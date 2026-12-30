#!/usr/bin/env python3
"""Offline parameter inspector & patcher for Magene L508 AT32F403A radar DSP v0.112.

Default patches change constants only: the inter-frame sleep byte, the float
literal pool of the filter 0x08010770, VFP immediates, and the start magnitude table
in the compressed .data section. Four opt-in flags change code: --adaptive-idle and
--warmup-wfi (source: firmware/at32_patches/adaptive_idle.s), and --live-tune and
--fix-sticky-suppress (source: firmware/at32_patches/live_tune.s).
Reset_Handler, UART5 and the MG 0x01 bootloader entry never change. The file size
never changes. This tool does NOT flash the device.

Examples:
  .venv/bin/python tools/tune_at32.py inspect [image.bin]
  .venv/bin/python tools/tune_at32.py patch --list-presets
  .venv/bin/python tools/tune_at32.py patch --preset motorbike -o tuned_at32.bin
  .venv/bin/python tools/tune_at32.py patch --preset motorbike --sleep-ms 35 -o tuned_at32.bin
  .venv/bin/python tools/tune_at32.py patch --preset motorbike --adaptive-idle -o tuned_at32.bin
  .venv/bin/python tools/tune_at32.py patch --live-tune --fix-sticky-suppress --tag auto -o tuned_at32.bin
"""
from __future__ import annotations

import argparse
import hashlib
import os
import struct
import sys

_TOOLS_DIR = os.path.dirname(os.path.abspath(__file__))
if _TOOLS_DIR not in sys.path:
    sys.path.insert(0, _TOOLS_DIR)

import mmcu_offline as mmcu  # noqa: E402

ROOT = os.path.dirname(_TOOLS_DIR)
STOCK_AT32 = os.path.join(
    ROOT, "stock_firmware/at32/dfu_L508_Radar_AT32_M263_V0.112_overseas_online.bin"
)
STOCK_SHA256 = "60a02bd705312ff5bb5cbabd26582254384320d7a5d1799fb83a6cb6068c16a9"
BASE = 0x08005000

# Verified file offsets (flash_addr - 0x08005000) in stock AT32 v0.112 (ea64fb9)
OFF_SLEEP_IMM = 0x08EAC        # 0x0800deac: cmp r4, #0x1e (1e 2c) -> 1..250 ms WFI sleep
OFF_CFAR_DB = 0x02ADA          # 0x08007ada: vmov.f32 s0, #16.0  CFAR threshold (dB)
OFF_SNR_TIER2 = 0x0B85C        # 0x0801085c: vmov.f32 s2, #25.0  SNR cutoff for TTC < 5.0 s (dB)
OFF_TTC_RANGE = 0x0BBCC        # 0x08010bcc: 52.0f  short-range TTC suppression gate (m)
OFF_SNR_TIER1 = 0x0BBD0        # 0x08010bd0: 22.5f  SNR cutoff for TTC < 6.5 s (dB)
OFF_SNR_TIER3 = 0x0BBD4        # 0x08010bd4: 26.5f  SNR cutoff for TTC < 4.0 s (dB)
OFF_FAR_CLUTTER = 0x0BBD8      # 0x08010bd8: 100.0f far clutter range gate (m)
OFF_CLUTTER_A = 0x0BBDC        # 0x08010bdc: 110.0f far clutter gate A (m)
OFF_CLUTTER_B = 0x0BBE0        # 0x08010be0: 130.0f far clutter gate B (m)

# Start magnitude table: float dB[151], index = range in m, RAM 0x20000204. An echo below
# the table value cannot start a track (0x0800ebcc). The table is in the compressed .data.
DATA_LMA, DATA_END, DATA_LEN = 0x204F4, 0x20808, 0x4EC    # file offsets and RAM length
TABLE_OUT, TABLE_N = 0x204, 151
TABLE_REF_IDX, TABLE_REF_DB = 100, 62.77870178222656      # stock value, all bytes are literals
TABLE_TOL_DB = 0.26            # some bytes are shared between entries by the compression

# attr, label, offset, kind, stock value, lowest and highest permitted value
PARAMS = [
    ("sleep_ms", "sleep_ms", OFF_SLEEP_IMM, "u8", 30, 1, 250),
    ("mag_offset_db", "mag_offset_db", DATA_LMA, "table", 0.0, -10.0, 6.0),
    ("cfar_db", "cfar_db", OFF_CFAR_DB, "vfp", 16.0, 12.0, 20.0),
    ("ttc_range", "ttc_range_m", OFF_TTC_RANGE, "f32", 52.0, 0.0, 200.0),
    ("snr_tier1", "snr_tier1_db", OFF_SNR_TIER1, "f32", 22.5, 0.0, 60.0),
    ("snr_tier2", "snr_tier2_db", OFF_SNR_TIER2, "vfp", 25.0, 8.0, 31.0),
    ("snr_tier3", "snr_tier3_db", OFF_SNR_TIER3, "f32", 26.5, 0.0, 60.0),
    ("far_clutter", "far_clutter_m", OFF_FAR_CLUTTER, "f32", 100.0, 0.0, 400.0),
    ("clutter_a", "clutter_a_m", OFF_CLUTTER_A, "f32", 110.0, 0.0, 400.0),
    ("clutter_b", "clutter_b_m", OFF_CLUTTER_B, "f32", 130.0, 0.0, 400.0),
]

