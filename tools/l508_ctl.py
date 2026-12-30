#!/usr/bin/env python3
"""Open-source BLE controller, diagnostic dumper, live radar viewer, and
battery logger for the sealed Magene L508 radar tail light.

Uses the reverse-engineered Magene custom GATT service (8ce5cc01-...)
documented in BLE_PROTOCOL.md. No Magene account or phone app required.

Examples:
  .venv/bin/python l508_ctl.py dump
  .venv/bin/python l508_ctl.py watch --poll
  .venv/bin/python l508_ctl.py watch --stream
  .venv/bin/python l508_ctl.py set --quiet-brightness 50 --fix-warning-limit
  .venv/bin/python l508_ctl.py battery-log --interval 30 --csv battery.csv
  .venv/bin/python l508_ctl.py radar-cfg
  .venv/bin/python l508_ctl.py tune-live                                  # read
  .venv/bin/python l508_ctl.py tune-live --mag-offset-db -3 --cfar-db 15  # set until AT32 restart
  .venv/bin/python l508_ctl.py tune-live --reset
"""
from __future__ import annotations

import argparse
import asyncio
import csv
import datetime as dt
import os
import struct
import sys
import time
from typing import Optional

from bleak import BleakClient, BleakScanner

_TOOLS_DIR = os.path.dirname(os.path.abspath(__file__))
if _TOOLS_DIR not in sys.path:
    sys.path.insert(0, _TOOLS_DIR)

import tune_at32 as tune  # noqa: E402

MAGENE_CC02 = "8ce5cc02-0a4d-11e9-ab14-d663bd873d93"
MAGENE_CC03 = "8ce5cc03-0a4d-11e9-ab14-d663bd873d93"
MAGENE_CC04 = "8ce5cc04-0a4d-11e9-ab14-d663bd873d93"
BATTERY_CHAR = "00002a19-0000-1000-8000-00805f9b34fb"
DIS_MODEL = "00002a24-0000-1000-8000-00805f9b34fb"
DIS_SERIAL = "00002a25-0000-1000-8000-00805f9b34fb"
DIS_FW = "00002a26-0000-1000-8000-00805f9b34fb"
DIS_HW = "00002a27-0000-1000-8000-00805f9b34fb"

MODE_NAMES = {
    0: "Solid",
    1: "Flashing",
    2: "Pulse",
    3: "Peloton",
    4: "Rotation",
    5: "QuickFlash",
    6: "RadarOnly",
}


def fmt_mode_mask(mask: int) -> str:
    on = [f"{i}:{MODE_NAMES[i]}" for i in range(7) if mask & (1 << i)]
    return f"0x{mask:02x} [{', '.join(on) if on else 'none'}]"


def fmt_peak_valley(val: int) -> str:
    peak = val & 0xFFFF
    valley = (val >> 16) & 0xFFFF
    return f"0x{val:08x} (peak={peak} [{2*peak+20}%], valley={valley} [{2*valley}%])"


def decode_w08_targets(payload: bytes) -> dict:
    """Decode the 26-byte payload from W 0x08 (0x2E904)."""
    if len(payload) < 25:
        return {"raw": payload.hex(), "count": 0, "targets": [], "status": b""}
    count = payload[0]
    targets = []
    for i in range(8):
        rng_m = payload[1 + 2 * i]
        spd_raw = payload[2 + 2 * i]
        if i < count or rng_m > 0 or spd_raw > 0:
            targets.append({
                "index": i + 1,
                "range_m": rng_m,
                "speed_mps": round(spd_raw / 5.0, 1),
                "speed_kph": round((spd_raw / 5.0) * 3.6, 1),
            })
    return {
        "count": count,
        "targets": targets,
        "status": payload[17:25],
        "radar_git_hash": payload[17:25].split(b"\x00", 1)[0].decode("ascii", "replace"),
    }


def decode_ant_page(page: bytes) -> str:
    """Decode an 8-byte ANT+ Bike Radar page streamed via W 0x09 0x01."""
    if len(page) != 8:
        return f"len={len(page)} hex={page.hex()}"
    pg = page[0]
    if pg in (0x30, 0x31):
        base = 1 if pg == 0x30 else 5
        threat_byte = page[1]
        # ANT+ Bike Radar pages 48/49: 4 targets per page
        # Byte 1: 4 x 2-bit threat levels (0=none, 1=approaching, 2=fast)
        # Bytes 2..4: 4 x 6-bit range (3.125 m steps)
        # Bytes 5..7: 4 x 6-bit closing speed (3.04 m/s steps in Magene's packer)
        ranges_24 = page[2] | (page[3] << 8) | (page[4] << 16)
        speeds_24 = page[5] | (page[6] << 8) | (page[7] << 16)
        parts = []
        for i in range(4):
            thr = (threat_byte >> (2 * i)) & 0x3
            rc = (ranges_24 >> (6 * i)) & 0x3F
            sc = (speeds_24 >> (6 * i)) & 0x3F
            if thr or rc or sc:
                parts.append(
                    f"T{base+i}(thr={thr}, ~{rc*3.125:.1f}m, ~{sc*3.04:.1f}m/s)"
                )
        return f"ANT 0x{pg:02x} [{', '.join(parts) if parts else 'clear'}]"
    return f"ANT 0x{pg:02x} data={page[1:].hex()}"


