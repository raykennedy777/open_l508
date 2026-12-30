#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Offline reproducible builder for minimal L508 nRF52832 observation test apps.

STRICTLY OFFLINE: reads only the pinned stock application image and writes
candidate images under builds/. No BLE, hardware, or live device is accessed.

Stock image:
  stock_firmware/nrf52/L508_NRF52832_S313_APP.bin
  base 0x26000, 63196 bytes (0xF6DC), SHA-256 e3b1161b...3d356d

Minimal observation patch (page 0x2F, function FUN_0002f020 @ 0x2F020):
  The device-information (DIS) firmware revision string is built with
  format "%d.%03d" from immediates r2=0 and r3=0x74 (116) -> "0.116".
  At 0x2F08C the instruction is `movs r3,#0x74` (bytes 74 23).
  Changing the immediate to 0x75 (bytes 75 23) makes the DIS firmware
  revision string read "0.117". No vector table, entry point, other page or
  control flow is touched.

Outputs:
  builds/nrf_testapp_l508.bin
      One byte changed at 0x2F08C inside the 2-byte `movs r3,#0x74`
      instruction (0x74 -> 0x75). App CRC32 changes.
  builds/nrf_testapp_crc_l508.bin
      Same revision patch plus 4 correction bytes inside unreachable alignment
      padding in page 0x2F, solved by CRC32 linearity so the standard
      nRF5-SDK/zlib CRC32 of the full 63196-byte image equals the stock
      image CRC32 (0x1c4c60e0).

Pinned CRC32 semantics:
  The nRF5 SDK crc32_compute() is standard CRC-32/ISO-HDLC (reflected
  polynomial 0xEDB88320, init 0xFFFFFFFF, xorout 0xFFFFFFFF), identical to
  Python zlib.crc32(). This is cross-checked against
  logs/nrf_restore_20261230/layout.log, whose cumulative page CRCs and final
  DFU image CRC 0x1c4c60e0 match zlib.crc32 over the stock BIN.

Usage:
    .venv-emu/bin/python tools/build_nrf_testapp.py
