#!/usr/bin/env python3
"""Offline MMCU packet builder, chunking planner, and AT32 image safety checker.

Strictly OFFLINE: this module never opens a BLE connection and never touches the
radar. It implements the wire formats verified from the nRF52832 app 0.116
(`decompilation/nrf52/L508.c`) and the Magene Utility 1.9.1 Dart snapshot
(`libapp.so`, 0x7d6fb0-0x7d9490).

Verified facts encoded here
---------------------------
* BLE CC03 (`8ce5cc03`) request layout: `51 <op> <u16_le len> <body...>`.
  `len` counts the body bytes (= total frame length - 4).
* AT32 node selector for Q 0x23..Q 0x29 is `01 33 00` (nRF `0x30430` requires
  byte4==0x01, byte5==0x33).
* Real command order (nRF `0x30280` -> `send_pending_request` table `0x3048c`):
    Q 0x23 -> MG 01 07  (AT32 app writes "TAGM" @0x08004800 and resets -> bootloader; AT 0x01 ack)
    Q 0x24 -> MG 02 07  (bootloader ready; AT 0x02 ack)
    Q 0x25 -> MG 03 0E  (file info: flag, total_packets_be16, file_size_be32; AT 0x03 ack)
    Q 0x26 -> MG 04     (file data: pkt_idx_be16, chunk_len_be16, bytes; AT 0x04 ack)
    Q 0x27 -> MG 05 07  (file done; CRC16 is *not* forwarded; AT 0x05 ack)
    Q 0x28 -> MG 06 07  (update result; AT 0x06 status)
    Q 0x29 -> MG 07 09  (confirm/erase TAGM; AT 0x07 status)
  The Dart app therefore sends Q 0x23 (enter bootloader) *first*, then Q 0x24.
* Q 0x26 `pkt_idx` is **1-based** (Dart loop counter i=0..N-1 sends i+1).
  chunk range = [i*chunk, min((i+1)*chunk, file_size)).
* chunk_size = min(240, floor((max_write_len - 11) / 4) * 4), where max_write_len
  is the BLE write payload budget (ATT MTU - 3). The resulting Q 0x26 frame is
  exactly 11 + chunk bytes, so it always fits one write. total_packets = ceil(size/chunk).
* No retry exists in the official app: each step waits for one Q notification
  (10 s timeout, 20 s for Q 0x29) and aborts on status != 0.
* The nRF rejects Q 0x2A/0x2B node-agnostically; FDS record 6 is an isolated
  24-bit value unrelated to firmware/boot.
"""
from __future__ import annotations

import argparse
import hashlib
import os
import struct
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
STOCK_AT32 = os.path.join(
    ROOT, "stock_firmware/at32/dfu_L508_Radar_AT32_M263_V0.112_overseas_online.bin"
)
STOCK_AT32_SHA256 = "60a02bd705312ff5bb5cbabd26582254384320d7a5d1799fb83a6cb6068c16a9"
STOCK_AT32_BASE = 0x08005000
STOCK_AT32_SIZE = 133128
AT32_NODE = bytes((0x01, 0x33, 0x00))


def crc16_ibm(data: bytes) -> int:
    """Reflected CRC-16/IBM (poly 0x8005 -> 0xA001, init 0x0000), Dart 0x7d8fbc."""
    crc = 0x0000
    for b in data:
        crc ^= b
        for _ in range(8):
            crc = ((crc >> 1) ^ 0xA001) if (crc & 1) else (crc >> 1)
    return crc & 0xFFFF