class L508Client:
    def __init__(self, client: BleakClient):
        self.client = client
        self.resp_q: asyncio.Queue[bytes] = asyncio.Queue()
        self.stream_q: asyncio.Queue[bytes] = asyncio.Queue()
        self.cc03_q: asyncio.Queue[bytes] = asyncio.Queue()
        self._stream_active = False

    def _on_cc02(self, _sender, data: bytearray):
        raw = bytes(data)
        if self._stream_active and len(raw) == 11 and raw[:3] == b"W\x09\x00":
            self.stream_q.put_nowait(raw[3:])
            return
        self.resp_q.put_nowait(raw)

    def _on_cc03(self, _sender, data: bytearray):
        self.cc03_q.put_nowait(bytes(data))

    async def start(self):
        await self.client.start_notify(MAGENE_CC02, self._on_cc02)
        await self.client.start_notify(MAGENE_CC03, self._on_cc03)

    async def stop(self):
        for uuid in (MAGENE_CC02, MAGENE_CC03):
            try:
                await self.client.stop_notify(uuid)
            except Exception:
                pass

    async def q_cmd(self, opcode: int, body: bytes = b"\x00\x00\x00",
                    timeout: float = 4.0) -> bytes:
        """Send a 'Q' command on 8ce5cc03 (minimum 7 bytes: 'Q', op, len_lo, len_hi, body...)."""
        while not self.cc03_q.empty():
            self.cc03_q.get_nowait()
        if len(body) < 3:
            body = body.ljust(3, b"\x00")
        frame = bytes([0x51, opcode]) + struct.pack("<H", len(body)) + body
        await self.client.write_gatt_char(MAGENE_CC03, frame, response=True)
        deadline = time.monotonic() + timeout
        while True:
            rem = deadline - time.monotonic()
            if rem <= 0:
                raise asyncio.TimeoutError(f"Timeout waiting for Q 0x{opcode:02x}")
            resp = await asyncio.wait_for(self.cc03_q.get(), timeout=rem)
            if len(resp) >= 4 and resp[0] == 0x51 and resp[1] == opcode:
                return resp

    async def cmd(self, opcode: int, payload: bytes = b"",
                  timeout: float = 3.0) -> tuple[int, bytes]:
        while not self.resp_q.empty():
            self.resp_q.get_nowait()
        frame = bytes([0x57, opcode]) + payload
        await self.client.write_gatt_char(MAGENE_CC02, frame, response=True)
        deadline = time.monotonic() + timeout
        while True:
            rem = deadline - time.monotonic()
            if rem <= 0:
                raise asyncio.TimeoutError(f"Timeout waiting for W 0x{opcode:02x}")
            resp = await asyncio.wait_for(self.resp_q.get(), timeout=rem)
            if len(resp) >= 3 and resp[0] == 0x57 and resp[1] == opcode:
                return resp[2], resp[3:]

    async def read_u32(self, opcode: int, sub_zero: bool = False) -> tuple[int, int]:
        st, body = await self.cmd(opcode, b"\x00" if sub_zero else b"")
        val = struct.unpack_from("<I", body, 0)[0] if len(body) >= 4 else 0
        return st, val

    async def write_u32(self, opcode: int, value: int,
                        sub_one: bool = False) -> tuple[int, Optional[int]]:
        prefix = b"\x01" if sub_one else b""
        st, body = await self.cmd(opcode, prefix + struct.pack("<I", value))
        val = struct.unpack_from("<I", body, 0)[0] if len(body) >= 4 else None
        return st, val


async def connect_l508(address: Optional[str], timeout: float = 8.0) -> BleakClient:
    if address:
        client = BleakClient(address, timeout=12.0)
        await client.connect()
        return client

    def _match(dev, adv) -> bool:
        name = dev.name or adv.local_name or ""
        mfr = adv.manufacturer_data.get(65535, b"")
        return "27711" in name or (len(mfr) >= 7 and mfr[0:2] == b"\x6b\x00" and mfr[5:7] == b"\x40\x01")

    dev = await BleakScanner.find_device_by_filter(_match, timeout=timeout)
    if dev is None:
        raise SystemExit("L508 not found advertising. Wake the radar and close Magene Utility.")
    print(f"Found L508 {dev.name!r} ({dev.address})")
    client = BleakClient(dev, timeout=12.0)
    await client.connect()
    return client


