#!/usr/bin/env python3
"""Phase C live read-only Q 0x22 priming check on the sealed L508.

Sends exactly the 7-byte priming request `51 22 05 00 01 13 68` on CC03 and
records the notification. Sends NO Q 0x26 and performs no writes to the nRF.
Verifies that the response carries the custom AT32 node bytes and the
expected saved-r4/saved-LR bytes:
  response[5..8] = 13 68 00 20  -> saved r4 = 0x20006813
  response[9..12] = df 94 02 00 -> saved LR = 0x000294df
"""
from __future__ import annotations

import argparse
import asyncio
import os
import struct
import sys
import time

_TOOLS_DIR = os.path.dirname(os.path.abspath(__file__))
if _TOOLS_DIR not in sys.path:
    sys.path.insert(0, _TOOLS_DIR)

from l508_ctl import L508Client, MAGENE_CC03, connect_l508  # noqa: E402

FRAME = bytes.fromhex("51 22 05 00 01 13 68")
NODE = bytes.fromhex("20 00 df 94 02 00 00 00 00 00")


async def _run(args) -> int:
    client = await connect_l508(args.address, args.timeout)
    async with client:
        l508 = L508Client(client)
        await l508.start()
        try:
            while not l508.cc03_q.empty():
                l508.cc03_q.get_nowait()
            print(f"[send] Q 0x22 priming request: {FRAME.hex(' ')}")
            await client.write_gatt_char(MAGENE_CC03, FRAME, response=True)
            t0 = time.monotonic()
            resp = await asyncio.wait_for(l508.cc03_q.get(), timeout=args.wait)
            dt = time.monotonic() - t0
            print(f"[recv] {resp.hex(' ')} ({len(resp)} bytes, {dt:.3f}s)")
            if len(resp) < 17:
                print(f"FAIL: short response ({len(resp)} bytes)", file=sys.stderr)
                return 2
            if resp[0] != 0x51 or resp[1] != 0x22:
                print("FAIL: unexpected header/opcode", file=sys.stderr)
                return 2
            status = resp[7]
            saved_r4 = struct.unpack_from("<I", resp, 5)[0]
            saved_lr = struct.unpack_from("<I", resp, 9)[0]
            mapped_node = bytes((resp[8], 0, resp[9], resp[10], resp[11],
                                 resp[12], resp[13], resp[14], resp[15], resp[16]))
            print(f"  status       : {status}")
            print(f"  response[5..8] : {resp[5:9].hex(' ')} -> saved r4=0x{saved_r4:08x}")
            print(f"  response[9..12]: {resp[9:13].hex(' ')} -> saved LR=0x{saved_lr:08x}")
            print(f"  mapped node  : {mapped_node.hex(' ')}")
            checks = [
                (status == 0, "status must be 0"),
                (resp[8] == NODE[0], "node[0] -> response[8] must be 0x20"),
                (resp[9:13] == NODE[2:6], "node[2..5] -> response[9..12] must be df 94 02 00"),
                (saved_r4 == 0x20006813, "saved r4 must be 0x20006813"),
                (saved_lr == 0x000294DF, "saved LR must be 0x000294df"),
            ]
            ok = True
            for cond, msg in checks:
                if not cond:
                    print(f"FAIL: {msg}", file=sys.stderr)
                    ok = False
            print("RESULT:", "PASS" if ok else "FAIL")
            print("No Q 0x26 or write command was sent.")
            return 0 if ok else 2
        finally:
            await l508.stop()


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--address", help="BLE address/UUID (optional; auto-discovers L508)")
    ap.add_argument("--timeout", type=float, default=8.0, help="BLE scan timeout (s)")
    ap.add_argument("--wait", type=float, default=6.0, help="Notification wait timeout (s)")
    args = ap.parse_args()
    return asyncio.run(_run(args))


if __name__ == "__main__":
    raise SystemExit(main())