PRESETS: dict[str, dict] = {
    "motorbike": {
        "why": "Most sensitive. Stock 8 Hz rate. A 3 dB weaker echo can start a track, and the filter "
               "suppresses fewer weak, fast targets. Expect more false alerts.",
        "values": {"sleep_ms": 30, "mag_offset_db": -3.0, "cfar_db": 15.0, "ttc_range": 40.0,
                   "snr_tier1": 18.0, "snr_tier2": 20.0, "snr_tier3": 22.0},
    },
    "balanced": {
        "why": "Half of the motorbike sensitivity step. Rate about 7.4 Hz. Stock CFAR threshold.",
        "values": {"sleep_ms": 40, "mag_offset_db": -1.5, "snr_tier1": 20.0, "snr_tier2": 22.0, "snr_tier3": 24.0},
    },
    "eco": {
        "why": "Rate about 5.7 Hz. The balanced sensitivity offsets part of the slower confirmation "
               "(5 hits take about 0.9 s, stock 0.6 s).",
        "values": {"sleep_ms": 80, "mag_offset_db": -1.5, "snr_tier1": 20.0, "snr_tier2": 22.0, "snr_tier3": 24.0},
    },
    "max-battery": {
        "why": "Rate about 3.6 Hz ALL the time, also with a car behind. 5 hits take about 1.4 s and "
               "the nRF range projection lags. --adaptive-idle is the better way to save power.",
        "values": {"sleep_ms": 180},
    },
}

# --- Opt-in code patches. Bytes come from firmware/at32_patches/adaptive_idle.s ---------
REGION_A = (0x0800DE44, 108)
REGION_B = (0x0800960C, 28)
REGION_A_CODE = bytes.fromhex(
    "1c4c4ff480716846f9f76cfc45f24140c5f6aa000090502221460df10500f9f7"
    "c8fb5521684600f0c9f88df855008df856808df857905821684600f089f8"
    "0e4b6068196bda78084318bf00221e20282a2cbf96200132da70fbf7b6fb06e0"
).ljust(108, b"\0")
REGION_B_CODE = bytes.fromhex("06490a6822f004020a6030bfb3f8321809b90138f9d17047").ljust(28, b"\0")
_POLICY = REGION_A_CODE.index(bytes.fromhex("1e20282a2cbf9620"))
A_ACTIVE, A_HOLD, A_IDLE = _POLICY, _POLICY + 2, _POLICY + 6      # byte positions in region A
WARMUP_WFI = [                 # address, stock bytes, new bytes
    (0x08007C70, bytes.fromhex("98b1"), bytes.fromhex("98b3")),
    (0x08007CA2, bytes.fromhex("68b1"), bytes.fromhex("d0b1")),
    (0x08007CD2, bytes.fromhex("10b9"), bytes.fromhex("20b9")),
    (0x08007CDA, bytes.fromhex("66484079"), bytes.fromhex("30bf42e1")),
]
DEFAULT_IDLE_MS, DEFAULT_HOLD = 150, 40
MIN_HOLD = 25                  # the nRF needs 22 empty reports to clear its presence state

# --- Code patches in the cave. Source: firmware/at32_patches/live_tune.s ------------------
# The cave is the CMSIS function arm_cfft_radix8by4_f32. This firmware never uses the FFT
# lengths (32, 256, 2048) that call it. CAVE_HOOKS["fft"] removes the only call.
CAVE = (0x080060A8, 1708)
CAVE_STATE = 0x20027000        # RAM above the initial SP; live values are here only
CAVE_CODE = bytes.fromhex(     # follows the 32-byte defaults and the ttc_params pointer
    "10b5bc4c40f2cc31204601f027fb2022aff2380104f1280001f087fa40f25c22b54904f5b87001f080fa012084f82200"
    "1ff8540084f823002022aff26001204601f073fa00202071bde8104007f0c0bdf0b4e078f7286ed1ae4954f8040f8842"
    "03d054f8020f884265d1a24e06f1480524222146284601f058fa284600f026f98127298c884251d183272879002852d0"
    "02284bd82ad082276879a979ea79002844d0fa2842d81ff8c830db0702d411433cd105e0814239d3fa2937d8192a35d3"
    "05f1080094a10622b0ec010af1ec020ab4eee00af1ee10fa28dbb4eec10af1ee10fa23dc013aefd1012706e02022aff2"
    "1411284601f019fa022720222946304601f013fa96ed020ad6ed0c0a30ee600a06f5b87078499722f0ec010a70ee800a"
    "e1ec010a013af7d1242100e025213771705c01307054f0bc7449d1e9000107f0babf6e4908786e4a1379184353791843"
    "01d007f037bd70b5664d05f170044ff48071204601f07afa284600f0aff828846748206048222946201d01f0d6f9f421"
    "204607f0d7fe84f8f4000d2084f8f5000a2084f8f600f7212046bde8704007f093be544890ed030a09f072bb514b534a"
    "5879d97969b193f82660524c6468156b2c4318bf00268e422cbf9879013683f826604d490b6823f004030b6030bfb2f8"
    "321809b90138f9d107f0fcbd5ff8f431002167e0626852f82100027ed0ed080ad3ed051a93ed062ad3ed072a5fea826c"
    "36d490ed130a93ed041ab4eec10af1ee10fa4ed2b1ee400a90ed091a80ee010af4eee10af1ee10fa06d2b1ee0a1ab4ee"
    "c10af1ee10fa17d3f4eec20af1ee10fa06d2b1ee041ab4eec10af1ee10fa0bd3f4eee20af1ee10fa2bd2b1ee001ab4ee"
    "c10af1ee10fa24d242f02002028320e01ff8a4c25fea8c7c1bd5427ccab9f4eee10af1ee10fa12dbf4eec20af1ee10fa"
    "0ddbf4eee20af1ee10fa08db427e0132022a05d3027e22f02002028301e0002242760131a94295d30af095ba00212022"
    "10f8013b59400823490828bf81f4204128bf81f00101013bf6d1013af0d10846704700bf007002200402002000000020"
    "a8280020ec04002010ed00e0f4e200084154acf754554e31000020c10000c040000040410000a0410000000000004843"
    "000000000000704200000000000070420000000000007042"
)
CAVE_HOOKS = {                 # name: (address, stock bytes, new bytes)
    "fft": (0x080067DA, bytes.fromhex("fff765fc"), bytes.fromhex("00bf00bf")),
    "init": (0x0800DC4A, bytes.fromhex("00f027f8"), bytes.fromhex("f8f73ffa")),
    "sleep": (0x0800DEA0, bytes.fromhex("00240120"), bytes.fromhex("f8f7eab9")),
    "ae": (0x0800E17C, bytes.fromhex("5da1d1e90001"), bytes.fromhex("f7f7cebf00bf")),
    "ac": (0x0800E2B8, bytes.fromhex("fff7eafc"), bytes.fromhex("f7f7a9ff")),
    "cfar": (0x0800F0E4, bytes.fromhex("00f03afc"), bytes.fromhex("f7f7c3f8")),
    "ttc": (0x080107F2, bytes.fromhex("002163e0"), bytes.fromhex("f5f761bd")),
}
LIVE_HOOKS = ("fft", "init", "sleep", "ae", "ac", "cfar", "ttc")
STICKY_HOOKS = ("fft", "ttc")
CAVE_ADAPTIVE, CAVE_STICKY, CAVE_IDLE_CLOCK = 1, 2, 4      # flag bits in the defaults
CAVE_FIELDS = ("mag_offset_db", "cfar_db", "ttc_range", "snr_tier1", "snr_tier2", "snr_tier3")