async def cmd_dump(args):
    client = await connect_l508(args.address, args.timeout)
    async with client:
        l508 = L508Client(client)
        await l508.start()
        try:
            batt_raw = await client.read_gatt_char(BATTERY_CHAR)
            batt = batt_raw[0]
            fw = (await client.read_gatt_char(DIS_FW)).decode("utf-8", "replace")
            hw = (await client.read_gatt_char(DIS_HW)).decode("utf-8", "replace")
            serial = (await client.read_gatt_char(DIS_SERIAL)).decode("utf-8", "replace")
            proto = (await client.read_gatt_char(MAGENE_CC04)).decode("utf-8", "replace")

            _, sleep_min = await l508.read_u32(0x00)
            _, radar_mask = await l508.read_u32(0x02)
            _, flash_ms = await l508.read_u32(0x04)
            _, pulse_ms = await l508.read_u32(0x06)
            _, cur_mode = await l508.read_u32(0x0A, sub_zero=True)
            _, modes_en = await l508.read_u32(0x0B, sub_zero=True)
            _, brake_mask = await l508.read_u32(0x0C, sub_zero=True)
            _, warn_word = await l508.read_u32(0x0D, sub_zero=True)
            _, solid_bri = await l508.read_u32(0x0E, sub_zero=True)
            _, peloton_bri = await l508.read_u32(0x0F, sub_zero=True)
            _, m1_pv = await l508.read_u32(0x40, sub_zero=True)
            _, m2_pv = await l508.read_u32(0x41, sub_zero=True)
            _, m4_pv = await l508.read_u32(0x42, sub_zero=True)
            _, rot_ms = await l508.read_u32(0x43, sub_zero=True)
            _, quiet_bri = await l508.read_u32(0x44, sub_zero=True)
            _, qf_bri = await l508.read_u32(0x45, sub_zero=True)

            acc_st, _ = await l508.cmd(0x10)
            temp_st, temp_body = await l508.cmd(0x11)
            uicr_st, uicr_body = await l508.cmd(0x55)
            w08_st, w08_body = await l508.cmd(0x08)

            est_true_batt = max(0, batt - 5) if batt >= 10 else batt
            temp_val = struct.unpack("<b", temp_body[:1])[0] if temp_body else None
            uicr_val = struct.unpack("<H", uicr_body[:2])[0] if len(uicr_body) >= 2 else None
            warn_en = warn_word & 0xFFFF
            warn_lim = (warn_word >> 16) & 0xFFFF

            print("\n=== Magene L508 Status & Settings ===")
            print(f"  Firmware / HW / Serial : {fw} / rev {hw} / {serial} (CC04={proto})")
            print(f"  Battery (BLE 0x2A19)   : {batt}% reported (~{est_true_batt}% de-offset)")
            print(f"  Active Light Mode (0A) : {cur_mode} ({MODE_NAMES.get(cur_mode, 'unknown')})")
            print(f"  Auto-Sleep Timeout (00): {sleep_min} min")
            print(f"  Radar Enabled (02)     : {fmt_mode_mask(radar_mask)}")
            print(f"  Enabled Modes (0B)     : {fmt_mode_mask(modes_en)}")
            print(f"  Brake Light (0C)       : {fmt_mode_mask(brake_mask)}")
            print(f"  Warning Flash (0D lo)  : {fmt_mode_mask(warn_en)}")
            print(f"  5-Flash Limit (0D hi)  : {fmt_mode_mask(warn_lim)}  <-- high bits cause first-car suppression")
            print(f"  Quiet Brightness (44)  : {quiet_bri}% (no-car multiplier; 50..100%)")
            print(f"  Solid Brightness (0E)  : {solid_bri} (0..200)")
            print(f"  Peloton Bright (0F)    : {peloton_bri} (0..100)")
            print(f"  QuickFlash Bright (45) : {qf_bri} (0..200)")
            print(f"  Flash Period (04)      : {flash_ms} ms | duty (40): {fmt_peak_valley(m1_pv)}")
            print(f"  Pulse Period (06)      : {pulse_ms} ms | duty (41): {fmt_peak_valley(m2_pv)}")
            print(f"  Rotation Step (43)     : {rot_ms} ms | duty (42): {fmt_peak_valley(m4_pv)}")
            print("\n=== Diagnostics ===")
            print(f"  Accel Level Check (10) : {'LEVEL (ok)' if acc_st == 0 else f'TILTED (status={acc_st})'}")
            print(f"  NTC Temp Raw (11)      : raw_signed={temp_val} (byte=0x{temp_body.hex() if temp_body else '--'}, status={temp_st})")
            print(f"  UICR 0x10001088 (55)   : {f'0x{uicr_val:04x}' if uicr_val is not None else 'n/a'} (status={uicr_st})")

            snap = decode_w08_targets(w08_body)
            print(f"  Live Radar (08, st={w08_st}) : count={snap['count']}, AT32_hash={snap['radar_git_hash']!r} ({snap['status'].hex()})")
            for t in snap["targets"]:
                print(f"    Target {t['index']}: {t['range_m']:3d} m @ {t['speed_mps']:4.1f} m/s ({t['speed_kph']:5.1f} km/h)")
        finally:
            await l508.stop()


