#!/usr/bin/env python3
"""Pure-Python wire request builders for the v2 offline-verified install plan.

No BLE, hardware, or Unicorn imports here; used by both the offline installer
model (tools/poc_nrf_v2_install.py) and the live staging frontend
(tools/live_v2_stage.py). The request layout matches the offline-proven
Q 0x22/Q 0x26 chain builder in tools/poc_nrf_flash_chain.py.
"""
from __future__ import annotations
import struct

DATA_AREA = 0x20006804
CHAIN_OFF = 0x24
K_LR = 0x20
STAGE2_SRC = DATA_AREA + K_LR - 0x109   # 0x2000671b
TABLE_OFF = 0x04
TABLE_PTR = DATA_AREA + TABLE_OFF
F_STACKCOPY = 0x0002E30C
G_POP = 0x0002EFCE
G_CALL_STUB_R3 = 0x000328A0
G_CALL_STUB_R2 = 0x0002B184
BLOCK_COPY = 0x00026464
G_STORE32 = 0x000284F6
F_SDH_DISABLE = 0x000313AC
SVC_FLASH_ERASE = 0x00032E6E
SVC_FLASH_WRITE = 0x00032E64
RESET_AFTER_STORE = 0x0002C82C
MAX_WIRE = 248
SCRATCH = 0x2000A000
PAGE36_ADDR = 0x36000
Q22_PRIME = bytes.fromhex("51 22 05 00 01 13 68")
Q22_R4 = 0x20006813
Q22_LR = 0x000294DF


def pack_request(chain_words):
    req = bytearray(0xFE)
    req[0:11] = bytes((0x51, 0x26, 0x0B, 0x01, 0x01, 0x33,
                       0x00, 0x00, 0x01, 0x00, 0x01))

    def data(off, blob):
        req[11 + off:11 + off + len(blob)] = blob

    chain_bytes = struct.pack("<%dI" % len(chain_words), *chain_words)
    if CHAIN_OFF + len(chain_bytes) > 243:
        raise AssertionError("chain overflow")
    data(CHAIN_OFF, chain_bytes)
    last = CHAIN_OFF + len(chain_bytes) - 1
    stage2_len = last + (DATA_AREA - STAGE2_SRC) + 1
    data(TABLE_OFF, struct.pack("<I", F_STACKCOPY | 1))
    data(TABLE_OFF + 4, struct.pack("<H", stage2_len))
    data(0x0F, b"\x00")
    data(0x10, b"\x01")
    data(0x11, b"\x00\x00")
    data(0x17, struct.pack("<I", TABLE_PTR))
    data(0x1B, struct.pack("<I", STAGE2_SRC))
    data(0x20, struct.pack("<I", G_POP | 1))
    wire = 11 + last + 1
    assert wire <= MAX_WIRE, wire
    return bytes(req[:wire]), wire, stage2_len, last


def build_patch32_request(page_addr, offset, value32):
    words = []

    def w(*v):
        words.extend(x & 0xFFFFFFFF for x in v)

    def emit_call_r3(target, r0=0, r1=0, r2=0):
        w(r0, r1, r2, target | 1, 0, G_CALL_STUB_R3 | 1)
        w(0, 0, G_POP | 1)

    def emit_call_r2(target):
        w(0, 0, target | 1, 0, 0, G_CALL_STUB_R2 | 1)
        w(0, G_POP | 1)

    def emit_svc(site, r0, r1, r2, frame_pc):
        w(r0, r1, r2, 0, DATA_AREA, site | 1)
        w(0, 0, 0, 0, 0, frame_pc | 1)

    emit_call_r3(BLOCK_COPY, SCRATCH, page_addr, 0x1000)
    w(value32, SCRATCH + offset, 0, 0, 0, G_STORE32 | 1)
    emit_call_r2(F_SDH_DISABLE)
    emit_svc(SVC_FLASH_ERASE, page_addr >> 12, 0, 0, G_POP | 1)
    emit_svc(SVC_FLASH_WRITE, page_addr, SCRATCH, 0x400, RESET_AFTER_STORE | 1)
    assert len(words) == 47, len(words)
    return pack_request(words)


def build_jump_request(entry, expected_crc):
    """Final jump chain: r0=expected page-0x36 CRC32, PC=installer_entry."""
    words = [expected_crc & 0xFFFFFFFF, 0, 0, 0, 0, entry | 1]
    return pack_request(words)


def page36_session_words(page36_bytes):
    """Return ordered list of (offset, word32) for all non-0xFFFFFFFF words."""
    out = []
    for off in range(0, 0x1000, 4):
        word = struct.unpack_from("<I", page36_bytes, off)[0]
        if word != 0xFFFFFFFF:
            out.append((off, word))
    return out