# --- Opt-in idle clock-scaling extension in the same cave (0x08006420..0x08006537) -------
# Source: firmware/at32_patches/idle_clock_scale.s. Replaces the hook_sleep target when
# --live-tune and --idle-clock-scale are both enabled.
IDLE_CLK_ADDR = 0x08006420
IDLE_CLK_CODE = bytes.fromhex(
    "3b4b3c4a5879d97969b193f826603a4c6468156b2c4318bf00268e422cbf9879013683f8266035490b6823f004030b60"
    "00285ad0b2f83218002956d1304ce16811f0300f4bd12f4c48f2a065c0f20105216811f0400f02d1013df9d13fe02a4c"
    "2a4d72b6b2f83218b1bb666840f2fc7106ea0103b3f5816f30d126f4fe6343f080036360224b00216b60a960bff34f8f"
    "bff36f8f62b6b2f8321811b930bf0138f9d172b6636d43f030036365bff34f8f6660bff34f8f142100bf0139fcd123f0"
    "30036365134b00216b60a960bff34f8fbff36f8f62b608e062b606e062b6b2f8321811b930bf0138f9d107f0d1bc00bf"
    "0070022000000020ec04002010ed00e0000c0140005000400010024010e000e0bfd401007fa90300"
)
IDLE_CLK_HOOK = (0x0800DEA0, bytes.fromhex("00240120"), bytes.fromhex("f8f7beba"))

# Build tag: 8 bytes (7 characters and NUL) that each AT 0xAA report carries to W 0x08.
OFF_TAG, STOCK_TAG = 0x0CE72, "ea64fb9"

# Code that an update back to stock needs. No patch may change these ranges.
RECOVERY_RANGES = (
    (0x08005000, 0x080052F0, "vector table and start-up"),
    (0x0800531C, 0x08005380, "Reset_Handler"),
    (0x08008A74, 0x08008DCC, "flash driver"),
    (0x08009DBC, 0x08009F8C, "UART5 receive interrupt and driver"),
    (0x0800DED0, 0x0800E17C, "UART5 set-up, transmit, checksum and MG parser"),
    (0x0800E188, 0x0800E2B8, "MG 00-07 handlers, with MG 01 bootloader entry"),
    (0x0800E2BC, 0x0800E330, "MG literals"),
)

BUSY_MS = 95                   # emulated CPU time per frame, tools/emu_at32.py --exact


def crc16_ibm(data: bytes) -> int:
    """Reflected CRC-16/IBM (poly 0x8005 / 0xA001, init 0x0000) matching libapp.so 0x7d8fbc."""
    return mmcu.crc16_ibm(data)


def vfp_expand(imm8: int) -> float:
    """VFPExpandImm for single precision, positive values only."""
    exp = (imm8 >> 4 & 3) + (-3 if imm8 & 0x40 else 1)
    return (16 + (imm8 & 15)) / 16 * 2.0 ** exp


VFP_IMM = {vfp_expand(i): i for i in range(128)}


def decompress_data(d: bytes) -> tuple[bytes, list[int | None], int]:
    """ARM scatter decompressor 0x080051b8: (RAM bytes, literal file offset per byte, end offset)."""
    out, origin, p = bytearray(), [], DATA_LMA
    while len(out) < DATA_LEN:
        token = d[p]
        p += 1
        lit, run = token & 7, token >> 4
        if lit == 0:
            lit, p = d[p], p + 1
        if run == 0:
            run, p = d[p], p + 1
        for _ in range(lit - 1):
            out.append(d[p])
            origin.append(p)
            p += 1
        back = 0
        if token & 8:
            back, p, run = d[p], p + 1, run + 2
        for _ in range(run):
            out.append(out[-back] if back else 0)
            origin.append(None)
    return bytes(out), origin, p


def read_table(d: bytes) -> list[float]:
    return list(struct.unpack_from(f"<{TABLE_N}f", decompress_data(d)[0], TABLE_OUT))