def _parse_q22_node(resp: bytes) -> dict:
    # Live 17-byte response from nRF 0x33a96:
    # [0]='Q', [1]=0x22, [2..3]=0x000d (len 13), [4]=node_idx, [5]=sub, [6]=0, [7]=status,
    # [8]=type (0x01), [9..10]=product_id (u16 LE, 320=0x0140),
    # [11..12]=node_id (u16 LE, 0=nRF / 263=AT32),
    # [13..14]=hw_ver (u16 LE, 1), [15..16]=fw_u16 (u16 LE, 116=0.116 / 112=0.112)
    if len(resp) < 17:
        return {"raw": resp.hex()}
    node_type = resp[8]
    product_id = struct.unpack_from("<H", resp, 9)[0]
    node_id = struct.unpack_from("<H", resp, 11)[0]
    hw_ver = struct.unpack_from("<H", resp, 13)[0]
    fw_u16 = struct.unpack_from("<H", resp, 15)[0]
    return {
        "raw": resp.hex(),
        "status": resp[7],
        "node_type": node_type,
        "product_id": product_id,
        "node_id": node_id,
        "hw_ver": hw_ver,
        "fw_u16": fw_u16,
    }


async def cmd_nodes(args):
    client = await connect_l508(args.address, args.timeout)
    async with client:
        l508 = L508Client(client)
        await l508.start()
        try:
            r20 = await l508.q_cmd(0x20, b"\x00\x00\x00")
            r21 = await l508.q_cmd(0x21, b"\x00\x00\x00")
            r22_n0 = await l508.q_cmd(0x22, b"\x00\x01\x00")
            r22_n1 = await l508.q_cmd(0x22, b"\x01\x03\x00", timeout=6.0)
            r2b = await l508.q_cmd(0x2B, b"\x00\x00\x00")
            print("=== CC03 ('Q') Multi-MCU Node Info ===")
            print(f"  Q 0x20 (status/batt) : {r20.hex()}")
            print(f"  Q 0x21 (node dir)    : {r21.hex()}")
            print(f"  Q 0x22 Node 0 (nRF)  : {r22_n0.hex()} -> {_parse_q22_node(r22_n0)}")
            print(f"  Q 0x22 Node 1 (AT32) : {r22_n1.hex()} -> {_parse_q22_node(r22_n1)}")
            print(f"  Q 0x2B (FDS rec 6)   : {r2b.hex()}")
        finally:
            await l508.stop()


async def cmd_watch(args):
    client = await connect_l508(args.address, args.timeout)
    csv_file = open(args.csv, "w", newline="") if args.csv else None
    writer = csv.writer(csv_file) if csv_file else None
    async with client:
        l508 = L508Client(client)
        await l508.start()
        try:
            if args.stream:
                l508._stream_active = True
                st, _ = await l508.cmd(0x09, b"\x01")
                print(f"Enabled ANT+ radar page stream (W 0x09 01 -> st={st}). Ctrl-C to stop.")
                if writer:
                    writer.writerow(["timestamp", "hex", "decoded"])
                end_at = time.monotonic() + args.duration if args.duration else None
                while end_at is None or time.monotonic() < end_at:
                    try:
                        page = await asyncio.wait_for(l508.stream_q.get(), timeout=1.0)
                    except asyncio.TimeoutError:
                        continue
                    ts = dt.datetime.now().strftime("%H:%M:%S.%f")[:-3]
                    dec = decode_ant_page(page)
                    print(f"[{ts}] {dec}")
                    if writer:
                        writer.writerow([ts, page.hex(), dec])
                        csv_file.flush()
            else:
                print(f"Polling high-res radar targets (W 0x08) at {args.hz} Hz. Ctrl-C to stop.")
                if writer:
                    writer.writerow(["timestamp", "count", "targets", "status_hex"])
                period = 1.0 / max(0.2, args.hz)
                end_at = time.monotonic() + args.duration if args.duration else None
                while end_at is None or time.monotonic() < end_at:
                    t0 = time.monotonic()
                    _, body = await l508.cmd(0x08)
                    snap = decode_w08_targets(body)
                    ts = dt.datetime.now().strftime("%H:%M:%S.%f")[:-3]
                    t_str = ", ".join(
                        f"#{t['index']}:{t['range_m']}m/{t['speed_kph']}kph"
                        for t in snap["targets"]
                    ) or "clear"
                    print(f"[{ts}] count={snap['count']} | {t_str} | st={snap['status'].hex()}")
                    if writer:
                        writer.writerow([ts, snap["count"], t_str, snap["status"].hex()])
                        csv_file.flush()
                    await asyncio.sleep(max(0.0, period - (time.monotonic() - t0)))
        except KeyboardInterrupt:
            pass
        finally:
            if args.stream:
                l508._stream_active = False
                try:
                    await l508.cmd(0x09, b"\x00")
                except Exception:
                    pass
            await l508.stop()
            if csv_file:
                csv_file.close()


