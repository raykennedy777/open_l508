#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Offline reproducible builder for the L508 nRF52832 retained-membership patch.

STRICTLY OFFLINE: reads only the pinned stock image and local assembly
sources; writes candidate images under builds/. No BLE, hardware, or live
device is accessed.

What the patch does (stock app 0.116, base 0x26000, size 63196, CRC32
0x1c4c60e0):

  * At automatic sleep entry (0x2D8CA -> 0x33828 hook at 0x2D8D2) saves a
    versioned, length-checked, CRC32-protected 20-byte membership record to
    retained RAM 0x20009700, but only while a live accepted light assignment
    exists (live index 1..5, which stock sets only from an accepted page
    0x21 and clears on disconnect/teardown, and count 0..4).
  * On motion/short-press wake (0x2D874 reset sequence) flips the one-shot
    marker 1 -> 2 only when the power state is sleep (4).
  * On boot after channel configuration, before ordinary opens/traffic
    (0x2C514 hook, after init and before 0x2D6AC) validates magic/version/length/
    marker/index/count/CRC, consumes the record before publication, restores
    L+0x48..0x4E and L+0x0F/L+0x01, and calls the stock page-0x21 handler
    0x2CAEC to rebuild the shared channel (ch3 main, ch2 secondary).
  * Invalidates the record on inbound page 0x20 disconnect (0x2C8E8 hook),
    BLE W 0x13 user reset (0x2C816 hook), button-off transition (0x2D8B8
    hook), and on every failed restore or sleep without valid membership.

Code placement (all inside the stock 63196-byte image):
  * 0x2601C..0x2602B (16 B) - invalidate(), uses reserved Cortex-M4 vector
    slots vec 7..10 (zero in stock, never active on nRF52832).
  * 0x260B8..0x260BF (8 B) - reset_hook(), uses stock-zero vector slots
    vec 46..47 (no handler in stock; never enabled by app).
  * 0x260DC..0x261FB (288 B) - main cave: reserved vector slots vec 55..63
    plus stock zero padding before runtime_start at 0x26200.
  * 0x261FC..0x261FF (4 B) - CRC32 correction slots (zero, unused tail).
  Only pages 0x26, 0x2C and 0x2D are modified.

CRC32 preservation:
  Same standard nRF5-SDK / zlib CRC-32 as the stock image (0x1c4c60e0).
  Four zero bytes in the cave tail 0x261FC..0x261FF are solved over GF(2)
  to restore the stock CRC after all patch changes. Page 0x2F stays stock.

Outputs:
  builds/nrf_membership_patch_l508.bin      patched, natural CRC32
  builds/nrf_membership_patch_crc_l508.bin  patched + CRC32 correction
                                            (CRC32 == stock 0x1c4c60e0)

Usage:
    .venv-emu/bin/python tools/build_nrf_membership_patch.py

