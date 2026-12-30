#!/usr/bin/env python3
"""Safe sealed-device BLE MMCU flasher for Magene L508 AT32F403A radar DSP.

Wraps the verified wire builders and offline image safety checks in
`tools/mmcu_offline.py` with strict pre-flight gates and dry-run-by-default
execution. Never writes to flash unless `--flash --i-understand` are both
explicitly provided.

Verified BLE CC03 (`8ce5cc03`) MMCU sequence:
  Pre-flight : Battery check (>=30%) + Q 0x22 Node 1 (AT32 node_id=263)
  Step 1     : Q 0x23 -> MG 01 07 (AT32 writes "TAGM" @0x08004800 & resets to BL)
  Step 2     : Q 0x24 -> MG 02 07 (Bootloader ready handshake)
  Step 3     : Q 0x25 -> MG 03 0E (FileInfo: flag=0, total_packets, file_size)
  Step 4     : Q 0x26 -> MG 04    (FileData: 1-based pkt_idx 1..N, <=240 B/pkt)
  Step 5     : Q 0x27 -> MG 05 07 (FileDone: finalize & boot 0x08005000)
  Step 6     : Q 0x28 -> MG 06 07 (UpdateResult: AT32 app status)
  Step 7     : Q 0x29 -> MG 07 09 (Confirm/End: erase TAGM & check version)
  Post-flight: Q 0x22 Node 1 + W 0x08 live snapshot verification

Examples:
  # Default offline dry-run against stock AT32 0.112 (touches NO hardware):
  .venv/bin/python tools/mmcu_flash.py

  # Offline dry-run against a tuned AT32 image:
  .venv/bin/python tools/mmcu_flash.py tuned_at32.bin

  # Live stock 0.112 -> stock 0.112 validation reflash (stop battery-log first!):
  .venv/bin/python tools/mmcu_flash.py --flash --i-understand

  # Live flash of a verified custom/tuned image:
  .venv/bin/python tools/mmcu_flash.py tuned_at32.bin --flash --i-understand --allow-custom

  # Recovery if AT32 is already sitting in bootloader (TAGM set):
  .venv/bin/python tools/mmcu_flash.py --flash --i-understand --resume-bootloader
"""
from __future__ import annotations

import argparse
import asyncio
import hashlib
import os
import sys
import time
from dataclasses import dataclass
from typing import Optional, Protocol

# Ensure sibling tool imports work whether invoked from repo root or tools/
_TOOLS_DIR = os.path.dirname(os.path.abspath(__file__))
if _TOOLS_DIR not in sys.path:
    sys.path.insert(0, _TOOLS_DIR)

import mmcu_offline as mmcu  # noqa: E402
from l508_ctl import (  # noqa: E402
    BATTERY_CHAR,
    L508Client,
    MAGENE_CC03,
    _parse_q22_node,
    connect_l508,
    decode_w08_targets,
)

EXPECTED_AT32_NODE_ID = 263  # 0x0107
STEP_TIMEOUT_S = 10.0        # Dart 0x2710 ms
CONFIRM_TIMEOUT_S = 20.0     # Dart 0x4e20 ms (Q 0x29)


class MMCUError(RuntimeError):
    """Raised when an MMCU step fails or returns a non-zero status."""


@dataclass
class FlashPlan:
    image_path: str
    data: bytes
    sha256: str
    crc16: int
    is_stock: bool
    mtu: int
    chunk_size: int
    total_packets: int
    fw_major: int
    fw_minor: int


class MMCUTransport(Protocol):
    """Minimal transport interface for live BLE or mocked offline testing."""

    @property
    def mtu_size(self) -> int: ...

    async def read_battery(self) -> int: ...

    async def exchange_q(self, frame: bytes, expected_op: int, timeout: float) -> bytes: ...

    async def read_w08_snapshot(self) -> Optional[dict]: ...


