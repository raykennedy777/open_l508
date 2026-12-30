#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Offline builder for the L508 nRF52832 v2 retained-membership candidate.

STRICTLY OFFLINE. No BLE, hardware, SWD or live device is accessed.

V2 differs from v1:
  * All code lives in a separate appended 4 KiB page 0x36 at 0x36000.
    The stock active vector table (page 0x26) is completely untouched.
  * App image changes only pages 0x2C (hooks), 0x2D (hooks), 0x2F (four
    CRC32 correction bytes in unreferenced alignment padding). App size
    stays 63196 bytes and CRC32 stays stock 0x1c4c60e0.
  * Full lifecycle logic: accepted-sequence tracking separate from L+0x0F;
    strict save checks (live index, page-0x21 index, count, ID/type mirror,
    expected shared-channel open state 3); custom restore that rebuilds
    fields/status/shared channel without stock 0x2CAEC's unsolicited
    page-0x12 response; record invalidation on disconnect/button-off/user
    reset/failed restore/sleep without valid membership.

Outputs:
  builds/nrf_membership_v2_l508.bin      63196-byte app image (pages 0x26..0x35)
  builds/nrf_membership_v2_page36.bin    4096-byte code page 0x36 image
  builds/v2_pages/page_2c.bin            4096-byte full page image
  builds/v2_pages/page_2d.bin
  builds/v2_pages/page_2f.bin
  builds/v2_pages/page_36.bin
  builds/nrf_membership_v2_manifest.json page/write manifest for the installer

Usage:
    .venv-emu/bin/python tools/build_nrf_membership_v2.py
