"""Check the pinned stock ZIP offline, or reinstall it once on the known L508.
No arbitrary files, partial transfers, retries, aborts or forced resets.
"""
import argparse
import asyncio
import datetime
import hashlib
import io
import json
import os
from pathlib import Path
import struct
import zipfile
import zlib

from bleak import BleakClient, BleakScanner

from decode_init_packet import decode_packet
from l508_ctl import BATTERY_CHAR, DIS_FW, DIS_HW, DIS_SERIAL, MAGENE_CC04

ROOT = Path(__file__).resolve().parents[1] / "stock_firmware/nrf52"
ZIP = "dfu_L508_Radar_Nordic_M320_V0.116.zip"
BIN = "L508_NRF52832_S313_APP.bin"
DAT = "L508_NRF52832_S313_APP.dat"
SHA = {
    ZIP: "2bfab33601c2037175acea5934521b305f206e92caaab9645393b0df6231fef2",
    BIN: "e3b1161bb37e53262ef745346682d483b72cb7ab0d401af3ee24c4a4823d356d",
    DAT: "79488d435683ee34c110d4737d1825c1c7f08e1d384be04e24a6e0d5451a9092",
    "manifest.json": "f22fe3434da637dd71f2eb53059a4224bce3e1e38d8ae26db9a2441a01dc49b4",
}
APP_ID = os.environ.get("L508_APP_ID", "")
NAME = os.environ.get("L508_NAME", "L508")
FE59 = "0000fe59-0000-1000-8000-00805f9b34fb"
CP, PACKET, BUTTON = [f"8ec9000{i}-f315-4f60-9fb8-838830daea50" for i in (1, 2, 3)]


def log(*args):
    print(datetime.datetime.now().astimezone().isoformat(timespec="milliseconds"), *args, flush=True)


def require(ok, reason):
    if not ok:
        raise RuntimeError(reason)


def verify(name, data):
    digest = hashlib.sha256(data).hexdigest()
    log(name, len(data), "sha256", digest, "md5", hashlib.md5(data).hexdigest())
    require(digest == SHA[name], f"unexpected {name}")


def package():
    raw = (ROOT / ZIP).read_bytes()
    verify(ZIP, raw)
    with zipfile.ZipFile(io.BytesIO(raw)) as archive:
        require(sorted(archive.namelist()) == sorted([BIN, DAT, "manifest.json"]), "ZIP entries")
        files = {name: archive.read(name) for name in archive.namelist()}
    for name, data in files.items():
        verify(name, data)
        require(data == (ROOT / name).read_bytes(), f"saved copy differs: {name}")
    require(json.loads(files["manifest.json"]) == {
        "manifest": {"application": {"bin_file": BIN, "dat_file": DAT}}
    }, "unexpected manifest")
    dat, app = files[DAT], files[BIN]
    signed = decode_packet(dat)["signed_command"]
    init = signed["command"]["init"]
    require(signed["signature_type"] == "ECDSA_P256_SHA256" and len(signed["signature"]) == 64
            and signed["command"]["op_code"] == "INIT" and init["type"] == "APPLICATION"
            and init["app_size"] == len(app) == 63196 and init["sd_size"] == init["bl_size"] == 0
            and (init["fw_version"], init["hw_version"], init["sd_req"]) == (1, 52, [208])
            and not init["is_debug"] and init["hash"]["hash_type"] == "SHA256"
            and init["hash"]["hash"] == hashlib.sha256(app).digest()[::-1], "init mismatch")
    catalog = json.loads((ROOT / "response.json").read_bytes())["data"]
    node, = [n for n in catalog["nodes"] if n["firmware_version"] == "0.116"
             and n["hardware_version"] == 1 and n["node_id"] == 320]
    require(node["firmware_url"].endswith("/" + ZIP)
            and node["firmware_md5"] == "38b34862ea41db117535839f844ad60e", "catalog changed")
    log("WARNING: catalog MD5", node["firmware_md5"], "differs. ZIP and saved copies consistent.",
        "ECDSA signature present, verification left to bootloader.")
    return dat, app


async def discover(boot, expected=None):
    log("Discovering", "bootloader" if boot else "app")
    seen = await BleakScanner.discover(timeout=6, return_adv=True)
    matches = [(d, a) for d, a in seen.values()
               if (NAME and NAME in (a.local_name, d.name))
               or (APP_ID and d.address == APP_ID)
               or FE59 in a.service_uuids]
    require(len(matches) == 1, f"expected exactly one candidate, saw {len(matches)}")
    dev, adv = matches[0]
    log(dev.address, dev.name, adv.local_name, adv.rssi, adv.service_uuids)
    require((adv.local_name or dev.name) == NAME and dev.name in (None, NAME), "name")
    require(expected is None or dev.address == expected, "unexpected identifier")
    if boot:
        require(FE59 in adv.service_uuids, "no FE59 advertising")
    else:
        require((not APP_ID or dev.address == APP_ID) and adv.manufacturer_data.get(65535) ==
                bytes.fromhex("6b003f6c054001010074"), "app advertisement mismatch")
    return dev