class BleMMCUTransport:
    """Live BLE transport backed by `L508Client` (`8ce5cc02` + `8ce5cc03`)."""

    def __init__(self, l508: L508Client):
        self.l508 = l508

    @property
    def mtu_size(self) -> int:
        return int(self.l508.client.mtu_size)

    async def read_battery(self) -> int:
        raw = await self.l508.client.read_gatt_char(BATTERY_CHAR)
        return int(raw[0])

    async def exchange_q(self, frame: bytes, expected_op: int, timeout: float) -> bytes:
        while not self.l508.cc03_q.empty():
            self.l508.cc03_q.get_nowait()
        await self.l508.client.write_gatt_char(MAGENE_CC03, frame, response=True)
        deadline = time.monotonic() + timeout
        while True:
            rem = deadline - time.monotonic()
            if rem <= 0:
                raise asyncio.TimeoutError(f"Timeout ({timeout:.1f}s) waiting for Q 0x{expected_op:02x}")
            resp = await asyncio.wait_for(self.l508.cc03_q.get(), timeout=rem)
            if len(resp) >= 4 and resp[0] == 0x51 and resp[1] == expected_op:
                return resp

    async def read_w08_snapshot(self) -> Optional[dict]:
        try:
            _, body = await self.l508.cmd(0x08, timeout=3.0)
            return decode_w08_targets(body)
        except Exception:
            return None


def build_plan(
    image_path: str,
    *,
    mtu: int,
    chunk_size_override: Optional[int] = None,
    fw_major: int = 0,
    fw_minor: int = 112,
) -> tuple[FlashPlan, list[str], list[str]]:
    if not os.path.isfile(image_path):
        raise SystemExit(f"Image not found: {image_path}")
    data = open(image_path, "rb").read()
    problems, info = mmcu.check_at32_image(image_path)
    sha = hashlib.sha256(data).hexdigest()
    crc = mmcu.crc16_ibm(data)
    max_write = mtu - 3
    derived_chunk = mmcu.chunk_size_for_mtu(mtu)
    if chunk_size_override is not None:
        if not (4 <= chunk_size_override <= 240):
            raise ValueError(f"--chunk-size must be in 4..240 (got {chunk_size_override})")
        if chunk_size_override % 4 != 0:
            raise ValueError(f"--chunk-size must be a multiple of 4 (got {chunk_size_override})")
        if 11 + chunk_size_override > max_write:
            raise ValueError(
                f"chunk_size={chunk_size_override} produces {11 + chunk_size_override}-byte Q 0x26 frame, "
                f"exceeding BLE write budget {max_write} (ATT MTU {mtu} - 3)"
            )
        chunk = chunk_size_override
    else:
        chunk = derived_chunk
    n_pkts = mmcu.total_packets(len(data), chunk)
    plan = FlashPlan(
        image_path=image_path,
        data=data,
        sha256=sha,
        crc16=crc,
        is_stock=(sha == mmcu.STOCK_AT32_SHA256),
        mtu=mtu,
        chunk_size=chunk,
        total_packets=n_pkts,
        fw_major=fw_major,
        fw_minor=fw_minor,
    )
    return plan, problems, info


def print_plan(plan: FlashPlan, problems: list[str], info: list[str]) -> None:
    print("=== AT32F403A Sealed MMCU Flash Plan ===")
    for line in info:
        print(f"  {line}")
    print(f"  ATT MTU       : {plan.mtu} (write budget {plan.mtu - 3} B)")
    print(f"  chunk_size    : {plan.chunk_size} B (Q 0x26 frame {11 + plan.chunk_size} B)")
    print(f"  total_packets : {plan.total_packets} (1-based pkt_idx 1..{plan.total_packets})")
    print(f"  last chunk    : {len(plan.data) - (plan.total_packets - 1) * plan.chunk_size} B")
    print(f"  confirm ver   : ({plan.fw_major}, {plan.fw_minor}) [0x{plan.fw_minor:02x}]")
    est_s = plan.total_packets * 0.045 + 3.0
    print(f"  est. duration : ~{est_s:.0f}–{est_s * 2:.0f} s over BLE + 115200 UART")
    print()
    print("  Handshake frames:")
    print(f"    Q 0x23 Start/Enter BL : {mmcu.q23_start().hex(' ')}")
    print(f"    Q 0x24 Ready          : {mmcu.q24_ready().hex(' ')}")
    print(
        f"    Q 0x25 FileInfo       : "
        f"{mmcu.q25_file_info(len(plan.data), plan.chunk_size, fw_major=plan.fw_major, fw_minor=plan.fw_minor).hex(' ')}"
    )
    print(f"    Q 0x27 FileDone       : {mmcu.q27_file_done(plan.crc16).hex(' ')}")
    print(f"    Q 0x28 UpdateResult   : {mmcu.q28_update_result().hex(' ')}")
    print(f"    Q 0x29 Confirm/End    : {mmcu.q29_end(plan.fw_major, plan.fw_minor).hex(' ')}")
    print()
    if problems:
        print("SAFETY CHECK: FAILED")
        for p in problems:
            print(f"  ! {p}")
    else:
        kind = "STOCK 0.112" if plan.is_stock else "CUSTOM / PATCHED (requires --allow-custom)"
        print(f"SAFETY CHECK: PASSED ({kind})")