def write_table_offset(d: bytearray, delta_db: float) -> None:
    """Add delta_db to every table entry. Changes literal bytes only, and verifies the result."""
    ram, origin, _ = decompress_data(d)
    want = [v + delta_db for v in struct.unpack_from(f"<{TABLE_N}f", ram, TABLE_OUT)]

    def put(i: int, value: float) -> None:
        for k, byte in enumerate(struct.pack("<f", value)):
            if origin[TABLE_OUT + 4 * i + k] is not None:
                d[origin[TABLE_OUT + 4 * i + k]] = byte

    for i, v in enumerate(want):
        put(i, v)
    for i, v in enumerate(read_table(d)):      # entries that copy the low bytes of another entry
        if abs(v - want[i]) > 0.25:
            put(i, v + (0.5 if v < want[i] else -0.5))
    after, _, end = decompress_data(d)
    lo, hi = TABLE_OUT, TABLE_OUT + 4 * TABLE_N
    if end != DATA_END or after[:lo] != ram[:lo] or after[hi:] != ram[hi:]:
        raise SystemExit("Magnitude table patch changed other .data bytes; refused.")
    worst = max(abs(a - b) for a, b in zip(read_table(d), want))
    if worst > TABLE_TOL_DB:
        raise SystemExit(f"Magnitude table patch is off by {worst:.2f} dB; refused.")


def read_param(d: bytes, off: int, kind: str) -> float:
    if kind == "table":
        return round(read_table(d)[TABLE_REF_IDX] - TABLE_REF_DB, 2) + 0.0
    if kind == "u8":
        return d[off]
    if kind == "f32":
        return struct.unpack_from("<f", d, off)[0]
    hw1, hw2 = struct.unpack_from("<HH", d, off)
    if hw1 & 0xFFB0 != 0xEEB0 or hw2 & 0x0FF0 != 0x0A00:
        raise SystemExit(f"No positive vmov.f32 immediate at 0x{off:05x}: {d[off:off + 4].hex()}")
    return vfp_expand((hw1 & 15) << 4 | (hw2 & 15))


def write_param(d: bytearray, off: int, kind: str, val: float) -> None:
    if kind == "table":
        write_table_offset(d, val - read_param(d, off, kind))
    elif kind == "u8":
        d[off] = int(val)
    elif kind == "f32":
        struct.pack_into("<f", d, off, float(val))
    else:
        imm8 = VFP_IMM[float(val)]
        d[off] = d[off] & 0xF0 | imm8 >> 4
        d[off + 2] = d[off + 2] & 0xF0 | imm8 & 15


def read_adaptive(d: bytes) -> dict | None:
    """Return the adaptive-idle values, or None when regions A and B do not hold that patch."""
    a, b = REGION_A[0] - BASE, REGION_B[0] - BASE
    code = bytearray(d[a:a + REGION_A[1]])
    if len(code) != REGION_A[1]:
        return None
    vals = {"sleep_ms": code[A_ACTIVE], "hold": code[A_HOLD], "idle_ms": code[A_IDLE]}
    for pos in (A_ACTIVE, A_HOLD, A_IDLE):
        code[pos] = REGION_A_CODE[pos]
    ok = code == REGION_A_CODE and d[b:b + REGION_B[1]] == REGION_B_CODE
    if ok:
        return vals
    cave = read_cave(d)        # with --live-tune, the rule is in the cave
    return {k: cave[k] for k in vals} if cave and cave["live"] and cave["adaptive"] else None


def read_cave(d: bytes) -> dict | None:
    """Return the defaults and options of the cave patches, or None when they are absent."""
    o = CAVE[0] - BASE
    if d[o + 36:o + 36 + len(CAVE_CODE)] != CAVE_CODE:
        return None
    magic, flags, sleep, idle, hold, *floats = struct.unpack_from("<4s4B6f", d, o)
    pointer = struct.unpack_from("<I", d, o + 32)[0]
    live = pointer == CAVE_STATE
    idle_clk = bool(flags & CAVE_IDLE_CLOCK)
    hooks = dict(CAVE_HOOKS)
    if idle_clk:
        hooks["sleep"] = IDLE_CLK_HOOK
    on = {n for n, (a, _, new) in hooks.items() if d[a - BASE:a - BASE + len(new)] == new}
    ic_off = IDLE_CLK_ADDR - BASE
    has_ic_code = d[ic_off:ic_off + len(IDLE_CLK_CODE)] == IDLE_CLK_CODE
    if (magic != b"TUN1" or on != set(LIVE_HOOKS if live else STICKY_HOOKS)
            or pointer not in (CAVE_STATE, CAVE[0])
            or (idle_clk and (not live or not has_ic_code))
            or (not idle_clk and has_ic_code)):
        raise SystemExit("The cave patch is incomplete or damaged; do not flash this image.")
    return {"live": live, "sticky": bool(flags & CAVE_STICKY), "adaptive": bool(flags & CAVE_ADAPTIVE),
            "idle_clock_scale": idle_clk,
            "sleep_ms": sleep, "idle_ms": idle, "hold": hold, **dict(zip(CAVE_FIELDS, floats))}


def write_cave(d: bytearray, live: bool, sticky: bool, adaptive: tuple[int, int] | None,
               idle_clock_scale: bool = False) -> None:
    """Install the cave code and its hooks. The defaults come from the values already in `d`."""
    vals = read_values(d)
    stock = open(STOCK_AT32, "rb").read()
    o = CAVE[0] - BASE
    if d[o:o + CAVE[1]] != stock[o:o + CAVE[1]]:
        raise SystemExit(f"Code at 0x{CAVE[0]:08x} is not stock; the cave patches are refused.")
    if idle_clock_scale and not live:
        raise SystemExit("--idle-clock-scale requires --live-tune")
    idle, hold = adaptive if live and adaptive else (0, 0)
    flags = CAVE_STICKY * sticky + CAVE_ADAPTIVE * bool(hold) + CAVE_IDLE_CLOCK * bool(idle_clock_scale)
    d[o:o + 36] = struct.pack("<4s4B6fI", b"TUN1", flags, int(vals["sleep_ms"]), idle, hold,
                              *(vals[f] for f in CAVE_FIELDS), CAVE_STATE if live else CAVE[0])
    d[o + 36:o + 36 + len(CAVE_CODE)] = CAVE_CODE
    if idle_clock_scale:
        ic_off = IDLE_CLK_ADDR - BASE
        d[ic_off:ic_off + len(IDLE_CLK_CODE)] = IDLE_CLK_CODE
    for name in LIVE_HOOKS if live else STICKY_HOOKS:
        addr, old, new = IDLE_CLK_HOOK if (name == "sleep" and idle_clock_scale) else CAVE_HOOKS[name]
        if d[addr - BASE:addr - BASE + len(old)] != old:
            raise SystemExit(f"Code at 0x{addr:08x} is not stock; the cave patches are refused.")
        d[addr - BASE:addr - BASE + len(new)] = new


