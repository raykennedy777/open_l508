#!/usr/bin/env python3
"""Live BLE frontend for the v2 staged install (NOT executed by offline work).

This script sends the offline-verified Q 0x22 priming + Q 0x26 requests:
  * staging: one 32-bit word per session into appended page 0x36 (outside the
    app CRC); the stock app remains bootable between sessions.
  * final (one-way risk): after all 219 staging sessions, jump to
    installer_entry in page 0x36 to write pages 0x2C/0x2D/0x2F and reset.

Safety/behavior:
  * --dry-run requires no BLE imports or connection and prints exact payloads.
  * live sends require --i-understand and a fully charged healthy unit.
  * no write retry on failure; reconnect observation loops only.
  * --final additionally requires --confirm-staging-complete and records the
    exact manifest digests being used.

Usage examples:
  # Offline inspection only
  .venv-emu/bin/python tools/live_v2_stage.py --dry-run
  .venv-emu/bin/python tools/live_v2_stage.py --dry-run --session 0

  # First real test: one staging session (writes only page 0x36 word 0)
  .venv/bin/python tools/live_v2_stage.py --session 0 --i-understand

  # Later staging sessions (range end exclusive), then final one-way write
  .venv/bin/python tools/live_v2_stage.py --staging-start 1 --staging-end 217 --i-understand
  .venv/bin/python tools/live_v2_stage.py --final --confirm-staging-complete --i-understand
"""
from __future__ import annotations

import argparse
import asyncio
import hashlib
import json
import os
import struct
import sys
import time

TOOLS = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(TOOLS)
if TOOLS not in sys.path:
    sys.path.insert(0, TOOLS)
import nrf_v2_requests as reqs  # noqa: E402

MANIFEST_PATH = os.path.join(ROOT, "builds", "nrf_membership_v2_manifest.json")
PAGE36_PATH = os.path.join(ROOT, "builds", "nrf_membership_v2_page36.bin")
APP_PATH = os.path.join(ROOT, "builds", "nrf_membership_v2_l508.bin")


def load_plan():
    manifest = json.load(open(MANIFEST_PATH))
    page36 = open(PAGE36_PATH, "rb").read()
    app = open(APP_PATH, "rb").read()
    assert len(page36) == 0x1000
    assert hashlib.sha256(page36).hexdigest() == manifest["code_page"]["sha256"]
    assert hashlib.sha256(app).hexdigest() == manifest["app_image"]["sha256"]
    sessions = reqs.page36_session_words(page36)
    entry = int(manifest["code_page"]["installer_entry"], 16)
    expected_crc = int(manifest["code_page"]["crc32"], 16)
    return manifest, page36, sessions, entry, expected_crc


def session_payload(sessions, index):
    if index < 0 or index >= len(sessions):
        raise SystemExit(f"session index {index} outside 0..{len(sessions)-1}")
    off, word = sessions[index]
    wire, wlen, s2, last = reqs.build_patch32_request(
        reqs.PAGE36_ADDR, off, word)
    return off, word, wire, wlen, s2, last


def print_plan(args, manifest, sessions, entry, expected_crc):
    print("manifest app:", manifest["app_image"]["sha256"],
          manifest["app_image"]["crc32"])
    print("manifest page36:", manifest["code_page"]["sha256"])
    print(f"staging sessions total: {len(sessions)}")
    if args.session is not None:
        off, word, wire, wlen, s2, last = session_payload(sessions, args.session)
        print(f"session {args.session}: page36+0x{off:03x} <= 0x{word:08x} "
              f"wire={wlen} sha256={hashlib.sha256(wire).hexdigest()}")
    else:
        off, word, wire, wlen, s2, last = session_payload(sessions, 0)
        print(f"session 0 (first real test): page36+0x{off:03x} <= "
              f"0x{word:08x} wire={wlen} "
              f"sha256={hashlib.sha256(wire).hexdigest()}")
        offN, wordN = sessions[-1]
        print(f"last session {len(sessions)-1}: page36+0x{offN:03x} <= "
              f"0x{wordN:08x}")
    jwire, jwlen, js2, jlast = reqs.build_jump_request(entry, expected_crc)
    print(f"final jump: entry=0x{entry:06x} page36_crc32=0x{expected_crc:08x} "
          f"wire={jwlen} sha256={hashlib.sha256(jwire).hexdigest()}")


