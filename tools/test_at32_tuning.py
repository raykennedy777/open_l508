#!/usr/bin/env python3
"""Offline tests for tune_at32.py, its opt-in Thumb-2 patches, and benchmark_l508.py.

Never opens BLE. Three groups:
  core  : needs only .venv
  llvm  : assembles and disassembles the patches (skipped without Homebrew LLVM)
  emu   : runs whole images in tools/emu_at32.py (skipped without .venv-emu), in parallel

  .venv/bin/python tools/test_at32_tuning.py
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
from concurrent.futures import ThreadPoolExecutor

_TOOLS_DIR = os.path.dirname(os.path.abspath(__file__))
if _TOOLS_DIR not in sys.path:
    sys.path.insert(0, _TOOLS_DIR)

import mmcu_offline as mmcu
import tune_at32 as T

ROOT = T.ROOT
STOCK = open(T.STOCK_AT32, "rb").read()
EMU_PY = os.path.join(ROOT, ".venv-emu/bin/python")
LLVM = "/opt/homebrew/opt/llvm/bin"
PATCH_S = os.path.join(ROOT, "firmware/at32_patches/adaptive_idle.s")

LIVE_S = os.path.join(ROOT, "firmware/at32_patches/live_tune.s")

FLAGS = [p[0] for p in T.PARAMS] + ["preset", "idle_sleep_ms", "idle_hold_frames", "tag"]
CODE = ("adaptive_idle", "warmup_wfi", "live_tune", "fix_sticky_suppress")
POWER = {"adaptive_idle": True, "warmup_wfi": True}
ALL = dict.fromkeys(CODE, True)


def build(**kw) -> bytes:
    """Run patch_bin with the given flags and return the image."""
    with tempfile.TemporaryDirectory() as td:
        out = os.path.join(td, "o.bin")
        ns = argparse.Namespace(input=T.STOCK_AT32, output=out, allow_non_stock=False,
                                **dict.fromkeys(CODE, False), **dict.fromkeys(FLAGS))
        vars(ns).update(kw)
        with contextlib.redirect_stdout(io.StringIO()):
            T.patch_bin(ns)
        return open(out, "rb").read()


def refused(**kw) -> bool:
    try:
        build(**kw)
    except SystemExit:
        return True
    return False


# --- core ----------------------------------------------------------------------------
def test_presets_are_valid_images():
    import itertools

    import mmcu_flash
    for name in T.PRESETS:
        for on in itertools.product((False, True), repeat=len(CODE)):
            code = dict(zip(CODE, on))
            d = build(preset=name, tag="auto" if code["live_tune"] else None, **code)
            assert len(d) == 133128
            with tempfile.NamedTemporaryFile(suffix=".bin") as f:
                f.write(d)
                f.flush()
                problems, _ = mmcu.check_at32_image(f.name)
                assert not problems, (name, problems)
                buf = io.StringIO()
                with contextlib.redirect_stdout(buf):
                    assert mmcu_flash.main([f.name]) == 0, buf.getvalue()      # dry-run is the default
                    assert T.inspect_bin(f.name) == 0
            assert T.match_preset(T.read_values(d)) == name
            assert bool(T.read_adaptive(d)) == bool(code.get("adaptive_idle"))
            assert T.has_warmup_wfi(d) == bool(code.get("warmup_wfi"))
            cave = T.read_cave(d)
            assert (cave["live"], cave["sticky"]) == on[2:] if cave else not any(on[2:])
            if cave and cave["live"]:
                assert cave["adaptive"] == code["adaptive_idle"] and (cave["hold"] or not cave["adaptive"])
            assert not T.recovery_problems(d)
            changed = {i for i in range(len(d)) if d[i] != STOCK[i]}
            assert changed and changed <= T.tunable_offsets(d)


def test_presets_change_no_code_by_default():
    lo = T.DATA_LMA
    for name in T.PRESETS:
        d = build(preset=name)
        slots = {T.OFF_SLEEP_IMM, T.OFF_CFAR_DB, T.OFF_CFAR_DB + 2, T.OFF_SNR_TIER2, T.OFF_SNR_TIER2 + 2}
        slots |= set(range(T.OFF_TTC_RANGE, T.OFF_CLUTTER_B + 4)) | set(range(lo, T.DATA_END))
        assert {i for i in range(len(d)) if d[i] != STOCK[i]} <= slots


def test_flags_replace_preset_values():
    v = T.read_values(build(preset="motorbike", sleep_ms=35, snr_tier1=19.0))
    assert v["sleep_ms"] == 35 and v["snr_tier1"] == 19.0 and v["snr_tier3"] == 22.0
    assert T.read_values(STOCK) == T.stock_values() and T.match_preset(T.stock_values()) == "stock"
    assert T.read_adaptive(STOCK) is None and not T.has_warmup_wfi(STOCK)


def test_bad_input_is_refused():
    assert refused(cfar_db=16.5) and refused(cfar_db=30.0) and refused(snr_tier2=25.5)
    assert refused(sleep_ms=0) and refused(sleep_ms=251) and refused(mag_offset_db=-11.0)
    assert refused(idle_sleep_ms=150) and refused(adaptive_idle=True, idle_hold_frames=22)
    assert refused(adaptive_idle=True, idle_sleep_ms=20) and refused(sleep_ms=30) and refused()


def _branches(d: bytes, o: int) -> list[int]:
    """Targets of a direct branch at file offset o, for each halfword, code or data."""
    def sx(v, bits):
        return v - (1 << bits) if v >> (bits - 1) & 1 else v
    a, h1 = T.BASE + o + 4, struct.unpack_from("<H", d, o)[0]
    h2 = struct.unpack_from("<H", d, o + 2)[0] if o + 3 < len(d) else 0
    if h1 & 0xF800 == 0xE000:
        return [a + 2 * sx(h1 & 0x7FF, 11)]
    if h1 & 0xF000 == 0xD000 and h1 >> 8 & 15 < 14:
        return [a + 2 * sx(h1 & 0xFF, 8)]
    if h1 & 0xF500 == 0xB100:
        return [a + ((h1 >> 9 & 1) << 6 | (h1 >> 3 & 31) << 1)]
    if h1 & 0xF800 == 0xF000 and h2 & 0x8000:
        sign, j1, j2 = h1 >> 10 & 1, h2 >> 13 & 1, h2 >> 11 & 1
        if h2 & 0x1000:
            return [a + sx(sign << 24 | (1 ^ j1 ^ sign) << 23 | (1 ^ j2 ^ sign) << 22
                           | (h1 & 0x3FF) << 12 | (h2 & 0x7FF) << 1, 25)]
        if not h2 & 0x4000 and h1 >> 6 & 15 < 14:
            return [a + sx(sign << 20 | j2 << 19 | j1 << 18 | (h1 & 0x3F) << 12 | (h2 & 0x7FF) << 1, 21)]
    return []


def _entries(d: bytes) -> set[int]:
    """Addresses outside the cave that can branch into it. A pointer into the cave fails the test."""
    lo, hi = T.CAVE[0], T.CAVE[0] + T.CAVE[1]
    outside = [o for o in range(0, len(d) - 1) if not lo <= T.BASE + o < hi]
    assert not [o for o in outside if o + 3 < len(d) and lo <= struct.unpack_from("<I", d, o)[0] < hi]
    return {T.BASE + o for o in outside if o % 2 == 0 for t in _branches(d, o) if lo <= t < hi}


def test_cave_is_dead_in_stock():
    fft = T.CAVE_HOOKS["fft"][0]
    assert _entries(STOCK) == {fft}, "only the CMSIS dispatcher may call the radix8by4 function"
    # The dispatcher calls it for FFT length 32, 256 and 2048. The two configured sizes are the
    # constant 128 (0x0800a09e, 0x0800a0a8): real FFT 128 -> complex 64, and Doppler FFT 128.
    def at(a, n):
        return STOCK[a - T.BASE:a - T.BASE + n].hex()
    assert at(0x0800A09E, 4) == "80250586" and at(0x0800A0A8, 4) == "8025c586"
    assert [struct.unpack_from("<H", STOCK, a - T.BASE)[0] for a in
            struct.unpack_from("<I4xII", STOCK, 0x0800F81C - T.BASE)] == [128, 64, 32]
    assert at(0x0800F7D0, 4) == "802c03d1", "length 128 selects the first instance"


def test_cave_entries_after_the_patch():
    def hooks(names):
        return {T.CAVE_HOOKS[n][0] for n in names if n != "fft"}
    assert _entries(build(fix_sticky_suppress=True)) == hooks(T.STICKY_HOOKS)
    assert _entries(build(**ALL)) == hooks(T.LIVE_HOOKS)


def test_damaged_cave_is_refused():
    good = build(**ALL)
    for off in (T.CAVE[0] - T.BASE, T.CAVE[0] - T.BASE + 14, T.CAVE[0] - T.BASE + 32,
                T.CAVE_HOOKS["fft"][0] - T.BASE, T.CAVE_HOOKS["ae"][0] - T.BASE, T.OFF_SNR_TIER1 + 2):
        d = bytearray(good)
        d[off] ^= 0x40
        try:
            T.read_values(bytes(d))
        except SystemExit:
            continue
        raise AssertionError(hex(off))
    d = bytearray(good)
    d[0x0800E1FC - T.BASE] ^= 1
    assert any("MG 01" in p for p in T.recovery_problems(d))


def test_build_tag():
    for tag, raw in (("bike-01", b"bike-01\0"), ("x", b"x" + bytes(7))):
        d = build(tag=tag)
        assert d[T.OFF_TAG:T.OFF_TAG + 8] == raw and T.read_tag(d) == tag
        assert {i for i in range(len(d)) if d[i] != STOCK[i]} <= set(range(T.OFF_TAG, T.OFF_TAG + 7))
    a, b = build(tag="auto", sleep_ms=40), build(tag="auto", sleep_ms=41)
    assert a == build(tag="auto", sleep_ms=40) and T.read_tag(a) != T.read_tag(b) and len(T.read_tag(a)) == 7
    assert T.read_tag(build(sleep_ms=40)) == T.STOCK_TAG
    assert refused(tag="") and refused(tag="12345678") and refused(tag="a b") and refused(tag="\u00e9")
    assert refused(tag=T.STOCK_TAG), "the stock tag alone changes nothing"


LIVE_VALS = {"sleep_ms": 30, "idle_sleep_ms": 150, "hold_frames": 40, "mag_offset_db": 0.0, "cfar_db": 16.0,
             "ttc_range_m": 52.0, "snr_tier1_db": 22.5, "snr_tier2_db": 25.0, "snr_tier3_db": 26.5}


def test_tune_protocol():
    p = T.build_tune_payload(T.TUNE_SET, LIVE_VALS)
    assert len(p) == 238 and p[:8].hex() == "54554e31011e9628" and not any(p[34:])
    assert not T.tune_errors(LIVE_VALS, True) and T.tune_errors(LIVE_VALS, False)
    for k, v in (("sleep_ms", 0), ("sleep_ms", 151), ("hold_frames", 24), ("cfar_db", 20.1), ("mag_offset_db", -10.5),
                 ("snr_tier2_db", float("nan"))):
        assert T.tune_errors({**LIVE_VALS, k: v}, True), k
    limits = struct.unpack("<12f", T.CAVE_CODE[-48:])       # the table that the AT32 code uses
    assert [(lo, hi) for *_, lo, hi in T.TUNE_FIELDS[3:]] == list(zip(limits[::2], limits[1::2]))


class MockGatt:
    """GATT client with a model of nRF 0.116 and of an AT32 with --live-tune (None = stock AT32)."""

    def __init__(self, L, adaptive=True, corrupt=False, live=True):
        self.L, self.live, self.corrupt, self.sent = L, live, corrupt, []
        self.flags = 1 if adaptive else 0
        self.defaults = bytearray(T.build_tune_payload(0, LIVE_VALS if adaptive else
                                                       {**LIVE_VALS, "idle_sleep_ms": 0, "hold_frames": 0})[:32])
        self.active, self.count = bytearray(self.defaults), [0, 0]

    async def start_notify(self, uuid, cb):
        if uuid == self.L.MAGENE_CC02:
            self.cb = cb

    async def stop_notify(self, uuid):
        pass

    async def write_gatt_char(self, uuid, frame, response):
        assert uuid == self.L.MAGENE_CC02 and frame[0] == 0x57 and len(frame) <= 244
        self.sent.append(frame)
        reply = getattr(self, f"op_{frame[1]:02x}")(bytes(frame))
        self.cb(None, bytearray(b"\x57" + frame[1:2] + reply))

    def op_21(self, frame):
        if not self.live:
            return b"\x04"
        body = self.active + struct.pack("<H", mmcu.crc16_ibm(self.active)) + bytes((1, self.flags, *self.count, 0, 0))
        return b"\0" + bytes(body + self.defaults).ljust(240, b"\0")

    def op_23(self, frame):
        mg = bytearray(frame[:240].ljust(240, b"\0"))       # from the raw frame, `57 23` included
        if self.corrupt:
            mg[20] ^= 1
        block = mg[2:34]
        ok = mmcu.crc16_ibm(block) == struct.unpack_from("<H", mg, 34)[0]
        if ok:
            self.active = bytearray(block if block[4] == T.TUNE_SET else self.defaults)
        self.active[4] = block[4] if ok else 0x81
        self.count[0 if ok else 1] += 1
        return b"\0"                                        # the nRF never shows the AT32 result


def test_tune_live_with_mock_ble():
    import l508_ctl as L

    async def go(changes, reset=False, **kw):
        gatt = MockGatt(L, **kw)
        radar = L.L508Client(gatt)
        await radar.start()
        try:
            return gatt, await L.tune_live(radar, changes, reset), None
        except ValueError as e:
            return gatt, None, str(e)

    def run_(*a, **kw):
        return asyncio.run(go(*a, **kw))

    gatt, state, err = run_({})
    assert err is None and [f[1] for f in gatt.sent] == [0x21] and state["active"] == LIVE_VALS
    gatt, state, err = run_({"cfar_db": 14.3, "sleep_ms": 45})
    assert err is None and [f[1] for f in gatt.sent] == [0x21, 0x23, 0x21] and len(gatt.sent[1]) == 240
    assert abs(state["active"]["cfar_db"] - 14.3) < 1e-5 and state["active"]["sleep_ms"] == 45
    assert state["active"]["snr_tier1_db"] == 22.5 and state["defaults"] == LIVE_VALS and state["accepted"] == 1
    gatt, state, err = run_({}, reset=True)
    assert err is None and state["status"] == 2 and gatt.sent[1][6] == T.TUNE_RESET
    gatt, _, err = run_({"cfar_db": 25.0})
    assert "nothing was sent" in err and len(gatt.sent) == 1
    gatt, _, err = run_({"idle_sleep_ms": 100, "hold_frames": 40}, adaptive=False)
    assert "no adaptive idle" in err and len(gatt.sent) == 1
    gatt, _, err = run_({"cfar_db": 15.0}, corrupt=True)
    assert "bad CRC" in err
    gatt, _, err = run_({"cfar_db": 15.0}, live=False)
    assert "no live tuning" in err and len(gatt.sent) == 1


def test_vfp_immediates():
    for db, hw in ((16.0, "b3ee000a"), (15.0, "b2ee0e0a"), (18.0, "b3ee020a")):
        d = bytearray(STOCK)
        T.write_param(d, T.OFF_CFAR_DB, "vfp", db)
        assert d[T.OFF_CFAR_DB:T.OFF_CFAR_DB + 4].hex() == hw, (db, d[T.OFF_CFAR_DB:T.OFF_CFAR_DB + 4].hex())


def test_magnitude_table():
    stock, origin, end = T.decompress_data(STOCK)
    assert len(stock) == T.DATA_LEN and end == T.DATA_END
    base = T.read_table(STOCK)
    assert abs(max(base) - 80.13) < 0.01 and base.index(max(base)) == 19
    for off in (-10.0, -7.3, -3.0, -1.5, -0.5, 0.5, 2.0, 6.0):
        d = build(mag_offset_db=off)
        ram, _, e = T.decompress_data(d)
        assert e == T.DATA_END and ram[:0x204] == stock[:0x204] and ram[0x204 + 604:] == stock[0x204 + 604:]
        assert max(abs(a - b - off) for a, b in zip(T.read_table(d), base)) <= T.TABLE_TOL_DB
        assert T.read_values(d)["mag_offset_db"] == off


def test_benchmark_compare_and_battery():
    import analyze_battery as ab
    import benchmark_l508 as B
    with tempfile.TemporaryDirectory() as td:
        buf = io.StringIO()
        with contextlib.redirect_stdout(buf):
            assert B.main(["dry-run", "--out-dir", td]) == 0
        assert "SYNTHETIC" in buf.getvalue() and "est. runtime h" in buf.getvalue()
        p = [os.path.join(td, n) for n in ("before.json", "after.json", "before.csv", "after.csv")]
        lut = ab.load_voltage_lut()
        res = B.compare(B.load_capture(p[0]), B.load_capture(p[1]), ab.analyze_csv(p[2], lut), ab.analyze_csv(p[3], lut))
        row = {r["metric"]: r for r in res["rows"]}
        assert abs(row["AT32 rate est. Hz"]["before"] - 8.0) < 0.2, row["AT32 rate est. Hz"]
        assert abs(row["AT32 rate est. Hz"]["after"] - 3.6) < 0.2
        assert row["ANT+ page rate Hz"]["delta"] == 0
        assert row["Mode 1 hit rate %"]["delta"] == 6.25
        assert abs(row["drain %/h"]["before"] - 6.3) < 0.1 and abs(row["drain %/h"]["after"] - 4.8) < 0.1
        assert any("synthetic" in w for w in res["warnings"])
        after = B.load_capture(p[1])
        after["state"]["mode"] = 0
        assert any("mode differs" in w for w in B.compare(B.load_capture(p[0]), after)["warnings"])


def test_benchmark_rate_needs_evidence():
    import benchmark_l508 as B
    static = [(i / 30, bytes(26)) for i in range(300)]
    assert B.rate_summary([], static)["at32_hz_est"] is None
    slow = [(i / 9, bytes([1, i % 200, 25]) + bytes(23)) for i in range(100)]
    assert B.rate_summary([], slow)["at32_hz_est"] is None           # each poll changes: aliased


class FakeRadar:
    """Answers the CC02/CC03 commands that `capture` sends. No BLE."""

    def __init__(self, L, fail_selftest=False):
        self.L, self.fail, self.ops = L, fail_selftest, []
        self._stream_active, self.stream_q, self.n = False, asyncio.Queue(), 0

    async def read_gatt_char(self, uuid):
        return bytes([85]) if uuid == self.L.BATTERY_CHAR else b"0.116"

    async def read_u32(self, op, sub_zero=False):
        return 0, {0x0A: 6, 0x44: 50}.get(op, 0)

    async def q_cmd(self, op, body, timeout=4.0):
        return bytes([0x51, 0x22, 13, 0, body[0]]) + bytes(12)

    async def cmd(self, op, payload=b"", timeout=3.0):
        self.ops.append(op)
        if op == 0x09 and payload == b"\x01":
            for _ in range(5):
                self.stream_q.put_nowait(bytes(8))
        if op == 0x08:
            self.n += 1
            return 0, bytes([1, 200 - self.n % 150, 25]) + bytes(14) + b"ea64fb9\0" + b"\0"
        if op == 0x21:
            if self.fail:
                raise asyncio.TimeoutError("no reply")
            return 0, bytes(240)
        return 0, b"\xb0"


def test_benchmark_capture_with_fake_radar():
    import benchmark_l508 as B
    import l508_ctl as L
    args = argparse.Namespace(label="x", image=T.STOCK_AT32, stream_s=0.05, poll_s=0.3, poll_hz=100.0,
                              no_selftest=False, frames=16, range_m=10.0, range_tol=5.0, selftest_wait_s=0.0)
    for fail in (False, True):
        r = FakeRadar(L, fail)
        out = asyncio.run(B.capture_from(r, r, L, args))
        assert r.ops[-1] == 0x22, "Mode 1 must always be closed"
        assert out["device"]["at32_git_hash"] == "ea64fb9" and out["image"]["preset"] == "stock"
        assert out["rates"]["ant_pages"] == 5 and bool(out["errors"]) == fail
        assert not {0x01, 0x05, 0x07} & set(r.ops), "capture must not write settings"


def test_benchmark_capture_refuses_during_battery_log():
    import benchmark_l508 as B
    old, B.battery_log_running = B.battery_log_running, lambda: True
    try:
        B.main(["capture", "--label", "x", "-o", "/dev/null"])
    except SystemExit as e:
        assert "Capture refused" in str(e)
    else:
        raise AssertionError("capture must refuse")
    finally:
        B.battery_log_running = old


# --- llvm ----------------------------------------------------------------------------
GOLDEN = """
800de44 ldr r4, [pc, #0x70]
800de46 mov.w r1, #0x100
800de4a mov r0, sp
800de4c bl 0x8007728
800de50 movw r0, #0x5441
800de54 movt r0, #0x58aa
800de58 str r0, [sp]
800de5a movs r2, #0x50
800de5c mov r1, r4
800de5e add.w r0, sp, #0x5
800de62 bl 0x80075f6
800de66 movs r1, #0x55
800de68 mov r0, sp
800de6a bl 0x800e000
800de6e strb.w r0, [sp, #0x55]
800de72 strb.w r8, [sp, #0x56]
800de76 strb.w r9, [sp, #0x57]
800de7a movs r1, #0x58
800de7c mov r0, sp
800de7e bl 0x800df94
800de82 ldr r3, [pc, #0x38]
800de84 ldr r0, [r4, #0x4]
800de86 ldr r1, [r3, #0x30]
800de88 ldrb r2, [r3, #0x3]
800de8a orrs r0, r1
800de8c it ne
800de8e movne r2, #0x0
800de90 movs r0, #0x1e
800de92 cmp r2, #0x28
800de94 ite hs
800de96 movhs r0, #0x96
800de98 addlo r2, #0x1
800de9a strb r2, [r3, #0x3]
800de9c bl 0x800960c
800dea0 b 0x800deb0
800960c ldr r1, [pc, #0x18]
800960e ldr r2, [r1]
8009610 bic r2, r2, #0x4
8009614 str r2, [r1]
8009616 wfi
8009618 ldrh.w r1, [r3, #0x832]
800961c cbnz r1, 0x8009622
800961e subs r0, #0x1
8009620 bne 0x8009616
8009622 bx lr
8007c70 cbz r0, 0x8007cda
8007ca2 cbz r0, 0x8007cda
8007cd2 cbnz r0, 0x8007cde
8007cda wfi
8007cdc b 0x8007f64
8007cde cmp r0, #0x1
800deb0 add sp, #0x1f8
800deb2 pop.w {r4, r5, r6, r7, r8, r9, r10, pc}
"""


def run(*cmd) -> str:
    return subprocess.run(cmd, check=True, capture_output=True, text=True).stdout


def assemble(path: str) -> bytes:
    with tempfile.TemporaryDirectory() as td:
        o, b = os.path.join(td, "p.o"), os.path.join(td, "p.bin")
        run(f"{LLVM}/llvm-mc", "--triple=thumbv7em-none-eabihf", "--mcpu=cortex-m4", "--filetype=obj", "-o", o, path)
        assert "no relocations" in run(f"{LLVM}/llvm-readelf", "-r", o)
        run(f"{LLVM}/llvm-objcopy", "-O", "binary", "-j", ".text", o, b)
        return open(b, "rb").read()


def disassemble(d: bytes, ranges) -> dict[str, str]:
    """llvm-objdump of whole-image ranges: {hex address: instruction}."""
    got = {}
    with tempfile.TemporaryDirectory() as td:
        b, e = os.path.join(td, "i.bin"), os.path.join(td, "i.elf")
        open(b, "wb").write(d)
        run(f"{LLVM}/llvm-objcopy", "-I", "binary", "-O", "elf32-littlearm", "--rename-section", ".data=.text,code",
            "--change-section-address", ".data=0x08005000", b, e)
        for lo, hi in ranges:
            txt = run(f"{LLVM}/llvm-objdump", "-d", "--no-show-raw-insn", "--triple=thumbv7em-none-eabihf",
                      "--mcpu=cortex-m4", f"--start-address={lo:#x}", f"--stop-address={hi:#x}", e)
            for line in txt.splitlines():
                a, sep, ins = line.partition(":")
                if sep and ins.strip() and all(c in "0123456789abcdef" for c in a.strip()):
                    got[a.strip()] = " ".join(ins.split("@")[0].split(" <_")[0].split())
    return got


def llvm_assembled_bytes_match():
    asm = assemble(PATCH_S)
    want = [(T.REGION_A[0], T.REGION_A_CODE), (T.REGION_B[0], T.REGION_B_CODE)] + [(a, n) for a, _, n in T.WARMUP_WFI]
    for addr, code in want:
        assert asm[addr - 0x08007500:][:len(code)] == code, hex(addr)


def llvm_image_disassembly_is_golden():
    got = disassemble(build(adaptive_idle=True, warmup_wfi=True),
                      ((0x0800DE44, 0x0800DEB6), (0x0800960C, 0x08009624), (0x08007C70, 0x08007C72),
                       (0x08007CA2, 0x08007CA4), (0x08007CD2, 0x08007CD4), (0x08007CDA, 0x08007CE0)))
    for line in GOLDEN.strip().splitlines():
        a, want = line.split(" ", 1)
        assert got.get(a) == want, (a, want, got.get(a))


def llvm_live_tune_bytes_match():
    asm, org = assemble(LIVE_S), 0x08006000
    cave = asm[T.CAVE[0] - org:][:36 + len(T.CAVE_CODE)]
    assert cave[36:] == T.CAVE_CODE and len(cave) <= T.CAVE[1]
    assert not any(asm[T.CAVE[0] - org + len(cave):T.CAVE_HOOKS["fft"][0] - org]), "code after the cave end"
    for name, (addr, old, new) in T.CAVE_HOOKS.items():
        assert asm[addr - org:][:len(new)] == new and STOCK[addr - T.BASE:][:len(old)] == old, name
    # The defaults in the source are the stock values, and only the pointer and flags depend on the options.
    assert build(live_tune=True)[T.CAVE[0] - T.BASE:][:32] == cave[:32]


def llvm_live_tune_disassembly():
    lo = T.CAVE[0] + 36
    hooks = [(a, a + len(n)) for a, _, n in T.CAVE_HOOKS.values()]
    got = disassemble(build(**ALL), [(lo, 0x080063C0)] + hooks + [(0x0800E186, 0x0800E188)])
    want = {"80067da": "nop", "80067dc": "nop", "800dc4a": "bl 0x80060cc", "800dea0": "b.w 0x8006278",
            "800e17c": "b.w 0x800611c", "800e180": "nop", "800e186": "b 0x800e2d8", "800e2b8": "bl 0x800620e",
            "800f0e4": "bl 0x800626e", "80107f2": "b.w 0x80062b8"}
    for a, ins in want.items():
        assert got.get(a) == ins, (a, ins, got.get(a))
    code = {int(a, 16): i for a, i in got.items() if lo <= int(a, 16) < 0x080063C0}
    assert not [i for i in code.values() if "unknown" in i or i.startswith(("udf", "bkpt", "svc", "cps", "msr"))]
    # Each direct branch goes to an instruction in the cave, or to one of these stock addresses.
    stock = {0x080075F6, 0x08007728, 0x0800DC90, 0x0800DC9C, 0x0800DEB0, 0x0800DF94, 0x0800E000, 0x0800E182,
             0x0800F95C, 0x080108C2}
    used = set()
    for a, i in code.items():
        op, _, arg = i.partition(" ")
        if (op.startswith("b") and not op.startswith("bic") and arg != "lr") or op.startswith("cb"):
            t = int(arg.split()[-1], 16)
            assert t in code or t in stock, (hex(a), i)
            used |= {t} & stock
    assert used == stock, {hex(x) for x in stock - used}


# --- emu (each case runs in its own .venv-emu process) --------------------------------
def _emu(d, **kw):
    import emu_at32
    return emu_at32.AT32Emu(d, **kw)


def _targets(e):
    return [f for f in e.reports() if f["targets"]]


def _track(d, amp, noise, rng, v):
    e = _emu(d, noise=noise)
    end = 300 + (rng - 6) / v * 1000
    e.targets = [(rng, v, amp, 300, end)]
    e.run(ms=end)
    return len(_targets(e))


def emu_frame_period():
    from emu_at32 import measure
    for ms, want in ((30, 125), (180, 275)):
        d = STOCK if ms == 30 else build(sleep_ms=ms)
        r = measure(d, frames=4, skip=3)
        assert abs(r["period_ms"] - want) <= 2 and r["frames_ok"], r


def _report_bytes_equal_stock(opts):
    got = []
    for d in (STOCK, build(**opts)):
        e = _emu(d)
        e.targets = [(60, 8, 40.0, 300, 9e9)]
        e.run(until=lambda x: len(x.reports()) >= 20)
        assert all(f["ok"] and len(f["raw"]) == 88 for f in e.reports())
        got.append([(f["raw"][:4], [round(v, 1) for t in f["targets"] for v in t]) for f in e.reports()])
    for a, b in zip(*got):                      # the sampling time moves by microseconds
        assert a[0] == b[0] and len(a[1]) == len(b[1])
        assert all(abs(x - y) <= 0.11 for x, y in zip(a[1], b[1])), (a, b)
    raw = []
    for d in (STOCK, build(**opts)):
        e = _emu(d)
        e.run(until=lambda x: len(x.reports()) >= 10)
        raw.append([f["raw"] for f in e.reports()])
    assert raw[0] == raw[1], "empty-road report bytes differ from stock"


def emu_report_bytes_equal_stock():
    _report_bytes_equal_stock(POWER)


def emu_report_bytes_equal_stock_all_patches():
    _report_bytes_equal_stock(ALL)


def _adaptive_cycle(**opts):
    b = _emu(build(adaptive_idle=True, **opts))
    t0 = 6500.0
    b.targets = [(80, 10, 40.0, t0, t0 + 4000)]
    b.run(until=lambda x: x.now / 240e3 > t0 + 4000 and _targets(x) and x.now / 240e3 > _targets(x)[-1]["t_ms"] + 5600)
    assert all(f["ok"] for f in b.frames)
    t = [f["t_ms"] for f in b.reports()]
    gap = [(x, y - x) for x, y in zip(t, t[1:])]
    first, last = _targets(b)[0]["t_ms"], _targets(b)[-1]["t_ms"]
    assert first - t0 < 900, first - t0
    assert all(abs(g - 245) <= 3 for x, g in gap if 5500 < x < t0 - 250), "idle period"
    assert all(abs(g - 125) <= 3 for x, g in gap if first - 260 < x < last + 24 * 125), "active and hold period"
    back = next(x for x, g in gap if x > last and g > 200)
    assert abs(back - last - 40 * 125) <= 130, ("the hold must be 40 reports", back - last)


def emu_adaptive_cycle():
    _adaptive_cycle()


def emu_adaptive_cycle_live():
    _adaptive_cycle(live_tune=True)


def emu_worst_case_first_report():
    d = build(adaptive_idle=True)
    for phase in (0, 80, 160):
        got = []
        for img in (STOCK, d):
            e = _emu(img)
            t0 = 6500.0 + phase
            e.targets = [(80, 20, 40.0, t0, t0 + 3000)]
            e.run(until=lambda x: _targets(x) or x.now / 240e3 > t0 + 2500)
            got.append(_targets(e)[0]["t_ms"] - t0)
        assert got[1] - got[0] <= 250, got


def emu_mg_commands():
    from emu_at32 import mg_frame
    for d in (STOCK, build(**POWER), build(**ALL)):
        live = T.read_cave(d) is not None
        e = _emu(d)
        e.run(ms=6500)                          # the adaptive image is idle now
        for cmd, reply in ((0x02, 0x02), (0x06, 0x06), (0x07, 0x07), (0xAE, 0xAE), (0xAD, 0xAD), (0x00, 0x00), (0xAC, 0xAC if live else None)):
            n, t = len(e.frames), e.now
            e.send(mg_frame(cmd, bytes(240) if cmd == 0xAE else b""))
            e.run(ms=300)
            got = [f for f in e.frames[n:] if f["type"] != 0xAA]
            assert [f["type"] for f in got] == ([reply] if reply is not None else []), (hex(cmd), got)
            assert all(f["ok"] and f["t_ms"] - t / 240e3 < 100 for f in got)
        t = e.now
        e.send(mg_frame(0x01))
        e.run(ms=500)
        assert e.reset_requested and (e.now - t) / 240e3 < 100
        assert bytes(e.uc.mem_read(0x08004800, 4)) == b"TAGM"


def emu_mode1_matches_stock():
    import types
    stub = types.ModuleType("bleak")
    stub.BleakClient = stub.BleakScanner = object
    sys.modules.setdefault("bleak", stub)
    import l508_ctl as L
    from emu_at32 import mg_frame
    res = []
    for d in (STOCK, build(**POWER), build(**ALL)):
        e = _emu(d)
        e.run(ms=700)
        e.send(mg_frame(0xAB, L.build_mode1_selftest_payload(frames=8)))
        e.run(ms=1500)
        assert not [f for f in e.reports() if f["t_ms"] > 900], "Mode 1 must stop the target reports"
        e.send(mg_frame(0xAC))
        e.run(ms=300)
        e.send(mg_frame(0xAD))
        e.run(ms=600)
        res.append([f["raw"] for f in e.frames if f["type"] in (0xAB, 0xAC, 0xAD)])
        assert L.decode_mode1_selftest_result(res[-1][1][4:-3])["total_frames"] == 8
        assert e.reports()[-1]["t_ms"] > 2700, "Mode 0 must start again"
    assert res[0] == res[1] == res[2]


# --- emu: live tuning and the sticky fix
class EmuRadar:
    """Gives l508_ctl.tune_live a real AT32 image behind a model of the nRF bridge."""

    def __init__(self, e):
        self.e = e

    async def cmd(self, op, payload=b"", timeout=0.0):
        from emu_at32 import mg_frame, w23_frame
        n = len(self.e.frames)
        self.e.send({0x21: lambda: mg_frame(0xAC), 0x23: lambda: w23_frame(payload)}[op]())
        self.e.run(ms=400)
        got = [f for f in self.e.frames[n:] if f["type"] != 0xAA]
        if not got:
            return 4, b""
        assert len(got) == 1 and got[0]["ok"] and got[0]["type"] == {0x21: 0xAC, 0x23: 0xAE}[op], got
        return 0, got[0]["raw"][4:-3] if op == 0x21 else b""


def _stub_ctl():
    import types
    stub = types.ModuleType("bleak")
    stub.BleakClient = stub.BleakScanner = object
    sys.modules.setdefault("bleak", stub)
    import l508_ctl
    return l508_ctl


def _tune(e, reset=False, **changes):
    return asyncio.run(_stub_ctl().tune_live(EmuRadar(e), changes, reset))


def _periods(e, n=4):
    e.run(until=lambda x, k=len(e.reports()): len(x.reports()) >= k + n + 2)
    t = [f["t_ms"] for f in e.reports()[-n - 1:]]
    return [y - x for x, y in zip(t, t[1:])]


def _table(e):
    return struct.unpack("<151f", e.uc.mem_read(0x20000204, 604))


def emu_live_set_read_reset():
    e = _emu(build(live_tune=True, preset="balanced"))
    e.run(ms=700)
    base = _table(e)
    s0 = _tune(e)
    assert s0["status"] == 0 and s0["active"] == s0["defaults"] and s0["active"]["mag_offset_db"] == -1.5
    assert all(abs(p - 135) <= 2 for p in _periods(e))
    s1 = _tune(e, sleep_ms=100, mag_offset_db=-4.0, cfar_db=14.25)
    assert s1["status"] == 1 and s1["defaults"] == s0["defaults"] and s1["accepted"] == 1
    assert all(abs(p - 195) <= 2 for p in _periods(e)), "sleep_ms must act at once"
    assert abs(e.f32(0x200000F8) - 10 ** (14.25 / 20)) < 1e-5, "CFAR multiplier"
    assert max(abs(b - a - 2.5) for a, b in zip(_table(e), base)) < 1e-5
    for _ in range(5):                                   # no error builds up in the table
        _tune(e, mag_offset_db=3.3)
        _tune(e, mag_offset_db=-7.7)
    s2 = _tune(e, reset=True)
    assert s2["status"] == 2 and s2["active"] == s0["active"] and _table(e) == base
    assert all(abs(p - 135) <= 2 for p in _periods(e))
    assert all(f["ok"] for f in e.frames)


def emu_live_adaptive_values():
    e = _emu(build(live_tune=True, adaptive_idle=True))
    e.run(ms=6500)
    assert all(abs(p - 245) <= 3 for p in _periods(e))
    _tune(e, idle_sleep_ms=250, hold_frames=25)
    assert all(abs(p - 345) <= 3 for p in _periods(e))
    _tune(e, idle_sleep_ms=30)
    assert all(abs(p - 125) <= 3 for p in _periods(e)), "idle = active sleep switches adaptive idle off"


def emu_live_rejects_bad_frames():
    import random
    from emu_at32 import mg_frame, w23_frame
    e = _emu(build(live_tune=True, adaptive_idle=True))
    e.run(ms=700)
    ref = (_tune(e)["active"], _table(e))
    rejected = 0

    def send(frame, status):
        nonlocal rejected
        n = len(e.frames)
        e.send(frame)
        e.run(ms=260)
        assert [f["type"] for f in e.frames[n:] if f["type"] != 0xAA] == [0xAE], "the short reply must stay"
        st = _tune(e)
        rejected += status is not None
        assert (st["active"], _table(e)) == ref and st["rejected"] == rejected and st["accepted"] == 0
        assert status is None or st["status"] == status, (st["status"], status)

    good = T.build_tune_payload(T.TUNE_SET, {**LIVE_VALS, "cfar_db": 13.0})
    r = random.Random(4)
    for _ in range(6):                                   # one bad bit in the block or its CRC
        b = bytearray(good)
        b[r.randrange(4, 34)] ^= 1 << r.randrange(8)
        send(w23_frame(bytes(b)), 0x81)
    nan, inf = float("nan"), float("inf")
    for k, v in (("sleep_ms", 0), ("sleep_ms", 251), ("sleep_ms", 200), ("idle_sleep_ms", 251), ("hold_frames", 24),
                 ("mag_offset_db", -10.1), ("mag_offset_db", nan), ("cfar_db", 11.9), ("cfar_db", inf),
                 ("ttc_range_m", 200.5), ("snr_tier1_db", -0.1), ("snr_tier2_db", nan), ("snr_tier3_db", 60.1)):
        send(w23_frame(T.build_tune_payload(T.TUNE_SET, {**LIVE_VALS, k: v})), 0x82)
    send(w23_frame(T.build_tune_payload(3, LIVE_VALS)), 0x83)
    send(w23_frame(T.build_tune_payload(T.TUNE_READ, LIVE_VALS)), None)
    send(mg_frame(0xAE, bytes(240)), None)               # no magic: the stock behaviour
    send(mg_frame(0xAE, good[:40]), None)                # not the length that the nRF sends
    e.send(mg_frame(0x01))
    e.run(ms=500)
    assert e.reset_requested and bytes(e.uc.mem_read(0x08004800, 4)) == b"TAGM"


def emu_live_no_adaptive_in_image():
    from emu_at32 import w23_frame
    e = _emu(build(live_tune=True))
    e.run(ms=700)
    e.send(w23_frame(T.build_tune_payload(T.TUNE_SET, LIVE_VALS)))
    e.run(ms=300)
    st = _tune(e)
    assert st["status"] == 0x82 and st["active"]["hold_frames"] == 0
    # A restart, warm or cold, gives the flashed values again.
    _tune(e, cfar_db=13.0)
    e2 = _emu(build(live_tune=True))
    e2.uc.mem_write(0x20027000, bytes(e.uc.mem_read(0x20027000, 0x1000)))
    e2.run(ms=700)
    st = _tune(e2)
    assert st["status"] == 0 and st["active"] == st["defaults"] and st["accepted"] == 0


def emu_live_payload_at_offset_0():
    from emu_at32 import mg_frame
    e = _emu(build(live_tune=True))
    e.run(ms=700)
    vals = {**LIVE_VALS, "idle_sleep_ms": 0, "hold_frames": 0, "cfar_db": 13.0}
    e.send(mg_frame(0xAE, T.build_tune_payload(T.TUNE_SET, vals).ljust(240, b"\0")))
    e.run(ms=300)
    assert _tune(e)["active"]["cfar_db"] == 13.0


def _live_track(changes, amp, noise, rng, v, **opts):
    e = _emu(build(live_tune=True, **opts), noise=noise)
    e.run(ms=700)
    if changes:
        _tune(e, **changes)
    t0 = e.now / 240e3 + 300
    end = t0 + (rng - 6) / v * 1000
    e.targets = [(rng, v, amp, t0, end)]
    n = len(_targets(e))
    e.run(until=lambda x: len(_targets(x)) > n or x.now / 240e3 >= end)
    return len(_targets(e)) > n


def emu_live_magnitude_acts_on_detection():
    assert not _live_track({}, 3.0, 3.0, 40, 8) and _live_track({"mag_offset_db": -6.0}, 3.0, 3.0, 40, 8)


def emu_live_snr_tiers_act_on_detection():
    assert not _live_track({}, 16.0, 40.0, 45, 12)
    assert _live_track({"snr_tier1_db": 18.0, "snr_tier2_db": 20.0, "snr_tier3_db": 22.0}, 16.0, 40.0, 45, 12)


def emu_live_ttc_range_acts_on_detection():
    assert _live_track({"ttc_range_m": 0.0}, 16.0, 40.0, 45, 12)


def emu_live_bootloader_entry():
    from emu_at32 import mg_frame, w23_frame
    e = _emu(build(**ALL, tag="auto"))
    e.run(ms=700)
    _tune(e, idle_sleep_ms=250, sleep_ms=250)
    for state in ("sleep", "after a set"):
        e2 = e
        if state == "after a set":
            e2 = _emu(build(**ALL))
            e2.run(ms=700)
            e2.send(w23_frame(T.build_tune_payload(T.TUNE_SET, LIVE_VALS)))
            e2.run(ms=130)
        t = e2.now
        e2.send(mg_frame(0x01))
        e2.run(ms=500)
        assert e2.reset_requested and (e2.now - t) / 240e3 < 150, state
        assert bytes(e2.uc.mem_read(0x08004800, 4)) == b"TAGM"


def _approach(d, seed=1, v=12, amp=14.0, r0=45.0, grow=True):
    """Echo amplitude grows with 1/R^2. Returns the true range at the first report, or None."""
    e = _emu(d, noise=40.0, seed=seed)
    end = 300 + (r0 - 6) / v * 1000
    e.targets = [(r0, v, (lambda r: amp * (r0 / r) ** 2) if grow else amp, 300, end)]
    e.run(until=lambda x: _targets(x) or x.now / 240e3 >= end)
    return r0 - v * (_targets(e)[0]["t_ms"] - 300) / 1000 if _targets(e) else None


def emu_sticky_stock_hides_motorbike():
    assert _approach(STOCK) is None, "stock must hide the motorbike until its track ends"
    assert _approach(STOCK, amp=30.0) > 30, "a strong echo at confirmation is reported by stock"


def emu_sticky_fix_reports_motorbike():
    r = _approach(build(fix_sticky_suppress=True))
    assert r and 25 < r < 40, r


def emu_sticky_fix_with_all_patches():
    r = _approach(build(**ALL), seed=2)
    assert r and 25 < r < 40, r


def emu_sticky_fix_keeps_weak_targets_hidden():
    assert _approach(build(fix_sticky_suppress=True), grow=False) is None


def emu_sticky_fix_noise():
    e = _emu(build(fix_sticky_suppress=True), noise=40.0, seed=2)
    e.run(until=lambda x: len(x.reports()) >= 80)
    assert not _targets(e)


def emu_ttc_filter_fuzz():
    """Run 0x08010770 on random track lists. The rewritten loop must equal stock bit for bit."""
    import random

    from emu_at32 import RET, A
    r = random.Random(11)
    nan = float("nan")

    def call(e, tracks, ego, ref):
        uc, base, lst, obj = e.uc, 0x20030000, 0x20031000, 0x20031100
        uc.mem_write(base, b"".join(tracks))
        uc.mem_write(lst, struct.pack("<16I", *(base + 0xAC * i for i in range(16))))
        uc.mem_write(obj, struct.pack("<II", 16, lst))
        uc.mem_write(e.u32(0x200001F4) + 0x44, struct.pack("<f", ego))
        uc.mem_write(e.u32(0x200001F8) + 0xC, struct.pack("<f", ref))
        for reg, v in ((A.UC_ARM_REG_SP, 0x20026F00), (A.UC_ARM_REG_R0, obj), (A.UC_ARM_REG_LR, RET | 1)):
            uc.reg_write(reg, v)
        saved = [getattr(A, f"UC_ARM_REG_R{i}") for i in range(4, 12)]
        for i, reg in enumerate(saved):
            uc.reg_write(reg, 0x1000 + i)
        uc.emu_start(0x08010771, RET)
        assert [uc.reg_read(x) for x in saved] == [0x1000 + i for i in range(8)]
        assert uc.reg_read(A.UC_ARM_REG_SP) == 0x20026F00
        return bytes(uc.mem_read(base, 0xAC * 16)), bytes(uc.mem_read(lst, 64))

    def track(i):
        t = bytearray(r.randbytes(0xAC))
        rng = r.choice((r.uniform(2, 150), 52.0, 51.99, nan))
        struct.pack_into("<I", t, 4, i if i < 12 else r.choice((0xFFFFFFFF, i)))
        # FUN_08010be4 puts the confirmed tracks first, so bit 0 and a valid id go together here
        t[0x11], t[0x18], t[0x19] = r.choice((0, 0, 1)), r.getrandbits(8) & 0xFE | (i < 12), r.choice((0, 0, 1))
        struct.pack_into("<fff", t, 0x1C, r.uniform(1, 150), r.choice((r.uniform(10, 40), 22.5, 25.0, 26.5, nan)),
                         r.choice((r.uniform(-30, 30), 0.0, -0.0, -8.0, nan)))
        struct.pack_into("<f", t, 0x4C, rng)
        return bytes(t)

    images = {"stock": STOCK, "live": build(live_tune=True), "mb": build(preset="motorbike"),
              "mb-live": build(preset="motorbike", live_tune=True), "fix": build(fix_sticky_suppress=True)}
    emus = {k: _emu(v) for k, v in images.items()}
    for e in emus.values():
        e.run(ms=200)
        e.uc.hook_del(e.block_hook)
    released = 0
    for _ in range(1500):
        args = [track(i) for i in range(16)], r.uniform(-2, 20), r.uniform(5, 30)
        # stock never touches the padding byte +0x19; the new loop clears it when it suppresses
        out = {k: call(e, *args) for k, e in emus.items()}
        clean = {k: bytes(b for i, b in enumerate(v[0]) if i % 0xAC != 0x19) + v[1] for k, v in out.items()}
        assert clean["live"] == clean["stock"] and clean["mb-live"] == clean["mb"]
        for i, t in enumerate(args[0]):
            a, b = out["stock"][0][i * 0xAC:][:0xAC], out["fix"][0][i * 0xAC:][:0xAC]
            snr = struct.unpack_from("<f", t, 0x20)[0]
            free = t[0x18] & 0x20 and not b[0x18] & 0x20
            released += bool(free)
            assert not free or (snr >= 26.5 and t[0x11] == 0 and t[0x19] == 1 and t[0x18] & 1), (snr, t[0x11], t[0x19])
            assert a[0x18] & 0x20 or not b[0x18] & 0x20, "the fix never suppresses more than stock"
    assert released > 100, released


def emu_cave_never_runs_in_stock():
    """Tracks, noise, MG commands and Mode 1: no FFT length except 64 and 128, no use of the patch RAM."""
    from emu_at32 import UC_HOOK_CODE, A, mg_frame
    L = _stub_ctl()
    e = _emu(STOCK, noise=40.0)
    ran, lengths = [], set()
    e.uc.hook_add(UC_HOOK_CODE, lambda *a: ran.append(a[1]), begin=T.CAVE[0], end=T.CAVE[0] + T.CAVE[1] - 1)
    e.uc.hook_add(UC_HOOK_CODE, lambda uc, *a: lengths.add(
        struct.unpack("<H", uc.mem_read(uc.reg_read(A.UC_ARM_REG_R0), 2))[0]), begin=0x08006754, end=0x08006754)
    top = bytes(e.uc.mem_read(0x20026FD8, 0x20038000 - 0x20026FD8))
    e.targets = [(45, 12, lambda r: 14 * (45 / r) ** 2, 300, 3400), (90, 10, 60, 300, 9e9)]
    e.run(ms=2000)
    for f in (mg_frame(0xAE, bytes(240)), mg_frame(0xAB, L.build_mode1_selftest_payload(frames=8)), mg_frame(0xAC),
              mg_frame(0xAD), mg_frame(0x07, b"\0\x70")):
        e.send(f)
        e.run(ms=1500 if f[2] == 0xAB else 300)
    assert not ran and lengths == {64, 128} and _targets(e)
    assert bytes(e.uc.mem_read(0x20026FD8, len(top))) == top, "stock wrote RAM above its initial SP"


def emu_build_tag():
    from emu_at32 import mg_frame
    for d, tag in ((STOCK, b"ea64fb9\0"), (build(tag="moto1"), b"moto1\0\0\0")):
        e = _emu(d)
        e.run(until=lambda x: len(x.reports()) >= 2)
        assert all(f["raw"][0x4D:0x55] == tag for f in e.reports())          # bytes 72..79 of the report
        got = []
        for f in (mg_frame(0x00), mg_frame(0x07, b"\0\x70"), mg_frame(0x07, b"\0\x71")):
            n = len(e.frames)
            e.send(f)
            e.run(ms=300)
            got += [x["raw"].hex() for x in e.frames[n:] if x["type"] != 0xAA]
        assert got[0][10:30] == "01004001070101007000" and [int(x[8:10], 16) for x in got[1:]] == [0, 1], got


def emu_magnitude_gate():
    assert _track(STOCK, 2.0, 3.0, 40, 8) == 0 == _track(STOCK, 3.0, 3.0, 40, 8)
    assert _track(STOCK, 9.0, 3.0, 40, 8) > 0 < _track(build(mag_offset_db=-6.0), 3.0, 3.0, 40, 8)


def emu_snr_tiers():
    mb = build(preset="motorbike")
    assert _track(STOCK, 16.0, 40.0, 45, 12) == 0 < _track(mb, 16.0, 40.0, 45, 12)


def emu_noise_gives_no_targets():
    e = _emu(build(preset="motorbike"), seed=3)
    e.run(until=lambda x: len(x.reports()) >= 80)
    assert not _targets(e)


def emu_warmup_wfi():
    from emu_at32 import measure
    a = measure(STOCK, frames=2, skip=2, exact=True)
    b = measure(build(warmup_wfi=True), frames=2, skip=2, exact=True)
    assert a["period_ms"] == b["period_ms"] and a["pb5_ms"] == b["pb5_ms"], (a, b)
    assert 23 <= a["cpu_awake_ms"] - b["cpu_awake_ms"] <= 27, (a, b)


def main() -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--emu-case", help=argparse.SUPPRESS)
    args = ap.parse_args()
    if args.emu_case:
        globals()[args.emu_case]()
        return 0
    failed = skipped = 0
    names = list(globals())
    for prefix, ready in (("test_", True), ("llvm_", os.path.exists(f"{LLVM}/llvm-mc"))):
        for n in [n for n in names if n.startswith(prefix)]:
            if not ready:
                skipped += 1
                print(f"SKIP {n}: {LLVM} not found")
                continue
            try:
                globals()[n]()
                print(f"ok   {n}")
            except (Exception, SystemExit) as e:
                failed += 1
                print(f"FAIL {n}: {type(e).__name__}: {e}")
    cases = [n for n in names if n.startswith("emu_")]
    if not os.path.exists(EMU_PY):
        skipped += len(cases)
        print(f"SKIP {len(cases)} emulator cases: see the .venv-emu setup in tools/emu_at32.py")
    else:
        def one(n):
            return n, subprocess.run([EMU_PY, os.path.abspath(__file__), "--emu-case", n], capture_output=True, text=True)
        with ThreadPoolExecutor(min(6, max(1, (os.cpu_count() or 2) - 2))) as pool:
            for n, r in pool.map(one, cases):
                if r.returncode:
                    failed += 1
                    print(f"FAIL {n}: {r.stderr.strip().splitlines()[-1] if r.stderr.strip() else r.returncode}")
                else:
                    print(f"ok   {n}")
    print(f"\n{'FAILED' if failed else 'PASSED'}: {failed} failed, {skipped} skipped")
    return 1 if failed else 0


if __name__ == "__main__":
    raise SystemExit(main())
