#!/usr/bin/env python3
"""Build/verify AT32 node-info variants for nRF Q 0x22 priming (offline only).

Patches only the 10-byte node descriptor at file offset 0x0cde0 (flash
0x08011de0) to the custom priming bytes:
    20 00 df 94 02 00 00 00 00 00
which makes nRF Q 0x22 node-1 response[5..8]/[9..12] = 0x20006813/0x000294df.

Preserves all code and the build tag of whichever base AT32 image is provided
(stock 0.112, balanced bal01, or tracka trka1). Offline only: no BLE/hardware.
"""
from __future__ import annotations

import argparse
import hashlib
import os
import struct
import sys

TOOLS = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(TOOLS)
sys.path.insert(0, TOOLS)

import build_nodeinfo_at32 as bi  # noqa: E402
import mmcu_offline as mmcu  # noqa: E402
import tune_at32 as T  # noqa: E402

BASES = {
    "stock": os.path.join(ROOT, "builds/at32_nodeinfo_l508.bin"),  # already nodeinfo
    "stock_raw": os.path.join(
        ROOT, "stock_firmware/at32/"
        "dfu_L508_Radar_AT32_M263_V0.112_overseas_online.bin"),
    "bal01": os.path.join(ROOT, "builds/at32_balanced_bal01.bin"),
    "trka1": os.path.join(ROOT, "builds/at32_tracka_trka1.bin"),
}
STOCK_NODE = bi.STOCK_NODE
TARGET_NODE = bi.TARGET_NODE
NODE_OFF = bi.NODE_OFF
NODE_ADDR = bi.NODE_ADDR
BASE = bi.BASE
SIZE = bi.SIZE


def sha256(b):
    return hashlib.sha256(b).hexdigest()


def crc16_ibm(data):
    crc = 0
    for x in data:
        crc ^= x
        for _ in range(8):
            crc = (crc >> 1) ^ 0xA001 if crc & 1 else crc >> 1
    return crc & 0xFFFF


def build_variant(base_bytes, tag):
    if len(base_bytes) != SIZE:
        raise SystemExit(f"{tag}: size {len(base_bytes)} != {SIZE}")
    node = base_bytes[NODE_OFF:NODE_OFF + 10]
    if node == TARGET_NODE:
        raise SystemExit(f"{tag}: already nodeinfo")
    if node != STOCK_NODE:
        raise SystemExit(f"{tag}: unexpected base node descriptor {node.hex(' ')}")
    ptr = struct.unpack_from("<I", base_bytes, bi.NODE_PTR_LITERAL_OFF)[0]
    if ptr != NODE_ADDR:
        raise SystemExit(f"{tag}: node pointer literal 0x{ptr:08x}")
    image = bytearray(base_bytes)
    image[NODE_OFF:NODE_OFF + 10] = TARGET_NODE
    image = bytes(image)
    changed = [i for i in range(SIZE) if image[i] != base_bytes[i]]
    if not set(changed) <= set(range(NODE_OFF, NODE_OFF + 10)):
        raise SystemExit(f"{tag}: changed outside node slot")
    return image


def verify_variant(image, base_bytes, tag):
    problems = []
    if image[NODE_OFF:NODE_OFF + 10] != TARGET_NODE:
        problems.append("node descriptor not target")
    if struct.unpack_from("<I", image, bi.NODE_PTR_LITERAL_OFF)[0] != NODE_ADDR:
        problems.append("node pointer changed")
    changed = [i for i in range(SIZE) if image[i] != base_bytes[i]]
    if not set(changed) <= set(range(NODE_OFF, NODE_OFF + 10)):
        problems.append("diff outside node slot")
    # Static MMCU image safety checks (format, vectors, MG recovery literals).
    import tempfile
    with tempfile.NamedTemporaryFile(suffix=".bin") as f:
        f.write(image)
        f.flush()
        probs, _info = mmcu.check_at32_image(f.name)
    problems.extend(probs)
    try:
        problems.extend(f"recovery: {p}" for p in T.recovery_problems(image))
    except Exception as e:
        problems.append(f"recovery check raised: {e}")
    # nRF Q22 mapping.
    try:
        q = bi.q22_mapping_checks(image)
        if q["r4"] != 0x20006813 or q["lr"] != 0x000294DF:
            problems.append("Q22 mapping mismatch")
    except Exception as e:
        problems.append(f"Q22 mapping: {e}")
    # Emulator: AT 0x00 returns target descriptor; MG 07 version check passes.
    try:
        from emu_at32 import AT32Emu, mg_frame
    except ImportError as e:
        problems.append(f"emulator unavailable: {e}")
    else:
        e = AT32Emu(image)
        e.run(ms=300)
        n = len(e.frames)
        e.send(mg_frame(0x00))
        e.run(ms=200)
        got = [f for f in e.frames[n:] if f["type"] == 0x00]
        if len(got) != 1 or not got[0]["ok"]:
            problems.append(f"AT 0x00 reply missing: {got}")
        elif got[0]["raw"][5:15] != TARGET_NODE:
            problems.append(f"AT 0x00 node={got[0]['raw'][5:15].hex(' ')}")
        n = len(e.frames)
        e.send(mg_frame(0x07, b"\x00\x70"))
        e.run(ms=150)
        got = [f for f in e.frames[n:] if f["type"] != 0xAA]
        if len(got) != 1 or got[0]["type"] != 0x07 or got[0]["raw"][4] != 0:
            problems.append(f"MG 07 confirm bad: {got}")
    if problems:
        raise SystemExit(f"{tag}: FAIL: " + "; ".join(problems))
    return True


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--base", choices=sorted(BASES), default=None)
    args = ap.parse_args()
    tags = [args.base] if args.base else ["stock_raw", "bal01", "trka1"]
    for tag in tags:
        path = BASES[tag]
        base = open(path, "rb").read()
        print(f"=== {tag}: base {path} ===")
        print(f"  base sha256={sha256(base)} crc16=0x{crc16_ibm(base):04x}")
        image = build_variant(base, tag)
        verify_variant(image, base, tag)
        out_tag = "stock_nodeinfo_l508" if tag == "stock_raw" else f"{tag}_nodeinfo"
        out = os.path.join(ROOT, f"builds/at32_{out_tag}.bin")
        with open(out, "wb") as f:
            f.write(image)
        print(f"  wrote {out}")
        print(f"  sha256={sha256(image)} size={len(image)} "
              f"crc16=0x{crc16_ibm(image):04x}")
        print("  AT 0x00 node descriptor = " + image[NODE_OFF:NODE_OFF+10].hex(" "))
        print("  Q22 priming: response[5..8]=0x20006813 response[9..12]=0x000294df")
        print("  PASS")


if __name__ == "__main__":
    main()