def recovery_problems(d: bytes) -> list[str]:
    """Compare the code that a recovery flash needs with the stock image."""
    stock = open(STOCK_AT32, "rb").read()
    return [f"{what} (0x{a:08x}-0x{b:08x}) differs from stock" for a, b, what in RECOVERY_RANGES
            if d[a - BASE:b - BASE] != stock[a - BASE:b - BASE]]


def read_tag(d: bytes) -> str:
    return d[OFF_TAG:OFF_TAG + 8].split(b"\0", 1)[0].decode("ascii", "replace")


def write_tag(d: bytearray, tag: str) -> str:
    """Write the build tag. "auto" gives "t" and 6 hex digits of the SHA-256 of the other bytes."""
    if tag == "auto":
        d[OFF_TAG:OFF_TAG + 8] = bytes(8)
        tag = "t" + hashlib.sha256(d).hexdigest()[:6]
    if not 1 <= len(tag) <= 7 or not all("!" <= c <= "~" for c in tag):
        raise SystemExit("--tag must be 1..7 printable ASCII characters without spaces")
    d[OFF_TAG:OFF_TAG + 8] = tag.encode().ljust(8, b"\0")
    return tag


# --- TUN1 protocol: W 0x23 sets, W 0x21 reads. Only an image with --live-tune answers it ---
# name in the protocol, struct offset, format, lowest and highest value that the AT32 accepts
TUNE_FIELDS = (
    ("sleep_ms", 5, "B", 1, 250), ("idle_sleep_ms", 6, "B", 0, 250), ("hold_frames", 7, "B", 0, 255),
    ("mag_offset_db", 8, "<f", -10.0, 6.0), ("cfar_db", 12, "<f", 12.0, 20.0), ("ttc_range_m", 16, "<f", 0.0, 200.0),
    ("snr_tier1_db", 20, "<f", 0.0, 60.0), ("snr_tier2_db", 24, "<f", 0.0, 60.0), ("snr_tier3_db", 28, "<f", 0.0, 60.0),
)
TUNE_READ, TUNE_SET, TUNE_RESET = 0, 1, 2
TUNE_STATUS = {0: "flashed defaults, no command since AT32 start", 1: "live values set", 2: "flashed defaults restored",
               0x81: "rejected: bad CRC", 0x82: "rejected: value out of range", 0x83: "rejected: unknown operation"}


def tune_errors(vals: dict, adaptive: bool) -> list[str]:
    """Range check with the same limits as the AT32 code."""
    bad = [f"{n} must be in {lo:g}..{hi:g}" for n, _, _, lo, hi in TUNE_FIELDS if not lo <= vals[n] <= hi]
    if adaptive:
        if not vals["sleep_ms"] <= vals["idle_sleep_ms"]:
            bad.append("idle_sleep_ms must not be less than sleep_ms")
        if vals["hold_frames"] < MIN_HOLD:
            bad.append(f"hold_frames must be {MIN_HOLD} or more")
    elif vals["idle_sleep_ms"] or vals["hold_frames"]:
        bad.append("this image has no adaptive idle; idle_sleep_ms and hold_frames must be 0")
    return bad


def build_tune_payload(op: int, vals: dict | None = None) -> bytes:
    """238 bytes after `57 23`. The nRF forwards 240 bytes and starts at the `57`, not after it."""
    b = bytearray(32)
    b[0:4], b[4] = b"TUN1", op
    for name, off, fmt, *_ in TUNE_FIELDS if vals else ():
        struct.pack_into(fmt, b, off, vals[name])
    return (bytes(b) + struct.pack("<H", crc16_ibm(b))).ljust(238, b"\0")


def parse_tune_reply(body: bytes) -> dict:
    """Decode the 240 bytes of AT 0xAC (W 0x21) from an image with --live-tune."""
    if len(body) < 72 or body[:4] != b"TUN1":
        raise ValueError("no TUN1 block: this AT32 image has no live tuning")
    if struct.unpack_from("<H", body, 32)[0] != crc16_ibm(body[:32]):
        raise ValueError("TUN1 block has a bad CRC")
    def fields(b):
        return {n: struct.unpack_from(f, b, o)[0] for n, o, f, *_ in TUNE_FIELDS}
    return {"status": body[4], "version": body[34], "adaptive_idle": bool(body[35] & CAVE_ADAPTIVE),
            "sticky_fix": bool(body[35] & CAVE_STICKY),
            "idle_clock_scale": bool(body[35] & CAVE_IDLE_CLOCK),
            "accepted": body[36], "rejected": body[37],
            "active": fields(body), "defaults": fields(body[40:72])}


def has_warmup_wfi(d: bytes) -> bool:
    return all(d[a - BASE:a - BASE + len(new)] == new for a, _, new in WARMUP_WFI)