def check_service(client, wanted):
    service = client.services.get_service(FE59)
    require(service is not None, "missing FE59")
    chars = {ch.uuid: ch for ch in service.characteristics}
    log("FE59", {k: v.properties for k, v in chars.items()})
    require(chars.keys() == wanted.keys(), "unexpected FE59 characteristics")
    for key, props in wanted.items():
        require(props.issubset(chars[key].properties), f"properties {key}")
    return chars


async def check_app(client):
    check_service(client, {BUTTON: {"write", "indicate"}})
    for uuid, value in [(DIS_SERIAL, os.environ.get("L508_SERIAL", "000000000").encode()), (DIS_HW, b"1"),
                        (DIS_FW, b"0.116"), (MAGENE_CC04, b"0x50")]:
        actual = bytes(await client.read_gatt_char(uuid))
        log(uuid, actual)
        require(actual == value, "unexpected app identity")
    battery, = await client.read_gatt_char(BATTERY_CHAR)
    log("Battery %", battery)
    require(50 <= battery <= 100, "battery outside bench range")


async def command(client, queue, payload, length=0, button=False):
    require(queue.empty(), "unsolicited notification")
    log("TX", payload.hex())
    async with asyncio.timeout(15):
        await client.write_gatt_char(BUTTON if button else CP, payload, response=True)
        reply = await queue.get()
    log("RX", reply.hex())
    header = bytes([0x20 if button else 0x60, payload[0], 1])
    require(reply[:3] == header and len(reply) == 3 + length, f"unexpected reply {reply.hex()}")
    return reply[3:]


async def transfer(client, queue, packet_size, dat, app):
    # Disable automatic receipts. Explicit cumulative CRC requests pace each burst.
    await command(client, queue, b"\x02\x00\x00")
    for kind, image in ((1, dat), (2, app)):
        response = await command(client, queue, bytes([6, kind]), 12)
        maximum, offset, crc = struct.unpack("<III", response)
        log("SELECT type", kind, "maximum", maximum, "offset", offset, "crc", hex(crc))
        require(offset == crc == 0, "nonempty transfer state, no resume")
        require(maximum in ((512,) if kind == 1 else (4096, 16384)), "unexpected object size")
        for start in range(0, len(image), maximum):
            end = min(start + maximum, len(image))
            log("CREATE type", kind, "range", start, end)
            await command(client, queue, struct.pack("<BBI", 1, kind, end - start))
            for index, pos in enumerate(range(start, end, packet_size), 1):
                require(queue.empty(), "unsolicited response during transfer")
                sent = min(pos + packet_size, end)
                await asyncio.wait_for(client.write_gatt_char(
                    PACKET, image[pos:sent], response=False), 5)
                await asyncio.sleep(0.02)
                if index % 12 == 0 or sent == end:
                    result = await command(client, queue, b"\x03", 8)
                    require(struct.unpack("<II", result) == (sent, zlib.crc32(image[:sent])),
                            f"offset/CRC mismatch at {sent}")
            log("Verified", end, f"CRC32 {zlib.crc32(image[:end]):08x}")
            await command(client, queue, b"\x04")
            log("EXECUTE success type", kind, "offset", end)


async def install(dat, app, boot_id):
    if boot_id is None:
        dev = await discover(False)
        disconnected = asyncio.Event()
        async with BleakClient(dev, disconnected_callback=lambda _: disconnected.set()) as client:
            await check_app(client)
            queue = asyncio.Queue()
            await client.start_notify(BUTTON, lambda _, data: queue.put_nowait(bytes(data)))
            await command(client, queue, b"\x01", button=True)
            await asyncio.wait_for(disconnected.wait(), 12)
            log("App disconnected after entry")
        await asyncio.sleep(2)

    dev = await discover(True, boot_id)
    reboot = asyncio.Event()
    async with BleakClient(dev, disconnected_callback=lambda _: reboot.set()) as client:
        chars = check_service(client, {CP: {"write", "notify"}, PACKET: {"write-without-response"}})
        require(client.services.get_characteristic(DIS_SERIAL) is None
                and client.services.get_characteristic(MAGENE_CC04) is None, "app services present")
        limit = chars[PACKET].max_write_without_response_size
        size = min(120, limit // 4 * 4)
        log("Packet limit", limit, "using", size)
        require(size >= 20, "unexpected packet size")
        queue = asyncio.Queue()
        await client.start_notify(CP, lambda _, data: queue.put_nowait(bytes(data)))
        await transfer(client, queue, size, dat, app)
        await asyncio.wait_for(reboot.wait(), 20)
        require(queue.empty(), "extra response after execute")
        log("Bootloader disconnected after final EXECUTE")
    await asyncio.sleep(5)
    dev = await discover(False)
    async with BleakClient(dev) as client:
        await check_app(client)
    log("Stock app identity verified. Compare dump and nodes next.")


async def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--install-stock-0116", action="store_true", help="write signed stock image once")
    parser.add_argument("--known-boot-id", help="only for an independently identified, idle bootloader")
    args = parser.parse_args()
    dat, app = package()
    if args.install_stock_0116:
        async with asyncio.timeout(300):
            await install(dat, app, args.known_boot_id)
    else:
        log("Offline checks passed. No BLE access.")


if __name__ == "__main__":
    try:
        asyncio.run(main())
    except Exception as exc:
        log("STOP, no retry or reset:", repr(exc))
        raise
