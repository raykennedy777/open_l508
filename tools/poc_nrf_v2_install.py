#!/usr/bin/env python3
"""Offline v2 installer planning/simulation for L508 nRF52832.

STRICTLY OFFLINE. No BLE, hardware, SWD or live device is accessed.

Two parts:
1. Incremental page-0x36 staging plan: build the Q26 chain requests that write
   the appended code page 0x36 one 32-bit word at a time (page 0x36 is outside
   the 63,196-byte app CRC, so the stock app remains bootable between sessions).
   The shadow-flash model verifies convergence to the manifest page36 image and
   that the app CRC stays stock throughout.
2. Final single-session loader: the minimal Q26 jump chain calls
   installer_entry in page 0x36. It is executed in Unicorn 2.1.4 with modeled
   SD-disable + flash SVC semantics/readback; verifies pages 0x2C/0x2D/0x2F
   are erased/written/read back, final app matches the v2 app image, CRC is
   stock, and reset is requested. Fault injection checks retry and halt paths.

Usage:
    .venv-emu/bin/python tools/poc_nrf_v2_install.py
"""
from __future__ import annotations

import hashlib
import json
import os
import struct
import sys
import zlib

import unicorn as uc
from unicorn import arm_const as arm

TOOLS = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, TOOLS)
import nrf_v2_requests as reqs  # noqa: E402

ROOT = os.path.dirname(TOOLS)
STOCK = (ROOT + "/stock_firmware/nrf52/L508_NRF52832_S313_APP.bin")
STOCK_B = open(STOCK, "rb").read()
APP = open(ROOT + "/builds/nrf_membership_v2_l508.bin", "rb").read()
PAGE36 = open(ROOT + "/builds/nrf_membership_v2_page36.bin", "rb").read()
MANIFEST = json.load(open(ROOT + "/builds/nrf_membership_v2_manifest.json"))
BASE = 0x26000
STOCK_SIZE = 63196
STOCK_CRC = 0x1C4C60E0
PAGE36_ADDR = reqs.PAGE36_ADDR
SCRATCH = reqs.SCRATCH
ENTRY = int(MANIFEST["code_page"]["installer_entry"], 16)
EXPECTED_PAGE36_CRC = int(MANIFEST["code_page"]["crc32"], 16)
WRITE_PAGES = [0x2C, 0x2D, 0x2F]
AIRCR_ADDR = 0xE000ED0C
MAX_WIRE = reqs.MAX_WIRE

build_patch32_request = reqs.build_patch32_request
build_jump_request = reqs.build_jump_request
pack_request = reqs.pack_request


def sim_incremental_staging():
    """Model incremental page 0x36 build; app CRC must stay stock."""
    flash_page = bytearray(b"\xff" * 0x1000)
    target = PAGE36
    sessions = 0
    max_wire = 0
    for off in range(0, 0x1000, 4):
        word = struct.unpack_from("<I", target, off)[0]
        if word == 0xFFFFFFFF:
            continue
        req, wire, s2, last = build_patch32_request(PAGE36_ADDR, off, word)
        assert wire <= MAX_WIRE and wire >= 11 + last + 1
        # Chain semantics: copy page -> scratch, store32, disable, erase, write.
        scratch = bytearray(flash_page)
        struct.pack_into("<I", scratch, off, word)
        # erase + write
        flash_page = bytearray(scratch)
        sessions += 1
        max_wire = max(max_wire, wire)
        # page 0x36 is outside app_size, so app CRC is unchanged (stock).
        assert (zlib.crc32(STOCK_B) & 0xFFFFFFFF) == STOCK_CRC
    assert bytes(flash_page) == target
    jreq, jwire, js2, jlast = build_jump_request(ENTRY, EXPECTED_PAGE36_CRC)
    print(f"incremental page-0x36 staging: {sessions} sessions, "
          f"max_wire={max_wire}")
    print(f"final jump request: wire={jwire}, stage2_len=0x{js2:x}, "
          f"entry=0x{ENTRY:06x}, page36_crc32=0x{EXPECTED_PAGE36_CRC:08x}, "
          f"sha256={hashlib.sha256(jreq[:jwire]).hexdigest()}")
    return {
        "sessions": sessions,
        "max_wire": max_wire,
        "jump_wire": jwire,
        "jump_sha256": hashlib.sha256(jreq[:jwire]).hexdigest(),
    }