def read_values(d: bytes) -> dict[str, float]:
    vals = {attr: read_param(d, off, kind) for attr, _, off, kind, *_ in PARAMS if attr != "sleep_ms"}
    ad = read_adaptive(d)
    cave = read_cave(d)
    if ad:
        vals["sleep_ms"] = ad["sleep_ms"]
    elif d[OFF_SLEEP_IMM + 1] == 0x2C:
        vals["sleep_ms"] = d[OFF_SLEEP_IMM]
    else:
        raise SystemExit(f"Unknown code at 0x{OFF_SLEEP_IMM:05x}: {d[OFF_SLEEP_IMM:OFF_SLEEP_IMM + 2].hex()}")
    if cave and any(abs(cave[k] - vals[k]) > 0.011 for k in ("sleep_ms", *CAVE_FIELDS)):
        raise SystemExit("The cave defaults do not agree with the stock parameter slots; do not flash this image.")
    return vals


def stock_values() -> dict[str, float]:
    return {p[0]: p[4] for p in PARAMS}


def preset_values(name: str) -> dict[str, float]:
    return {**stock_values(), **PRESETS[name]["values"]}


def match_preset(vals: dict[str, float]) -> str:
    for name, want in [("stock", stock_values())] + [(n, preset_values(n)) for n in PRESETS]:
        if all(abs(vals[k] - want[k]) < 1e-4 for k in want):
            return name
    return "custom"


def predict(sleep_ms: float) -> tuple[int, float]:
    """Frame period (ms) and rate (Hz) from the emulated frame budget."""
    period = max(100, BUSY_MS + sleep_ms)
    return round(period), 1000 / period


def list_presets() -> None:
    names = [p[0] for p in PARAMS]
    rows = [["preset", *names, "~Hz"]]
    for name, vals in [("stock", stock_values())] + [(n, preset_values(n)) for n in PRESETS]:
        rows.append([name, *(f"{vals[k]:g}" for k in names), f"{predict(vals['sleep_ms'])[1]:.1f}"])
    widths = [max(len(r[i]) for r in rows) for i in range(len(rows[0]))]
    for r in rows:
        print("  ".join(c.ljust(w) for c, w in zip(r, widths)).rstrip())
    print()
    for name, p in PRESETS.items():
        print(f"{name}: {p['why']}")
    print("\nThe rates are emulator estimates. No preset has been tested on the road.")


def safety_summary(path: str) -> bool:
    problems, info = mmcu.check_at32_image(path)
    print("\nMMCU safety summary (tools/mmcu_offline.py inspect-at32):")
    for line in info[2:]:
        print(f"  {line}")
    for p in problems:
        print(f"  ! {p}")
    print(f"  RESULT: {'REVIEW NEEDED - do not flash' if problems else 'passes the offline safety invariants'}")
    return not problems


def inspect_bin(path: str) -> int:
    d = open(path, "rb").read()
    sha = hashlib.sha256(d).hexdigest()
    print(f"File          : {path} ({len(d)} bytes)")
    print(f"SHA-256       : {sha} ({'STOCK 0.112' if sha == STOCK_SHA256 else 'MODIFIED'})")
    if len(d) != mmcu.STOCK_AT32_SIZE:
        print("Tunables      : not shown, the size is not the size of stock 0.112")
        return 0 if safety_summary(path) else 1
    vals = read_values(d)
    ad = read_adaptive(d)
    cave = read_cave(d)
    print(f"Preset        : {match_preset(vals)}")
    print(f"Build tag     : {read_tag(d)}{'' if read_tag(d) == STOCK_TAG else '  (stock: ' + STOCK_TAG + ')'}")
    print("\nTunable parameters ('*' = differs from stock 0.112):")
    for attr, label, off, _, stock, *_ in PARAMS:
        if attr == "sleep_ms" and ad and not cave:
            off = REGION_A[0] - BASE + A_ACTIVE
        mark = " " if abs(vals[attr] - stock) < 1e-4 else "*"
        print(f" {mark} {label:14s} (@0x{off:05x}): {vals[attr]:7.2f}  (stock: {stock})")
    table = read_table(d)
    print("   start magnitude: " + ", ".join(f"{m} m {table[m]:.1f} dB" for m in (10, 20, 40, 60, 80, 100, 120)))
    period, hz = predict(vals["sleep_ms"])
    print(f"   estimated frame period: {period} ms = {hz:.1f} Hz (emulated CPU time {BUSY_MS} ms + sleep)")
    print("\nOpt-in code patches:")
    if ad:
        period, hz = predict(ad["idle_ms"])
        print(f"  adaptive idle : ON, idle sleep {ad['idle_ms']} ms (~{period} ms, {hz:.1f} Hz) "
              f"after {ad['hold']} empty reports")
    else:
        print("  adaptive idle : off")
    print(f"  warm-up WFI   : {'ON' if has_warmup_wfi(d) else 'off'}")
    print(f"  live tuning   : {'ON, W 0x23 sets and W 0x21 reads (RAM only)' if cave and cave['live'] else 'off'}")
    print(f"  sticky fix    : {'ON' if cave and cave['sticky'] else 'off'}")
    print(f"  idle clock    : {'ON, AHB/2 + APB1/1 during inter-frame WFI (PB4=PB5=0)' if cave and cave['idle_clock_scale'] else 'off'}")

    recovery = recovery_problems(d)
    for p in recovery:
        print(f"  ! RECOVERY: {p}")
    if sha != STOCK_SHA256 and os.path.exists(STOCK_AT32):
        ref = open(STOCK_AT32, "rb").read()
        extra = [i for i in range(len(d)) if d[i] != ref[i] and i not in tunable_offsets(d)]
        n = sum(a != b for a, b in zip(d, ref))
        print(f"\nDiff vs stock : {n} bytes, {len(extra)} outside the slots that this tool knows")
        if extra:
            print("  ! first unknown changes at " + ", ".join(f"0x{i:05x}" for i in extra[:8]))
    return 0 if safety_summary(path) and not recovery else 1


