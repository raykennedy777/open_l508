#!/usr/bin/env python3
"""Offline tests for the AT32F403A idle clock-scaling patch (AHB/2 + APB1/1).

Strictly offline: never imports bleak and never opens BLE/ANT/SWD/hardware.

Run with:
  .venv-emu/bin/python -B tools/test_at32_idle_clock_scale.py
"""
from __future__ import annotations

import argparse
import asyncio
import contextlib
import io
import os
import struct
import subprocess
import sys
import tempfile
import types

_TOOLS_DIR = os.path.dirname(os.path.abspath(__file__))
if _TOOLS_DIR not in sys.path:
    sys.path.insert(0, _TOOLS_DIR)

import build_at32_power_variant as bpv
import build_nodeinfo_at32 as bi
import emu_at32 as E
import mmcu_offline as mmcu
import tune_at32 as T

ROOT = T.ROOT
LLVM = "/opt/homebrew/opt/llvm/bin"
IDLE_S = os.path.join(ROOT, "firmware/at32_patches/idle_clock_scale.s")
STOCK = open(T.STOCK_AT32, "rb").read()
TRKA1_NODEINFO = open(os.path.join(ROOT, "builds/at32_trka1_nodeinfo.bin"), "rb").read()
POWER_BIN_PATH = os.path.join(ROOT, "builds/at32_trka1_power.bin")
POWER_IMG = bpv.make_image()


def _stub_ctl():
    stub = types.ModuleType("bleak")
    stub.BleakClient = stub.BleakScanner = object
    sys.modules.setdefault("bleak", stub)
    import l508_ctl
    return l508_ctl


class _EmuRadar:
    def __init__(self, e):
        self.e = e

    async def cmd(self, op, payload=b"", timeout=0.0):
        n = len(self.e.frames)
        self.e.send({0x21: lambda: E.mg_frame(0xAC), 0x23: lambda: E.w23_frame(payload)}[op]())
        self.e.run(ms=400)
        got = [f for f in self.e.frames[n:] if f["type"] != 0xAA]
        if not got:
            return 4, b""
        assert len(got) == 1 and got[0]["ok"] and got[0]["type"] == {0x21: 0xAC, 0x23: 0xAE}[op], got
        return 0, got[0]["raw"][4:-3] if op == 0x21 else b""


def _tune(e, reset=False, **changes):
    return asyncio.run(_stub_ctl().tune_live(_EmuRadar(e), changes, reset))


def _targets(e):
    return [f for f in e.reports() if f["targets"]]


def _periods(e, n=4):
    e.run(until=lambda x, k=len(e.reports()): len(x.reports()) >= k + n + 2)
    t = [f["t_ms"] for f in e.reports()[-n - 1:]]
    return [y - x for x, y in zip(t, t[1:])]


# ---- 1. Static / LLVM assembly / cave / safety checks ---------------------------------
def test_llvm_idle_clock_bytes_match():
    if not os.path.exists(f"{LLVM}/llvm-mc"):
        raise RuntimeError(f"{LLVM}/llvm-mc not found")
    with tempfile.TemporaryDirectory() as td:
        o, b = os.path.join(td, "p.o"), os.path.join(td, "p.bin")
        subprocess.run([f"{LLVM}/llvm-mc", "--triple=thumbv7em-none-eabihf", "--mcpu=cortex-m4",
                        "--filetype=obj", "-o", o, IDLE_S], check=True)
        rel = subprocess.run([f"{LLVM}/llvm-readelf", "-r", o], check=True, capture_output=True, text=True).stdout
        assert "no relocations" in rel, rel
        syms = subprocess.run([f"{LLVM}/llvm-nm", o], check=True, capture_output=True, text=True).stdout
        symmap = {p[-1]: int(p[0], 16) for p in map(str.split, syms.splitlines()) if len(p) == 3}
        subprocess.run([f"{LLVM}/llvm-objcopy", "-O", "binary", "-j", ".text", o, b], check=True)
        raw = open(b, "rb").read()
        org = 0x08006000
        code = raw[T.IDLE_CLK_ADDR - org:symmap["idle_clk_end"]]
        hook = raw[T.IDLE_CLK_HOOK[0] - org:T.IDLE_CLK_HOOK[0] - org + 4]
        assert code == T.IDLE_CLK_CODE, "assembled bytes differ from tune_at32.IDLE_CLK_CODE"
        assert hook == T.IDLE_CLK_HOOK[2], "assembled hook differs from tune_at32.IDLE_CLK_HOOK"
        assert T.CAVE[0] + 36 + len(T.CAVE_CODE) <= T.IDLE_CLK_ADDR
        assert T.IDLE_CLK_ADDR + len(code) <= T.CAVE[0] + T.CAVE[1]
        # No code emitted outside the cave extension and hook_sleep_ahb2
        assert not any(raw[:T.IDLE_CLK_ADDR - org])
        assert not any(raw[symmap["idle_clk_end"]:T.IDLE_CLK_HOOK[0] - org])