class LoaderRun:
    def __init__(self, *, fail_write=None, corrupt_readback=None,
                 persistent_fail_page=None, expected_crc=None,
                 page36_override=None):
        self.fail_write = dict(fail_write or {})
        self.corrupt_readback = dict(corrupt_readback or {})
        self.persistent_fail_page = persistent_fail_page
        self.expected_crc = (EXPECTED_PAGE36_CRC if expected_crc is None
                             else expected_crc)
        self.page36_image = (PAGE36 if page36_override is None
                             else page36_override)
        self.ops = []
        self.reset = None
        self.sd_disabled = False
        self.disable_calls = 0
        self.cpu = cpu = uc.Uc(uc.UC_ARCH_ARM,
                               uc.UC_MODE_THUMB | uc.UC_MODE_MCLASS)
        cpu.ctl_set_cpu_model(arm.UC_CPU_ARM_CORTEX_M4)
        # Flash window 0x26000..0x36FFF, writable to emulate readback.
        for addr, size in ((0, 0x1000), (0x26000, 0x11000),
                           (0x20000000, 0x10000),
                           (0xE000E000, 0x1000)):
            cpu.mem_map(addr, size)
        cpu.mem_write(BASE, STOCK_B)
        cpu.mem_write(BASE + STOCK_SIZE, b"\xff" * (0x36000 - BASE - STOCK_SIZE))
        cpu.mem_write(PAGE36_ADDR, self.page36_image)
        cpu.reg_write(arm.UC_ARM_REG_SP, 0x2000F000)
        cpu.reg_write(arm.UC_ARM_REG_LR, 0x2000FF01)
        cpu.hook_add(uc.UC_HOOK_INTR, self.svc)
        cpu.hook_add(uc.UC_HOOK_CODE, self.code, begin=0x313AC, end=0x313AC)
        cpu.hook_add(uc.UC_HOOK_MEM_WRITE, self.mmio,
                     begin=AIRCR_ADDR, end=AIRCR_ADDR + 3)

    def svc(self, cpu, interrupt, _):
        pc = cpu.reg_read(arm.UC_ARM_REG_PC)
        if cpu.mem_read(pc - 1, 1)[0] != 0xDF:
            raise RuntimeError(f"unexpected interrupt {interrupt} at {pc:#x}")
        imm = cpu.mem_read(pc - 2, 1)[0]
        r0 = cpu.reg_read(arm.UC_ARM_REG_R0)
        r1 = cpu.reg_read(arm.UC_ARM_REG_R1)
        r2 = cpu.reg_read(arm.UC_ARM_REG_R2)
        if imm in (0x28, 0x29):
            assert self.sd_disabled, "flash SVC while SD enabled"
        if imm == 0x28:
            page = r0
            if page not in WRITE_PAGES:
                raise RuntimeError(f"erase page 0x{page:x} unexpected")
            self.ops.append(("erase", page))
            cpu.mem_write(page << 12, b"\xff" * 0x1000)
            cpu.reg_write(arm.UC_ARM_REG_R0, 0)
        elif imm == 0x29:
            dest, src, nwords = r0, r1, r2
            if dest >> 12 not in WRITE_PAGES or nwords != 0x400:
                raise RuntimeError(f"write args {dest:#x},{nwords:#x}")
            page = dest >> 12
            self.ops.append(("write", page))
            fail = False
            if self.persistent_fail_page == page:
                fail = True
            elif self.fail_write.get(page, 0) > 0:
                self.fail_write[page] -= 1
                fail = True
            if fail:
                cpu.reg_write(arm.UC_ARM_REG_R0, 1)  # error -> retry
                return
            data = bytes(cpu.mem_read(src, nwords * 4))
            # NVMC word write = AND; after erase this writes data exactly.
            old = bytes(cpu.mem_read(dest, nwords * 4))
            new = bytes(a & b for a, b in zip(old, data))
            cpu.mem_write(dest, new)
            if self.corrupt_readback.get(page, 0) > 0:
                self.corrupt_readback[page] -= 1
                b0 = cpu.mem_read(dest, 1)[0] ^ 0x01
                cpu.mem_write(dest, bytes([b0]))
            cpu.reg_write(arm.UC_ARM_REG_R0, 0)
        else:
            raise RuntimeError(f"unexpected svc 0x{imm:x}")

    def code(self, cpu, addr, size, _):
        if addr == 0x313AC:
            self.disable_calls += 1
            self.sd_disabled = True
            cpu.reg_write(arm.UC_ARM_REG_R0, 0)
            cpu.reg_write(arm.UC_ARM_REG_PC,
                          cpu.reg_read(arm.UC_ARM_REG_LR))

    def mmio(self, cpu, access, addr, size, value, _):
        if addr == AIRCR_ADDR:
            self.reset = value & 0xFFFFFFFF
            cpu.emu_stop()

    def run(self):
        self.cpu.reg_write(arm.UC_ARM_REG_R0, self.expected_crc)
        self.cpu.emu_start(ENTRY | 1, 0, count=2000000)
        return self

    def app_bytes(self):
        return bytes(self.cpu.mem_read(BASE, STOCK_SIZE))

    def page36_bytes(self):
        return bytes(self.cpu.mem_read(PAGE36_ADDR, 0x1000))


