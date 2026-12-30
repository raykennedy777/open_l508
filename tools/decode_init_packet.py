#!/usr/bin/env python3
"""Decode a Nordic DFU .dat init packet (dfu-cc.proto, Packet/SignedCommand).

Usage:
    python3 decode_init_packet.py [path/to/FILE.dat] [--firmware path/to/app.bin]

Verified against the official pc-nrfutil dfu-cc.proto (saved next to this
script as dfu-cc.proto).  The parser is deliberately self-contained and
does not require the generated Python bindings.
"""
from __future__ import annotations

import hashlib
import struct
import sys

ENUMS = {
    "op_code": {0: "RESET", 1: "INIT"},
    "type": {0: "APPLICATION", 1: "SOFTDEVICE", 2: "BOOTLOADER",
             3: "SOFTDEVICE_BOOTLOADER", 4: "EXTERNAL_APPLICATION"},
    "hash_type": {0: "NO_HASH", 1: "CRC", 2: "SHA128", 3: "SHA256", 4: "SHA512"},
    "validation_type": {0: "NO_VALIDATION", 1: "VALIDATE_GENERATED_CRC",
                        2: "VALIDATE_SHA256", 3: "VALIDATE_ECDSA_P256_SHA256"},
    "signature_type": {0: "ECDSA_P256_SHA256", 1: "ED25519"},
}


def read_varint(buf: bytes, i: int) -> tuple[int, int]:
    value = shift = 0
    while True:
        b = buf[i]
        i += 1
        value |= (b & 0x7F) << shift
        if not b & 0x80:
            return value, i
        shift += 7


def fields(buf: bytes):
    """Yield (field_number, wire_type, value) for a protobuf message."""
    i = 0
    while i < len(buf):
        key, i = read_varint(buf, i)
        number, wire = key >> 3, key & 7
        if wire == 0:
            value, i = read_varint(buf, i)
        elif wire == 1:
            value = buf[i:i + 8]; i += 8
        elif wire == 2:
            length, i = read_varint(buf, i)
            value = buf[i:i + length]; i += length
        elif wire == 5:
            value = buf[i:i + 4]; i += 4
        else:
            raise ValueError(f"unsupported wire type {wire}")
        yield number, wire, value


def decode_hash(buf: bytes) -> dict:
    out = {"hash_type": None, "hash": b"", "raw": buf}
    for n, _, v in fields(buf):
        if n == 1:
            out["hash_type"] = ENUMS["hash_type"].get(v, v)
        elif n == 2:
            out["hash"] = v
    return out


def decode_boot_validation(buf: bytes) -> dict:
    out = {"type": None, "bytes": b"", "raw": buf}
    for n, _, v in fields(buf):
        if n == 1:
            out["type"] = ENUMS["validation_type"].get(v, v)
        elif n == 2:
            out["bytes"] = v
    return out


def decode_init(buf: bytes) -> dict:
    out = {"raw": buf}
    for n, _, v in fields(buf):
        if n == 1:
            out["fw_version"] = v
        elif n == 2:
            out["hw_version"] = v
        elif n == 3:
            # packed repeated uint32
            vals, i = [], 0
            while i < len(v):
                x, i = read_varint(v, i)
                vals.append(x)
            out["sd_req"] = vals
        elif n == 4:
            out["type"] = ENUMS["type"].get(v, v)
        elif n == 5:
            out["sd_size"] = v
        elif n == 6:
            out["bl_size"] = v
        elif n == 7:
            out["app_size"] = v
        elif n == 8:
            out["hash"] = decode_hash(v)
        elif n == 9:
            out["is_debug"] = bool(v)
        elif n == 10:
            out.setdefault("boot_validation", []).append(decode_boot_validation(v))
    return out


def decode_command(buf: bytes) -> dict:
    out = {"raw": buf}
    for n, _, v in fields(buf):
        if n == 1:
            out["op_code"] = ENUMS["op_code"].get(v, v)
        elif n == 2:
            out["init"] = decode_init(v)
        elif n == 3:
            for nn, _, vv in fields(v):
                if nn == 1:
                    out["reset_timeout"] = vv
    return out


def decode_packet(buf: bytes) -> dict:
    out = {"raw": buf}
    for n, _, v in fields(buf):
        if n == 1:
            out["command"] = decode_command(v)
        elif n == 2:
            signed = {"raw": v}
            for nn, _, vv in fields(v):
                if nn == 1:
                    signed["command"] = decode_command(vv)
                elif nn == 2:
                    signed["signature_type"] = ENUMS["signature_type"].get(vv, vv)
                elif nn == 3:
                    signed["signature"] = vv
            out["signed_command"] = signed
    return out


def main() -> int:
    argv = sys.argv[1:]
    firmware = None
    positional = []
    i = 0
    while i < len(argv):
        if argv[i] == "--firmware" and i + 1 < len(argv):
            firmware = argv[i + 1]
            i += 2
        elif argv[i].startswith("--"):
            i += 1
        else:
            positional.append(argv[i])
            i += 1
    default = "stock_firmware/nrf52/L508_NRF52832_S313_APP.dat"
    path = positional[0] if positional else default
    data = open(path, "rb").read()
    pkt = decode_packet(data)

    print(f"file: {path} ({len(data)} bytes)")
    signed = pkt.get("signed_command")
    if signed:
        cmd = signed["command"]
        print("Packet.signed_command (field 2):")
        print(f"  command (field 1): op_code={cmd.get('op_code')}")
        init = cmd.get("init", {})
        print("    init (field 2):")
        for key in ("fw_version", "hw_version", "sd_req", "type", "sd_size",
                    "bl_size", "app_size", "is_debug"):
            if key in init:
                print(f"      {key} = {init[key]!r}")
        h = init.get("hash")
        if h:
            print(f"      hash.hash_type = {h['hash_type']}")
            print(f"      hash.hash = {h['hash'].hex()}")
            print(f"      hash.hash (reversed) = {h['hash'][::-1].hex()}")
        for bv in init.get("boot_validation", []):
            print(f"      boot_validation: type={bv['type']} bytes_len={len(bv['bytes'])}")
        print(f"  signature_type (field 2) = {signed.get('signature_type')} "
              f"(enum 0 = ECDSA_P256_SHA256)")
        sig = signed.get("signature", b"")
        print(f"  signature (field 3) = {len(sig)} bytes")
        print(f"    {sig.hex()}")
    else:
        cmd = pkt.get("command", {})
        print(f"Packet.command: op_code={cmd.get('op_code')}")

    if firmware:
        fw = open(firmware, "rb").read()
        sha = hashlib.sha256(fw).hexdigest()
        print(f"\nfirmware: {firmware} ({len(fw)} bytes)")
        print(f"  SHA-256              = {sha}")
        print(f"  SHA-256 byte-reversed = {bytes.fromhex(sha)[::-1].hex()}")
        if signed:
            init = signed["command"]["init"]
            print(f"  matches init.hash (little-endian) = "
                  f"{init['hash']['hash'] == bytes.fromhex(sha)[::-1]}")
            print(f"  matches init.hash (big-endian)    = "
                  f"{init['hash']['hash'] == bytes.fromhex(sha)}")
            print(f"  app_size matches file size        = {init.get('app_size') == len(fw)}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
