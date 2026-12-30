#!/usr/bin/env python3
"""Non-destructive Magene L508 / Nordic Secure DFU probe (bleak).

This script was written after the radar was found *not advertising* during the
session, so it has NOT been executed against hardware.  Read the safety notes
before using any option other than --scan / --read-gatt / --test-init.

Safety model
------------
* --scan            passive BLE scan only.
* --read-gatt       connects to the app (name "L508-XXXXX" or --address) and only
                    reads GATT values.  No writes.
* --test-init       offline: builds and prints the probe init packet.
* --probe-dfu       ONLY if the device is already in the DFU bootloader
                    (advertising "DfuTarg" / FE59): connects, reads the DFU
                    characteristics (no writes), and with --execute-reject
                    sends SELECT command -> CREATE command -> init packet
                    bytes -> EXECUTE.  It NEVER sends firmware/data-object
                    writes.  The init packet intentionally has:
                      * hw_version = 0xFFFFFFFF (wrong; bootloader hw=52)
                      * app_size   = 0x7FFFFFFF (would not fit)
                      * bad/missing ECDSA signature
                    Per nRF5 SDK 17.1 nrf_dfu_validation.c the bootloader
                    rejects this during nrf_dfu_validation_prevalidate()
                    BEFORE nrf_dfu_cache_prepare() can erase anything:
                      - if NRF_DFU_REQUIRE_SIGNED_APP_UPDATE=1:
                        result 0x05 (NRF_DFU_RES_CODE_INVALID_OBJECT)
                      - if signature is not required:
                        result 0x0B + ext 0x06 (HW_VERSION_FAILURE)
                    Both outcomes are safe.  A 0x01 (SUCCESS) response would
                    be unexpected and the script stops immediately.
* --enter-bootloader connects to the app and writes opcode 0x01 to
                    characteristic 8EC90003-... which sets GPREGRET=0xB1 and
                    resets into the bootloader.  This CHANGES DEVICE STATE.
                    Requires both --enter-bootloader and --i-understand.
                    After a rejected probe the app is still intact in flash;
                    a power cycle/button press returns to the app.  Do not
                    use unless you can physically power-cycle the radar.

Dependencies: pip install bleak   (tested target bleak 0.22+/1.x; any modern
version with BleakScanner.discover(return_adv=True) works).
"""
from __future__ import annotations

import argparse
import asyncio
import sys

try:
    from bleak import BleakClient, BleakScanner
    from bleak.exc import BleakError
except ImportError:  # allow --test-init to run without bleak
    BleakClient = BleakScanner = None
    BleakError = Exception

# ---------------------------------------------------------------------------
# UUIDs
# ---------------------------------------------------------------------------
DFU_SERVICE = "0000fe59-0000-1000-8000-00805f9b34fb"
DFU_CONTROL_POINT = "8ec90001-f315-4f60-9fb8-838830daea50"
DFU_PACKET = "8ec90002-f315-4f60-9fb8-838830daea50"
BUTTONLESS_DFU = "8ec90003-f315-4f60-9fb8-838830daea50"
MAGENE_SERVICE = "8ce5cc01-0a4d-11e9-ab14-d663bd873d93"
MAGENE_CC02 = "8ce5cc02-0a4d-11e9-ab14-d663bd873d93"
MAGENE_CC03 = "8ce5cc03-0a4d-11e9-ab14-d663bd873d93"
MAGENE_CC04 = "8ce5cc04-0a4d-11e9-ab14-d663bd873d93"
DIS_SERVICE = "0000180a-0000-1000-8000-00805f9b34fb"
DIS_CHARS = {
    "2a29": "Manufacturer",
    "2a24": "Model",
    "2a25": "Serial",
    "2a26": "Firmware revision",
    "2a27": "Hardware revision",
    "2a28": "Software revision",
}