def test_static_diff_mmcu_recovery_nodeinfo_q22():
    assert os.path.exists(POWER_BIN_PATH), "build builds/at32_trka1_power.bin first"
    disk = open(POWER_BIN_PATH, "rb").read()
    assert disk == POWER_IMG, "on-disk artifact does not match reproducible build"
    problems = bpv.static_verify(disk)
    assert not problems, problems
    # Diff vs trka1_nodeinfo is strictly flags + cave extension + hook_sleep
    changed = {i for i in range(len(disk)) if disk[i] != TRKA1_NODEINFO[i]}
    assert changed <= bpv.expected_diff_offsets_vs_trka1_nodeinfo()
    assert (T.CAVE[0] - T.BASE + 4) in changed
    hook_off = T.IDLE_CLK_HOOK[0] - T.BASE
    assert any(o in changed for o in range(hook_off, hook_off + 4))
    # Inspect passes with exit code 0
    buf = io.StringIO()
    with contextlib.redirect_stdout(buf):
        assert T.inspect_bin(POWER_BIN_PATH) == 0
    assert "idle clock    : ON" in buf.getvalue()
    # Cave entries outside the cave must be exact LIVE_HOOKS (excluding fft)
    import test_at32_tuning as tat
    want_entries = {T.CAVE_HOOKS[n][0] for n in T.LIVE_HOOKS if n != "fft"}
    assert tat._entries(disk) == want_entries


def test_idle_clock_flag_validation_and_damage_detection():
    # Refused without --live-tune
    with tempfile.TemporaryDirectory() as td:
        out = os.path.join(td, "x.bin")
        ns = argparse.Namespace(
            input=T.STOCK_AT32, output=out, allow_non_stock=False,
            preset="balanced", sleep_ms=None, mag_offset_db=None, cfar_db=None,
            ttc_range=None, snr_tier1=None, snr_tier2=None, snr_tier3=None,
            far_clutter=None, clutter_a=None, clutter_b=None,
            adaptive_idle=True, idle_sleep_ms=None, idle_hold_frames=None,
            warmup_wfi=False, live_tune=False, fix_sticky_suppress=False,
            idle_clock_scale=True, tag="bad1",
        )
        try:
            T.patch_bin(ns)
        except SystemExit as exc:
            assert "--live-tune" in str(exc)
        else:
            raise AssertionError("expected refusal without --live-tune")

    # Damaging flags, hook_sleep, or IDLE_CLK_CODE must be rejected by read_cave
    for off in (T.CAVE[0] - T.BASE + 4, T.IDLE_CLK_ADDR - T.BASE + 16, T.IDLE_CLK_HOOK[0] - T.BASE + 2):
        bad = bytearray(POWER_IMG)
        bad[off] ^= 0x04
        try:
            T.read_cave(bytes(bad))
        except SystemExit:
            continue
        raise AssertionError(f"damaged cave byte at {off:#x} was not refused")