async def cmd_set(args):
    client = await connect_l508(args.address, args.timeout)
    async with client:
        l508 = L508Client(client)
        await l508.start()
        try:
            if args.fix_warning_limit:
                _, cur = await l508.read_u32(0x0D, sub_zero=True)
                new_val = cur & 0xFFFF
                st, rb = await l508.write_u32(0x0D, new_val, sub_one=True)
                print(f"W 0x0D warning word: 0x{cur:08x} -> 0x{new_val:08x} (st={st}, readback=0x{(rb or 0):08x})")
            if args.warning_word is not None:
                val = int(args.warning_word, 0)
                st, rb = await l508.write_u32(0x0D, val, sub_one=True)
                print(f"W 0x0D warning word -> 0x{val:08x} (st={st}, readback=0x{(rb or 0):08x})")
            if args.quiet_brightness is not None:
                v = max(50, min(100, args.quiet_brightness))
                st, rb = await l508.write_u32(0x44, v, sub_one=True)
                print(f"W 0x44 quiet brightness -> {v}% (st={st}, readback={rb}%)")
            if args.sleep_min is not None:
                st, rb = await l508.write_u32(0x01, args.sleep_min, sub_one=False)
                print(f"W 0x01 auto-sleep -> {args.sleep_min} min (st={st}, readback={rb})")
            if args.solid_brightness is not None:
                v = max(0, min(200, args.solid_brightness))
                st, rb = await l508.write_u32(0x0E, v, sub_one=True)
                print(f"W 0x0E solid brightness -> {v} (st={st}, readback={rb})")
            if args.peloton_brightness is not None:
                v = max(0, min(100, args.peloton_brightness))
                st, rb = await l508.write_u32(0x0F, v, sub_one=True)
                print(f"W 0x0F peloton brightness -> {v} (st={st}, readback={rb})")
            if args.quickflash_brightness is not None:
                v = max(0, min(200, args.quickflash_brightness))
                st, rb = await l508.write_u32(0x45, v, sub_one=True)
                print(f"W 0x45 quickflash brightness -> {v} (st={st}, readback={rb})")
            if args.flash_interval is not None:
                v = max(100, min(4000, args.flash_interval))
                st, _ = await l508.write_u32(0x05, v, sub_one=False)
                _, rb = await l508.read_u32(0x04)
                print(f"W 0x05 flash interval -> {v} ms (st={st}, readback={rb} ms)")
            if args.pulse_interval is not None:
                v = max(1000, min(8000, args.pulse_interval))
                st, _ = await l508.write_u32(0x07, v, sub_one=False)
                _, rb = await l508.read_u32(0x06)
                print(f"W 0x07 pulse interval -> {v} ms (st={st}, readback={rb} ms)")
            if args.rotation_interval is not None:
                v = max(50, min(300, args.rotation_interval))
                st, rb = await l508.write_u32(0x43, v, sub_one=True)
                print(f"W 0x43 rotation step -> {v} ms (st={st}, readback={rb} ms)")
            if args.cycle_mode:
                st, body = await l508.cmd(0x0A, b"\x01")
                mode = struct.unpack_from("<I", body, 0)[0] if len(body) >= 4 else -1
                print(f"W 0x0A cycle mode -> {mode} ({MODE_NAMES.get(mode, '?')}, st={st})")
            if args.find:
                st, _ = await l508.cmd(0x12)
                print(f"W 0x12 find blink (st={st})")
        finally:
            await l508.stop()


async def cmd_battery_log(args):
    if args.csv:
        os.makedirs(os.path.dirname(os.path.abspath(args.csv)), exist_ok=True)
    csv_file = open(args.csv, "a", newline="") if args.csv else None
    writer = csv.writer(csv_file) if csv_file else None
    if writer and os.path.getsize(args.csv) == 0:
        writer.writerow(["iso_time", "elapsed_s", "mode", "mode_name", "quiet_bri", "batt_reported", "batt_deoffset", "temp_raw", "target_count"])
        csv_file.flush()
    t_start = time.monotonic()
    first_batt = None
    first_t = None
    print(f"Logging battery/mode/temp every {args.interval}s -> {args.csv or 'stdout'}. Ctrl-C to stop.", flush=True)
    try:
        while True:
            try:
                client = await connect_l508(args.address, args.timeout)
                async with client:
                    l508 = L508Client(client)
                    await l508.start()
                    if args.keep_awake:
                        st, rb = await l508.write_u32(0x01, 1440, sub_one=False)
                        print(f"[battery-log] set auto-sleep -> 1440 min (st={st}, rb={rb})", flush=True)
                    try:
                        while True:
                            batt = (await client.read_gatt_char(BATTERY_CHAR))[0]
                            est = max(0, batt - 5) if batt >= 10 else batt
                            _, mode = await l508.read_u32(0x0A, sub_zero=True)
                            _, qbri = await l508.read_u32(0x44, sub_zero=True)
                            _, temp_b = await l508.cmd(0x11)
                            temp_raw = struct.unpack("<b", temp_b[:1])[0] if temp_b else None
                            _, w08_b = await l508.cmd(0x08)
                            cnt = w08_b[0] if w08_b else 0
                            now_iso = dt.datetime.now().isoformat(timespec="seconds")
                            elapsed = int(time.monotonic() - t_start)
                            if first_batt is None:
                                first_batt, first_t = batt, time.monotonic()
                            rate_str = ""
                            dt_hr = (time.monotonic() - first_t) / 3600.0
                            if dt_hr > 0.05 and first_batt > batt:
                                rate = (first_batt - batt) / dt_hr
                                rate_str = f" (~{rate:.1f}%/hr, est {100.0/rate:.1f}h total)"
                            mname = MODE_NAMES.get(mode, str(mode))
                            print(f"[{now_iso} +{elapsed:5d}s] mode={mname} quiet={qbri}% batt={batt}% (~{est}%){rate_str} temp_raw={temp_raw} targets={cnt}", flush=True)
                            if writer:
                                writer.writerow([now_iso, elapsed, mode, mname, qbri, batt, est, temp_raw, cnt])
                                csv_file.flush()
                            await asyncio.sleep(args.interval)
                    finally:
                        await l508.stop()
            except KeyboardInterrupt:
                raise
            except (Exception, SystemExit) as e:
                print(f"[{dt.datetime.now().isoformat(timespec='seconds')}] Waiting for L508 ({e}); retrying in 10s...", flush=True)
                await asyncio.sleep(10.0)
    except KeyboardInterrupt:
        pass
    finally:
        if csv_file:
            csv_file.close()