# Secure DFU opcodes (nrf_dfu_req_handler.h)
OP_PROTOCOL_VERSION = 0x00
OP_CREATE = 0x01
OP_CRC_GET = 0x03
OP_EXECUTE = 0x04
OP_SELECT = 0x06
OP_MTU_GET = 0x07
OP_RESPONSE = 0x60
OBJ_TYPE_COMMAND = 0x01
RESULT = {
    0x01: "SUCCESS",
    0x02: "OP_CODE_NOT_SUPPORTED",
    0x03: "INVALID_PARAMETER",
    0x04: "INSUFFICIENT_RESOURCES",
    0x05: "INVALID_OBJECT (bad signature / requirements not met / parse)",
    0x07: "UNSUPPORTED_TYPE",
    0x08: "OPERATION_NOT_PERMITTED",
    0x0A: "OPERATION_FAILED",
    0x0B: "EXT_ERROR",
}
EXT_ERROR = {
    0x04: "INIT_COMMAND_INVALID",
    0x05: "FW_VERSION_FAILURE",
    0x06: "HW_VERSION_FAILURE",
    0x07: "SD_VERSION_FAILURE",
    0x08: "SIGNATURE_MISSING",
    0x09: "WRONG_HASH_TYPE",
    0x0A: "HASH_FAILED",
    0x0B: "WRONG_SIGNATURE_TYPE",
    0x0C: "VERIFICATION_FAILED",
    0x0D: "INSUFFICIENT_SPACE",
}


# ---------------------------------------------------------------------------
# Minimal protobuf encoder for the probe init packet
# ---------------------------------------------------------------------------
def _varint(v: int) -> bytes:
    out = bytearray()
    while True:
        b = v & 0x7F
        v >>= 7
        if v:
            out.append(b | 0x80)
        else:
            out.append(b)
            return bytes(out)


def _field_varint(num: int, v: int) -> bytes:
    return _varint((num << 3) | 0) + _varint(v)


def _field_bytes(num: int, data: bytes) -> bytes:
    return _varint((num << 3) | 2) + _varint(len(data)) + data


def build_test_init_packet(signature_mode: str = "bad") -> bytes:
    """Build a SignedCommand init packet that can only fail validation.

    * hw_version = 0xFFFFFFFF (bootloader expects 52)
    * app_size   = 0x7FFFFFFF (impossible size)
    * hash       = 32 zero bytes (hash of no firmware)
    * signature  = 64 zero bytes ("bad") or omitted ("missing")
    """
    init = b"".join([
        _field_varint(1, 1),                # fw_version = 1
        _field_varint(2, 0xFFFFFFFF),       # hw_version = wrong
        _field_bytes(3, _varint(0xD0)),     # sd_req = [S313 FWID 0xD0]
        _field_varint(4, 0),                # type = APPLICATION
        _field_varint(7, 0x7FFFFFFF),       # app_size = huge
        _field_bytes(8, _field_varint(1, 3) + _field_bytes(2, b"\x00" * 32)),
        _field_varint(9, 0),                # is_debug = false
    ])
    command = _field_varint(1, 1) + _field_bytes(2, init)  # op_code=INIT, init
    if signature_mode == "unsigned":
        return _field_bytes(1, command)  # Packet.command (no signature -> EXT_ERROR 0x08 if signed required)
    signed = _field_bytes(1, command) + _field_varint(2, 0)  # ECDSA_P256_SHA256
    if signature_mode != "missing":
        signed += _field_bytes(3, b"\x00" * 64)
    return _field_bytes(2, signed)  # Packet.signed_command


def format_dfu_response(data: bytes) -> str:
    if len(data) < 3 or data[0] != OP_RESPONSE:
        return f"non-response notification: {data.hex()}"
    op, res = data[1], data[2]
    text = f"op=0x{op:02x} result=0x{res:02x} ({RESULT.get(res, 'unknown')})"
    if res == 0x0B and len(data) > 3:
        text += f" ext=0x{data[3]:02x} ({EXT_ERROR.get(data[3], 'unknown')})"
    if op == OP_SELECT and len(data) >= 15:
        mx, off, crc = (int.from_bytes(data[i:i + 4], "little")
                        for i in (3, 7, 11))
        text += f" max_size={mx} offset={off} crc=0x{crc:08x}"
    if op in (OP_CREATE, OP_EXECUTE) and len(data) >= 11:
        off, crc = (int.from_bytes(data[i:i + 4], "little") for i in (3, 7))
        text += f" offset={off} crc=0x{crc:08x}"
    return text


