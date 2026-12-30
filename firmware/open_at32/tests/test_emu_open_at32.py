#!/usr/bin/env python3
"""Unicorn tests of the real open_at32.bin. Stock image 0.112 runs in the same model as reference.

    .venv-emu/bin/python firmware/open_at32/tests/test_emu_open_at32.py [-l] [group ...]

Each group runs in its own process. OFFLINE ONLY: no BLE and no device access.
"""
import argparse
import multiprocessing as mp
import os
import struct
import subprocess
import sys
import time
import traceback

sys.dont_write_bytecode = True
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
REPO = os.path.dirname(os.path.dirname(ROOT))
sys.path.insert(0, HERE)
import emu as M  # noqa: E402

STOCK = os.path.join(REPO, "stock_firmware/at32/dfu_L508_Radar_AT32_M263_V0.112_overseas_online.bin")
NM = os.path.join(os.environ.get("LLVM", "/opt/homebrew/opt/llvm/bin"), "llvm-nm")
STOCK_WFI, STOCK_DSP, STOCK_DSP_CYCLES = 0x0800961A, 0x0800F394, int(48.3 * 240e3)
OPEN_DSP_CYCLES = 3_600_000              # from the group "budget"
FOREVER = 1e12
_cache = {}


def image(kind):
    path = {"stock": STOCK, "open": f"{ROOT}/build/open_at32.bin", "ahb2": f"{ROOT}/build/ahb2/open_at32.bin"}[kind]
    with open(path, "rb") as f:
        return f.read()


def sym(name, kind="open"):
    if kind not in _cache:
        elf = f"{ROOT}/build/{'ahb2/' if kind == 'ahb2' else ''}open_at32.elf"
        out = subprocess.run([NM, elf], capture_output=True, text=True, check=True).stdout
        _cache[kind] = {p[-1]: int(p[0], 16) & ~1 for p in map(str.split, out.splitlines()) if len(p) == 3}
    return _cache[kind][name]


def emu(kind="open", fast=True, **kw):
    """fast: the signal processing runs without the time model and costs a fixed number of cycles."""
    if kind == "stock":
        if fast:
            kw.update(dsp=STOCK_DSP, dsp_cycles=STOCK_DSP_CYCLES)
        return M.Emu(image(kind), wfi=[STOCK_WFI], **kw)
    if fast:
        kw.update(dsp=sym("dsp_process", kind), dsp_cycles=OPEN_DSP_CYCLES)
    return M.Emu(image(kind), wfi=[sym("hw_wfi", kind)], **kw)


class Check:
    def __init__(self):
        self.n, self.bad, self.notes = 0, [], []

    def __call__(self, ok, text):
        self.n += 1
        if not ok:
            self.bad.append(text)
        return ok

    def note(self, text):
        self.notes.append(text)


GROUPS = {}


def group(f):
    GROUPS[f.__name__] = f
    return f


def reports(e, n, limit_ms=8000):
    want = len(e.reports()) + n
    e.run(ms=limit_ms, until=lambda x: len(x.reports()) >= want)
    if len(e.reports()) < want:
        raise RuntimeError(f"only {len(e.reports())} of {want} reports after {e.ms():.0f} ms")
    return e.reports()[-n:]


def ask(e, cmd, payload=b"", ms=400):
    """Send one MG command and return the reply frames that are not AT 0xAA."""
    n = len(e.frames)
    e.send(M.mg_frame(cmd, payload))
    e.run(ms=ms, until=lambda x: any(f["type"] == cmd for f in x.frames[n:]))
    if e.overruns:
        raise RuntimeError(f"{e.overruns} UART overruns")
    return [f for f in e.frames[n:] if f["type"] != 0xAA]