"""
from __future__ import annotations

import hashlib
import json
import os
import struct
import subprocess
import tempfile
import zlib

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TOOLS = os.path.join(ROOT, "tools")
STOCK = os.path.join(ROOT, "stock_firmware", "nrf52",
                     "L508_NRF52832_S313_APP.bin")
BUILDS = os.path.join(ROOT, "builds")
PAGES_DIR = os.path.join(BUILDS, "v2_pages")
OUT_APP = os.path.join(BUILDS, "nrf_membership_v2_l508.bin")
OUT_PAGE36 = os.path.join(BUILDS, "nrf_membership_v2_page36.bin")
OUT_MANIFEST = os.path.join(BUILDS, "nrf_membership_v2_manifest.json")

BASE = 0x26000
STOCK_SIZE = 63196
STOCK_SHA256 = (
    "e3b1161bb37e53262ef745346682d483b72cb7ab0d401af3ee24c4a4823d356d"
)
STOCK_CRC32 = 0x1C4C60E0

FAR_ADDR = 0x36000
FAR_SIZE = 0x1000

HOOKS = [
    (0x2C514, bytes.fromhex("01f0caf8"), "restore_hook",
     "boot before 0x2D6AC: bl 0x2D6AC -> restore + bl 0x2D6AC"),
    (0x2C816, bytes.fromhex("bff34f8f"), "reset_hook",
     "BLE W0x13 user reset: dsb sy -> invalidate + dsb sy"),
    (0x2C8E8, bytes.fromhex("0b7b002b"), "disconnect_hook",
     "page 0x20 handler: invalidate + reproduce ldrb/cmp"),
    (0x2CA5A, bytes.fromhex("01f0d1fa"), "accepted_seq_hook",
     "accepted page 0x22 supported mode: track accepted seq"),
    (0x2CAEE, bytes.fromhex("90f84810"), "connect_seq_hook",
     "accepted page 0x21 connect: track connect seq"),
    (0x2D874, bytes.fromhex("bff34f8f"), "wake_hook",
     "wake reset: state 4 marker 1->2 + dsb sy"),
    (0x2D8B8, bytes.fromhex("05f0b6ff"), "buttonoff_then_shutdown",
     "button-off transition: invalidate + shutdown"),
    (0x2D8D2, bytes.fromhex("05f0a9ff"), "save_then_shutdown",
     "auto-sleep entry: save membership + shutdown"),
]

CORRECTION_ADDRS = [0x2F7C6, 0x2F7C7, 0x2FE76, 0x2FE77]
WRITE_PAGES = [0x36, 0x2C, 0x2D, 0x2F]


def sha256(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def encode_bl(addr: int, target: int) -> bytes:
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
        if s["name"] == ".text.far":
            out_secs[s["name"]] = {
                "addr": s["addr"],
                "data": data[s["offset"]:s["offset"] + s["size"]],
            }
    syms = {}
    for s in secs:
        if s["type"] != 2:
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
    src = os.path.join(TOOLS, "nrf_membership_v2_far.S")
    obj = os.path.join(tmpdir, "far.o")
    subprocess.run([
        "clang", "--target=armv7m-none-eabi", "-mcpu=cortex-m4",
        "-mthumb", "-c", src, "-o", obj,
    ], check=True)
    script = os.path.join(tmpdir, "link.ld")
    with open(script, "w") as fh:
        fh.write(
            f"ENTRY(save_then_shutdown)\nSECTIONS {{\n"
            f"  . = {FAR_ADDR:#x};\n"
            "  .text.far : { *(.text.far) }\n"
            "  /DISCARD/ : { *(.ARM.attributes) *(.comment) *(.note*) }\n"
            "}\n")
    elf = os.path.join(tmpdir, "far.elf")
    subprocess.run([
        "ld.lld", "-T", script,
        "--defsym=shutdown_33828=0x33828",
        "--defsym=apply_mode_2e000=0x2e000",
        "--defsym=boot_cont_2d6ac=0x2d6ac",
        "--defsym=open_main_2cb78=0x2cb78",
        "--defsym=open_secondary_2cc34=0x2cc34",
        "--defsym=sdh_disable_313ac=0x313ac",
        "--defsym=block_copy_26464=0x26464",
        "-o", elf, obj,
    ], check=True)
    return parse_elf(elf)


def solve_crc_correction(stock: bytes, patched: bytes,
                         positions: list[int]) -> bytes:
    assert len(positions) == 4
    for p in positions:
        assert stock[p] == 0 and patched[p] == 0, hex(BASE + p)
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
    assert len(stock) == STOCK_SIZE
    assert sha256(stock) == STOCK_SHA256
    assert (zlib.crc32(stock) & 0xFFFFFFFF) == STOCK_CRC32
    print("stock sha256=", STOCK_SHA256)
    print(f"stock crc32=0x{STOCK_CRC32:08x} size={STOCK_SIZE}")

    for site, orig, _, label in HOOKS:
        got = stock[site - BASE:site - BASE + len(orig)]
        assert got == orig, (hex(site), got.hex(), orig.hex(), label)
    for addr in CORRECTION_ADDRS:
        assert stock[addr - BASE] == 0, hex(addr)

    with tempfile.TemporaryDirectory() as tmpdir:
        secs, syms = assemble(tmpdir)
    assert ".text.far" in secs
    far = secs[".text.far"]
    assert far["addr"] == FAR_ADDR, hex(far["addr"])
    assert 0 < len(far["data"]) <= FAR_SIZE, len(far["data"])
    print(f"far cave: addr=0x{FAR_ADDR:06x} size={len(far['data'])} / {FAR_SIZE}")
    needed = ("save_then_shutdown", "buttonoff_then_shutdown",
              "disconnect_hook", "reset_hook", "wake_hook",
              "accepted_seq_hook", "connect_seq_hook", "restore_hook",
              "installer_entry", "patch_table", "invalidate", "crc32")
    for sym in needed:
        assert sym in syms, sym
        print(f"  symbol {sym} = 0x{syms[sym]:06x}")

    patched = bytearray(stock)
    for site, orig, target_sym, label in HOOKS:
        target = syms[target_sym]
        bl = encode_bl(site, target)
        patched[site - BASE:site - BASE + 4] = bl
        print(f"hook 0x{site:06x}: {orig.hex()} -> {bl.hex()} "
              f"(bl 0x{target:06x}) {label}")
    patched = bytes(patched)

    corr_pos = [a - BASE for a in CORRECTION_ADDRS]
    corr = solve_crc_correction(stock, patched, corr_pos)
    app = bytearray(patched)
    for p, v in zip(corr_pos, corr):
        assert app[p] == 0
        app[p] = v
    app = bytes(app)
    assert len(app) == STOCK_SIZE
    assert (zlib.crc32(app) & 0xFFFFFFFF) == STOCK_CRC32
    # Active vector table and first 0x100 bytes untouched.
    assert app[:0x100] == stock[:0x100]
    diff = [BASE + i for i in range(STOCK_SIZE) if stock[i] != app[i]]
    pages = sorted({a >> 12 for a in diff})
    assert pages == [0x2C, 0x2D, 0x2F], [hex(p) for p in pages]
    print("CRC32 corrections:",
          ", ".join(f"0x{BASE + p:06x}=0x{v:02x}"
                    for p, v in zip(corr_pos, corr)))
    print(f"app sha256={sha256(app)} crc32=0x{zlib.crc32(app) & 0xFFFFFFFF:08x} "
          f"diff_bytes={len(diff)} pages={[hex(p) for p in pages]}")
    print("vector table / first 0x100: identical to stock")

    # Build 108-byte patch table for installer_entry.
    entries_by_page = {0x2C000: [], 0x2D000: [], 0x2F000: []}
    for site, orig, target_sym, label in HOOKS:
        target = syms[target_sym]
        bl = encode_bl(site, target)
        page = site & ~0xFFF
        entries_by_page[page].append(
            (site & 0xFFF, 4, int.from_bytes(bl, "little")))
    entries_by_page[0x2F000].append(
        (0x7C6, 2, corr[0] | (corr[1] << 8)))
    entries_by_page[0x2F000].append(
        (0xE76, 2, corr[2] | (corr[3] << 8)))
    table = bytearray()
    pages_order = [0x2C000, 0x2D000, 0x2F000]
    table += struct.pack("<I", len(pages_order))
    # Interleaved layout expected by installer_entry:
    #   u32 page_count, then per page {u32 addr, u32 nentries, entries...}
    for p in pages_order:
        table += struct.pack("<II", p, len(entries_by_page[p]))
        for off, ln, val in entries_by_page[p]:
            table += struct.pack("<HHI", off, ln, val)
    assert len(table) == 108, len(table)
    page36 = bytearray(b"\xff" * FAR_SIZE)
    page36[:len(far["data"])] = far["data"]
    table_off = syms["patch_table"] - FAR_ADDR
    assert 0 <= table_off and table_off + len(table) <= FAR_SIZE
    page36[table_off:table_off + len(table)] = table
    page36 = bytes(page36)
    print(f"page36 sha256={sha256(page36)} code_bytes={len(far['data'])}")
    print(f"installer_entry=0x{syms['installer_entry']:06x} "
          f"patch_table=0x{syms['patch_table']:06x}")

    os.makedirs(BUILDS, exist_ok=True)
    os.makedirs(PAGES_DIR, exist_ok=True)
    with open(OUT_APP, "wb") as fh:
        fh.write(app)
    with open(OUT_PAGE36, "wb") as fh:
        fh.write(page36)
    print("wrote", OUT_APP)
    print("wrote", OUT_PAGE36)

    page_images = {}
    for page in WRITE_PAGES:
        addr = page << 12
        if page == 0x36:
            data = page36
        else:
            off = addr - BASE
            data = app[off:off + 0x1000]
            assert len(data) == 0x1000
        path = os.path.join(PAGES_DIR, f"page_{page:02x}.bin")
        with open(path, "wb") as fh:
            fh.write(data)
        page_images[page] = {
            "page": f"0x{page:02x}",
            "addr": f"0x{addr:06x}",
            "size": 0x1000,
            "file": os.path.relpath(path, ROOT),
            "sha256": sha256(data),
            "crc32": f"0x{zlib.crc32(data) & 0xFFFFFFFF:08x}",
            "inside_app_crc": page != 0x36,
        }
        print(f"page 0x{page:02x}: addr=0x{addr:06x} sha256={sha256(data)}")

    manifest = {
        "format": "l508-nrf-membership-v2",
        "base": "0x26000",
        "app_size": STOCK_SIZE,
        "stock": {
            "file": os.path.relpath(STOCK, ROOT),
            "sha256": STOCK_SHA256,
            "crc32": f"0x{STOCK_CRC32:08x}",
        },
        "app_image": {
            "file": os.path.relpath(OUT_APP, ROOT),
            "size": STOCK_SIZE,
            "sha256": sha256(app),
            "crc32": f"0x{zlib.crc32(app) & 0xFFFFFFFF:08x}",
            "changed_pages": [f"0x{p:02x}" for p in pages],
        },
        "code_page": {
            "page": "0x36",
            "addr": "0x36000",
            "file": os.path.relpath(OUT_PAGE36, ROOT),
            "size": 0x1000,
            "sha256": sha256(page36),
            "crc32": f"0x{zlib.crc32(page36) & 0xFFFFFFFF:08x}",
            "inside_app_crc": False,
            "installer_entry": f"0x{syms['installer_entry']:06x}",
            "patch_table": f"0x{syms['patch_table']:06x}",
        },
        "write_pages": [page_images[p] for p in WRITE_PAGES],
        "write_order": [f"0x{p:02x}" for p in WRITE_PAGES],
        "notes": [
            "All four pages must be written in one session before reset.",
            "Bootloader CRC covers only app_size bytes (pages 0x26..0x35); "
            "page 0x36 is a separate appended code page outside that range.",
            "Page 0x2F changes only four unreferenced padding bytes for CRC32.",
        ],
    }
    with open(OUT_MANIFEST, "w") as fh:
        json.dump(manifest, fh, indent=2, sort_keys=True)
        fh.write("\n")
    print("wrote", OUT_MANIFEST)
    print("ALL V2 BUILD CHECKS PASSED")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
