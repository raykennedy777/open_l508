#!/usr/bin/env python3
"""Enter the L508 AT32 bootloader by sending the verified Q 0x23 frame.

This is a small live helper for recovery flows where the custom AT32 node-info
image reports node_id=2 so `mmcu_flash.py`'s normal Q 0x22 preflight cannot
match stock node_id=263. It only sends Q 0x23 (MG 01: AT32 writes TAGM and
resets into bootloader) and verifies status 0. It does NOT write flash by
itself.

After this succeeds, run:
  .venv/bin/python tools/mmcu_flash.py \
      stock_firmware/at32/dfu_L508_Radar_AT32_M263_V0.112_overseas_online.bin \
      --flash --i-understand --resume-bootloader --chunk-size 128

Refuses to run unless --i-understand is given.
"""
from __future__ import annotations

import argparse
import asyncio
import os
import sys

_TOOLS_DIR = os.path.dirname(os.path.abspath(__file__))
if _TOOLS_DIR not in sys.path:
    sys.path.insert(0, _TOOLS_DIR)

import mmcu_offline as mmcu  # noqa: E402
from l508_ctl import L508Client, connect_l508  # noqa: E402
from mmcu_flash import BleMMCUTransport, STEP_TIMEOUT_S, _check_q_ok  # noqa: E402


async def _run(args) -> int:
    client = await connect_l508(args.address, args.timeout)
    async with client:
        l508 = L508Client(client)
        await l508.start()
        try:
            transport = BleMMCUTransport(l508)
            batt = await transport.read_battery()
            print(f"[preflight] battery={batt}% ATT MTU={transport.mtu_size}")
            if batt < args.min_battery:
                raise SystemExit(f"Battery too low: {batt}% < {args.min_battery}%")
            frame = mmcu.q23_start()
            print(f"[send] Q 0x23 Start/Enter AT32 bootloader: {frame.hex(' ')}")
            resp = await transport.exchange_q(frame, 0x23, STEP_TIMEOUT_S)
            _check_q_ok("Q 0x23 Start/Enter BL", 0x23, resp)
            print(f"[ok] response: {resp.hex(' ')}")
            print("AT32 TAGM is set; use mmcu_flash.py --resume-bootloader --chunk-size 128 next.")
            return 0
        finally:
            await l508.stop()


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--address", help="BLE address/UUID (optional; auto-discovers L508)")
    ap.add_argument("--timeout", type=float, default=8.0, help="BLE scan timeout (s)")
    ap.add_argument("--min-battery", type=int, default=30)
    ap.add_argument("--i-understand", action="store_true", required=True,
                    help="Required confirmation before entering AT32 bootloader")
    args = ap.parse_args()
    return asyncio.run(_run(args))


if __name__ == "__main__":
    raise SystemExit(main())