# ---------------------------------------------------------------------------
# BLE helpers
# ---------------------------------------------------------------------------
async def scan(timeout: float = 8.0):
    devices = await BleakScanner.discover(timeout=timeout, return_adv=True)
    rows = []
    for addr, (dev, adv) in devices.items():
        name = dev.name or adv.local_name or ""
        mfr = {str(k): v.hex() for k, v in adv.manufacturer_data.items()}
        rows.append((addr, name, adv.rssi, adv.service_uuids, mfr))
    return rows


async def find_device(name_substr: str, timeout: float = 8.0,
                      service_substr: str | None = None):
    devices = await BleakScanner.discover(timeout=timeout, return_adv=True)
    for addr, (dev, adv) in devices.items():
        name = dev.name or adv.local_name or ""
        if name_substr and name_substr.lower() in name.lower():
            return dev, name
        svcs = [s.lower() for s in adv.service_uuids]
        if service_substr and any(service_substr.lower() in s for s in svcs):
            return dev, name
        if not service_substr and "8ce5cc01" in svcs:
            return dev, name
    return None, None


async def read_gatt(address: str | None):
    if BleakClient is None:
        raise SystemExit("bleak is not installed: pip install bleak")
    if not address:
        address, name = await find_device("27711")
        if not address:
            print("L508 app (name L508-XXXXX) not advertising. Is the radar awake?")
            return 1
        print(f"found {name!r} at {address}")
    async with BleakClient(address) as client:
        print(f"connected: {client.is_connected}")
        for service in client.services:
            print(f"\nservice {service.uuid} ({service.description})")
            for ch in service.characteristics:
                props = ",".join(ch.properties)
                val = ""
                if "read" in ch.properties:
                    try:
                        raw = await client.read_gatt_char(ch)
                        if ch.uuid.startswith("00002a") and len(raw) <= 32:
                            val = f" = {raw.decode('utf-8', 'replace')!r} ({raw.hex()})"
                        else:
                            val = f" = {raw.hex()}"
                    except Exception as e:  # pragma: no cover - device specific
                        val = f" <read failed: {e}>"
                print(f"  char {ch.uuid} [{props}]{val}")
    return 0


class DfuSession:
    def __init__(self, client: BleakClient, cp_uuid: str, verbose=True):
        self.client = client
        self.cp_uuid = cp_uuid
        self.verbose = verbose
        self.queue: asyncio.Queue[bytes] = asyncio.Queue()

    def _on_notify(self, _sender, data: bytearray):
        self.queue.put_nowait(bytes(data))

    async def start(self):
        await self.client.start_notify(self.cp_uuid, self._on_notify)

    async def stop(self):
        try:
            await self.client.stop_notify(self.cp_uuid)
        except Exception:
            pass

    async def command(self, payload: bytes, expect_op: int | None = None,
                      timeout: float = 5.0) -> bytes:
        # Drain stale notifications.
        while not self.queue.empty():
            self.queue.get_nowait()
        await self.client.write_gatt_char(self.cp_uuid, payload, response=True)
        resp = await asyncio.wait_for(self.queue.get(), timeout=timeout)
        if self.verbose:
            print(f"  CP write {payload.hex()} -> {resp.hex()}")
            print(f"    {format_dfu_response(resp)}")
        if expect_op is not None and (len(resp) < 2 or resp[1] != expect_op):
            raise RuntimeError(f"unexpected DFU response: {resp.hex()}")
        return resp