"""
from __future__ import annotations

import hashlib
import os
import struct
import zlib

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
STOCK = os.path.join(ROOT, "stock_firmware", "nrf52",
                     "L508_NRF52832_S313_APP.bin")
BUILDS = os.path.join(ROOT, "builds")
OUT_MIN = os.path.join(BUILDS, "nrf_testapp_l508.bin")
OUT_CRC = os.path.join(BUILDS, "nrf_testapp_crc_l508.bin")

BASE = 0x26000
STOCK_SIZE = 0xF6DC
STOCK_SHA256 = (
    "e3b1161bb37e53262ef745346682d483b72cb7ab0d401af3ee24c4a4823d356d"
)
STOCK_CRC32 = 0x1C4C60E0
PAGE_2F_START = 0x2F000
PAGE_2F_SIZE = 0x1000
PAGE_2F_CUM_CRC32 = 0x7361F17E

REV_INSN_OFF = 0x2F08C - BASE      # movs r3,#0x74  (bytes 74 23)
REV_OLD_BYTE = 0x74
REV_NEW_BYTE = 0x75                # 0x75 -> revision "0.117"

# Four unreachable alignment-padding bytes in page 0x2F, all 0x00 in stock:
#   0x2F7C6..0x2F7C7: padding between `b.w 0x31086` @0x2F7C2 and the literal
#                     pool word at 0x2F7C8 used by FUN_0002f7a0.
#   0x2FE76..0x2FE77: padding between FUN_0002fdde (ends `bx r0` @0x2FE74)
#                     and FUN_0002fe78.
# None is decoded as an instruction or referenced by any PC-relative load.
CORRECTION_ADDRS = [
    0x2F7C6, 0x2F7C7, 0x2FE76, 0x2FE77,
]


def sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def solve_crc_correction(stock: bytes, patched: bytes,
                         positions: list[int]) -> bytes:
    """Return 4 correction bytes (at the given file offsets) so CRC32 matches.

    Uses the linearity of CRC32 over GF(2). Each input bit is one column of a
    32-bit linear map; we solve a 32x32 binary linear system exactly.
    """
    assert len(positions) == 4
    for p in positions:
        assert stock[p] == 0 and patched[p] == 0, (
            "correction slots must start from zero: 0x%x" % (BASE + p,))
    target = (zlib.crc32(stock) & 0xFFFFFFFF) ^ (
        zlib.crc32(patched) & 0xFFFFFFFF)

    cols = []
    for bit in range(32):
        trial = bytearray(patched)
        trial[positions[bit // 8]] ^= 1 << (bit % 8)
        delta = (zlib.crc32(trial) & 0xFFFFFFFF) ^ (
            zlib.crc32(patched) & 0xFFFFFFFF)
        cols.append(delta)

    # Gaussian elimination with combination masks.
    basis: dict[int, tuple[int, int]] = {}
    for i, col in enumerate(cols):
        vec, mask = col, 1 << i
        for pivot in sorted(basis.keys(), reverse=True):
            if (vec >> pivot) & 1:
                bv, bm = basis[pivot]
                vec ^= bv
                mask ^= bm
        if vec:
            basis[vec.bit_length() - 1] = (vec, mask)
    vec, mask = target, 0
    for pivot in sorted(basis.keys(), reverse=True):
        if (vec >> pivot) & 1:
            bv, bm = basis[pivot]
            vec ^= bv
            mask ^= bm
    if vec != 0:
        raise RuntimeError("no CRC32 correction solution for chosen slots")
    corr = bytearray(4)
    for i in range(32):
        if (mask >> i) & 1:
            corr[i // 8] ^= 1 << (i % 8)
    return bytes(corr)


def verify_common(stock: bytes, cand: bytes, label: str) -> None:
    assert len(cand) == STOCK_SIZE, (label, len(cand))
    # Vector table / reset entry unchanged.
    assert cand[:0x100] == stock[:0x100], label + ": vector table changed"
    msp, reset = struct.unpack_from("<II", cand, 0)
    assert msp == 0x20009688 and reset == 0x000263C1, (label, hex(msp), hex(reset))
    # Only page 0x2F may differ.
    diff_addrs = [BASE + i for i in range(len(stock)) if stock[i] != cand[i]]
    pages = sorted({a >> 12 for a in diff_addrs})
    assert pages == [0x2F], (label, pages)
    # All other complete pages byte-identical.
    for page in range(0x26, 0x36):
        if page == 0x2F:
            continue
        lo = (page << 12) - BASE
        hi = min(lo + 0x1000, STOCK_SIZE)
        assert cand[lo:hi] == stock[lo:hi], (label, hex(page))
    print(f"[{label}] size={len(cand)} (0x{len(cand):x}) base=0x{BASE:x}")
    print(f"[{label}] sha256={sha256(cand)}")
    print(f"[{label}] crc32=0x{zlib.crc32(cand) & 0xFFFFFFFF:08x} "
          f"(stock 0x{STOCK_CRC32:08x})")
    print(f"[{label}] changed pages: {[hex(p) for p in pages]} "
          f"({len(diff_addrs)} bytes)")
    for a in diff_addrs:
        off = a - BASE
        print(f"    {a:06x}: {stock[off]:02x} -> {cand[off]:02x}")
    # Confirm the revision instruction still decodes as movs r3,#0x75:
    # Thumb MOVS r3,#imm8 is halfword 0x2300 | imm8 => bytes imm8, 0x23.
    low, high = cand[REV_INSN_OFF], cand[REV_INSN_OFF + 1]
    assert (low, high) == (REV_NEW_BYTE, 0x23), (hex(low), hex(high))
    assert struct.unpack_from("<H", cand, REV_INSN_OFF)[0] == (
        0x2300 | REV_NEW_BYTE)
    print(f"[{label}] DIS revision immediate: 0x{REV_OLD_BYTE:02x} -> "
          f"0x{REV_NEW_BYTE:02x} => BLE DIS Firmware Revision "
          f"'0.116' -> '0.117'")


def main() -> int:
    with open(STOCK, "rb") as fh:
        stock = fh.read()
    assert len(stock) == STOCK_SIZE, len(stock)
    assert sha256(stock) == STOCK_SHA256, sha256(stock)
    assert (zlib.crc32(stock) & 0xFFFFFFFF) == STOCK_CRC32
    page_end = (PAGE_2F_START + PAGE_2F_SIZE) - BASE
    assert (zlib.crc32(stock[:page_end]) & 0xFFFFFFFF) == PAGE_2F_CUM_CRC32

    print("stock image:", STOCK)
    print(f"stock sha256={STOCK_SHA256}")
    print(f"stock crc32=0x{STOCK_CRC32:08x} "
          f"page-2F cumulative crc32=0x{PAGE_2F_CUM_CRC32:08x}")

    # 1) Minimal two-byte revision observation patch.
    minimal = bytearray(stock)
    assert minimal[REV_INSN_OFF] == REV_OLD_BYTE
    assert minimal[REV_INSN_OFF + 1] == 0x23
    minimal[REV_INSN_OFF] = REV_NEW_BYTE
    minimal = bytes(minimal)
    verify_common(stock, minimal, "minimal")
    os.makedirs(BUILDS, exist_ok=True)
    with open(OUT_MIN, "wb") as fh:
        fh.write(minimal)
    print("wrote", OUT_MIN)

    # 2) CRC32-preserving candidate (same observable revision patch plus four
    #    padding correction bytes in page 0x2F).
    corr_pos = [a - BASE for a in CORRECTION_ADDRS]
    corr = solve_crc_correction(stock, minimal, corr_pos)
    crc_cand = bytearray(minimal)
    for pos, val in zip(corr_pos, corr):
        assert crc_cand[pos] == 0
        crc_cand[pos] = val
    crc_cand = bytes(crc_cand)
    assert (zlib.crc32(crc_cand) & 0xFFFFFFFF) == STOCK_CRC32, (
        hex(zlib.crc32(crc_cand) & 0xFFFFFFFF))
    verify_common(stock, crc_cand, "crc_preserving")
    print("correction bytes:",
          ", ".join(f"0x{BASE + p:06x}=0x{v:02x}"
                    for p, v in zip(corr_pos, corr)))
    with open(OUT_CRC, "wb") as fh:
        fh.write(crc_cand)
    print("wrote", OUT_CRC)
    print("CRC32-preserving check: STOCK == CANDIDATE = "
          f"0x{STOCK_CRC32:08x}")
    print("ALL BUILD CHECKS PASSED")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