def _check_q_ok(step_name: str, expected_op: int, raw: bytes, *, check_confirm_byte: bool = False) -> dict:
    parsed = mmcu.parse_q_response(raw)
    if parsed["op"] != expected_op:
        raise MMCUError(f"{step_name}: unexpected opcode 0x{parsed['op']:02x} (expected 0x{expected_op:02x})")
    if parsed["status"] != 0:
        raise MMCUError(
            f"{step_name}: device returned non-zero status={parsed['status']} (raw={raw.hex()})"
        )
    # In nRF 0x33ad2 (Q 0x29 response builder), when AT 0x07 reports status=1,
    # the nRF moves 1 into body[4] (frame[8]) and sets body[3] (frame[7]) = 0!
    if check_confirm_byte and len(parsed["body"]) >= 5 and parsed["body"][4] != 0:
        raise MMCUError(
            f"{step_name}: AT32 confirm/version check failed (body[4]={parsed['body'][4]}, raw={raw.hex()})"
        )
    return parsed


def _q22_node1_frame() -> bytes:
    return b"\x51\x22\x03\x00\x01\x03\x00"


async def run_mmcu_flash(
    transport: MMCUTransport,
    plan: FlashPlan,
    *,
    min_battery: int = 30,
    resume_bootloader: bool = False,
    bl_settle_s: float = 1.5,
    post_settle_s: float = 0.6,
    quiet_progress: bool = False,
) -> dict:
    """Execute the verified Q 0x23..Q 0x29 MMCU flash flow on `transport`.

    Strict abort on any non-zero status or timeout (no blind retries).
    """
    t0 = time.monotonic()

    # Pre-flight 1: Battery safety gate
    batt = await transport.read_battery()
    if batt < min_battery:
        raise MMCUError(
            f"Battery too low to flash safely: {batt}% reported (minimum required: {min_battery}%)"
        )
    print(f"[preflight] battery={batt}% (>= {min_battery}%), ATT MTU={plan.mtu}, chunk={plan.chunk_size} B")

    # Pre-flight 2: Confirm AT32 Node 1 responds before entering bootloader
    pre_node = None
    if not resume_bootloader:
        raw22 = await transport.exchange_q(_q22_node1_frame(), 0x22, STEP_TIMEOUT_S)
        pre_node = _parse_q22_node(raw22)
        if pre_node.get("status") != 0 or pre_node.get("node_id") != EXPECTED_AT32_NODE_ID:
            raise MMCUError(f"Pre-flight Q 0x22 Node 1 mismatch: {pre_node}")
        print(
            f"[preflight] AT32 Node 1 alive: node_id={pre_node['node_id']} "
            f"hw={pre_node['hw_ver']} fw_u16={pre_node['fw_u16']} (raw={pre_node['raw']})"
        )
    else:
        print("[preflight] --resume-bootloader set: skipping Q 0x22 and Q 0x23")

    # Step 1: Q 0x23 Start / Enter AT32 bootloader (writes TAGM @0x08004800 & resets)
    if not resume_bootloader:
        print("[step 1/7] Q 0x23 Start / Enter AT32 bootloader (MG 01)...", flush=True)
        r23 = await transport.exchange_q(mmcu.q23_start(), 0x23, STEP_TIMEOUT_S)
        _check_q_ok("Q 0x23 Start/Enter BL", 0x23, r23)
        print(f"           OK ({r23.hex()})", flush=True)
        if bl_settle_s > 0:
            await asyncio.sleep(bl_settle_s)

    # Step 2: Q 0x24 Ready handshake
    print("[step 2/7] Q 0x24 Bootloader Ready (MG 02)...", flush=True)
    r24 = await transport.exchange_q(mmcu.q24_ready(), 0x24, STEP_TIMEOUT_S)
    _check_q_ok("Q 0x24 Ready", 0x24, r24)
    print(f"           OK ({r24.hex()})", flush=True)

    # Step 3: Q 0x25 FileInfo
    print(
        f"[step 3/7] Q 0x25 FileInfo (MG 03: size={len(plan.data)}, "
        f"packets={plan.total_packets}, chunk={plan.chunk_size})...",
        flush=True,
    )
    f25 = mmcu.q25_file_info(
        len(plan.data),
        plan.chunk_size,
        fw_major=plan.fw_major,
        fw_minor=plan.fw_minor,
    )
    r25 = await transport.exchange_q(f25, 0x25, STEP_TIMEOUT_S)
    _check_q_ok("Q 0x25 FileInfo", 0x25, r25)
    print(f"           OK ({r25.hex()})", flush=True)

    # Step 4: Q 0x26 FileData (1-based pkt_idx 1..total_packets)
    packets = mmcu.split_packets(plan.data, plan.chunk_size)
    assert len(packets) == plan.total_packets
    print(f"[step 4/7] Q 0x26 Streaming {plan.total_packets} packets (MG 04)...", flush=True)
    t_xfer = time.monotonic()
    bytes_sent = 0
    for idx, chunk in packets:
        f26 = mmcu.q26_file_data(idx, chunk)
        try:
            r26 = await transport.exchange_q(f26, 0x26, STEP_TIMEOUT_S)
            _check_q_ok(f"Q 0x26 FileData pkt {idx}/{plan.total_packets}", 0x26, r26)
        except Exception as exc:
            raise MMCUError(
                f"Transfer aborted at packet {idx}/{plan.total_packets} ({bytes_sent}/{len(plan.data)} B): {exc}. "
                "AT32 TAGM should still be set; you can retry recovery with --resume-bootloader."
            ) from exc
        bytes_sent += len(chunk)
        if not quiet_progress and (idx == 1 or idx == plan.total_packets or idx % 25 == 0):
            elapsed = max(0.001, time.monotonic() - t_xfer)
            pct = 100.0 * idx / plan.total_packets
            kbps = (bytes_sent / 1024.0) / elapsed
            print(
                f"           [{idx:4d}/{plan.total_packets}] {pct:5.1f}%  "
                f"{bytes_sent:6d}/{len(plan.data)} B  ({kbps:.1f} KB/s)",
                flush=True,
            )

    # Step 5: Q 0x27 FileDone
    print(f"[step 5/7] Q 0x27 FileDone (MG 05, crc16=0x{plan.crc16:04x})...", flush=True)
    r27 = await transport.exchange_q(mmcu.q27_file_done(plan.crc16), 0x27, STEP_TIMEOUT_S)
    _check_q_ok("Q 0x27 FileDone", 0x27, r27)
    print(f"           OK ({r27.hex()})", flush=True)

    # Step 6: Q 0x28 UpdateResult
    print("[step 6/7] Q 0x28 UpdateResult (MG 06)...", flush=True)
    r28 = await transport.exchange_q(mmcu.q28_update_result(), 0x28, STEP_TIMEOUT_S)
    _check_q_ok("Q 0x28 UpdateResult", 0x28, r28)
    print(f"           OK ({r28.hex()})", flush=True)

    # Step 7: Q 0x29 Confirm/End (AT32 app erases TAGM & validates (fw_major, fw_minor))
    print(
        f"[step 7/7] Q 0x29 Confirm/End (MG 07, expect ver={plan.fw_major}.{plan.fw_minor})...",
        flush=True,
    )
    r29 = await transport.exchange_q(
        mmcu.q29_end(plan.fw_major, plan.fw_minor), 0x29, CONFIRM_TIMEOUT_S
    )
    _check_q_ok("Q 0x29 Confirm/End", 0x29, r29, check_confirm_byte=True)
    print(f"           OK ({r29.hex()})", flush=True)

    # Post-flight verification
    if post_settle_s > 0:
        await asyncio.sleep(post_settle_s)
    raw22_post = await transport.exchange_q(_q22_node1_frame(), 0x22, STEP_TIMEOUT_S)
    post_node = _parse_q22_node(raw22_post)
    snap = await transport.read_w08_snapshot()
    total_s = time.monotonic() - t0
    print(
        f"[postflight] AT32 Node 1 verified in {total_s:.1f}s: "
        f"node_id={post_node.get('node_id')} hw={post_node.get('hw_ver')} "
        f"fw_u16={post_node.get('fw_u16')} "
        f"radar_git_hash={snap.get('radar_git_hash') if snap else 'n/a'!r}"
    )
    return {
        "battery_pct": batt,
        "pre_node": pre_node,
        "post_node": post_node,
        "snapshot": snap,
        "packets_sent": plan.total_packets,
        "bytes_sent": bytes_sent,
        "elapsed_s": round(total_s, 2),
    }