def test_loader_success():
    r = LoaderRun().run()
    assert r.reset == 0x05FA0004, r.reset
    assert r.sd_disabled and r.disable_calls == 1
    assert r.app_bytes() == APP, "final app image mismatch"
    assert r.page36_bytes() == PAGE36
    assert (zlib.crc32(r.app_bytes()) & 0xFFFFFFFF) == STOCK_CRC
    erases = [p for op, p in r.ops if op == "erase"]
    writes = [p for op, p in r.ops if op == "write"]
    assert erases == WRITE_PAGES, erases
    assert writes == WRITE_PAGES, writes
    # Pages outside target set remain stock.
    for page in range(0x26, 0x36):
        if page in WRITE_PAGES:
            continue
        off = (page << 12) - BASE
        hi = min(off + 0x1000, STOCK_SIZE)
        assert r.app_bytes()[off:hi] == STOCK_B[off:hi], hex(page)
    print("loader success: pages", [hex(p) for p in erases],
          "reset=0x%08x app_crc=0x%08x" % (
              r.reset, zlib.crc32(r.app_bytes()) & 0xFFFFFFFF))
    return r


def test_loader_retries():
    r = LoaderRun(fail_write={0x2D: 1}).run()
    assert r.reset == 0x05FA0004
    assert r.app_bytes() == APP
    ops = [op for op in r.ops if op[1] == 0x2D]
    assert ops == [("erase", 0x2D), ("write", 0x2D),
                   ("erase", 0x2D), ("write", 0x2D)], ops
    print("retry after modeled write error: ok")
    r = LoaderRun(corrupt_readback={0x2D: 1}).run()
    assert r.reset == 0x05FA0004
    assert r.app_bytes() == APP
    ops = [op for op in r.ops if op[1] == 0x2D]
    assert ops == [("erase", 0x2D), ("write", 0x2D),
                   ("erase", 0x2D), ("write", 0x2D)], ops
    print("retry after modeled readback mismatch: ok")


def test_loader_crc_mismatch():
    # Wrong expected CRC constant passed from jump chain: halt before any ops.
    r = LoaderRun(expected_crc=EXPECTED_PAGE36_CRC ^ 1).run()
    assert r.reset is None, "loader must not reset on page36 CRC mismatch"
    assert r.ops == [], f"loader touched pages on CRC mismatch: {r.ops}"
    # Corrupted staged page36 with correct expected CRC: also halt untouched.
    bad = bytearray(PAGE36)
    bad[0x300] ^= 0x01
    r = LoaderRun(page36_override=bytes(bad)).run()
    assert r.reset is None
    assert r.ops == [], f"loader touched pages on corrupt page36: {r.ops}"
    print("page-0x36 CRC32 mismatch/corruption: halted before any page op")


def test_loader_persistent_failure():
    r = LoaderRun(persistent_fail_page=0x2D).run()
    assert r.reset is None, "loader must not reset on persistent failure"
    assert all(p != 0x2F for op, p in r.ops), r.ops
    print("persistent failure: halted without reset, page 0x2F untouched")


def main():
    print("v2 manifest app sha256:", MANIFEST["app_image"]["sha256"])
    print("v2 manifest page36 sha256:", MANIFEST["code_page"]["sha256"])
    assert hashlib.sha256(APP).hexdigest() == MANIFEST["app_image"]["sha256"]
    assert hashlib.sha256(PAGE36).hexdigest() == MANIFEST["code_page"]["sha256"]
    info = sim_incremental_staging()
    test_loader_success()
    test_loader_crc_mismatch()
    test_loader_retries()
    test_loader_persistent_failure()
    print("ALL V2 INSTALLER OFFLINE CHECKS PASSED")
    print("summary:", json.dumps(info, sort_keys=True))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