Requires clang (ARMv7-M Thumb assembler) and ld.lld on PATH (both present
on the analysis host). The assembly sources live next to this script:
tools/nrf_membership_patch_main.S, ..._inv.S, ..._rst.S.
"""
from __future__ import annotations

import hashlib
import os
import shutil
import struct
import subprocess
import tempfile
import zlib

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TOOLS = os.path.join(ROOT, "tools")
STOCK = os.path.join(ROOT, "stock_firmware", "nrf52",
                     "L508_NRF52832_S313_APP.bin")
BUILDS = os.path.join(ROOT, "builds")
OUT_PATCH = os.path.join(BUILDS, "nrf_membership_patch_l508.bin")
OUT_CRC = os.path.join(BUILDS, "nrf_membership_patch_crc_l508.bin")

BASE = 0x26000
STOCK_SIZE = 63196
STOCK_SHA256 = (
    "e3b1161bb37e53262ef745346682d483b72cb7ab0d401af3ee24c4a4823d356d"
)
STOCK_CRC32 = 0x1C4C60E0

# Layout constraints (verified against stock zero bytes in verify input).
INV_ADDR, INV_MAX = 0x2601C, 16          # reserved vec 7..10: 0x2601C..0x2602B
RST_ADDR, RST_MAX = 0x260B8, 8           # stock-zero vec 46..47: 0x260B8..0x260BF
MAIN_ADDR, MAIN_MAX = 0x260DC, 288       # vec55..63 + pad; 0x261FC..FF CRC

# Hook sites and exact stock bytes replaced.
HOOKS = [
    # (site, stock_bytes, target_symbol, description)
    (0x2D8D2, bytes.fromhex("05f0a9ff"), "save_then_shutdown",
     "auto-sleep entry 0x2D8CA: bl 0x33828 -> save + shutdown"),
    (0x2D8B8, bytes.fromhex("05f0b6ff"), "buttonoff_then_shutdown",
     "button-off 0x2D8B0: bl 0x33828 -> invalidate + shutdown"),
    (0x2C8E8, bytes.fromhex("0b7b002b"), "disconnect_hook",
     "page 0x20 handler 0x2C8E4: ldrb+cmp -> invalidate + ldrb/cmp"),
    (0x2C816, bytes.fromhex("bff34f8f"), "reset_hook",
     "BLE W0x13 user reset: dsb sy -> invalidate + dsb sy"),
    (0x2D874, bytes.fromhex("bff34f8f"), "wake_hook",
     "wake reset: dsb sy -> mark wake (state 4) + dsb sy"),
    (0x2C514, bytes.fromhex("01f0caf8"), "restore_hook",
     "boot before 0x2D6AC: bl 0x2D6AC -> restore + bl 0x2D6AC"),
]

# Four zero, unused tail bytes of the main cave (verified zero in stock).
CORRECTION_ADDRS = [0x261FC, 0x261FD, 0x261FE, 0x261FF]


def sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def encode_bl(addr: int, target: int) -> bytes:
    """Thumb-2 BL encoding. addr = instruction address, target = even addr."""
    assert addr % 2 == 0 and target % 2 == 0
    off = target - (addr + 4)
    assert -(1 << 24) <= off < (1 << 24), (hex(addr), hex(target), off)
    S = (off >> 24) & 1
    I1 = (off >> 23) & 1
    I2 = (off >> 22) & 1
    J1 = ((~I1) & 1) ^ S
    J2 = ((~I2) & 1) ^ S
    imm10 = (off >> 12) & 0x3FF
    imm11 = (off >> 1) & 0x7FF
    hw1 = 0xF000 | (S << 10) | imm10
    hw2 = 0xD000 | (J1 << 13) | (J2 << 11) | imm11
    return struct.pack("<HH", hw1, hw2)


def parse_elf(path: str):
    """Minimal ELF32 little-endian parser: sections + symbols."""
    data = open(path, "rb").read()
    assert data[:4] == b"\x7fELF" and data[4] == 1 and data[5] == 1
    e_shoff = struct.unpack_from("<I", data, 0x20)[0]
    e_shentsize, e_shnum, e_shstrndx = struct.unpack_from("<HHH", data, 0x2E)
    secs = []
    for i in range(e_shnum):
        off = e_shoff + i * e_shentsize
        fields = struct.unpack_from("<IIIIIIIIII", data, off)
        secs.append({
            "name_off": fields[0], "type": fields[1], "flags": fields[2],
            "addr": fields[3], "offset": fields[4], "size": fields[5],
            "link": fields[6], "info": fields[7], "align": fields[8],
            "entsize": fields[9],
        })
    shstr = data[secs[e_shstrndx]["offset"]:
                 secs[e_shstrndx]["offset"] + secs[e_shstrndx]["size"]]

    def cstr(buf, off):
        end = buf.index(b"\0", off)
        return buf[off:end].decode()

    for s in secs:
        s["name"] = cstr(shstr, s["name_off"])
    out_secs = {}
    for s in secs:
        if s["name"].startswith(".text."):
            out_secs[s["name"]] = {
                "addr": s["addr"],
                "data": data[s["offset"]:s["offset"] + s["size"]],
            }
    syms = {}
    for s in secs:
        if s["type"] != 2:  # SHT_SYMTAB
            continue
        strtab = secs[s["link"]]
        strings = data[strtab["offset"]:strtab["offset"] + strtab["size"]]
        for j in range(s["size"] // s["entsize"]):
            off = s["offset"] + j * s["entsize"]
            st_name, st_value, st_size, st_info, st_other, st_shndx = (
                struct.unpack_from("<IIIBBH", data, off))
            if st_name:
                syms[cstr(strings, st_name)] = st_value & ~1
    return out_secs, syms


def assemble(tmpdir: str):
    sources = {
        ".text.inv": "nrf_membership_patch_inv.S",
        ".text.main": "nrf_membership_patch_main.S",
        ".text.rst": "nrf_membership_patch_rst.S",
    }
    objs = []
    for section, src in sources.items():
        obj = os.path.join(tmpdir, src.replace(".S", ".o"))
        subprocess.run([
            "clang", "--target=armv7m-none-eabi", "-mcpu=cortex-m4",
            "-mthumb", "-c", os.path.join(TOOLS, src), "-o", obj,
        ], check=True)
        objs.append(obj)
    script = os.path.join(tmpdir, "link.ld")
    layout = sorted([
        (INV_ADDR, ".text.inv", ".text.inv"),
        (RST_ADDR, ".text.rst", ".text.rst"),
        (MAIN_ADDR, ".text.main", ".text.main"),
    ])
    with open(script, "w") as fh:
        fh.write(
            "ENTRY(save_then_shutdown)\nSECTIONS {\n")
        for addr, name, pattern in layout:
            fh.write(f"  . = {addr:#x};\n"
                     f"  {name} : {{ *({pattern}) }}\n")
        fh.write("  /DISCARD/ : { *(.ARM.attributes) *(.comment) "
                 "*(.note*) }\n}\n")
    elf = os.path.join(tmpdir, "patch.elf")
    subprocess.run([
        "ld.lld", "-T", script,
        "--defsym=shutdown_33828=0x33828",
        "--defsym=connect_2caec=0x2caec",
        "--defsym=boot_cont_2d6ac=0x2d6ac",
        "-o", elf, *objs,
    ], check=True)
    return parse_elf(elf)


def verify_sections(secs, syms):
    expected = {
        ".text.inv": (INV_ADDR, INV_MAX),
        ".text.rst": (RST_ADDR, RST_MAX),
        ".text.main": (MAIN_ADDR, MAIN_MAX),
    }
    for name, (addr, max_size) in expected.items():
        assert name in secs, name
        sec = secs[name]
        assert sec["addr"] == addr, (name, hex(sec["addr"]), hex(addr))
        assert 0 < len(sec["data"]) <= max_size, (
            name, len(sec["data"]), max_size)
        print(f"cave {name}: addr=0x{addr:06x} size={len(sec['data'])} "
              f"(max {max_size})")
    for sym in ("save_then_shutdown", "buttonoff_then_shutdown",
                "disconnect_hook", "wake_hook", "restore_hook",
                "reset_hook", "invalidate", "crc32"):
        assert sym in syms, sym
        print(f"  symbol {sym} = 0x{syms[sym]:06x}")


def solve_crc_correction(stock: bytes, patched: bytes,
                         positions: list[int]) -> bytes:
    """Solve 4 byte corrections so standard zlib CRC32 equals stock."""
    assert len(positions) == 4
    for p in positions:
        assert stock[p] == 0 and patched[p] == 0, (
            "correction slot must be zero: 0x%x" % (BASE + p))
    target = (zlib.crc32(stock) & 0xFFFFFFFF) ^ (
        zlib.crc32(patched) & 0xFFFFFFFF)
    cols = []
    for bit in range(32):
        trial = bytearray(patched)
        trial[positions[bit // 8]] ^= 1 << (bit % 8)
        delta = (zlib.crc32(trial) & 0xFFFFFFFF) ^ (
            zlib.crc32(patched) & 0xFFFFFFFF)
        cols.append(delta)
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
        raise RuntimeError("no CRC32 correction solution")
    corr = bytearray(4)
    for i in range(32):
        if (mask >> i) & 1:
            corr[i // 8] ^= 1 << (i % 8)
    return bytes(corr)


def main() -> int:
    stock = open(STOCK, "rb").read()
    assert len(stock) == STOCK_SIZE, len(stock)
    assert sha256(stock) == STOCK_SHA256, sha256(stock)
    assert (zlib.crc32(stock) & 0xFFFFFFFF) == STOCK_CRC32
    print("stock:", STOCK)
    print(f"stock sha256={STOCK_SHA256}")
    print(f"stock crc32=0x{STOCK_CRC32:08x} size={STOCK_SIZE}")

    # Verify stock region preconditions (all cave bytes zero, hooks exact).
    for addr, size, label in (
            (INV_ADDR, INV_MAX, "inv cave"),
            (RST_ADDR, RST_MAX, "rst cave"),
            (MAIN_ADDR, MAIN_MAX, "main cave")):
        region = stock[addr - BASE:addr - BASE + size]
        assert region == bytes(size), (
            f"{label} not zero in stock at 0x{addr:06x}")
    for site, orig, _, label in HOOKS:
        got = stock[site - BASE:site - BASE + len(orig)]
        assert got == orig, (hex(site), got.hex(), orig.hex(), label)
    for addr in CORRECTION_ADDRS:
        assert stock[addr - BASE] == 0, hex(addr)
    # Active vector words (all nonzero stock entries) must stay fixed.
    vec_words = [struct.unpack_from("<I", stock, i * 4)[0]
                 for i in range(64)]

    with tempfile.TemporaryDirectory() as tmpdir:
        secs, syms = assemble(tmpdir)
    verify_sections(secs, syms)

    patched = bytearray(stock)
    # Place cave sections.
    for name, sec in secs.items():
        off = sec["addr"] - BASE
        patched[off:off + len(sec["data"])] = sec["data"]
    # Patch hooks with BL to ELF symbol addresses.
    for site, orig, target_sym, label in HOOKS:
        target = syms[target_sym]
        bl = encode_bl(site, target)
        off = site - BASE
        patched[off:off + 4] = bl
        print(f"hook 0x{site:06x}: {orig.hex()} -> {bl.hex()} "
              f"(bl 0x{target:06x})  {label}")
    patched = bytes(patched)

    # Verify reserved-only vector table overwrite: every nonzero stock vector
    # word is unchanged, and only known zero reserved slots may change.
    new_vec_words = [struct.unpack_from("<I", patched, i * 4)[0]
                     for i in range(64)]
    changed_vec = [i for i, (a, b) in enumerate(zip(vec_words, new_vec_words))
                   if a != b]
    assert all(vec_words[i] == 0 for i in changed_vec), (
        "active vector changed:",
        [(i, hex(vec_words[i]), hex(new_vec_words[i])) for i in changed_vec])
    allowed_reserved = (set(range(7, 11)) | {46, 47} | set(range(55, 64)))
    assert set(changed_vec) <= allowed_reserved, changed_vec
    print("reserved vector slots repurposed:",
          [f"vec{i}" for i in changed_vec])

    diff = [BASE + i for i in range(STOCK_SIZE)
            if stock[i] != patched[i]]
    pages = sorted({a >> 12 for a in diff})
    print(f"patched sha256={sha256(patched)} crc32="
          f"0x{zlib.crc32(patched) & 0xFFFFFFFF:08x}")
    print(f"changed bytes={len(diff)} across pages "
          f"{[hex(p) for p in pages]}")
    assert set(pages) <= {0x26, 0x2C, 0x2D}, pages
    assert len(patched) == STOCK_SIZE
    assert patched[:0x100] != stock[:0x100]  # reserved slots used

    os.makedirs(BUILDS, exist_ok=True)
    with open(OUT_PATCH, "wb") as fh:
        fh.write(patched)
    print("wrote", OUT_PATCH)

    # CRC32-preserving variant.
    corr_pos = [a - BASE for a in CORRECTION_ADDRS]
    corr = solve_crc_correction(stock, patched, corr_pos)
    crc_cand = bytearray(patched)
    for p, v in zip(corr_pos, corr):
        assert crc_cand[p] == 0
        crc_cand[p] = v
    crc_cand = bytes(crc_cand)
    assert (zlib.crc32(crc_cand) & 0xFFFFFFFF) == STOCK_CRC32
    assert len(crc_cand) == STOCK_SIZE
    # Only expected pages changed; only correction bytes added in 0x2F.
    diff2 = [BASE + i for i in range(STOCK_SIZE)
             if stock[i] != crc_cand[i]]
    pages2 = sorted({a >> 12 for a in diff2})
    assert set(pages2) == {0x26, 0x2C, 0x2D}, pages2
    print("CRC32 correction bytes:",
          ", ".join(f"0x{BASE + p:06x}=0x{v:02x}"
                    for p, v in zip(corr_pos, corr)))
    print(f"crc-preserved sha256={sha256(crc_cand)} "
          f"crc32=0x{zlib.crc32(crc_cand) & 0xFFFFFFFF:08x}")
    with open(OUT_CRC, "wb") as fh:
        fh.write(crc_cand)
    print("wrote", OUT_CRC)
    print("ALL BUILD CHECKS PASSED")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