# ---------------------------------------------------------------- registers
REGS = {
    0xE000E010: "SYSTICK_CTRL", 0xE000E014: "SYSTICK_LOAD", 0xE000ED08: "SCB_VTOR", 0xE000ED20: "SCB_SHPR3",
    0xE000ED88: "SCB_CPACR",
    0x40021000: "CRM_CTRL", 0x40021004: "CRM_CFG", 0x40021008: "CRM_CLKINT", 0x40021014: "CRM_AHBEN",
    0x40021018: "CRM_APB2EN", 0x4002101C: "CRM_APB1EN", 0x40021030: "CRM_MISC1", 0x40021054: "CRM_MISC3",
    0x40010004: "IOMUX_REMAP", 0x40010028: "IOMUX_REMAP6", 0x40010030: "IOMUX_REMAP8",
    0x40010800: "GPIOA_CFGLR", 0x40010804: "GPIOA_CFGHR", 0x40010C00: "GPIOB_CFGLR", 0x40010C04: "GPIOB_CFGHR",
    0x40011000: "GPIOC_CFGLR", 0x40011004: "GPIOC_CFGHR", 0x40011800: "GPIOE_CFGLR", 0x40011804: "GPIOE_CFGHR",
    0x40005008: "UART5_BAUDR", 0x4000500C: "UART5_CTRL1", 0x40005010: "UART5_CTRL2", 0x40005014: "UART5_CTRL3",
    0x40004C08: "UART4_BAUDR", 0x40004C0C: "UART4_CTRL1", 0x40004C10: "UART4_CTRL2", 0x40004C14: "UART4_CTRL3",
    0x40007400: "DAC_CTRL", 0x40007414: "DAC_D2DTH12R (VCO bias)",
    0x40012404: "ADC1_CTRL1", 0x40012408: "ADC1_CTRL2", 0x4001240C: "ADC1_SPT1", 0x40012410: "ADC1_SPT2",
    0x4001242C: "ADC1_OSQ1", 0x40012430: "ADC1_OSQ2", 0x40012434: "ADC1_OSQ3",
    0x40012804: "ADC2_CTRL1", 0x40012808: "ADC2_CTRL2", 0x4001280C: "ADC2_SPT1", 0x40012810: "ADC2_SPT2",
    0x4001282C: "ADC2_OSQ1", 0x40012830: "ADC2_OSQ2", 0x40012834: "ADC2_OSQ3",
    0x40013400: "TMR8_CTRL1", 0x40013404: "TMR8_CTRL2", 0x40013428: "TMR8_DIV", 0x4001342C: "TMR8_PR",
    0x40013430: "TMR8_RPR", 0x40020008: "DMA1_C1CTRL", 0x4002000C: "DMA1_C1DTCNT", 0x40020010: "DMA1_C1PADDR",
    0x40013414: "TMR8_SWEVT", 0x40020014: "DMA1_C1MADDR", 0x4002043C: "DMA2_C3MADDR",
    0x40020458: "DMA2_C5CTRL", 0x4002045C: "DMA2_C5DTCNT", 0x40020460: "DMA2_C5PADDR", 0x40020464: "DMA2_C5MADDR",
    0xE000E100: "NVIC_ISER0", 0xE000E104: "NVIC_ISER1", 0xE000ED10: "SCB_SCR",
    0x40020430: "DMA2_C3CTRL", 0x40020434: "DMA2_C3DTCNT", 0x40020438: "DMA2_C3PADDR",
}
# Differences that are intended. All other differences are an error.
INTENDED = {
    0x40004C0C: "UART4 RX interrupt is off: this firmware does not use UART4",
    0xE000E100: "NVIC enable 0..31", 0xE000E104: "NVIC enable 32..63: no UART4 and DMA2_CH3 interrupt",
    0x40020014: "RAM address of the ADC buffer", 0x4002043C: "RAM address of the ramp",
    0x40020458: "DMA2_CH5 copy: this firmware copies with the CPU",
    0x4002045C: "DMA2_CH5 copy", 0x40020460: "DMA2_CH5 copy", 0x40020464: "DMA2_CH5 copy",
    0x40013414: "TMR8 software event: write-only bit",
}
VOLATILE = {0xE000E018, 0x40005000, 0x40005004, 0x40004C00, 0x40004C04, 0x40007404, 0x40007408, 0x4001244C,
            0x4001284C, 0x40012400, 0x40012800, 0x40020000, 0x40020004, 0x40020400, 0x40020404,
            0xE000ED04, 0x40022004, 0x4002200C, 0x40022010, 0x40022044, 0x40022050,
            *range(0x40010810, 0x40012000, 0x400), *range(0x40010814, 0x40012000, 0x400)}


def snapshot(kind, chirp):
    e = emu(kind)
    e.snap_at, e.log = {chirp}, []
    e.run(until=lambda x: chirp in x.snaps, ms=3000)
    snap = e.snaps[chirp]

    def rd(a):
        base = 0xE000E000 if a >= 0xE000E000 else 0x40000000
        return struct.unpack_from("<I", snap[base], a - base)[0]
    return rd, {a & ~3 for _, a, _, _ in e.log}


