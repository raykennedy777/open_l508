#!/usr/bin/env python3
"""Build and verify the L508 AT32F403A trka1 + nodeinfo + idle AHB/2 power image (offline only).

Starts from stock AT32 0.112, applies the exact trka1 configuration:
  - balanced sensitivity (mag_offset_db=-1.5, cfar_db=16.0, ttc_range=52.0,
    snr_tier1/2/3 = 20/22/24 dB) with sleep_ms=30
  - --adaptive-idle (idle 150 ms after 40 empty reports)
  - --warmup-wfi
  - --live-tune
  - --fix-sticky-suppress
  - --idle-clock-scale (AHB/2 + APB1/1 during inter-frame WFI while PB4=PB5=0)
  - --tag trka1
and overlays the custom 10-byte node descriptor at file offset 0x0cde0:
  20 00 df 94 02 00 00 00 00 00 (nRF Q 0x22 priming: r4=0x20006813, LR=0x000294df).

Offline only: never imports bleak, never opens BLE/ANT/SWD/hardware.

Commands:
  .venv-emu/bin/python -B tools/build_at32_power_variant.py build
  .venv-emu/bin/python -B tools/build_at32_power_variant.py verify
"""
from __future__ import annotations

import argparse
import contextlib
import hashlib
import io
import os
import struct
import sys
import tempfile

TOOLS = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(TOOLS)
sys.path.insert(0, TOOLS)

import build_at32_nodeinfo_variant as bnv  # noqa: E402
import build_nodeinfo_at32 as bi  # noqa: E402
import mmcu_offline as mmcu  # noqa: E402
import tune_at32 as T  # noqa: E402

TRKA1_NODEINFO = os.path.join(ROOT, "builds/at32_trka1_nodeinfo.bin")
OUTPUT = os.path.join(ROOT, "builds/at32_trka1_power.bin")
BASE = T.BASE
SIZE = bi.SIZE


def sha256(b: bytes) -> str:
    return hashlib.sha256(b).hexdigest()


def build_trka1_power_base() -> bytes:
    """Build the trka1 + --idle-clock-scale image before applying the nodeinfo descriptor."""
    with tempfile.TemporaryDirectory() as td:
        out = os.path.join(td, "trka1_power_base.bin")
        ns = argparse.Namespace(
            input=T.STOCK_AT32,
            output=out,
            allow_non_stock=False,
            preset="balanced",
            sleep_ms=30,
            mag_offset_db=None,
            cfar_db=None,
            ttc_range=None,
            snr_tier1=None,
            snr_tier2=None,
            snr_tier3=None,
            far_clutter=None,
            clutter_a=None,
            clutter_b=None,
            adaptive_idle=True,
            idle_sleep_ms=None,
            idle_hold_frames=None,
            warmup_wfi=True,
            live_tune=True,
            fix_sticky_suppress=True,
            idle_clock_scale=True,
            tag="trka1",
        )
        with contextlib.redirect_stdout(io.StringIO()):
            T.patch_bin(ns)
        return open(out, "rb").read()


def make_image() -> bytes:
    base = build_trka1_power_base()
    return bnv.build_variant(base, "trka1_power")


def expected_diff_offsets_vs_trka1_nodeinfo() -> set[int]:
    """The only file offsets allowed to differ from builds/at32_trka1_nodeinfo.bin."""
    flags_off = T.CAVE[0] - BASE + 4
    ic_off = T.IDLE_CLK_ADDR - BASE
    hook_off = T.IDLE_CLK_HOOK[0] - BASE
    return (
        {flags_off}
        | set(range(ic_off, ic_off + len(T.IDLE_CLK_CODE)))
        | set(range(hook_off, hook_off + len(T.IDLE_CLK_HOOK[2])))
    )


def static_verify(image: bytes) -> list[str]:
    problems: list[str] = []
    if len(image) != SIZE:
        problems.append(f"size {len(image)} != {SIZE}")
    if image[bi.NODE_OFF:bi.NODE_OFF + 10] != bi.TARGET_NODE:
        problems.append("node descriptor mismatch")
    if struct.unpack_from("<I", image, bi.NODE_PTR_LITERAL_OFF)[0] != bi.NODE_ADDR:
        problems.append("node pointer literal mismatch")
    if T.read_tag(image) != "trka1":
        problems.append(f"tag {T.read_tag(image)!r} != 'trka1'")

    cave = T.read_cave(image)
    if not cave or not (cave["live"] and cave["sticky"] and cave["adaptive"] and cave["idle_clock_scale"]):
        problems.append(f"unexpected cave flags: {cave}")
    if not T.has_warmup_wfi(image):
        problems.append("warmup-wfi missing")

    vals = T.read_values(image)
    expected_vals = {
        "sleep_ms": 30.0, "mag_offset_db": -1.5, "cfar_db": 16.0, "ttc_range": 52.0,
        "snr_tier1": 20.0, "snr_tier2": 22.0, "snr_tier3": 24.0,
        "far_clutter": 100.0, "clutter_a": 110.0, "clutter_b": 130.0,
    }
    for k, want in expected_vals.items():
        if abs(vals[k] - want) > 0.011:
            problems.append(f"param {k}={vals[k]} != {want}")

    with tempfile.NamedTemporaryFile(suffix=".bin") as f:
        f.write(image)
        f.flush()
        probs, _ = mmcu.check_at32_image(f.name)
    problems.extend(probs)
    problems.extend(f"recovery: {p}" for p in T.recovery_problems(image))

    q = bi.q22_mapping_checks(image)
    if q["r4"] != 0x20006813 or q["lr"] != 0x000294DF:
        problems.append(f"Q22 mapping mismatch: {q}")

    if os.path.exists(TRKA1_NODEINFO):
        ref = open(TRKA1_NODEINFO, "rb").read()
        changed = {i for i in range(SIZE) if image[i] != ref[i]}
        allowed = expected_diff_offsets_vs_trka1_nodeinfo()
        extra = sorted(changed - allowed)
        if extra:
            problems.append(f"unexpected diff vs at32_trka1_nodeinfo.bin at {[hex(x) for x in extra[:10]]}")
        if not changed:
            problems.append("image is identical to at32_trka1_nodeinfo.bin")
    return problems