def pack_interleaved(buf: bytes) -> bytes:
    """Pack bytes into AT32 0x0800b278 (index, value) interleaved format + u32_le sum."""
    out = bytearray()
    for i, b in enumerate(buf):
        out.append(i)
        out.append(b)
    out.extend(struct.pack("<I", sum(buf)))
    return bytes(out)


def build_mode1_selftest_payload(
    frames: int = 16,
    timeout_ms: float = 5000.0,
    target_range_m: float = 10.0,
    range_tol_m: float = 5.0,
    target_vel_mps: float = 0.0,
    vel_tol_mps: float = 5.0,
    min_hit_rate: float = 60.0,
    snr_thresh: float = 4.0,
) -> bytes:
    """Build 240-byte W 0x20 (MG 0xAB) Mode 1 RF self-test payload."""
    cfg = struct.pack(
        "<Ifffffff",
        max(8, min(32, frames)),
        timeout_ms,
        target_range_m,
        range_tol_m,
        target_vel_mps,
        vel_tol_mps,
        min_hit_rate,
        snr_thresh,
    )
    auth = bytearray(64)
    auth[0:4] = bytes([0x66, 0x0A, 0x54, 0x29])  # 0x200000d8 factory magic
    auth[4:7] = bytes([20, 1, 1])                # start date
    auth[8:11] = bytes([99, 12, 31])             # end date
    auth[12:15] = bytes([26, 12, 30])            # current date (within window)
    payload = pack_interleaved(cfg) + pack_interleaved(bytes(auth))
    return payload.ljust(240, b"\x00")


def decode_mode1_selftest_result(body: bytes) -> dict:
    """Decode 240-byte AT 0xAC result from AT32 0x0800b978 + 0x0800d16c."""
    if len(body) < 148:
        return {"error": f"short response ({len(body)} bytes)", "raw": body.hex()}
    res = bytearray(72)
    pos = 0
    for _ in range(32):
        idx, val = body[pos], body[pos + 1]
        pos += 2
        if idx < 72:
            res[idx] = val
    for i in range(32, 72):
        a, b = body[pos], body[pos + 1]
        pos += 2
        idx, val = (a, b) if (i % 2 == 0) else (b, a)
        if idx < 72:
            res[idx] = val
    expected_sum = struct.unpack_from("<I", body, pos)[0]
    actual_sum = sum(res)
    vals = struct.unpack_from("<IIIIIfffffffffffff", res, 0)
    return {
        "checksum_ok": actual_sum == expected_sum,
        "pass": bool(vals[0]),
        "error_code": f"0x{vals[1]:x}",
        "total_frames": vals[2],
        "hit_frames": vals[3],
        "miss_frames": vals[4],
        "hit_rate_pct": round(vals[5], 2),
        "range_mean_min_max_ref": [round(x, 3) for x in vals[6:10]],
        "vel_mean_min_max_ref": [round(x, 3) for x in vals[10:14]],
        "snr_mean_min_max_ref": [round(x, 3) for x in vals[14:18]],
    }


async def cmd_selftest(args):
    payload = build_mode1_selftest_payload(
        frames=args.frames,
        timeout_ms=args.test_timeout_ms,
        target_range_m=args.range_m,
        range_tol_m=args.range_tol,
        target_vel_mps=args.vel_mps,
        vel_tol_mps=args.vel_tol,
        min_hit_rate=args.min_hit_rate,
        snr_thresh=args.snr_thresh,
    )
    if args.dry_run:
        print(f"Mode 1 payload ({len(payload)} bytes): {payload.hex()}")
        return
    client = await connect_l508(args.address, args.timeout)
    async with client:
        l508 = L508Client(client)
        await l508.start()
        try:
            st20, _ = await l508.cmd(0x20, payload, timeout=5.0)
            print(f"W 0x20 (enter Mode 1 RF self-test) -> status={st20}")
            await asyncio.sleep(args.wait_s)
            st21, body = await l508.cmd(0x21, timeout=6.0)
            print(f"W 0x21 (read Mode 1 result) -> status={st21}, len={len(body)} bytes")
            parsed = decode_mode1_selftest_result(body)
            for k, v in parsed.items():
                print(f"  {k:24s}: {v}")
        finally:
            try:
                st22, _ = await l508.cmd(0x22, timeout=3.0)
                print(f"W 0x22 (exit Mode 1 -> normal radar) -> status={st22}")
            except Exception as e:
                print(f"Warning: W 0x22 exit failed: {e}")
            await l508.stop()