def tunable_offsets(d: bytes) -> set[int]:
    """File offsets that this tool can change, for the patches that `d` contains."""
    size = {"u8": 1, "f32": 4, "vfp": 3, "table": 0}
    s = {off + i for _, _, off, kind, *_ in PARAMS for i in range(size[kind])}
    origin = decompress_data(d)[1]
    s |= {o for o in origin[TABLE_OUT:TABLE_OUT + 4 * TABLE_N] if o is not None}
    s |= set(range(OFF_TAG, OFF_TAG + 7))
    cave = read_cave(d)
    if cave:
        s |= set(range(CAVE[0] - BASE, CAVE[0] - BASE + 36 + len(CAVE_CODE)))
        if cave.get("idle_clock_scale"):
            s |= set(range(IDLE_CLK_ADDR - BASE, IDLE_CLK_ADDR - BASE + len(IDLE_CLK_CODE)))
        for name in LIVE_HOOKS if cave["live"] else STICKY_HOOKS:
            addr, old, _ = CAVE_HOOKS[name]
            s |= set(range(addr - BASE, addr - BASE + len(old)))
    if read_adaptive(d) and not (cave and cave["live"]):
        for addr, n in (REGION_A, REGION_B):
            s |= set(range(addr - BASE, addr - BASE + n))
    if has_warmup_wfi(d):
        for addr, old, _ in WARMUP_WFI:
            s |= set(range(addr - BASE, addr - BASE + len(old)))
    return s


def resolve_values(args) -> dict[str, float]:
    """Preset values first. A flag on the command line replaces the preset value."""
    preset = getattr(args, "preset", None)
    vals = dict(preset_values(preset)) if preset else {}
    for attr, label, _, kind, _, lo, hi in PARAMS:
        v = getattr(args, attr, None)
        if v is None:
            continue
        if not lo <= v <= hi:
            raise SystemExit(f"--{attr.replace('_', '-')} must be in {lo:g}..{hi:g}")
        if kind == "vfp" and float(v) not in VFP_IMM:
            raise SystemExit(f"--{attr.replace('_', '-')} {v:g} has no VFP immediate; "
                             "use a step of 0.5 up to 16 and a step of 1 above 16")
        vals[attr] = v
    return vals