async def _reconnect_stock(args, expect_fw="0.116"):
    from l508_ctl import BATTERY_CHAR, DIS_FW, connect_l508
    deadline = time.monotonic() + args.recover_timeout
    attempt = 0
    while time.monotonic() < deadline:
        attempt += 1
        try:
            client = await connect_l508(args.address, timeout=5.0)
        except (Exception, SystemExit) as e:
            # l508_ctl.connect_l508 raises SystemExit on scan failure.
            print(f"[recover] attempt {attempt}: {e}", flush=True)
            await asyncio.sleep(1.0)
            continue
        try:
            fw = (await client.read_gatt_char(DIS_FW)).decode(
                "utf-8", "replace").strip()
            batt = (await client.read_gatt_char(BATTERY_CHAR))[0]
            print(f"[recover] FW={fw!r} battery={batt}%", flush=True)
            if fw != expect_fw:
                print(f"STOP: unexpected FW {fw!r}", flush=True)
                return False
            return True
        finally:
            try:
                await client.disconnect()
            except Exception:
                pass
    print(f"[recover] no BLE within {args.recover_timeout}s", flush=True)
    return False


async def send_chain(args, wire, label):
    from l508_ctl import (BATTERY_CHAR, DIS_FW, L508Client, MAGENE_CC03,
                          connect_l508)
    client = await connect_l508(args.address, args.timeout)
    disconnected = False
    try:
        l508 = L508Client(client)
        await l508.start()
        try:
            batt = (await client.read_gatt_char(BATTERY_CHAR))[0]
            fw = (await client.read_gatt_char(DIS_FW)).decode(
                "utf-8", "replace").strip()
            print(f"[{label}] pre FW={fw!r} battery={batt}%", flush=True)
            if fw != "0.116":
                print(f"STOP: unexpected nRF FW {fw!r}", flush=True)
                return False
            if batt < args.min_battery:
                print(f"STOP: battery {batt}% < {args.min_battery}%",
                      flush=True)
                return False
            while not l508.cc03_q.empty():
                l508.cc03_q.get_nowait()
            await client.write_gatt_char(MAGENE_CC03, reqs.Q22_PRIME,
                                         response=True)
            resp = await asyncio.wait_for(l508.cc03_q.get(), timeout=6.0)
            if len(resp) < 17 or resp[0] != 0x51 or resp[1] != 0x22 \
                    or resp[7] != 0:
                print("STOP: priming response unexpected", flush=True)
                return False
            r4 = struct.unpack_from("<I", resp, 5)[0]
            lr = struct.unpack_from("<I", resp, 9)[0]
            if r4 != reqs.Q22_R4 or lr != reqs.Q22_LR:
                print(f"STOP: priming mapping mismatch r4=0x{r4:08x} "
                      f"lr=0x{lr:08x}", flush=True)
                return False
            print(f"[{label}] send Q 0x26 ({len(wire)} B) "
                  f"sha256={hashlib.sha256(wire).hexdigest()}", flush=True)
            try:
                await client.write_gatt_char(MAGENE_CC03, wire,
                                             response=True)
            except Exception as e:
                # A successful chain resets the MCU, which commonly closes
                # the BLE link before/while the ATT write response returns.
                # Treat only an actual disconnect as expected; decide below.
                print(f"[{label}] Q 0x26 write returned exception: {e}",
                      flush=True)
            deadline = time.monotonic() + args.disconnect_timeout
            while time.monotonic() < deadline and client.is_connected:
                await asyncio.sleep(0.05)
            disconnected = not client.is_connected
            print(f"[{label}] BLE disconnected={disconnected}", flush=True)
            if not disconnected:
                print("STOP: no BLE disconnect within timeout; "
                      "do not retry.", flush=True)
                return False
        finally:
            try:
                await l508.stop()
            except Exception:
                pass
    finally:
        try:
            await client.disconnect()
        except Exception:
            pass
    if not disconnected:
        return False
    return await _reconnect_stock(args)