async def cmd_radar_cfg(args):
    client = await connect_l508(args.address, args.timeout)
    async with client:
        l508 = L508Client(client)
        await l508.start()
        try:
            st, body = await l508.cmd(0x21, timeout=5.0)
            print(f"W 0x21 (MG AC 07 -> AT 0xAC) status={st}, len={len(body)} bytes")
            for off in range(0, len(body), 16):
                chunk = body[off:off + 16]
                hx = " ".join(f"{b:02x}" for b in chunk)
                asc = "".join(chr(b) if 32 <= b < 127 else "." for b in chunk)
                print(f"  {off:04x}: {hx:<47s}  {asc}")
        finally:
            await l508.stop()


async def tune_live_read(l508) -> dict:
    """Read the live values. Raises ValueError when the AT32 image has no --live-tune patch."""
    # Without the patch the AT32 gives no answer in Mode 0, and the nRF returns status 4 after 5 s.
    try:
        st, body = await l508.cmd(0x21, timeout=7.0)
    except asyncio.TimeoutError:
        st, body = 4, b""
    if st != 0:
        raise ValueError(f"no reply to W 0x21 (status {st}). This AT32 image has no live tuning, or the radar is off")
    return tune.parse_tune_reply(body)


async def tune_live(l508, changes: dict, reset: bool = False) -> dict:
    """Read, change and verify the live values. Returns the state that the AT32 confirmed."""
    before = await tune_live_read(l508)
    if not reset and not changes:
        return before
    if reset:
        want, payload = before["defaults"], tune.build_tune_payload(tune.TUNE_RESET)
    else:
        want = {**before["active"], **changes}
        errors = tune.tune_errors(want, before["adaptive_idle"])
        if errors:
            raise ValueError("nothing was sent: " + "; ".join(errors))
        payload = tune.build_tune_payload(tune.TUNE_SET, want)
    st, _ = await l508.cmd(0x23, payload, timeout=7.0)
    if st != 0:
        raise ValueError(f"W 0x23 status {st}: the AT32 did not acknowledge the command")
    # The nRF always reports status 0 for an acknowledged W 0x23. Only the readback shows the result.
    after = await tune_live_read(l508)
    same = all(abs(after["active"][k] - want[k]) < 1e-4 for k in want)
    if after["status"] != (2 if reset else 1) or not same:
        raise ValueError("the AT32 did not take the values: "
                         + tune.TUNE_STATUS.get(after["status"], f"status 0x{after['status']:02x}"))
    return after


def print_tune_state(state: dict) -> None:
    status = tune.TUNE_STATUS.get(state["status"], f"0x{state['status']:02x}")
    print(f"AT32 live tuning: {status} (accepted {state['accepted']}, rejected {state['rejected']} since AT32 start)")
    print(f"  adaptive idle {'in image' if state['adaptive_idle'] else 'not in image'}, "
          f"sticky fix {'in image' if state['sticky_fix'] else 'not in image'}")
    for name, value in state["active"].items():
        default = state["defaults"][name]
        print(f"  {'*' if abs(value - default) > 1e-4 else ' '} {name:14s}: {value:7.2f}  (flashed: {default:.2f})")