async def _run_live(args) -> int:
    client = await connect_l508(args.address, args.timeout)
    async with client:
        l508 = L508Client(client)
        await l508.start()
        try:
            transport = BleMMCUTransport(l508)
            live_mtu = transport.mtu_size
            plan, problems, info = build_plan(
                args.image,
                mtu=live_mtu,
                chunk_size_override=args.chunk_size,
                fw_major=args.fw_major,
                fw_minor=args.fw_minor,
            )
            print_plan(plan, problems, info)

            if args.probe_only:
                batt = await transport.read_battery()
                raw22 = await transport.exchange_q(_q22_node1_frame(), 0x22, STEP_TIMEOUT_S)
                node = _parse_q22_node(raw22)
                print(f"[probe-only] battery={batt}%, live ATT MTU={live_mtu}, Node 1={node}")
                print("[probe-only] No flash commands were sent.")
                return 0 if not problems else 1

            if problems:
                raise SystemExit("Refusing to flash: AT32 offline safety invariants failed.")
            if not plan.is_stock and not args.allow_custom:
                raise SystemExit(
                    "Refusing to flash non-stock AT32 image without --allow-custom. "
                    "Validate stock 0.112 -> stock 0.112 first!"
                )
            if not args.i_understand:
                raise SystemExit(
                    "Refusing to flash: pass BOTH --flash and --i-understand to write to the AT32."
                )

            await run_mmcu_flash(
                transport,
                plan,
                min_battery=args.min_battery,
                resume_bootloader=args.resume_bootloader,
                bl_settle_s=args.bl_settle_s,
            )
            return 0
        finally:
            await l508.stop()