def chunk_size_for_write_len(max_write_len: int) -> int:
    """floor((max_write_len - 11) / 4) * 4, clamped <= 240 (nRF MG 04 240-byte buffer).

    `max_write_len` is the BLE write payload budget (= ATT MTU - 3).
    """
    if max_write_len <= 15:
        raise ValueError("BLE write payload too small")
    return max(4, min(240, ((max_write_len - 11) // 4) * 4))


def chunk_size_for_mtu(mtu: int) -> int:
    """Convenience wrapper: ATT MTU -> write payload budget (mtu - 3)."""
    return chunk_size_for_write_len(mtu - 3)


def total_packets(file_size: int, chunk_size: int) -> int:
    return (file_size + chunk_size - 1) // chunk_size


def _frame(op: int, body: bytes) -> bytes:
    return bytes((0x51, op)) + struct.pack("<H", len(body)) + body


def q23_start(extra5: bytes = b"\x00\x00\x00\x00\x00") -> bytes:
    """Enter AT32 bootloader (-> MG 01). nRF ignores the 5 trailing bytes."""
    if len(extra5) != 5:
        raise ValueError("extra5 must be exactly 5 bytes")
    return _frame(0x23, AT32_NODE + extra5)


def q24_ready() -> bytes:
    """Bootloader ready handshake (-> MG 02)."""
    return _frame(0x24, AT32_NODE)


def q25_file_info(
    file_size: int,
    chunk_size: int,
    *,
    fw_type: int = 0,
    ext_flag: int = 0,  # 0x00 = raw .bin (passed to MG 03 as `flag`)
    hw_ver: int = 1,
    fw_major: int = 0,
    fw_minor: int = 112,
) -> bytes:
    """FileInfo (-> MG 03). Only ext_flag, total_packets, file_size reach AT32."""
    n = total_packets(file_size, chunk_size)
    if n > 0xFFFF:
        raise ValueError("total_packets does not fit u16")
    body = (
        AT32_NODE
        + bytes((fw_type & 0xFF, ext_flag & 0xFF, hw_ver & 0xFF, fw_major & 0xFF))
        + struct.pack("<H", fw_minor & 0xFFFF)
        + struct.pack("<H", n)
        + struct.pack("<I", file_size & 0xFFFFFFFF)
    )
    assert len(body) == 15  # -> 19-byte frame
    return _frame(0x25, body)


def q26_file_data(pkt_idx: int, chunk: bytes) -> bytes:
    """FileData (-> MG 04). pkt_idx is 1-based; chunk <= 240 bytes."""
    if not (1 <= pkt_idx <= 0xFFFF):
        raise ValueError("pkt_idx is 1-based and must fit u16")
    if not (1 <= len(chunk) <= 240):
        raise ValueError("chunk length must be 1..240")
    body = AT32_NODE + struct.pack("<HH", pkt_idx, len(chunk)) + chunk
    return _frame(0x26, body)


def q27_file_done(crc16: int) -> bytes:
    """FileDone (-> MG 05). nRF drops the CRC16; kept for protocol fidelity."""
    return _frame(0x27, AT32_NODE + struct.pack("<H", crc16 & 0xFFFF))


def q28_update_result() -> bytes:
    """UpdateResult (-> MG 06)."""
    return _frame(0x28, AT32_NODE)


def q29_end(maj: int = 0, minor: int = 112, pad: int = 0) -> bytes:
    """Confirm (-> MG 07). AT32 app erases TAGM and checks version == (maj, minor).

    Stock 0.112 app expects (0, 0x70) and reports status 0 only on match.
    """
    return _frame(0x29, AT32_NODE + bytes((maj & 0xFF, minor & 0xFF, pad & 0xFF)))


def split_packets(data: bytes, chunk_size: int) -> list[tuple[int, bytes]]:
    """1-based (pkt_idx, chunk) list, matching Magene Utility's FileData loop."""
    out = []
    for i in range(0, len(data), chunk_size):
        out.append((i // chunk_size + 1, bytes(data[i : i + chunk_size])))
    return out


def parse_q_response(frame: bytes) -> dict:
    """Parse a CC03 Q notification: 51 <op> <u16_le len> <body...>.

    Body = echoed node(3) + status(1) + optional data; `status` is body[3].
    """
    if len(frame) < 8 or frame[0] != 0x51:
        raise ValueError("not a Q frame")
    op = frame[1]
    ln = struct.unpack_from("<H", frame, 2)[0]
    body = frame[4 : 4 + ln]
    status = body[3] if len(body) >= 4 else None
    return {"op": op, "len": ln, "status": status, "body": body}


# ----------------------------------------------------------------------------
# Offline AT32 image safety checks (for the sealed MMCU path)
# ----------------------------------------------------------------------------
def check_at32_image(path: str) -> tuple[list[str], list[str]]:
    d = open(path, "rb").read()
    problems: list[str] = []
    info: list[str] = []

    sha = hashlib.sha256(d).hexdigest()
    info.append(f"file          : {path}")
    info.append(f"size          : {len(d)} bytes (stock {STOCK_AT32_SIZE})")
    info.append(f"sha256        : {sha}" + ("  [STOCK 0.112]" if sha == STOCK_AT32_SHA256 else "  [MODIFIED]"))
    info.append(f"crc16-ibm     : 0x{crc16_ibm(d):04x}")

    if len(d) < 0x100:
        problems.append("image too small to contain a vector table")
        return problems, info
    if len(d) > STOCK_AT32_SIZE:
        problems.append("image is larger than stock 133,128 bytes (avoid growing past verified app size)")

    sp, reset = struct.unpack_from("<II", d, 0)
    reset_addr = reset & ~1
    info.append(f"vectors       : SP=0x{sp:08x} Reset=0x{reset_addr:08x}")
    if not (0x20000000 <= sp <= 0x20040000):
        problems.append("initial SP is outside AT32F403A SRAM")
    if not (STOCK_AT32_BASE <= reset_addr < STOCK_AT32_BASE + len(d)):
        problems.append("Reset_Handler does not point inside the image")
    if not (reset & 1):
        problems.append("Reset_Handler is not a Thumb address (bit0 clear)")

    # MG 01 "TAGM + NVIC_SystemReset" handler invariants (stock 0x0800e1f6):
    #  * literal "TAGM" (0x4D474154) at 0x0800e300
    #  * AIRCR (0xE000ED0C) + SYSRESETREQ value (0x05FA0004) right after it
    #  * page pointer 0x08004800 at 0x0800e2ec
    #  * handler entry at 0x0800e1f6 begins with the flash-unlock BL
    o = 0x0800E2F0 - STOCK_AT32_BASE
    if d[o : o + 4] == struct.pack("<I", 0x08004800):
        info.append("MG01 page ptr : 0x08004800 present at 0x0800e2f0")
    else:
        problems.append("MG 01 page pointer 0x08004800 missing/changed (bootloader entry may be broken)")
    o = 0x0800E300 - STOCK_AT32_BASE
    if len(d) >= o + 16 and d[o : o + 4] == b"TAGM" and d[o + 4 : o + 8] == bytes.fromhex("0ced00e0") and d[
        o + 8 : o + 12
    ] == bytes.fromhex("0400fa05"):
        info.append("MG01 TAGM     : TAGM/AIRCR/SYSRESETREQ literals intact")
    else:
        problems.append("MG 01 TAGM/AIRCR reset literals missing or altered")
    o = 0x0800E1F6 - STOCK_AT32_BASE
    if len(d) >= o + 4:
        hw1, hw2 = struct.unpack_from("<HH", d, o)
        if (hw1 & 0xF800) == 0xF000 and (hw2 & 0xD000) == 0xD000:
            info.append(f"MG01 handler  : entry at 0x0800e1f6 starts with Thumb BL ({hw1:04x} {hw2:04x})")
        else:
            problems.append("0x0800e1f6 no longer looks like the MG 01 handler entry")
    else:
        problems.append("image truncated before 0x0800e1f6 MG 01 handler entry")

    for name, needle in (
        ("AT 0x02 literal", b"AT\x02\x00\x00\x00\r\n"),
        ("AT 0x06 literal", b"AT\x06\x00\x00\x00\r\n"),
        ("AT 0x07 literal", b"AT\x07\x00\x00\x00\r\n"),
    ):
        if needle in d:
            info.append(f"{name:14s}: present")
        else:
            problems.append(f"{name} missing - MG/app protocol handlers may be broken")

    # The 8 bytes after this prefix are only a label: AT 0xAA -> W 0x08. MG 00 and MG 07 use the
    # numeric version at 0x08011de0, so a custom build tag is permitted here.
    prefix = b"HW--V1.0APP-V0.9BOOT-0.9"
    o = d.find(prefix)
    tag, sep, _ = d[o + len(prefix) : o + len(prefix) + 8].partition(b"\0")
    if o < 0 or not sep or not tag or not all(0x21 <= b <= 0x7E for b in tag):
        problems.append("version string missing, or its build tag is not 1..7 ASCII characters and NUL")
    else:
        info.append(f"build tag     : {tag.decode()}" + ("  [STOCK]" if tag == b"ea64fb9" else "  [CUSTOM]"))

    return problems, info


def cmd_inspect(args) -> int:
    problems, info = check_at32_image(args.image)
    for l in info:
        print(l)
    print()
    if problems:
        print("RESULT: REVIEW NEEDED")
        for p in problems:
            print("  !", p)
        return 1
    print("RESULT: image passes offline safety invariants for a sealed MMCU flash")
    return 0


def cmd_plan(args) -> int:
    data = open(args.image, "rb").read()
    chunk = args.chunk_size or chunk_size_for_mtu(args.mtu)
    n = total_packets(len(data), chunk)
    crc = crc16_ibm(data)
    print(f"image        : {args.image} ({len(data)} bytes)")
    print(f"ATT MTU      : {args.mtu} -> chunk_size {chunk} (max 240)")
    print(f"total_packets: {n}  (pkt_idx 1..{n}, 1-based)")
    print(f"CRC16-IBM    : 0x{crc:04x} (sent in Q 0x27; nRF does not forward it)")
    print(f"last chunk   : {len(data) - (n - 1) * chunk} bytes")
    print()
    print("Handshake frames (hex):")
    print("  Q 0x23 Start/Enter BL :", q23_start().hex(" "))
    print("  Q 0x24 Ready          :", q24_ready().hex(" "))
    print("  Q 0x25 FileInfo       :", q25_file_info(len(data), chunk).hex(" "))
    for idx in (1, 2, n):
        if idx <= n:
            off = (idx - 1) * chunk
            c = data[off : min(off + chunk, len(data))]
            fr = q26_file_data(idx, c)
            print(
                f"  Q 0x26 FileData #{idx:<4}: {fr[:11].hex(' ')} | data {len(c)} B | frame {len(fr)} B"
            )
    print("  Q 0x27 FileDone       :", q27_file_done(crc).hex(" "))
    print("  Q 0x28 UpdateResult   :", q28_update_result().hex(" "))
    print("  Q 0x29 End            :", q29_end().hex(" "))
    if args.check_at32 and args.image.endswith(".bin"):
        print()
        print("AT32 image safety check:")
        probs, info = check_at32_image(args.image)
        for l in info:
            print("  " + l)
        for l in probs:
            print("  ! " + l)
    return 0


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest="cmd", required=True)
    pi = sub.add_parser("inspect-at32", help="Offline safety-invariant check of an AT32 .bin")
    pi.add_argument("image", nargs="?", default=STOCK_AT32)
    pi.set_defaults(func=cmd_inspect)
    pp = sub.add_parser("plan", help="Show chunking + exact Q 0x23..0x29 frames for an AT32 image")
    pp.add_argument("image", nargs="?", default=STOCK_AT32)
    pp.add_argument("--mtu", type=int, default=247, help="negotiated ATT MTU (default 247)")
    pp.add_argument("--chunk-size", type=int, default=None, help="override chunk size (<=240)")
    pp.add_argument("--check-at32", action="store_true", help="also run AT32 image safety checks")
    pp.set_defaults(func=cmd_plan)
    args = ap.parse_args()
    return args.func(args)


if __name__ == "__main__":
    raise SystemExit(main())