def patch_bin(args) -> None:
    d = bytearray(open(args.input, "rb").read())
    sha = hashlib.sha256(d).hexdigest()
    if sha != STOCK_SHA256 and not args.allow_non_stock:
        raise SystemExit(f"Input SHA-256 {sha} does not match stock AT32 0.112; pass --allow-non-stock to override.")
    if len(d) != mmcu.STOCK_AT32_SIZE:
        raise SystemExit(f"Input is {len(d)} bytes, not {mmcu.STOCK_AT32_SIZE}; the offsets are for stock 0.112 only.")
    if read_adaptive(d) or read_cave(d):
        raise SystemExit("Input already has a code patch; start again from the stock image.")
    if d[OFF_SLEEP_IMM + 1] != 0x2C:
        raise SystemExit(f"Unexpected opcode byte at 0x{OFF_SLEEP_IMM:x}: {d[OFF_SLEEP_IMM:OFF_SLEEP_IMM+2].hex()}")

    adaptive = getattr(args, "adaptive_idle", False)
    idle_ms = getattr(args, "idle_sleep_ms", None)
    hold = getattr(args, "idle_hold_frames", None)
    live = getattr(args, "live_tune", False)
    sticky = getattr(args, "fix_sticky_suppress", False)
    idle_clock_scale = getattr(args, "idle_clock_scale", False)
    tag = getattr(args, "tag", None)
    if not adaptive and (idle_ms is not None or hold is not None):
        raise SystemExit("--idle-sleep-ms and --idle-hold-frames need --adaptive-idle")
    if idle_clock_scale and not live:
        raise SystemExit("--idle-clock-scale requires --live-tune (uses the cave sleep hook)")

    vals = resolve_values(args)
    before = read_values(d)
    changes = []
    for attr, label, off, kind, *_ in PARAMS:
        if attr in vals and abs(vals[attr] - before[attr]) >= 1e-6:
            write_param(d, off, kind, vals[attr])
            changes.append(f"{label}: {before[attr]:g} -> {vals[attr]:g}")

    if adaptive:
        idle_ms = max(DEFAULT_IDLE_MS, d[OFF_SLEEP_IMM]) if idle_ms is None else idle_ms
        hold = DEFAULT_HOLD if hold is None else hold
        active = d[OFF_SLEEP_IMM]
        if not active <= idle_ms <= 250:
            raise SystemExit(f"--idle-sleep-ms must be in {active}..250")
        if not MIN_HOLD <= hold <= 255:
            raise SystemExit(f"--idle-hold-frames must be in {MIN_HOLD}..255 (the nRF clears after 22 empty reports)")
        changes.append(f"CODE adaptive idle: sleep {active} ms with targets, {idle_ms} ms after {hold} empty reports")
    if adaptive and not live:              # with --live-tune, the cave holds the same rule
        stock = open(STOCK_AT32, "rb").read()
        code = bytearray(REGION_A_CODE)
        code[A_ACTIVE], code[A_HOLD], code[A_IDLE] = active, hold, idle_ms
        for (addr, n), new in ((REGION_A, bytes(code)), (REGION_B, REGION_B_CODE)):
            o = addr - BASE
            have, want = bytearray(d[o:o + n]), bytearray(stock[o:o + n])
            if o <= OFF_SLEEP_IMM < o + n:
                have[OFF_SLEEP_IMM - o] = want[OFF_SLEEP_IMM - o]
            if have != want:
                raise SystemExit(f"Code at 0x{addr:08x} is not stock; adaptive idle refused.")
            d[o:o + n] = new
    if getattr(args, "warmup_wfi", False):
        for addr, old, new in WARMUP_WFI:
            o = addr - BASE
            if d[o:o + len(old)] != old:
                raise SystemExit(f"Code at 0x{addr:08x} is not stock; warm-up WFI refused.")
            d[o:o + len(new)] = new
        changes.append("CODE warm-up WFI: the CPU sleeps in the two RF warm-up waits")
    if live or sticky:
        # A table offset is not exact (TABLE_TOL_DB). The defaults keep the requested value.
        write_cave(d, live, sticky, (idle_ms, hold) if adaptive else None,
                   idle_clock_scale=idle_clock_scale)
        if "mag_offset_db" in vals:
            struct.pack_into("<f", d, CAVE[0] - BASE + 8, vals["mag_offset_db"])
        if live:
            changes.append("CODE live tuning: W 0x23 sets and W 0x21 reads the values, in RAM only")
        if sticky:
            changes.append("CODE sticky fix: a suppressed track is released after 2 hits with a clear SNR")
        if idle_clock_scale:
            changes.append("CODE idle clock scaling: AHB/2 + APB1/1 during inter-frame WFI (PB4=PB5=0)")
    if tag is not None:
        old_tag = read_tag(d)
        changes += [f"build tag: {old_tag} -> {write_tag(d, tag)}"] if tag != old_tag else []

    if not changes:
        raise SystemExit("No parameter differs from the input; nothing to patch.")
    after = read_values(d)
    if not after["snr_tier1"] <= after["snr_tier2"] <= after["snr_tier3"]:
        print("WARNING: the SNR tiers are not in ascending order. The highest tier wins at short TTC.",
              file=sys.stderr)

    recovery = recovery_problems(d)
    if recovery:
        raise SystemExit("The recovery path changed; nothing was written: " + "; ".join(recovery))
    os.makedirs(os.path.dirname(os.path.abspath(args.output)), exist_ok=True)
    with open(args.output, "wb") as f:
        f.write(d)
    problems, _ = mmcu.check_at32_image(args.output)
    if problems:
        os.unlink(args.output)
        raise SystemExit("Output failed the MMCU safety check and was removed: " + "; ".join(problems))
    print(f"Wrote {args.output} ({len(d)} bytes), MMCU safety check passed:")
    for c in changes:
        print(f"  - {c}")
    print(f"  SHA-256    : {hashlib.sha256(d).hexdigest()}")
    print(f"  CRC-16/IBM : 0x{crc16_ibm(bytes(d)):04x}")


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--list-presets", action="store_true", help="Show the presets and exit")
    sub = ap.add_subparsers(dest="cmd")

    p_in = sub.add_parser("inspect", help="Show the parameters, the matched preset and the safety summary")
    p_in.add_argument("input", nargs="?", default=STOCK_AT32)

    p = sub.add_parser("patch", help="Generate a tuned AT32 .bin offline (does not flash)")
    p.add_argument("--input", default=STOCK_AT32)
    p.add_argument("-o", "--output")
    p.add_argument("--allow-non-stock", action="store_true")
    p.add_argument("--list-presets", action="store_true", help="Show the presets and exit")
    p.add_argument("--preset", choices=sorted(PRESETS), help="Start values; the flags below replace them")
    p.add_argument("--sleep-ms", type=int, help="Inter-frame WFI sleep 1..250 ms (stock: 30)")
    p.add_argument("--mag-offset-db", type=float,
                   help="Offset for the per-range start magnitude table, -10..6 dB (stock: 0; lower = more sensitive)")
    p.add_argument("--cfar-db", type=float, help="CFAR detection threshold 12..20 dB (stock: 16)")
    p.add_argument("--ttc-range", type=float, help="Short-range TTC gate m (stock: 52.0)")
    p.add_argument("--snr-tier1", type=float, help="SNR cutoff for TTC<6.5s dB (stock: 22.5)")
    p.add_argument("--snr-tier2", type=float, help="SNR cutoff for TTC<5.0s dB (stock: 25.0)")
    p.add_argument("--snr-tier3", type=float, help="SNR cutoff for TTC<4.0s dB (stock: 26.5)")
    p.add_argument("--far-clutter", type=float, help="Far clutter gate m (stock: 100.0)")
    p.add_argument("--clutter-a", type=float, help="Far clutter gate A m (stock: 110.0)")
    p.add_argument("--clutter-b", type=float, help="Far clutter gate B m (stock: 130.0)")
    g = p.add_argument_group("opt-in CODE patches (emulator-tested only, not tested on a device)")
    g.add_argument("--adaptive-idle", action="store_true", help="Long sleep on an empty road, --sleep-ms with targets")
    g.add_argument("--idle-sleep-ms", type=int, help=f"Sleep on an empty road (default {DEFAULT_IDLE_MS})")
    g.add_argument("--idle-hold-frames", type=int, help=f"Empty reports before the long sleep (default {DEFAULT_HOLD})")
    g.add_argument("--warmup-wfi", action="store_true", help="Sleep the CPU in the RF warm-up waits")
    g.add_argument("--live-tune", action="store_true",
                   help="Set the values over BLE with `l508_ctl.py tune-live`. RAM only: an AT32 restart clears them")
    g.add_argument("--fix-sticky-suppress", action="store_true",
                   help="Release a track that the short-TTC filter suppressed, when its SNR clears the filter")
    g.add_argument("--idle-clock-scale", action="store_true",
                   help="Scale AHB/2 + APB1/1 during inter-frame WFI while PB4=PB5=0 (requires --live-tune)")
    p.add_argument("--tag", help="Build tag that W 0x08 shows, 1..7 ASCII characters, or 'auto' (stock: ea64fb9)")

    args = ap.parse_args()
    if args.list_presets:
        list_presets()
    elif args.cmd == "inspect":
        return inspect_bin(args.input)
    elif args.cmd == "patch":
        if not args.output:
            p.error("-o/--output is required")
        patch_bin(args)
    else:
        ap.error("a command is required: inspect or patch")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