def main(argv: Optional[list[str]] = None) -> int:
    ap = argparse.ArgumentParser(
        description=__doc__,
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    ap.add_argument(
        "image",
        nargs="?",
        default=mmcu.STOCK_AT32,
        help="Path to AT32F403A .bin image (default: stock v0.112)",
    )
    ap.add_argument("--address", help="BLE address/UUID (optional; auto-discovers L508)")
    ap.add_argument("--timeout", type=float, default=8.0, help="BLE scan timeout (s)")
    ap.add_argument(
        "--mtu",
        type=int,
        default=247,
        help="Simulated ATT MTU for offline dry-run (default: 247; live mode uses negotiated MTU)",
    )
    ap.add_argument(
        "--chunk-size",
        type=int,
        default=None,
        help="Override Q 0x26 chunk size (multiple of 4, <=240 and <=MTU-14)",
    )
    ap.add_argument("--fw-major", type=int, default=0, help="Expected Q 0x29 major version (default: 0)")
    ap.add_argument("--fw-minor", type=int, default=112, help="Expected Q 0x29 minor version (default: 112)")
    ap.add_argument(
        "--min-battery",
        type=int,
        default=30,
        help="Minimum reported BLE battery %% required to start flashing (default: 30)",
    )
    ap.add_argument(
        "--bl-settle-s",
        type=float,
        default=0.3,
        help="Delay after Q 0x23 before sending Q 0x24 Ready (default: 0.3s)",
    )
    ap.add_argument(
        "--probe-only",
        action="store_true",
        help="Connect over BLE to check live MTU, battery, and Q 0x22 Node 1 without flashing",
    )
    ap.add_argument(
        "--flash",
        action="store_true",
        help="Actually execute the live BLE MMCU flash (default is offline dry-run)",
    )
    ap.add_argument(
        "--i-understand",
        action="store_true",
        help="Required confirmation flag alongside --flash before writing to AT32 flash",
    )
    ap.add_argument(
        "--allow-custom",
        action="store_true",
        help="Required to flash any AT32 binary whose SHA-256 differs from stock 0.112",
    )
    ap.add_argument(
        "--resume-bootloader",
        action="store_true",
        help="Skip Q 0x22 and Q 0x23 and start directly at Q 0x24 Ready (recovery when TAGM is set)",
    )
    args = ap.parse_args(argv)

    if args.flash and args.probe_only:
        raise SystemExit("Cannot combine --flash and --probe-only.")

    if not args.flash and not args.probe_only:
        plan, problems, info = build_plan(
            args.image,
            mtu=args.mtu,
            chunk_size_override=args.chunk_size,
            fw_major=args.fw_major,
            fw_minor=args.fw_minor,
        )
        print_plan(plan, problems, info)
        print()
        print("DRY-RUN ONLY: no BLE connection opened and nothing was written.")
        if not problems:
            extra = "" if plan.is_stock else " --allow-custom"
            print(
                f"To execute live (stop battery-log first): "
                f".venv/bin/python tools/mmcu_flash.py {args.image} --flash --i-understand{extra}"
            )
        return 0 if not problems else 1

    return asyncio.run(_run_live(args))


if __name__ == "__main__":
    raise SystemExit(main())