async def probe_bootloader(address: str | None, execute_reject: bool,
                           signature_mode: str, enter_bootloader: bool,
                           understand: bool):
    if BleakClient is None:
        raise SystemExit("bleak is not installed: pip install bleak")
    if execute_reject and not understand:
        raise SystemExit("Refusing to send DFU objects without --i-understand.")
    if enter_bootloader and not understand:
        raise SystemExit("Refusing to enter bootloader without --i-understand.")

    if enter_bootloader:
        if not address:
            address, name = await find_device("27711")
            if not address:
                print("L508 app not advertising; cannot enter bootloader.")
                return 1
            print(f"found app {name!r} at {address}")
        async with BleakClient(address) as app_client:
            ind_q: asyncio.Queue[bytes] = asyncio.Queue()

            def _on_ind(_sender, data: bytearray):
                ind_q.put_nowait(bytes(data))

            print("enabling indications on buttonless DFU characteristic ...")
            await app_client.start_notify(BUTTONLESS_DFU, _on_ind)
            print("entering bootloader via buttonless write 0x01 ...")
            try:
                await app_client.write_gatt_char(BUTTONLESS_DFU, b"\x01",
                                                 response=True)
                try:
                    ind = await asyncio.wait_for(ind_q.get(), timeout=3.0)
                    print(f"  buttonless indication: {ind.hex()}")
                except asyncio.TimeoutError:
                    print("  (no buttonless indication received before timeout)")
            except Exception as e:
                print(f"  (disconnect/reset during buttonless write: {e})")
            await asyncio.sleep(1.5)
        print("waiting for DFU bootloader (DfuTarg / FE59) to advertise ...")
        address = None
        for _ in range(15):
            address, name = await find_device("dfu", timeout=3.0,
                                              service_substr="0000fe59")
            if address:
                print(f"found {name!r} at {getattr(address, 'address', address)}")
                break
        if not address:
            print("DFU bootloader not found. Power-cycle the radar to return to the app.")
            return 1
    elif not address:
        address, name = await find_device("dfu", timeout=8.0,
                                          service_substr="0000fe59")
        if not address:
            print("DFU bootloader (DfuTarg / FE59) not advertising. Put the radar in DFU "
                  "mode first (see --enter-bootloader) or pass --address.")
            return 1
        print(f"found {name!r} at {address}")

    async with BleakClient(address) as client:
        print(f"connected to DFU target: {client.is_connected}")
        # Discover services / characteristics.
        cp_uuid = None
        pkt_uuid = None
        for service in client.services:
            if service.uuid.lower().startswith(DFU_SERVICE[:8]):
                print(f"service {service.uuid}")
                for ch in service.characteristics:
                    print(f"  char {ch.uuid} [{','.join(ch.properties)}]")
                    if ch.uuid.lower() == DFU_CONTROL_POINT:
                        cp_uuid = ch.uuid
                    elif ch.uuid.lower() == DFU_PACKET:
                        pkt_uuid = ch.uuid
        if not cp_uuid or not pkt_uuid:
            print("DFU service/characteristics not found; is this DfuTarg?")
            return 1
        if not execute_reject:
            print("read-only inspection complete; pass --execute-reject to "
                  "send the rejecting init packet.")
            return 0

        init = build_test_init_packet(signature_mode)
        print(f"\nProbe init packet: {len(init)} bytes, mode={signature_mode}, "
              f"hw_version=0xffffffff, app_size=0x7fffffff")
        print(f"  {init.hex()}")

        session = DfuSession(client, cp_uuid)
        await session.start()
        try:
            # Optional protocol sanity ping (read-only w.r.t. flash).
            await session.command(bytes([OP_PROTOCOL_VERSION]),
                                  expect_op=OP_PROTOCOL_VERSION)

            # 1. Select command object.
            r = await session.command(bytes([OP_SELECT, OBJ_TYPE_COMMAND]),
                                      expect_op=OP_SELECT)
            if r[2] != 0x01:
                print("SELECT failed; aborting.")
                return 1

            # 2. Create command object sized to our init packet.
            create = bytes([OP_CREATE, OBJ_TYPE_COMMAND]) + len(init).to_bytes(4, "little")
            r = await session.command(create, expect_op=OP_CREATE)
            if r[2] != 0x01:
                print("CREATE failed; aborting (no flash touched).")
                return 1

            # 3. Write init packet bytes to DFU Packet (RAM buffer only).
            mtu = max(20, getattr(client, "mtu_size", 23) - 3)
            for i in range(0, len(init), mtu):
                chunk = init[i:i + mtu]
                await client.write_gatt_char(pkt_uuid, chunk, response=False)
                await asyncio.sleep(0.05)
            print(f"  wrote {len(init)} init-packet bytes to DFU Packet")

            # 4. Execute command object -> validation.
            r = await session.command(bytes([OP_EXECUTE]),
                                      expect_op=OP_EXECUTE)
            result = r[2] if len(r) > 2 else None
            ext = r[3] if len(r) > 3 else None
            print("\n=== RESULT ===")
            if result == 0x05:
                print("Bootloader REJECTED at signature validation "
                      "(result 0x05 INVALID_OBJECT). "
                      "=> SIGNED APP UPDATES ARE ENFORCED.")
                print("No firmware was written; flash was not erased "
                      "(validation precedes nrf_dfu_cache_prepare).")
            elif result == 0x0B and ext == 0x08:
                print("Bootloader decoded packet and REJECTED with "
                      "EXT_ERROR 0x08 (SIGNATURE_MISSING). "
                      "=> UNAMBIGUOUSLY CONFIRMED: SIGNED APP UPDATES ARE ENFORCED.")
                print("No firmware was written; flash was not erased.")
            elif result == 0x0B and ext == 0x06:
                print("Bootloader REJECTED at hw_version check "
                      "(EXT_ERROR 0x06 HW_VERSION_FAILURE). "
                      "=> Signature is NOT required for app updates "
                      "(or signature check was bypassed).")
                print("No firmware was written; flash was not erased.")
            elif result == 0x01:
                print("UNEXPECTED SUCCESS! Our intentionally invalid init "
                      "packet was accepted. Stopping without writing data.")
            else:
                print(f"Other rejection result 0x{result:02x}; no firmware "
                      "was written.")
            # Abort cleanly (sends DFU ABORT opcode, resets progress state).
            try:
                await session.command(bytes([0x0C]))
            except Exception as e:
                print(f"abort notification not received: {e}")
            return 0
        finally:
            await session.stop()


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--scan", action="store_true", help="passive scan")
    ap.add_argument("--read-gatt", action="store_true",
                    help="connect to app and read all readable GATT values")
    ap.add_argument("--test-init", action="store_true",
                    help="offline: print probe init packet and exit")
    ap.add_argument("--probe-dfu", action="store_true",
                    help="connect to DfuTarg bootloader (read-only unless --execute-reject)")
    ap.add_argument("--execute-reject", action="store_true",
                    help="with --probe-dfu: send rejecting init packet (needs --i-understand)")
    ap.add_argument("--enter-bootloader", action="store_true",
                    help="write buttonless DFU 0x01 to app (needs --i-understand)")
    ap.add_argument("--i-understand", action="store_true",
                    help="confirm state-changing DFU probe / reboot into bootloader")
    ap.add_argument("--address", help="BLE address/UUID to use")
    ap.add_argument("--signature-mode", choices=["bad", "missing", "unsigned"], default="bad")
    ap.add_argument("--timeout", type=float, default=8.0)
    args = ap.parse_args()

    if args.test_init:
        for mode in ("bad", "missing"):
            pkt = build_test_init_packet(mode)
            print(f"signature={mode}: {len(pkt)} bytes")
            print(pkt.hex())
        return 0

    if args.scan:
        rows = asyncio.run(scan(args.timeout))
        print(f"{len(rows)} devices:")
        for addr, name, rssi, svcs, mfr in rows:
            print(f"  {addr} name={name!r} rssi={rssi} svcs={svcs} mfr={mfr}")
        return 0

    if args.read_gatt:
        return asyncio.run(read_gatt(args.address))

    if args.probe_dfu or args.enter_bootloader:
        return asyncio.run(probe_bootloader(
            args.address, args.execute_reject, args.signature_mode,
            args.enter_bootloader, args.i_understand))

    ap.print_help()
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