async def _run(args, manifest, sessions, entry, expected_crc):
    if getattr(args, "_restage_indices", None) is not None:
        indices = args._restage_indices
    elif args.session is not None:
        indices = [args.session]
    elif args.staging_start is not None or args.staging_end is not None:
        start = args.staging_start if args.staging_start is not None else 0
        end = args.staging_end if args.staging_end is not None else len(sessions)
        if not (0 <= start < end <= len(sessions)):
            raise SystemExit(f"invalid range {start}:{end}")
        indices = list(range(start, end))
    elif args.final:
        indices = []
    else:
        raise SystemExit("choose --session/--staging-start/--staging-end/"
                         "--final (or --dry-run)")

    if not args.dry_run:
        if not args.i_understand:
            raise SystemExit("refusing live send without --i-understand")
        if args.final and not args.confirm_staging_complete:
            raise SystemExit("refusing final one-way write without "
                             "--confirm-staging-complete")
        print("[manifest] app:", manifest["app_image"]["sha256"],
              manifest["app_image"]["crc32"])
        print("[manifest] page36:", manifest["code_page"]["sha256"])

    for idx in indices:
        off, word, wire, wlen, s2, last = session_payload(sessions, idx)
        print(f"=== staging session {idx}/{len(sessions)-1}: "
              f"page36+0x{off:03x} <= 0x{word:08x} ===", flush=True)
        if not args.dry_run:
            ok = await send_chain(args, wire, f"stage {idx}")
            if not ok:
                print(f"STOP: staging session {idx} failed. Hard stop: "
                      "no operator retry, rerun or reset.", flush=True)
                return 2

    if args.final:
        jwire, jwlen, js2, jlast = reqs.build_jump_request(
            entry, expected_crc)
        print(f"=== FINAL ONE-WAY WRITE: entry=0x{entry:06x} "
              f"page36_crc32=0x{expected_crc:08x} "
              f"wire={jwlen} sha256={hashlib.sha256(jwire).hexdigest()} ===",
              flush=True)
        if not args.dry_run:
            ok = await send_chain(args, jwire, "FINAL")
            if not ok:
                print("STOP: final write not confirmed. No retry or reset.",
                      flush=True)
                return 3
            print("FINAL write session completed and device re-advertised "
                  "0.116. Run off-road acceptance checks.", flush=True)
    return 0


def main():
    ap = argparse.ArgumentParser(
        description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--address")
    ap.add_argument("--timeout", type=float, default=8.0)
    ap.add_argument("--min-battery", type=int, default=50)
    ap.add_argument("--disconnect-timeout", type=float, default=12.0)
    ap.add_argument("--recover-timeout", type=float, default=45.0)
    ap.add_argument("--session", type=int, help="single staging session index")
    ap.add_argument("--staging-start", type=int)
    ap.add_argument("--staging-end", type=int, help="end exclusive")
    ap.add_argument("--final", action="store_true",
                    help="send final 3-page write session (one-way risk)")
    ap.add_argument("--restage-diff", metavar="OLD_PAGE36",
                    help="stage only words differing from old page36 image")
    ap.add_argument("--confirm-staging-complete", action="store_true")
    ap.add_argument("--dry-run", action="store_true")
    ap.add_argument("--i-understand", action="store_true")
    args = ap.parse_args()
    manifest, page36, sessions, entry, expected_crc = load_plan()
    if args.restage_diff:
        old = open(args.restage_diff, "rb").read()
        if len(old) != 0x1000:
            raise SystemExit("--restage-diff image must be 4096 bytes")
        changed = {off for off in range(0, 0x1000, 4)
                   if old[off:off + 4] != page36[off:off + 4]}
        args._restage_indices = [
            i for i, (off, _w) in enumerate(sessions) if off in changed]
        if not args._restage_indices:
            raise SystemExit("no differing page-36 words")
        print(f"restage diff: {len(changed)} changed words, "
              f"{len(args._restage_indices)} sessions")
        if args.dry_run:
            print(f"restage sessions: {args._restage_indices[:10]}"
                  f"{' ...' if len(args._restage_indices) > 10 else ''}")
            return 0
    elif args.dry_run:
        print_plan(args, manifest, sessions, entry, expected_crc)
        return 0
    return asyncio.run(_run(args, manifest, sessions, entry, expected_crc))


if __name__ == "__main__":
    raise SystemExit(main())