# ---- 2. Emulated frame timing, clock scaling, and PB4/PB5 invariants ------------------
def test_emu_active_and_exact_timing_pb4_pb5():
    ref = E.measure(TRKA1_NODEINFO, frames=4, skip=2)
    pwr = E.measure(POWER_IMG, frames=4, skip=2)
    assert pwr["frames_ok"] and ref["frames_ok"]
    assert abs(pwr["period_ms"] - 125.5) <= 1.5, pwr
    assert pwr["pb5_ms"] == ref["pb5_ms"] == 36.75, (pwr, ref)
    assert pwr["pb4_ms"] == ref["pb4_ms"] == 11.75, (pwr, ref)
    assert abs(pwr["cpu_awake_ms"] - ref["cpu_awake_ms"]) <= 1.0, (pwr, ref)
    assert 29.0 <= pwr["cpu_wfi_ahb2_ms"] <= 30.5, pwr
    assert ref["cpu_wfi_ahb2_ms"] == 0.0

    # Exact-mode confirms warm-up WFI still saves ~25 ms awake time vs stock
    stk_ex = E.measure(STOCK, frames=2, skip=2, exact=True)
    pwr_ex = E.measure(POWER_IMG, frames=2, skip=2, exact=True)
    assert pwr_ex["frames_ok"]
    assert pwr_ex["pb5_ms"] == stk_ex["pb5_ms"] and pwr_ex["pb4_ms"] == stk_ex["pb4_ms"]
    assert 23.0 <= stk_ex["cpu_awake_ms"] - pwr_ex["cpu_awake_ms"] <= 27.5, (stk_ex, pwr_ex)
    assert 29.0 <= pwr_ex["cpu_wfi_ahb2_ms"] <= 30.5, pwr_ex


def test_emu_adaptive_idle_clock_invariants_and_systick():
    e = E.AT32Emu(POWER_IMG)
    t0 = 6500.0
    e.targets = [(80, 10, 40.0, t0, t0 + 4000)]
    e.run(until=lambda x: x.now / E.CLK * 1e3 > t0 + 4000 and _targets(x)
          and x.now / E.CLK * 1e3 > _targets(x)[-1]["t_ms"] + 5800)
    assert all(f["ok"] for f in e.frames)
    assert not e.clock_violations, e.clock_violations
    assert len(e.crm_events) >= 100, len(e.crm_events)

    # Verify every single CRM transition pair
    entries = [ev for ev in e.crm_events if ev["new_div"] == 2]
    exits = [ev for ev in e.crm_events if ev["new_div"] == 1]
    assert len(entries) >= 50 and abs(len(entries) - len(exits)) <= 1
    for ev in entries:
        assert ev["old"] == 0xE42C640A and ev["new"] == 0xE42C608A, ev
        assert ev["pb4"] == 0 and ev["pb5"] == 0 and ev["primask"] == 1 and ev["pclk1"] == 120_000_000.0
    for ev in exits:
        assert ev["old"] == 0xE42C608A and ev["new"] == 0xE42C640A, ev
        assert (ev["misc3"] & 0x30) == 0x30 and ev["primask"] == 1 and ev["pclk1"] == 120_000_000.0

    # Verify all UART5 TX occurred at 120 MHz PCLK1 and BAUDR 0x412
    assert e.tx_pclk1 and all(p == 120_000_000.0 for _, _, p, _ in e.tx_pclk1)
    assert (e.u32(E.UART5 + 8) & 0xFFFF) == 0x412

    # Verify adaptive idle timing (40 empty reports -> 245.8 ms, target -> 125.8 ms, hold 40 -> 245.8 ms)
    t = [f["t_ms"] for f in e.reports()]
    gap = [(x, y - x) for x, y in zip(t, t[1:])]
    first, last = _targets(e)[0]["t_ms"], _targets(e)[-1]["t_ms"]
    assert first - t0 < 900, first - t0
    assert all(abs(g - 245.8) <= 3.0 for x, g in gap if 5500 < x < t0 - 260), "idle period"
    assert all(abs(g - 125.8) <= 3.0 for x, g in gap if first - 260 < x < last + 24 * 126), "active/hold period"
    back = next(x for x, g in gap if x > last and g > 200)
    assert abs(back - last - 40 * 125.8) <= 160, back - last

    # Verify SysTick 1 ms counter (0x20000014) stayed accurate across ~16 seconds and >100 clock switches
    # Note: each SYST_VAL=0 clear adds at most ~0.85 ms of fractional tick elongation once per frame.
    tick_ms = e.u32(0x20000014)
    wall_ms = e.now / E.CLK * 1e3
    n_frames = len(e.reports())
    drift = wall_ms - tick_ms
    assert 0 <= drift <= n_frames * 1.1, (tick_ms, wall_ms, n_frames)

    # Verify substantial time spent in AHB/2 WFI sleep (both 30 ms active and 150 ms idle windows)
    ahb2_ms = e.asleep_by_div.get(2, 0.0) / E.CLK * 1e3
    assert ahb2_ms > 5000.0, ahb2_ms