@group
def registers(ck):
    """All peripheral registers at the start of chirp 1 of frame 2, against stock."""
    (stock, ws), (mine, wm) = snapshot("stock", 129), snapshot("open", 129)
    rows = []
    for a in sorted((ws | wm | set(REGS)) - VOLATILE):
        if 0xE000E180 <= a < 0xE000E500:         # clear registers and priorities: checked below
            continue
        s, m = stock(a), mine(a)
        name = REGS.get(a) or f"{a:#010x}"
        ok = s == m or a in INTENDED
        ck(ok, f"{name} ({a:#010x}): stock {s:#010x}, open {m:#010x}")
        rows.append((name, a, s, m, "equal" if s == m else INTENDED.get(a, "MISMATCH")))
    ck(len(ws) > 40, "stock trace is too short")
    for irq in (11, 53):
        ck(mine(0xE000E100 + irq // 32 * 4) >> irq % 32 & 1, f"IRQ {irq} is not enabled")
    ck(mine(0xE000E100) == 1 << 11 and mine(0xE000E104) == 1 << 21, "an extra interrupt is enabled")
    ck(mine(0xE000E434) >> 8 & 0xFF == 0 and mine(0xE000E408) >> 24 == 0x40, "interrupt priorities")
    ck.note(f"{len(rows)} registers compared, {sum(r[4] == 'equal' for r in rows)} equal, "
            f"{sum(r[4] not in ('equal', 'MISMATCH') for r in rows)} intended differences")
    if os.environ.get("REG_TABLE"):
        with open(os.environ["REG_TABLE"], "w") as f:
            f.write("| Register | Address | Stock 0.112 | Open | Result |\n|---|---|---|---|---|\n")
            f.writelines(f"| {n} | `{a:#010x}` | `{s:#x}` | `{m:#x}` | {r} |\n" for n, a, s, m, r in rows)


@group
def capture_sequence(ck):
    """The order of the RF switches and the ramp data, against stock."""
    out = {}
    for kind in ("stock", "open"):
        e = emu(kind)
        reports(e, 2)
        c = e.chirps
        n = 128
        t_on = [t for t, p, v in e.gpio if p == "PB5" and v and t <= c[n]][-1]
        t_tx = [t for t, p, v in e.gpio if p == "PB4" and v and t <= c[n]][-1]
        off = min(t for t, p, v in e.gpio if p == "PB4" and not v and t > c[2 * n - 1])
        pw = min(t for t, p, v in e.gpio if p == "PB5" and not v and t > c[2 * n - 1])
        e.run(until=lambda x: len(x.chirps) > 2 * n, ms=300)
        ramp = struct.unpack("<164H", e.uc.mem_read(e.u32(0x4002043C), 328))
        out[kind] = dict(warm=(t_tx - t_on) / 240e3, tx=(off - t_tx) / 240e3, tail=(pw - off) / 240e3, ramp=ramp,
                         period=(c[2 * n - 1] - c[n]) / 127 / 240, n=len(c))
        ck(t_on < t_tx <= c[n], f"{kind}: RF switch order")
        ck(e.on_ms("PB4", 0, e.now) < 30, f"{kind}: transmitter is on outside the capture")
    s, m = out["stock"], out["open"]
    ck(s["ramp"] == m["ramp"], "the DAC1 ramp is not equal to stock")
    ck(abs(m["warm"] - s["warm"]) < 1.5, f"warm-up {m['warm']:.2f} ms, stock {s['warm']:.2f} ms")
    ck(abs(m["period"] / 99.59 - 1) < 0.004, f"chirp period {m['period']:.2f} us")
    ck(m["tail"] < 0.01, "RF power stays on after the capture")
    ck.note(f"chirp period open {m['period']:.2f} us (SysTick), stock {s['period']:.2f} us (from the CPU cost model); "
            f"warm-up {m['warm']:.1f} / {s['warm']:.1f} ms; transmit {m['tx']:.1f} / {s['tx']:.1f} ms")


def dac2(kind, seq, n):
    e = emu(kind)
    e.adc2 = lambda ms, k=iter(range(10 ** 9)): seq[min(next(k), len(seq) - 1)]
    e.log = []
    reports(e, n)
    vals = [v for _, a, _, v in e.log if a == 0x40007414]
    return [v for i, v in enumerate(vals) if i == 0 or v != vals[i - 1]]


def vco_bias(ck, seq):
    """ADC2 (temperature) to DAC2 (VCO bias): the same final value as stock."""
    s, m = dac2("stock", seq, 28), dac2("open", seq, 28)
    ck(abs(s[-1] - m[-1]) <= 1 and (len(s) > 1) == (len(m) > 1), f"DAC2 stock {s}, open {m}")
    ck.note(f"ADC2 {seq[0]} to {seq[-1]}: DAC2 stock {s[-1]}, open {m[-1]}")


GROUPS["vco_bias_warm"] = lambda ck: vco_bias(ck, [1713] * 8 + [1800])
GROUPS["vco_bias_cold"] = lambda ck: vco_bias(ck, [1713] * 8 + [1600])
GROUPS["vco_bias_start"] = lambda ck: vco_bias(ck, [2000])


# ---------------------------------------------------------------- detection
def track_errors(e, targets):
    """Largest range and speed error of the reports, and the first report time for each target."""
    first, er, ev, extra = [None] * len(targets), 0.0, 0.0, 0
    for r in e.reports():
        truth = [(d - v * r["cap"] / 1e3, v) for d, v, *_ in targets]
        for x, c in r["targets"]:
            i = min(range(len(truth)), key=lambda k: abs(truth[k][0] - x) + abs(truth[k][1] - c))
            if abs(truth[i][0] - x) > 6 or abs(truth[i][1] - c) > 2:
                extra += 1
                continue
            first[i] = first[i] or r["cap"]
            er, ev = max(er, abs(truth[i][0] - x)), max(ev, abs(truth[i][1] - c))
    return first, er, ev, extra


@group
def scene_empty(ck):
    e = emu()
    r = reports(e, 45, 12000)
    ck(all(f["ok"] and len(f["raw"]) == 88 and f["targets"] == [] for f in r), "a false target or a bad frame")
    ck(all(f["raw"][77:85] == b"open001\0" for f in r), "build tag")
    ck(e.min_sp > 0x20000400, f"stack low mark {e.min_sp:#x}")
    ck.note(f"{len(r)} empty reports, lowest stack pointer in interrupts {e.min_sp:#x}")


def scene(ck, targets, n, seed=1, r_tol=0.6, v_tol=0.3):
    e = emu(seed=seed)
    e.targets = [(d, v, a, 0, FOREVER) for d, v, a in targets]
    r = reports(e, n)
    ck(all(f["ok"] and len(f["raw"]) == 88 for f in r), "bad frame")
    first, er, ev, extra = track_errors(e, targets)
    ck(None not in first, f"a target was never reported: {first}")
    ck(extra == 0, f"{extra} false targets")
    ck(er <= r_tol and ev <= v_tol, f"range error {er:.2f} m, speed error {ev:.2f} m/s")
    ck(all(f["targets"] == sorted(f["targets"]) for f in r), "nearest target is not first")
    seen = [f"{d:g} m at {v:g} m/s from {d - v * t / 1e3:.1f} m" for (d, v, _), t in zip(targets, first) if t is not None]
    ck.note(f"reported: {', '.join(seen)}; largest error {er:.2f} m, {ev:.2f} m/s")
    return e, first


@group
def scene_car(ck):
    scene(ck, [(60, 8, 60)], 20)


@group
def scene_motorbike(ck):
    """Fast and weak. Stock runs on the same signal."""
    tg = [(75, 25, 6)]
    e, first = scene(ck, tg, 16)
    s = emu("stock")
    s.targets = [(d, v, a, 0, FOREVER) for d, v, a in tg]
    reports(s, 18)
    f2, *_ = track_errors(s, tg)
    ck.note("stock: " + ("never reported" if f2[0] is None else f"first report from {75 - 25 * f2[0] / 1e3:.1f} m"))


@group
def scene_two(ck):
    scene(ck, [(60, 10, 40), (35, 6, 40)], 20)


@group
def scene_doppler_time(ck):
    """The Doppler phase comes from the true chirp start times, so the chirp period sets the speed."""
    e = emu(chirp_phys=True)
    e.targets = [(60, 15, 60, 0, FOREVER)]
    reports(e, 12)
    v = e.reports()[-1]["targets"]
    ck(len(v) == 1 and abs(v[0][1] - 15) < 0.3, f"speed for 15 m/s: {v}")
    ck.note(f"15 m/s target gives {v[0][1]:.2f} m/s" if v else "no target")


@group
def adaptive_idle(ck):
    e = emu()
    r = reports(e, 48, 12000)
    dt = [b["t"] - a["t"] for a, b in zip(r, r[1:])]
    full, slow = dt[:36], dt[-5:]
    ck(all(abs(x - 125) < 2 for x in full), f"full rate {min(full):.1f}..{max(full):.1f} ms")
    ck(all(abs(x - 245) < 2 for x in slow), f"idle rate {min(slow):.1f}..{max(slow):.1f} ms")
    t0 = e.ms()
    e.targets = [(40, 8, 60, t0, FOREVER)]
    r = [e.reports()[-1]] + reports(e, 12)
    dt = [b["t"] - a["t"] for a, b in zip(r, r[1:])]
    k = next((i for i, x in enumerate(dt) if x < 130), 99)
    ck(k <= 2, f"the full rate comes back after {k} reports")
    hit = next((f["t"] - t0 for f in r if f["targets"]), None)
    ck(hit is not None and hit < 1000, f"first report {hit} ms after the target comes")
    ck(all(abs(x - 125) < 2 for x in dt[k:]), "the rate is not stable after the change")
    ck.note(f"125 ms -> {slow[-1]:.0f} ms after 40 empty frames; back to {dt[-1]:.0f} ms on frame {k + 1}; "
            f"target reported {hit or -1:.0f} ms after it comes")


# ---------------------------------------------------------------- protocol
@group
def protocol(ck):
    """The replies are equal to stock, byte by byte."""
    cases = [(0, b""), (2, b""), (6, b""), (7, b"\0\x70"), (0xAD, b""), (3, bytes(7)), (0xAE, bytes(240))]
    got = {}
    for kind in ("stock", "open"):
        e = emu(kind)
        reports(e, 1)
        got[kind] = [[f["raw"].hex() for f in ask(e, c, p, 170)] for c, p in cases]
    want = {0: "415400120001004001070101007000620d0a", 2: "41540208009f0d0a", 6: "4154060800a30d0a",
            7: "4154070800a40d0a", 0xAD: "4154ad08004a0d0a", 0xAE: "4154ae08004b0d0a"}
    for (c, _), s, m in zip(cases, got["stock"], got["open"]):
        ck(s == ([want[c]] if c in want else []), f"MG {c:02x}: stock {s}")
        ck(m == s, f"MG {c:02x}: stock {s}, open {m}")
    e = emu()                            # noise, a bad sum and a cut frame do not block the next frame
    reports(e, 1)
    good = M.mg_frame(2)
    n = len(e.frames)
    e.send(b"\x00MGMG\xff" + good[:4] + b"\x00\r\n" + M.mg_frame(0xAE, bytes(240))[:100])
    e.run(ms=300)
    ck([f for f in e.frames[n:] if f["type"] != 0xAA] == [], "a reply to noise")
    ck(any(f["raw"] == good[:0] + bytes.fromhex(want[2]) for f in ask(e, 2)), "no reply after noise")
    for t in range(0, 125, 25):          # commands work in each part of the frame
        e.run(ms=125 + 25)
        ck(any(f["type"] == 0 for f in ask(e, 0)), f"no MG 00 reply at phase {t}")


def tun1(op=1, sleep=30, idle=150, hold=40, mag=-1.5, cfar=16.0, ttc=52.0, snr=(20.0, 22.0, 24.0), ext=None):
    b = b"TUN1" + bytes((op, sleep, idle, hold)) + struct.pack("<6f", mag, cfar, ttc, *snr)
    b += struct.pack("<H38x", crc16(b))
    if ext:
        x = b"EXT1" + bytes((ext["confirm"], ext["cfar"], ext["flags"], 0)) + struct.pack("<3f", *ext["f"])
        b += x + struct.pack("<H", crc16(x))
    return b.ljust(240, b"\0")


def crc16(data):
    crc = 0
    for x in data:
        crc ^= x
        for _ in range(8):
            crc = crc >> 1 ^ (0xA001 if crc & 1 else 0)
    return crc


@group
def live_tuning(ck):
    e = emu()
    e.targets = [(60, 5, 60, 0, FOREVER)]
    reports(e, 6)

    def page():
        r = ask(e, 0xAC)
        ck(len(r) == 1 and r[0]["ok"] and len(r[0]["raw"]) == 247, "AT 0xAC frame")
        return r[0]["raw"][4:244]

    def status(p, prefix=b"\x57\x23"):   # the nRF puts 57 23 before the payload
        r = ask(e, 0xAE, (prefix + p)[:240])
        ck([f["raw"].hex() for f in r] == ["4154ae08004b0d0a"], "AT 0xAE reply")
        q = page()
        return q[4] if q[:4] == b"TUN1" else -1
    p = page()
    dflt = tun1(op=0, ext=dict(confirm=4, cfar=0, flags=3, f=(1.0, 20.0, 5.0)))
    ck(p[:34] == dflt[:34] and p[72:94] == dflt[72:94] and p[40:72] == dflt[:32], "default page 0")
    ck(p[96:104] == b"open001\0", "tag in page 0")
    up = struct.unpack_from("<I", p, 104)[0]
    ck(abs(up - e.ms()) < 40, f"uptime {up} ms at {e.ms():.0f} ms")
    new = dict(sleep=45, idle=200, hold=30, mag=2.0, cfar=14.0, ttc=60.0, snr=(18.0, 19.0, 21.0))
    ext = dict(confirm=3, cfar=1, flags=2, f=(1.5, 22.0, 4.0))
    ck(status(tun1(**new, ext=ext)) == 1, "TUN1 set at offset 2")
    ck(status(tun1(**new, ext=ext), b"") == 1, "TUN1 set at offset 0")
    p = page()
    ck(p[5:32] == tun1(**new)[5:32] and p[72:94] == tun1(**new, ext=ext)[72:94], "TUN1 readback")
    r = reports(e, 5)[1:]                # the replies of 21 ms delay the first report
    ck(all(abs(b["t"] - a["t"] - 140) < 8 for a, b in zip(r, r[1:])), f"sleep_ms 45 does not give 140 ms: {[round(b['t'] - a['t'], 1) for a, b in zip(r, r[1:])]}")
    bad = bytearray(tun1(**new))
    bad[9] ^= 1
    ck(status(bytes(bad)) == 0x81, "a bad CRC must give status 0x81")
    ck(status(tun1(hold=5)) == 0x82 and status(tun1(cfar=float("nan"))) == 0x82, "a bad value must give 0x82")
    ck(status(tun1(op=9)) == 0x83, "a bad operation must give status 0x83")
    p = page()
    ck(p[5:32] == tun1(**new)[5:32], "a refused write changed the configuration")
    ck(p[36:38] == bytes((2, 4)), f"accepted and rejected counts {p[36]}, {p[37]}")
    ck(status(tun1(op=3, sleep=1)) == -1, "select page 1")
    reports(e, 1)
    p = page()
    noise = p[32:96]
    peak = max(range(3, 64), key=lambda i: p[96 + i] - noise[i])
    x = 60 - 5 * e.reports()[-1]["cap"] / 1e3
    ck(p[:4] == b"DIA1" and abs(peak * 2.4 - x) < 3, f"spectrum peak at bin {peak}, target at {x:.1f} m")
    lo, hi = struct.unpack_from("<HH", p, 8)
    ck(1950 < lo < 2048 < hi < 2150, f"ADC range {lo}..{hi}")
    ck(status(tun1(op=3, sleep=2)) == -1, "select page 2")
    p = page()
    x = 60 - 5 * e.reports()[-1]["cap"] / 1e3
    tr = [struct.unpack_from("<fff", p, 18 + 14 * i) for i in range(16) if p[16 + 14 * i] & 0x7F == 2]
    ck(p[:4] == b"TRK1" and any(abs(t[0] - x) < 1.5 and abs(t[1] - 5) < 0.3 for t in tr), f"track page {tr}, {x:.1f}")
    ck(status(tun1(op=2)) == 2 and page()[5:32] == tun1()[5:32], "restore the defaults")

    path = f"{REPO}/tools/tune_at32.py"  # the payload code of l508_ctl.py tune-live (read only)
    if os.path.exists(path) and "def build_tune_payload" in open(path, encoding="utf-8").read():
        sys.path.append(f"{REPO}/tools")
        import tune_at32 as host
        before = host.parse_tune_reply(page())
        want = {**before["active"], "cfar_db": 15.0, "sleep_ms": 40}
        ck(host.tune_errors(want, before["adaptive_idle"]) == [], "tune-live limits")
        ck(status(host.build_tune_payload(host.TUNE_SET, want)) == 1, "tune-live set")
        after = host.parse_tune_reply(page())
        ck(after["active"] == want and after["defaults"] == before["defaults"], "tune-live verify")
        ck(status(host.build_tune_payload(host.TUNE_RESET)) == 2, "tune-live reset")
        ck.note("the payload code of l508_ctl.py tune-live works with this image")


def selftest_request(frames=16, timeout=5000., rng=10., r_tol=5., v=0., v_tol=5., level=60., l_tol=4.):
    def pairs(b):
        return b"".join(bytes((i, x)) for i, x in enumerate(b)) + struct.pack("<I", sum(b))
    auth = bytearray(64)
    auth[0:4], auth[4:7], auth[8:11], auth[12:15] = b"\x66\x0a\x54\x29", b"\x14\x01\x01", b"\x63\x0c\x1f", b"\x1a\x0c\x1e"
    return (pairs(struct.pack("<I7f", frames, timeout, rng, r_tol, v, v_tol, level, l_tol)) + pairs(auth)).ljust(240, b"\0")


def selftest_decode(p):
    res = bytearray(72)
    for i in range(72):
        a, b = p[2 * i], p[2 * i + 1]
        k, x = (a, b) if i < 32 or i % 2 == 0 else (b, a)
        if k < 72:
            res[k] = x
    return struct.unpack("<5I13f", res), struct.unpack_from("<I", p, 144)[0] == sum(res)


def self_test(ck, name, amp, req):
    """Mode 1 (MG AB, AC, AD): the same decision as stock."""
    out = {}
    for kind in ("stock", "open"):
        e = emu(kind)
        e.targets = [(30, 0, amp, 0, FOREVER)] if amp else []
        reports(e, 2)
        r = ask(e, 0xAB, selftest_request(**req))
        ck([f["raw"].hex() for f in r] == ["4154ab0800480d0a"], f"{kind}: MG AB reply")
        n = len(e.reports())
        e.run(ms=2300)
        ck(len(e.reports()) <= n + 1, f"{kind}: AT AA during Mode 1")
        r = ask(e, 0xAC)
        ck(len(r) == 1 and r[0]["ok"], f"{kind}: MG AC reply")
        out[kind], ok = selftest_decode(r[0]["raw"][4:244])
        ck(ok, f"{kind}: result sum")
        r = ask(e, 0xAD)
        ck([f["raw"].hex() for f in r] == ["4154ad08004a0d0a"], f"{kind}: MG AD reply")
        if kind == "open":
            reports(e, 2)            # normal reports come back
    s, m = out["stock"], out["open"]
    ck(s[:2] == m[:2], f"{name}: pass and error code, stock {s[:5]}, open {m[:5]}")
    ck.note(f"{name}: pass {m[0]}, code {m[1]:#x}, frames {m[2]}, hits {m[3]} (stock {s[0]}, {s[1]:#x}, {s[2]}, {s[3]})")


ST_GOOD = dict(rng=30., level=98., l_tol=6.)
GROUPS["self_test_pass"] = lambda ck: self_test(ck, "target", 40, ST_GOOD)
GROUPS["self_test_empty"] = lambda ck: self_test(ck, "no target", 0, ST_GOOD)
GROUPS["self_test_level"] = lambda ck: self_test(ck, "wrong level", 40, dict(rng=30.))
GROUPS["self_test_bad"] = lambda ck: self_test(ck, "bad frame count", 40, dict(ST_GOOD, frames=4))


# ---------------------------------------------------------------- recovery
def recovered(ck, e, what, t0=None, limit_us=None):
    page = bytes(e.uc.mem_read(M.TAGM, 0x800))
    ok = ck(e.reset_requested, f"{what}: no SYSRESETREQ")
    ck(page[:4] == b"TAGM" and page[4:] == b"\xff" * 0x7FC, f"{what}: page starts with {page[:8].hex()}")
    ck(e.fmc_errors == [], f"{what}: {e.fmc_errors}")
    rest = bytes(e.uc.mem_read(M.BASE, len(e.image)))
    ck(sum(a != b for a, b in zip(rest, e.image)) <= 8, f"{what}: the application flash changed")
    off = [v for _, p, v in e.gpio if p == "PB4"]
    ck(off[-1:] in ([], [0]), f"{what}: the transmitter stays on")
    if ok and t0 is not None and limit_us:
        ck((e.reset_t / 240e3 - t0) * 1e3 < limit_us, f"{what}: {(e.reset_t / 240e3 - t0) * 1e3:.0f} us")


def mg01(ck, e, what, delay=0.0, prefix=b"", limit_us=41000):
    t = e.send(prefix + M.mg_frame(1), delay)
    e.run(ms=t - e.ms() + 200)
    recovered(ck, e, what, t, limit_us)     # 40 ms is the typical erase time in the model
    return e


@group
def mg01_active(ck):
    """MG 01 in each part of an active frame. The last byte is swept in steps across two chirps."""
    levels, pcs = set(), set()
    for i in range(16):
        e = emu()
        e.targets = [(60, 8, 60, 0, FOREVER)]
        e.run(until=lambda x: len(x.chirps) >= 60, ms=2000)
        mg01(ck, e, f"capture + {i * 13} us", i * 0.013)
        ck(len(e.chirps) < 128, "the reset came after the capture")
        levels.add(tuple(e.reset_level[1:]))
        pcs.update(e.reset_stack[:1])
    ck((0x40, 0) in levels, f"MG 01 never interrupted the DMA interrupt: {levels}")
    ck((0,) in levels, f"MG 01 never interrupted main: {levels}")
    ck.note(f"16 positions in the capture, {sum(1 for x in levels)} interrupt depths, limit 1 ms after the erase")


@group
def mg01_dsp(ck):
    lo, hi = sym("dsp_process"), sym("tracker_init")
    n = 0
    for i in range(5):
        e = emu(fast=False)
        e.targets = [(60, 8, 60, 0, FOREVER)]
        e.run(until=lambda x: len(x.chirps) >= 128 and x.gpio[-1][2] == 0, ms=2000)
        mg01(ck, e, f"DSP + {i * 0.9:.1f} ms", i * 0.9)
        pc = e.reset_stack[0] if e.reset_stack else 0
        n += lo <= pc < hi or sym("fft128") <= pc < sym("dsp_init")
    ck(n >= 4, f"only {n} of 5 resets interrupted the signal processing")
    ck.note(f"{n} of 5 positions interrupted the FFT or dsp_process")


@group
def mg01_idle(ck):
    """MG 01 during the adaptive idle sleep, warm-up, boot window, transmission and Mode 1."""
    e = emu()
    e.run(ms=50)
    ask(e, 0xAE, tun1(hold=25))
    ck(ask(e, 0xAC)[0]["raw"][8] == 1, "TUN1 in the boot window")
    r = reports(e, 32)
    ck(r[-1]["t"] - r[-2]["t"] > 240, "not at the idle rate")
    e.run(ms=100)
    asleep = e.asleep
    mg01(ck, e, "adaptive idle sleep")
    ck(e.asleep > asleep and len(e.chirps) == 128 * len(e.reports()), "the core was not in the idle gap")

    e = emu()
    e.run(ms=20)
    ck(e.chirps == [], "a chirp in the boot window")
    mg01(ck, e, "boot window")
    e = emu()                            # the bytes come before UART5 is on: the next try works
    e.send(M.mg_frame(1))
    e.run(ms=30)
    mg01(ck, e, "second MG 01 after an early one") if not e.reset_requested else recovered(ck, e, "early MG 01")

    e = emu()
    e.run(until=lambda x: x.gpio[-1:] and x.gpio[-1][1:] == ("PB5", 1), ms=2000)
    mg01(ck, e, "RF warm-up", 5)
    e = emu()
    reports(e, 1)
    e.run(until=lambda x: len(x.chirps) >= 256, ms=2000)
    e.run(until=lambda x: len(x.tx) > 20, ms=2000)
    mg01(ck, e, "during a report")
    e = emu()
    reports(e, 1)
    ask(e, 0xAB, selftest_request(rng=30., level=98., l_tol=6.))
    e.run(ms=333)
    mg01(ck, e, "Mode 1")


@group
def mg01_stress(ck):
    e = emu()
    reports(e, 1)
    mg01(ck, e, "after noise", prefix=b"MGMG\x01M\xffMG\xf7\xf7" + bytes(range(256)))
    e = emu()
    reports(e, 1)
    mg01(ck, e, "after 700 bytes", prefix=b"MG\xae\xf7" + b"\x55" * 700)
    e = emu()
    reports(e, 1)
    mg01(ck, e, "after MG 01 with a bad sum", prefix=b"MG\x01\x07\x9d\r\n")
    e = emu()
    reports(e, 1)
    e.send(M.mg_frame(7, b"\0\x70"))     # the erase of MG 07 needs 40 ms in the model
    e.run(until=lambda x: x.fmc_busy > x.now, ms=200)
    ck(e.fmc_busy > e.now, "MG 07 does not erase")
    mg01(ck, e, "during the erase of MG 07", limit_us=81000)
    e = emu()                            # three failed writes: error reply, normal work continues
    reports(e, 1)
    e.flash_dead = True
    r = ask(e, 1, ms=600)
    ck(not e.reset_requested, "a reset without the TAGM marker")
    ck(bool(r) and r[0]["raw"][:5] == b"AT\x01\x08\x01", f"flash failure reply {[f['raw'].hex() for f in r]}")
    reports(e, 3)
    e.flash_dead = False
    e.fmc_errors.clear()
    mg01(ck, e, "after a flash failure")


@group
def mg01_stock_match(ck):
    """The flash and reset register writes of MG 01, against stock."""
    seqs = {}
    for kind in ("stock", "open"):
        e = emu(kind)
        reports(e, 1)
        e.log = []
        mg01(ck, e, f"{kind} MG 01", limit_us=200000 if kind == "stock" else 41000)
        seqs[kind] = [(a, v) for _, a, _, v in e.log if 0x40022000 <= a < 0x40022100 or a == 0xE000ED0C]
        ck(bytes(e.uc.mem_read(M.TAGM, 4)) == b"TAGM", kind)
    s, m = seqs["stock"], seqs["open"]
    key = [(0x40022004, 0x45670123), (0x40022004, 0xCDEF89AB), (0x40022014, 0x08004800), (0xE000ED0C, 0x05FA0004)]
    for k in key:
        ck(k in s and k in m, f"{k[0]:#x} = {k[1]:#x} is missing")

    def norm(q):                         # drop status clears and writes that change nothing
        out = []
        for a, v in q:
            if a != 0x4002200C and (not out or out[-1] != (a, v)):
                out.append((a, v))
        return out
    s, m = norm(s), norm(m)
    ck(s == [x for x in m if x != (0x40022010, 0)] or s == m[:4] + m[5:], "the write order differs from stock")
    ck.note("stock: " + " ".join(f"{a & 0xFFF:03x}={v:x}" for a, v in s))
    ck.note("open:  " + " ".join(f"{a & 0xFFF:03x}={v:x}" for a, v in m))


@group
def faults(ck):
    """Each fault puts the unit into the bootloader (TAGM + reset), where MMCU can load an image."""
    def start(**kw):
        e = emu(**kw)
        reports(e, 1)
        return e
    e = start()
    e.uc.mem_write(sym("tracker_update"), b"\x00\xde")           # UDF
    e.trap_faults = True
    e.run(ms=400)
    recovered(ck, e, "undefined instruction")
    e = start()
    e.uc.mem_write(sym("tracker_update"), b"\x4f\xf0\xff\x30\x00\x68")   # ldr from 0xFFFFFFFF
    e.trap_faults = True
    e.run(ms=400)
    recovered(ck, e, "bad address")
    e = start()                          # endless recursion: push {r0-r7,lr}; bl .
    e.uc.mem_write(sym("tracker_update"), b"\xff\xb5\xff\xf7\xfd\xff")
    e.trap_faults = True
    e.run(ms=400)
    recovered(ck, e, "stack overflow")
    e = start()
    e.w32(0xE000E100, e.u32(0xE000E100) | 1 << 20)
    e.pending.add(20)
    e.run(ms=100)
    recovered(ck, e, "unexpected interrupt")
    e = start()
    a = sym("tracker_update")
    e.uc.mem_write(a, b"\xfe\xe7")       # b . : main stands still
    e.cost[(a, 2)] = 60000
    t = e.ms()
    e.run(ms=3000)
    recovered(ck, e, "main loop stands still")
    ck.note(f"main loop stop: reset after {e.reset_t / 240e3 - t:.0f} ms")
    e = emu()
    e.pll_dead = True
    e.run(ms=3000)
    recovered(ck, e, "PLL does not start")


@group
def capture_failure(ck):
    e = emu()
    reports(e, 2)
    e.capture_dead = True
    r = reports(e, 3)
    ck(all(f["targets"] == [] for f in r), "targets without a capture")
    ck(e.on_ms("PB4", 0, e.now) < 31 * 6, "the transmitter stays on")
    n = struct.unpack_from("<I", ask(e, 0xAC)[0]["raw"], 4 + 112)[0]
    ck(n >= 3, f"capture error counter {n}")
    mg01(ck, e, "MG 01 with a dead capture")


@group
def dirty_start(ck):
    """The state that a bootloader can leave: PLL on, interrupts pending, PRIMASK set, SysTick on."""
    from unicorn import arm_const as A
    e = emu()
    uc = e.uc
    e.w32(M.CRM + 4, 0xE42C640A)
    e.w32(M.CRM, 0x03000083)
    e.w32(M.CRM + 0x18, 0xFFFF)
    e.w32(0xE000E100, 0xFFFFFFFF)
    e.w32(0xE000E104, 0xFFFFFFFF)
    e.w32(0xE000ED08, 0x08000000)
    e.w32(0xE000E014, 71999)
    e._wr(uc, 0x10, 4, 7, 0xE000E000)
    e.pending |= {5, 40}
    e.w32(M.FMC + 0x10, 0)               # flash controller open
    uc.reg_write(A.UC_ARM_REG_PRIMASK, 1)
    for r in range(13):
        uc.reg_write(getattr(A, f"UC_ARM_REG_R{r}"), 0xDEADBEEF)
    r = reports(e, 3)
    ck(all(f["ok"] for f in r) and abs(r[2]["t"] - r[1]["t"] - 125) < 2, "no normal start")
    ck(e.u32(M.CRM + 4) == 0xE42C640A, f"CRM_CFG {e.u32(M.CRM + 4):#x}")
    mg01(ck, e, "MG 01 after a dirty start")


@group
def ahb2_build(ck):
    """The optional build with AHB / 2 in the idle gap."""
    e = emu("ahb2")
    e.targets = [(60, 8, 60, 0, FOREVER)]
    r = reports(e, 9)
    ck(all(f["ok"] for f in e.frames), "bad frame")
    ck(all(abs(b["t"] - a["t"] - 125) < 2 for a, b in zip(r, r[1:])), "frame period")
    ck(r[-1]["targets"] and abs(r[-1]["targets"][0][1] - 8) < 0.3, f"targets {r[-1]['targets']}")
    e.run(ms=60)
    ck(e.hclk_div() == 2, "AHB is not divided in the gap")
    ck(abs(e.pclk1() - 120e6) < 1, f"PCLK1 {e.pclk1():.0f} Hz: the UART5 rate changes")
    p = ask(e, 0xAC)[0]["raw"][4:244]
    up = struct.unpack_from("<I", p, 104)[0]
    ck(abs(up - e.ms()) < 40, f"the 1 ms tick is wrong: {up} against {e.ms():.0f}")
    e.run(until=lambda x: x.hclk_div() == 2, ms=300)
    e.run(ms=10)
    mg01(ck, e, "MG 01 with AHB / 2")


@group
def budget(ck):
    """CPU cycles (static cost model, zero wait states) and awake time."""
    e = emu(fast=False)
    e.targets = [(60, 8, 60, 0, FOREVER), (35, 6, 40, 0, FOREVER)]
    reports(e, 6)
    p = ask(e, 0xAC)[0]["raw"][4:244]
    ck(e.overruns == 0, "UART overrun")
    dsp, awake = struct.unpack_from("<II", p, 120)
    ck(dsp < 15000, f"DSP {dsp} us")
    ck(awake < 40000, f"awake {awake} us")
    s = emu("stock", fast=False)
    s.targets = list(e.targets)
    r = reports(s, 2)
    stock_dsp = r[-1]["t"] - s.chirps[len(r) * 128 - 1] / 240e3
    a0, n0 = s.awake, s.now
    reports(s, 1)
    ck.note(f"open: DSP {dsp / 1e3:.2f} ms ({dsp * 240 / 1e6:.2f} M cycles), awake {awake / 1e3:.1f} ms of 125 ms "
            f"({awake / 1250:.0f} %)")
    ck.note(f"stock: last chirp to report {stock_dsp:.1f} ms, awake {100 * (s.awake - a0) / (s.now - n0):.0f} %")


@group
def mmcu_image(ck):
    """The image passes the framing of the MMCU path. Checks for fixed stock addresses are listed apart."""
    r = subprocess.run([sys.executable, f"{ROOT}/tools/check_image.py", f"{ROOT}/build/open_at32.bin"],
                       capture_output=True, text=True)
    ck(r.returncode == 0, r.stdout + r.stderr)
    for line in r.stdout.splitlines():
        if line.startswith(("plan", "stock-only", "crc", "size")):
            ck.note(line)


SLOW = ("scene_empty", "adaptive_idle", "budget", "mg01_idle")       # these start first


def run_one(name):
    ck, t = Check(), time.time()
    try:
        GROUPS[name](ck)
    except Exception:
        ck.bad.append(traceback.format_exc(limit=-3))
    return name, ck.n, ck.bad, ck.notes, time.time() - t


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("groups", nargs="*")
    ap.add_argument("-l", "--list", action="store_true")
    ap.add_argument("-j", type=int, default=max(1, (os.cpu_count() or 4) - 5))
    a = ap.parse_args()
    if a.list:
        print("\n".join(GROUPS))
        return 0
    names = a.groups or sorted(GROUPS, key=lambda g: g not in SLOW)
    t, total, bad = time.time(), 0, 0
    with mp.Pool(min(a.j, len(names))) as pool:
        for name, n, errors, notes, dt in pool.imap_unordered(run_one, names, chunksize=1):
            print(f"{'FAIL' if errors else 'ok  '} {name:18s} {n:4d} checks {dt:6.1f} s")
            for x in notes:
                print(f"       {x}")
            for x in errors:
                print(f"     ! {x}")
            sys.stdout.flush()
            total, bad = total + n, bad + len(errors)
    print(f"{total} checks, {bad} failures, {time.time() - t:.0f} s")
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
