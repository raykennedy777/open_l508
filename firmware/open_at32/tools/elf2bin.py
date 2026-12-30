#!/usr/bin/env python3
"""Convert a little-endian ELF32 with PT_LOAD segments to a flat binary.

Usage: python3 tools/elf2bin.py input.elf output.bin
Fills gaps between segments with 0x00 and starts at the lowest flash PT_LOAD
physical address (LMA).  Segments whose LMA is outside 0x08005000-0x08025808 are
ignored (for example the ELF header segment and .bss).
"""
import struct
import sys


def main() -> int:
    if len(sys.argv) != 3:
        print(__doc__)
        return 2
    data = open(sys.argv[1], "rb").read()
    if data[:4] != b"\x7fELF" or data[4] != 1 or data[5] != 1:
        raise SystemExit("not a little-endian ELF32 file")
    e_phoff = struct.unpack_from("<I", data, 28)[0]
    e_phentsize, e_phnum = struct.unpack_from("<HH", data, 42)
    segs = []
    for i in range(e_phnum):
        off = e_phoff + i * e_phentsize
        p_type, p_offset, p_vaddr, p_paddr, p_filesz, p_memsz, p_flags, p_align = \
            struct.unpack_from("<IIIIIIII", data, off)
        # Use physical address (LMA): .data has VMA in RAM but LMA in flash.
        if p_type == 1 and p_filesz > 0 and 0x08005000 <= p_paddr < 0x08025808:
            segs.append((p_paddr, p_offset, p_filesz))
    if not segs:
        raise SystemExit("no PT_LOAD segments")
    base = min(s[0] for s in segs)
    if base != 0x08005000:
        raise SystemExit(f"image base is 0x{base:x}, not 0x08005000")
    end = max(s[0] + s[2] for s in segs)
    end = (end + 3) & ~3
    out = bytearray(end - base)
    for vaddr, offset, filesz in segs:
        out[vaddr - base:vaddr - base + filesz] = data[offset:offset + filesz]
    open(sys.argv[2], "wb").write(out)
    print(f"wrote {sys.argv[2]}: {len(out)} bytes, base 0x{base:x}, end 0x{end:x}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