# ---- 3. UART5 commands & MG 01 recovery during AHB/2 sleep ---------------------------
def test_emu_mg_commands_during_ahb2_sleep():
    e = E.AT32Emu(POWER_IMG)
    e.run(ms=6500)  # in adaptive idle (150 ms sleep windows)

    # Wait until we are actively inside an AHB/2 sleep window
    e.run(until=lambda x: x.hclk_div() == 2, ms=300)
    assert e.hclk_div() == 2, "expected to be in AHB/2 sleep"
    assert (e.u32(E.GPIOB + 0x0C) & 0x30) == 0

    for cmd, payload, want_reply in (
        (0x00, b"", 0x00),
        (0x02, b"", 0x02),
        (0x06, b"", 0x06),
        (0x07, b"\x00\x70", 0x07),
        (0x07, b"\x00\x71", 0x07),
        (0xAD, b"", 0xAD),
        (0xAE, bytes(240), 0xAE),
        (0xAC, b"", 0xAC),
    ):
        # Ensure we inject each command right inside an AHB/2 sleep window
        e.run(until=lambda x: x.hclk_div() == 2, ms=300)
        e.run(ms=5)
        assert e.hclk_div() == 2
        n, t = len(e.frames), e.now
        e.send(E.mg_frame(cmd, payload))
        e.run(ms=300)
        got = [f for f in e.frames[n:] if f["type"] != 0xAA]
        assert [f["type"] for f in got] == [want_reply], (hex(cmd), got)
        assert all(f["ok"] for f in got)
        latency_ms = got[0]["t_ms"] - t / E.CLK * 1e3
        assert latency_ms < 50.0, (hex(cmd), latency_ms)
        if cmd == 0x00:
            assert got[0]["raw"][5:15] == bi.TARGET_NODE
        elif cmd == 0x07 and payload == b"\x00\x70":
            assert got[0]["raw"][4] == 0
        elif cmd == 0x07 and payload == b"\x00\x71":
            assert got[0]["raw"][4] == 1
        elif cmd == 0xAC:
            parsed = T.parse_tune_reply(got[0]["raw"][4:-3])
            assert parsed["idle_clock_scale"] is True and parsed["adaptive_idle"] is True and parsed["sticky_fix"] is True

    # Confirm every RX byte arrived at PCLK1 == 120 MHz, including those while hclk_div == 2
    assert any(div == 2 for _, _, _, div in e.rx_pclk1), "no RX byte tested while HCLK was /2"
    assert all(p == 120_000_000.0 for _, _, p, _ in e.rx_pclk1)
    assert not e.clock_violations, e.clock_violations


def test_emu_mg01_recovery_across_ahb2_phases():
    # Test MG 01 at multiple phases inside long AHB/2 sleep (0 ms, 1 ms, 50 ms, 120 ms) and during active DSP
    for delay_ms in (0.0, 1.0, 50.0, 120.0):
        e = E.AT32Emu(POWER_IMG)
        e.run(ms=6500)
        # Wait for the START of a fresh long AHB/2 sleep window
        e.run(until=lambda x: x.hclk_div() == 1, ms=300)
        e.run(until=lambda x: x.hclk_div() == 2, ms=300)
        if delay_ms > 0:
            e.run(ms=delay_ms)
        assert e.hclk_div() == 2, f"not in AHB/2 at delay={delay_ms}"
        t0 = e.now
        e.send(E.mg_frame(0x01))
        e.run(ms=400)
        assert e.reset_requested, f"MG 01 did not reset at delay={delay_ms} ms"
        lat_ms = (e.now - t0) / E.CLK * 1e3
        assert lat_ms < 20.0, (delay_ms, lat_ms)
        assert bytes(e.uc.mem_read(0x08004800, 4)) == b"TAGM"
        assert e.hclk_div() == 1, "HCLK must be restored to 240 MHz before reset/flash write"
        assert (e.u32(E.CRM + 0x54) & 0x30) == 0, "auto-step must be cleared"
        assert not e.clock_violations, e.clock_violations

    # Also test MG 01 arriving during active DSP (so rx_count > 0 on entry to live_sleep_ahb2)
    e = E.AT32Emu(POWER_IMG)
    e.run(until=lambda x: len(x.reports()) >= 2)
    e.run(ms=45)  # mid-frame (active DSP)
    t0 = e.now
    e.send(E.mg_frame(0x01))
    e.run(ms=400)
    assert e.reset_requested and (e.now - t0) / E.CLK * 1e3 < 100.0
    assert bytes(e.uc.mem_read(0x08004800, 4)) == b"TAGM"
    assert not e.clock_violations, e.clock_violations