async def cmd_tune_live(args):
    changes = {n: getattr(args, n) for n, *_ in tune.TUNE_FIELDS if getattr(args, n) is not None}
    if args.reset and changes:
        raise SystemExit("--reset cannot be used with a value")
    if args.dry_run:
        base = dict(zip((n for n, *_ in tune.TUNE_FIELDS), (30, 0, 0, 0.0, 16.0, 52.0, 22.5, 25.0, 26.5)))
        vals = {**base, **changes}
        errors = tune.tune_errors(vals, bool(vals["hold_frames"]))
        if errors:
            raise SystemExit("; ".join(errors))
        op = tune.TUNE_RESET if args.reset else tune.TUNE_SET if changes else tune.TUNE_READ
        print(f"W 0x23 payload, stock base values: {tune.build_tune_payload(op, vals)[:34].hex()} + 204 zero bytes")
        return
    client = await connect_l508(args.address, args.timeout)
    async with client:
        l508 = L508Client(client)
        await l508.start()
        try:
            print_tune_state(await tune_live(l508, changes, args.reset))
            if changes:
                print("These values are in AT32 RAM only. An AT32 restart (sleep, radar off, flash) clears them.")
        except ValueError as e:
            raise SystemExit(f"tune-live: {e}")
        finally:
            await l508.stop()


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--address", help="BLE address/UUID (optional; auto-discovers L508)")
    ap.add_argument("--timeout", type=float, default=8.0, help="BLE scan timeout")
    sub = ap.add_subparsers(dest="cmd", required=True)

    sub.add_parser("dump", help="Read-only dump of all settings, diagnostics, and live radar snapshot")

    p_watch = sub.add_parser("watch", help="Live radar target monitor")
    p_watch.add_argument("--stream", action="store_true", help="Stream ANT+ pages via W 0x09 01 (default: poll W 0x08)")
    p_watch.add_argument("--hz", type=float, default=4.0, help="Poll rate in Hz (for --poll)")
    p_watch.add_argument("--duration", type=float, help="Stop after N seconds")
    p_watch.add_argument("--csv", help="Save observations to CSV")

    p_set = sub.add_parser("set", help="Modify persistent FDS settings on the sealed L508")
    p_set.add_argument("--fix-warning-limit", action="store_true",
                       help="Clear W 0x0D high-16-bit 5-flash-limit mask (fixes first-car warning suppression)")
    p_set.add_argument("--warning-word", help="Set raw W 0x0D u32 (e.g. 0x0000007f)")
    p_set.add_argument("--quiet-brightness", type=int, help="No-car brightness multiplier 50..100%% (W 0x44)")
    p_set.add_argument("--sleep-min", type=int, help="Auto-sleep timeout in minutes (W 0x01)")
    p_set.add_argument("--solid-brightness", type=int, help="Mode 0 Solid brightness 0..200 (W 0x0E)")
    p_set.add_argument("--peloton-brightness", type=int, help="Mode 3 Peloton brightness 0..100 (W 0x0F)")
    p_set.add_argument("--quickflash-brightness", type=int, help="Mode 5 QuickFlash brightness 0..200 (W 0x45)")
    p_set.add_argument("--flash-interval", type=int, help="Mode 1 Flash period 100..4000 ms (W 0x05)")
    p_set.add_argument("--pulse-interval", type=int, help="Mode 2 Pulse period 1000..8000 ms (W 0x07)")
    p_set.add_argument("--rotation-interval", type=int, help="Mode 4 Rotation step 50..300 ms (W 0x43)")
    p_set.add_argument("--cycle-mode", action="store_true", help="Cycle to next enabled light mode (W 0x0A 01)")
    p_set.add_argument("--find", action="store_true", help="Trigger find-my-light blink (W 0x12)")

    p_batt = sub.add_parser("battery-log", help="Log battery/mode/temperature over time")
    p_batt.add_argument("--interval", type=float, default=30.0, help="Seconds between samples")
    p_batt.add_argument("--csv", help="CSV output path")
    p_batt.add_argument("--keep-awake", action="store_true", help="Set W 0x01 auto-sleep to 1440 min on connect")

    sub.add_parser("nodes", help="Read-only CC03 ('Q') multi-MCU node directory & AT32F403A version info")
    sub.add_parser("radar-cfg", help="Read-only query of AT32F403A 240-byte AT 0xAC block via W 0x21")

    p_st = sub.add_parser("self-test", help="Run sealed AT32 Mode 1 RF/SNR self-test (W 0x20 -> W 0x21 -> W 0x22)")
    p_st.add_argument("--frames", type=int, default=16, help="Radar frames to accumulate (8..32)")
    p_st.add_argument("--test-timeout-ms", type=float, default=5000.0)
    p_st.add_argument("--range-m", type=float, default=10.0)
    p_st.add_argument("--range-tol", type=float, default=5.0)
    p_st.add_argument("--vel-mps", type=float, default=0.0)
    p_st.add_argument("--vel-tol", type=float, default=5.0)
    p_st.add_argument("--min-hit-rate", type=float, default=60.0)
    p_st.add_argument("--snr-thresh", type=float, default=4.0, help="SNR threshold (>3.5 and <=6.0)")
    p_st.add_argument("--wait-s", type=float, default=2.5, help="Wait before reading W 0x21 result")
    p_st.add_argument("--dry-run", action="store_true", help="Build and print 240-byte payload offline only")

    p_tl = sub.add_parser("tune-live", help="Read, set or reset the live values of an AT32 image with --live-tune "
                                              "(W 0x23 / W 0x21, RAM only)")
    for name, _, fmt, lo, hi in tune.TUNE_FIELDS:
        p_tl.add_argument("--" + name.replace("_", "-"), type=int if fmt == "B" else float, help=f"{lo:g}..{hi:g}")
    p_tl.add_argument("--reset", action="store_true", help="Go back to the flashed values")
    p_tl.add_argument("--dry-run", action="store_true", help="Print the payload offline only")

    args = ap.parse_args()
    handlers = {
        "dump": cmd_dump,
        "nodes": cmd_nodes,
        "watch": cmd_watch,
        "set": cmd_set,
        "battery-log": cmd_battery_log,
        "radar-cfg": cmd_radar_cfg,
        "self-test": cmd_selftest,
        "tune-live": cmd_tune_live,
    }
    asyncio.run(handlers[args.cmd](args))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