def cmd_build(output: str) -> int:
    image = make_image()
    problems = static_verify(image)
    if problems:
        raise SystemExit("Refusing to write image: " + "; ".join(problems))
    os.makedirs(os.path.dirname(os.path.abspath(output)), exist_ok=True)
    with open(output, "wb") as f:
        f.write(image)
    print(f"Wrote {output}")
    print(f"  size       : {len(image)} bytes")
    print(f"  sha256     : {sha256(image)}")
    print(f"  crc16-ibm  : 0x{mmcu.crc16_ibm(image):04x}")
    print(f"  build tag  : {T.read_tag(image)}")
    print(f"  node desc  : {image[bi.NODE_OFF:bi.NODE_OFF + 10].hex(' ')}")
    print("  Q22 priming: saved r4=0x20006813, saved LR=0x000294df")
    if os.path.exists(TRKA1_NODEINFO):
        ref = open(TRKA1_NODEINFO, "rb").read()
        n = sum(a != b for a, b in zip(image, ref))
        print(f"  diff vs at32_trka1_nodeinfo.bin: {n} bytes (flags + 0x08006420 cave + 0x0800dea0 hook only)")
    print("  static MMCU/recovery/nodeinfo/Q22 checks: PASS")
    return 0


def cmd_verify(output: str) -> int:
    image = open(output, "rb").read()
    rebuilt = make_image()
    if image != rebuilt:
        raise SystemExit(f"{output} is not reproducible from stock 0.112 + current patch bytes")
    problems = static_verify(image)
    if problems:
        raise SystemExit("Static verify FAILED: " + "; ".join(problems))

    from emu_at32 import AT32Emu, measure, mg_frame
    # Quick emulator verification: active + idle + AT 0x00 + MG 07 + MG 01 + clock invariants.
    m = measure(image, frames=4, skip=2)
    if not m["frames_ok"] or m["cpu_wfi_ahb2_ms"] < 25.0:
        raise SystemExit(f"Active AHB/2 sleep check failed: {m}")

    e = AT32Emu(image)
    e.run(ms=6500)  # reach adaptive idle
    if e.clock_violations:
        raise SystemExit(f"Clock violations during idle run: {e.clock_violations[:5]}")
    if e.asleep_by_div.get(2, 0.0) <= 0:
        raise SystemExit("Never entered AHB/2 WFI sleep")
    n = len(e.frames)
    e.send(mg_frame(0x00))
    e.run(ms=200)
    got00 = [f for f in e.frames[n:] if f["type"] == 0x00]
    if len(got00) != 1 or not got00[0]["ok"] or got00[0]["raw"][5:15] != bi.TARGET_NODE:
        raise SystemExit(f"AT 0x00 failed: {got00}")
    n = len(e.frames)
    e.send(mg_frame(0x07, b"\x00\x70"))
    e.run(ms=200)
    got07 = [f for f in e.frames[n:] if f["type"] == 0x07]
    if len(got07) != 1 or not got07[0]["ok"] or got07[0]["raw"][4] != 0:
        raise SystemExit(f"MG 07 failed: {got07}")
    t0 = e.now
    e.send(mg_frame(0x01))
    e.run(ms=300)
    if not e.reset_requested or bytes(e.uc.mem_read(0x08004800, 4)) != b"TAGM":
        raise SystemExit("MG 01 recovery failed")
    if e.clock_violations:
        raise SystemExit(f"Clock violations after MG commands: {e.clock_violations[:5]}")

    print(f"Verified {output}")
    print(f"  size / sha256 : {len(image)} bytes / {sha256(image)}")
    print(f"  crc16-ibm     : 0x{mmcu.crc16_ibm(image):04x}")
    print(f"  active frame  : {m['period_ms']} ms ({m['hz']} Hz), PB5={m['pb5_ms']} ms, PB4={m['pb4_ms']} ms, "
          f"awake={m['cpu_awake_ms']} ms, wfi={m['cpu_wfi_ms']} ms (AHB/2={m['cpu_wfi_ahb2_ms']} ms)")
    print(f"  CRM switches  : {len(e.crm_events)} transitions, 0 clock violations")
    print(f"  MG 01 reset   : {(e.now - t0) / 240e3:.1f} ms, TAGM intact")
    print("  ALL CHECKS PASSED")
    return 0


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("cmd", nargs="?", choices=("build", "verify"), default="build")
    ap.add_argument("-o", "--output", default=OUTPUT)
    args = ap.parse_args()
    return cmd_build(args.output) if args.cmd == "build" else cmd_verify(args.output)


if __name__ == "__main__":
    raise SystemExit(main())