# ---- 4. Parity: radar reports, sticky fix, live-tune, Mode 1 --------------------------
def test_emu_radar_tag_and_sticky_fix_parity():
    # Build tag and empty-road report bytes match trka1_nodeinfo
    raw = []
    for img in (TRKA1_NODEINFO, POWER_IMG):
        e = E.AT32Emu(img)
        e.run(until=lambda x: len(x.reports()) >= 8)
        assert all(f["ok"] and len(f["raw"]) == 88 for f in e.reports())
        assert all(f["raw"][0x4D:0x55] == b"trka1\0\0\0" for f in e.reports())
        raw.append([f["raw"] for f in e.reports()])
    assert raw[0] == raw[1], "empty-road AT 0xAA bytes differ from trka1_nodeinfo"

    # Sticky-suppression fix releases approaching motorbike just like trka1_nodeinfo
    def approach(img):
        e = E.AT32Emu(img, noise=40.0, seed=2)
        r0, v, amp = 45.0, 12.0, 14.0
        end = 300 + (r0 - 6) / v * 1000
        e.targets = [(r0, v, lambda r: amp * (r0 / r) ** 2, 300, end)]
        e.run(until=lambda x: _targets(x) or x.now / E.CLK * 1e3 >= end)
        assert not e.clock_violations, e.clock_violations
        return r0 - v * (_targets(e)[0]["t_ms"] - 300) / 1000 if _targets(e) else None

    r_ref, r_pwr = approach(TRKA1_NODEINFO), approach(POWER_IMG)
    assert r_ref is not None and r_pwr is not None
    assert 25.0 < r_pwr < 40.0 and abs(r_pwr - r_ref) < 2.0, (r_ref, r_pwr)


def test_emu_live_tune_and_mode1():
    e = E.AT32Emu(POWER_IMG)
    e.run(ms=700)
    base_table = struct.unpack("<151f", e.uc.mem_read(0x20000204, 604))
    s0 = _tune(e)
    assert s0["status"] == 0 and s0["idle_clock_scale"] is True
    assert s0["adaptive_idle"] is True and s0["sticky_fix"] is True
    assert s0["active"]["sleep_ms"] == 30 and s0["active"]["idle_sleep_ms"] == 150
    assert s0["active"]["mag_offset_db"] == -1.5

    # Set new sleep/idle/CFAR/mag values live and confirm AHB/2 tracks the new sleep_ms
    s1 = _tune(e, sleep_ms=80, idle_sleep_ms=200, cfar_db=14.5, mag_offset_db=-4.0)
    assert s1["status"] == 1 and s1["accepted"] == 1
    per = _periods(e, n=3)
    assert all(abs(p - 175.8) <= 3.0 for p in per), per
    assert abs(e.f32(0x200000F8) - 10 ** (14.5 / 20)) < 1e-5
    cur_table = struct.unpack("<151f", e.uc.mem_read(0x20000204, 604))
    assert max(abs(b - a - 2.5) for a, b in zip(cur_table, base_table)) < 1e-5

    # Reset restores flashed defaults bit-for-bit
    s2 = _tune(e, reset=True)
    assert s2["status"] == 2 and s2["active"] == s0["defaults"]
    assert struct.unpack("<151f", e.uc.mem_read(0x20000204, 604)) == base_table
    assert all(abs(p - 125.8) <= 3.0 for p in _periods(e, n=3))
    assert not e.clock_violations, e.clock_violations

    # Mode 1 self-test matches trka1_nodeinfo byte-for-byte
    L = _stub_ctl()
    res = []
    for img in (TRKA1_NODEINFO, POWER_IMG):
        em = E.AT32Emu(img)
        em.run(ms=700)
        em.send(E.mg_frame(0xAB, L.build_mode1_selftest_payload(frames=8)))
        em.run(ms=1500)
        assert not [f for f in em.reports() if f["t_ms"] > 900]
        em.send(E.mg_frame(0xAC))
        em.run(ms=300)
        em.send(E.mg_frame(0xAD))
        em.run(ms=600)
        res.append([f["raw"] for f in em.frames if f["type"] in (0xAB, 0xAC, 0xAD)])
        assert em.reports()[-1]["t_ms"] > 2700
        assert not em.clock_violations, em.clock_violations
    assert res[0] == res[1], "Mode 1 replies differ from trka1_nodeinfo"


