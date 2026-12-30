#!/usr/bin/env python3
"""Offline check of a clean-room AT32 image for the MMCU path. It sends nothing.

    python3 tools/check_image.py build/open_at32.bin

The generic checks stand here. The tool then runs the read-only checks of tools/mmcu_offline.py and
divides its messages: a check of a fixed address or string of stock 0.112 cannot apply to this image.
"""
import importlib.util
import os
import struct
import sys

sys.dont_write_bytecode = True
BASE, STOCK_SIZE = 0x08005000, 133128
STOCK_VECTORS = (0x20026FD8, 0x0800531D)
STOCK_ONLY = ("MG 01 page pointer", "MG 01 TAGM/AIRCR reset literals", "0x0800e1f6",
              "AT 0x02 literal", "AT 0x06 literal", "AT 0x07 literal", "version string missing")


def crc16_ibm(data):
    crc = 0
    for x in data:
        crc ^= x
        for _ in range(8):
            crc = crc >> 1 ^ (0xA001 if crc & 1 else 0)
    return crc


def main():
    path = sys.argv[1]
    with open(path, "rb") as f:
        d = f.read()
    bad = []

    def need(ok, text):
        if not ok:
            bad.append(text)
    need(len(d) <= STOCK_SIZE, "larger than stock")
    need(len(d) % 4 == 0, "size is not a multiple of 4")
    vec = struct.unpack_from("<96I", d)
    need(vec[:2] == STOCK_VECTORS, "vector words 0 and 1 differ from stock")
    for i, v in enumerate(vec):
        if i and v:
            need(v & 1 and BASE <= v < BASE + len(d), f"vector {i} = {v:#x}")
    for i in (2, 3, 4, 5, 6, 15, 16 + 11, 16 + 53):
        need(vec[i] != 0, f"vector {i} is empty")
    need(b"OPEN-AT32" in d[:0x400], "identity block")
    print(f"size       : {len(d)} bytes, {100 * len(d) / STOCK_SIZE:.0f} % of stock")
    print(f"crc16-ibm  : {crc16_ibm(d):#06x}")

    tool = os.path.join(os.path.dirname(os.path.abspath(__file__)), "../../../tools/mmcu_offline.py")
    if os.path.exists(tool):
        spec = importlib.util.spec_from_file_location("mmcu_offline", tool)
        m = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(m)
        problems, _ = m.check_at32_image(path)
        only = [p for p in problems if any(s in p for s in STOCK_ONLY)]
        bad += [p for p in problems if p not in only]
        need(m.crc16_ibm(d) == crc16_ibm(d), "CRC16 differs from mmcu_offline.py")
        for chunk in (m.chunk_size_for_mtu(247), m.chunk_size_for_mtu(23)):
            pk = m.split_packets(d, chunk)
            need(b"".join(c for _, c in pk) == d and len(pk) == m.total_packets(len(d), chunk), "packet split")
            print(f"plan       : {len(pk)} packets of {chunk} bytes")
        print(f"stock-only : {len(only)} checks of mmcu_offline.py do not apply")
        for p in only:
            print(f"             {p}")
    for p in bad:
        print(f"PROBLEM    : {p}")
    print("result     : " + ("FAIL" if bad else "ok"))
    return 1 if bad else 0


if __name__ == "__main__":
    sys.exit(main())