# ---- 5. Runtime safety fallback guards ------------------------------------------------
def test_emu_runtime_guard_pb5_high_skips_clock_scaling():
    """If PB5 (or PB4) were high at live_sleep_ahb2 entry, the guard must skip AHB/2."""
    from unicorn import UC_HOOK_CODE

    e = E.AT32Emu(POWER_IMG)
    e.run(until=lambda x: len(x.reports()) >= 1)

    # Inject PB5=1 in GPIOB_ODT right as the NEXT frame's live_sleep_ahb2 starts
    injected = [False]
    crm_at_inject = [0]

    def force_pb5(uc, addr, size, _):
        if not injected[0]:
            injected[0] = True
            crm_at_inject[0] = len(e.crm_events)
            e.w32(E.GPIOB + 0x0C, e.u32(E.GPIOB + 0x0C) | 0x20)

    e.uc.hook_add(UC_HOOK_CODE, force_pb5, begin=T.IDLE_CLK_ADDR, end=T.IDLE_CLK_ADDR)
    r0 = len(e.reports())
    e.run(until=lambda x: len(x.reports()) >= r0 + 1)
    assert injected[0], "hook did not fire"
    # On that guarded frame, no CRM_CFG AHB/2 transition should have occurred while PB5 was high!
    assert len(e.crm_events) == crm_at_inject[0], f"entered AHB/2 despite PB5=1: {e.crm_events[crm_at_inject[0]:]}"
    assert not e.clock_violations, e.clock_violations


def test_emu_runtime_guard_unexpected_crm_skips_clock_scaling():
    """If CRM_CFG is not in expected (PLL, AHB/1, APB1/2) state, skip scaling safely."""
    from unicorn import UC_HOOK_CODE

    e = E.AT32Emu(POWER_IMG)
    e.run(until=lambda x: len(x.reports()) >= 1)
    injected = [False]
    crm_at_inject = [0]
    t_inject = [0.0]

    def corrupt_apb1(uc, addr, size, _):
        if not injected[0]:
            injected[0] = True
            crm_at_inject[0] = len(e.crm_events)
            t_inject[0] = e.now
            # Set APB1DIV to /4 (0x500) instead of /2 (0x400) so Guard 6 fails
            e.w32(E.CRM + 4, (e.u32(E.CRM + 4) & ~0x700) | 0x500)

    e.uc.hook_add(UC_HOOK_CODE, corrupt_apb1, begin=T.IDLE_CLK_ADDR, end=T.IDLE_CLK_ADDR)
    e.run(until=lambda x: injected[0] and x.now > t_inject[0] + 35 * E.CLK / 1e3)
    assert injected[0]
    assert len(e.crm_events) == crm_at_inject[0], f"touched CRM_CFG: {e.crm_events[crm_at_inject[0]:]}"
    assert (e.u32(E.CRM + 4) & 0x700) == 0x500, "unexpectedly modified CRM_CFG"


def main() -> int:
    failed = 0
    tests = [v for k, v in list(globals().items()) if k.startswith("test_") and callable(v)]
    for fn in tests:
        try:
            fn()
            print(f"ok   {fn.__name__}")
        except (Exception, SystemExit) as exc:
            failed += 1
            print(f"FAIL {fn.__name__}: {type(exc).__name__}: {exc}")
    print(f"\n{'FAILED' if failed else 'PASSED'}: {len(tests) - failed}/{len(tests)} passed, {failed} failed")
    return 1 if failed else 0


if __name__ == "__main__":
    raise SystemExit(main())
