#!/usr/bin/env python3
"""Offline Unicorn tests for the L508 retained-membership v2 candidate.

Loads builds/nrf_membership_v2_l508.bin (63,196-byte app image) and
builds/nrf_membership_v2_page36.bin (4 KiB appended code page at 0x36000)
into Unicorn 2.1.4 with the same driver/SVC stubs as test_bt_ant_stack.py.
Strictly offline: no BLE, ANT hardware, SWD or live device.
"""
from collections import deque
from hashlib import sha256
from pathlib import Path
import json
import struct
import unittest
from zlib import crc32

import unicorn as uc
from unicorn import arm_const as arm

ROOT = Path(__file__).resolve().parents[1]
STOCK = (ROOT / "stock_firmware/nrf52/L508_NRF52832_S313_APP.bin").read_bytes()
DATA = (ROOT / "decompilation/nrf52/ram-20003310.bin").read_bytes()
APP = (ROOT / "builds/nrf_membership_v2_l508.bin").read_bytes()
PAGE36 = (ROOT / "builds/nrf_membership_v2_page36.bin").read_bytes()
MANIFEST = json.loads(
    (ROOT / "builds/nrf_membership_v2_manifest.json").read_text())
BASE, RETURN = 0x26000, 0x35FF0
FAR_BASE = 0x36000
LIGHT, RADAR, SECONDARY, MAIN = 0x200066C0, 0x20006798, 0x20007574, 0x200075F8
POWER, MODE = 0x2000767C, 0x200033D4
STATE = (RADAR + 5, LIGHT + 2, SECONDARY + 2, MAIN + 2)
REC = 0x20009700
WORK = 0x20009720
ARGS = (arm.UC_ARM_REG_R0, arm.UC_ARM_REG_R1, arm.UC_ARM_REG_R2, arm.UC_ARM_REG_R3)
STUBS = {
    0x2F1EC, 0x2F2F0, 0x2F200, 0x2F63C, 0x2F5F0, 0x2F8C4, 0x2F7D0,
    0x2D45C, 0x2EE24, 0x2FC28, 0x2FC34, 0x2721A, 0x27256, 0x30F66,
    0x2F744, 0x2F750, 0x2D554, 0x2F754,
}


def u32(value):
    return struct.pack("<I", value)


def connect(index, count=0, seq=8):
    return bytes((0x21, index, count, seq, 0xFF, 0x34, 0x12, 7))


def settings(index, seq, mode):
    return bytes((0x22, index, 0xFF, seq, 0xFF, 0xFF, mode << 2, 0xFF))


def make_record(index=1, count=0, conn_seq=8, opaque=0xFF, devnum=0x1234,
                typ=7, last_seq=10, marker=2):
    body = bytearray(15)
    body[0:4] = b"L508"
    body[4] = 1
    body[5] = 20
    body[6] = 0x21
    body[7] = index
    body[8] = count
    body[9] = conn_seq
    body[10] = opaque
    body[11] = devnum & 0xFF
    body[12] = (devnum >> 8) & 0xFF
    body[13] = typ
    body[14] = last_seq
    rec = bytearray(20)
    rec[:15] = body
    struct.pack_into("<I", rec, 15, crc32(bytes(body)) & 0xFFFFFFFF)
    rec[19] = marker
    return bytes(rec)


class V2Stock:
    def __init__(self, *, app=APP, retained=None, volts=(3.90, 3.90, 3.90)):
        self.queue = deque()
        self.timers, self.active = {}, {}
        self.pages, self.services, self.levels = [], [], []
        self.volts = volts
        self.reads = 0
        self.reset = None
        self.cpu = cpu = uc.Uc(uc.UC_ARCH_ARM,
                               uc.UC_MODE_THUMB | uc.UC_MODE_MCLASS)
        cpu.ctl_set_cpu_model(arm.UC_CPU_ARM_CORTEX_M4)
        for addr, size in ((0, 0x1000), (BASE, 0x10000),
                           (FAR_BASE, 0x1000),
                           (0x20000000, 0x10000),
                           (0x10000000, 0x2000), (0x40000000, 0x20000),
                           (0x50000000, 0x1000), (0xE000E000, 0x1000)):
            cpu.mem_map(addr, size)
        cpu.mem_write(BASE, app)
        cpu.mem_write(FAR_BASE, PAGE36)
        cpu.mem_protect(BASE, 0x11000, uc.UC_PROT_READ | uc.UC_PROT_EXEC)
        cpu.mem_write(0x20003310, DATA)
        if retained is not None:
            cpu.mem_write(REC, bytes(retained))
        cpu.mem_write(0x10000060, u32(27711))
        cpu.mem_write(0x10001080, b"\xff" * 12)
        cpu.reg_write(arm.UC_ARM_REG_C1_C0_2, 0xF00000)
        cpu.reg_write(arm.UC_ARM_REG_FPEXC, 0x40000000)
        cpu.hook_add(uc.UC_HOOK_INTR, self.service)
        cpu.hook_add(uc.UC_HOOK_CODE, self.driver)
        for addr, end in ((0x50000508, 0x5000050F),
                          (0xE000ED0C, 0xE000ED0F)):
            cpu.hook_add(uc.UC_HOOK_MEM_WRITE, self.mmio,
                         begin=addr, end=end)
        for fn in (0x305DC, 0x30630, 0x2CEC8, 0x2C928, 0x2EEA4,
                   0x2D9DC, 0x2D9A0):
            self.call(fn)
        ptr = self.word(0x2E7D8)
        self.timers[self.word(ptr)] = self.word(0x2E7D4) & ~1
        self.timers[self.word(ptr + 4)] = 0x2E740
        self.run_until(0x2C514, 0x2C518)
        self.pump()

    def byte(self, addr):
        return self.cpu.mem_read(addr, 1)[0]

    def word(self, addr):
        return int.from_bytes(self.cpu.mem_read(addr, 4), "little")

    def service(self, cpu, interrupt, _):
        pc = cpu.reg_read(arm.UC_ARM_REG_PC)
        if self.byte(pc - 1) != 0xDF:
            raise RuntimeError(f"unexpected interrupt {interrupt} at {pc:#x}")
        svc = self.byte(pc - 2)
        args = tuple(cpu.reg_read(reg) for reg in ARGS)
        self.services.append((svc, args))
        if svc in (0xC7, 0xC8):
            self.pages.append((args[0], bytes(cpu.mem_read(args[2], 8))))
        cpu.reg_write(ARGS[0], 0)

    def mmio(self, cpu, access, addr, size, value, _):
        if addr == 0xE000ED0C:
            self.reset = value
            cpu.emu_stop()
        else:
            old = self.word(0x50000504)
            cpu.mem_write(0x50000504, u32(
                old | value if addr == 0x50000508 else old & ~value))

    def driver(self, cpu, addr, size, _):
        if addr == 0x2F314:
            self.reads += 1
        elif addr == 0x2F214:
            voltage = self.volts[min(len(self.levels), len(self.volts) - 1)]
            cpu.reg_write(arm.UC_ARM_REG_S0, int.from_bytes(
                struct.pack("<f", voltage / 4), "little"))
        elif addr == 0x2EFD4:
            self.levels.append(cpu.reg_read(ARGS[0]))
        elif addr in (0x29548, 0x295C4, 0x29658, 0x29428):
            a, b, c = (cpu.reg_read(reg) for reg in ARGS[:3])
            if addr == 0x29548:
                self.timers[self.word(a)] = c & ~1
            elif addr == 0x295C4:
                self.active[a] = (b, c)
            elif addr == 0x29658:
                self.active.pop(a, None)
            else:
                self.queue.append((c & ~1, bytes(cpu.mem_read(a, b))))
        elif addr == 0x29390:
            raise RuntimeError(
                f"app error from {cpu.reg_read(arm.UC_ARM_REG_LR):#x}")
        elif addr not in STUBS:
            return
        cpu.reg_write(ARGS[0], 0)
        cpu.reg_write(arm.UC_ARM_REG_PC, cpu.reg_read(arm.UC_ARM_REG_LR))

    def call(self, fn, *args):
        for reg, value in zip(ARGS, args):
            self.cpu.reg_write(reg, value)
        self.cpu.reg_write(arm.UC_ARM_REG_SP, 0x2000F000)
        self.cpu.reg_write(arm.UC_ARM_REG_LR, RETURN | 1)
        self.cpu.emu_start(fn | 1, RETURN, count=400000)
        if self.reset is None and self.cpu.reg_read(arm.UC_ARM_REG_PC) != RETURN:
            raise RuntimeError(f"instruction limit at {fn:#x}")

    def run_until(self, start, stop):
        self.cpu.reg_write(arm.UC_ARM_REG_SP, 0x2000F000)
        self.cpu.reg_write(arm.UC_ARM_REG_LR, RETURN | 1)
        self.cpu.emu_start(start | 1, stop, count=400000)
        if self.cpu.reg_read(arm.UC_ARM_REG_PC) != stop:
            raise RuntimeError(f"run_until {start:#x}->{stop:#x} stopped at "
                               f"{self.cpu.reg_read(arm.UC_ARM_REG_PC):#x}")

    def pump(self):
        for _ in range(100):
            if not self.queue or self.reset is not None:
                return
            fn, payload = self.queue.popleft()
            self.cpu.mem_write(0x20001000, payload)
            self.call(fn, 0x20001000, len(payload))
        raise RuntimeError("scheduler did not drain")

    def fire(self, callback):
        timer = next(t for t in self.active if self.timers.get(t) == callback)
        ticks, context = self.active.pop(timer)
        self.call(callback, context)
        self.pump()
        return ticks

    def ant(self, channel, event, page=None):
        data = bytearray(48)
        data[:3] = bytes((9, 0x4F if page else 0x40, channel))
        if page:
            data[3:11] = page
        data[44:46] = bytes((channel, event))
        for addr in range(0x35374, 0x35394, 8):
            self.cpu.mem_write(0x20001100, bytes(data))
            self.call(self.word(addr) & ~1, 0x20001100, self.word(addr + 4))
        self.pump()

    def tx(self, channel, n):
        start = len(self.pages)
        for _ in range(n):
            if channel == 0:
                self.cpu.mem_write(0x20001000, bytes(96))
                self.call(0x2E88C, 0x20001000)
            self.ant(channel, 3)
        return [p for ch, p in self.pages[start:] if ch == channel]

    def idle(self, seconds):
        self.cpu.mem_write(0x20003319, b"\x01")
        self.cpu.mem_write(0x20003494, u32(self.word(0x2000331C) + seconds))
        self.call(0x2D520)
        self.pump()

    def join(self, page):
        self.tx(0, 1)
        self.tx(1, 1)
        self.ant(1, 0x80, page)
        if page[1] == 1:
            self.tx(3, 1)
        else:
            self.ant(2, 0x80, bytes.fromhex("02 01 4a 00 08 ff 10 28"))

    def record(self):
        return bytes(self.cpu.mem_read(REC, 20))

    def set_record(self, rec):
        self.cpu.mem_write(REC, bytes(rec))

    def sleep_to_reset(self, index, count=0, event=8, seq_join=8,
                       seq_accept=10):
        self.join(connect(index, count, seq=seq_join))
        self.ant(1, 0x80, settings(index, seq_accept - 1, 7))
        if self.word(MODE) != 5:
            raise AssertionError("QuickFlash not accepted")
        self.ant(1, 0x80, settings(index, seq_accept, 4))
        if self.word(MODE) != 0:
            raise AssertionError("Solid not accepted")
        self.idle(301)
        if self.byte(POWER) != 4:
            raise AssertionError("did not enter sleep")
        rec = self.record()
        if rec[19] != 1 or rec[0:4] != b"L508":
            raise AssertionError(f"bad saved record {rec.hex()}")
        expect = (b"L508" + bytes((1, 20, 0x21, index, count, seq_join,
                                    0xFF, 0x34, 0x12, 7, seq_accept)))
        if rec[:15] != expect:
            raise AssertionError((rec[:15].hex(), expect.hex()))
        if struct.unpack_from("<I", rec, 15)[0] != (
                crc32(rec[:15]) & 0xFFFFFFFF):
            raise AssertionError("record CRC mismatch")
        self.fire(0x2E740)
        shared = 3 if index == 1 else 2
        if shared == 3:
            if self.tx(3, 1)[0][:2] != b"\x00\x20":
                raise AssertionError("missing page 0x20 disconnect")
            self.fire(0x301B0)
        for ch in (0, 1, shared):
            self.ant(ch, 7)
        if self.byte(LIGHT + 12) != 0:
            raise AssertionError("teardown did not clear index")
        if self.record() != rec:
            raise AssertionError("teardown modified record")
        self.call(0x2D9C4, event)
        self.pump()
        if self.reset != 0x05FA0004:
            raise AssertionError("wake reset missing")
        rec2 = self.record()
        if rec2[:19] != rec[:19] or rec2[19] != 2:
            raise AssertionError("wake marker not set")
        return rec2


class V2Tests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        if sha256(STOCK).hexdigest() != (
                "e3b1161bb37e53262ef745346682d483b72cb7ab0d401af3ee"
                "24c4a4823d356d"):
            raise ValueError("stock hash mismatch")
        if len(APP) != 63196 or crc32(APP) & 0xFFFFFFFF != 0x1C4C60E0:
            raise ValueError("v2 app size/CRC mismatch")
        if len(PAGE36) != 0x1000:
            raise ValueError("page36 size mismatch")
        if sha256(APP).hexdigest() != MANIFEST["app_image"]["sha256"]:
            raise ValueError("manifest app hash mismatch")
        if sha256(PAGE36).hexdigest() != MANIFEST["code_page"]["sha256"]:
            raise ValueError("manifest page36 hash mismatch")

    def assert_unassigned(self, s):
        self.assertEqual(s.byte(LIGHT + 12), 0)
        self.assertEqual(s.byte(LIGHT + 0x30), 0)
        self.assertEqual([s.byte(a) for a in STATE[2:]], [0, 0])
        opens = [a[0] for n, a in s.services if n == 0xC4]
        self.assertEqual(opens, [0, 1], opens)

    def test_image_layout_and_manifest(self):
        diff_pages = sorted({(BASE + i) >> 12 for i in range(63196)
                             if STOCK[i] != APP[i]})
        self.assertEqual(diff_pages, [0x2C, 0x2D, 0x2F])
        self.assertEqual(APP[:0x100], STOCK[:0x100])
        for i in range(64):
            self.assertEqual(
                struct.unpack_from("<I", APP, i * 4)[0],
                struct.unpack_from("<I", STOCK, i * 4)[0])
        # Manifest pages match emitted files.
        for entry in MANIFEST["write_pages"]:
            p = ROOT / entry["file"]
            data = p.read_bytes()
            self.assertEqual(len(data), 0x1000, entry["file"])
            self.assertEqual(sha256(data).hexdigest(), entry["sha256"])
            if entry["page"] == "0x36":
                self.assertEqual(data, PAGE36)
            else:
                page = int(entry["page"], 16)
                off = (page << 12) - BASE
                self.assertEqual(data, APP[off:off + 0x1000])

    def test_cold_boot_absent_record(self):
        s = V2Stock()
        self.assert_unassigned(s)
        self.assertEqual(s.record()[0:4], b"\0\0\0\0")
        self.assertEqual(s.record()[19], 0)

    def test_indices_and_restore_without_page12_response(self):
        cases = [(1, 0, 8), (1, 3, 3), (2, 0, 8), (2, 2, 8),
                 (3, 0, 8), (4, 1, 8), (5, 4, 8)]
        for index, count, event in cases:
            with self.subTest(index=index, count=count, event=event):
                s = V2Stock()
                rec = s.sleep_to_reset(index, count, event)
                s2 = V2Stock(retained=rec)
                shared = 3 if index == 1 else 2
                opens = [a[0] for n, a in s2.services if n == 0xC4]
                self.assertEqual(opens, [shared, 0, 1], opens)
                self.assertIn((0xD3, (shared, 0x1234, 0x24, 7)),
                              s2.services)
                self.assertEqual(s2.byte(LIGHT + 12), index)
                self.assertEqual(s2.byte(LIGHT + 0x30), index)
                self.assertEqual(s2.byte(LIGHT + 1),
                                 count if index == 1 else 0)
                self.assertEqual(s2.record()[8], count)
                self.assertEqual(bytes(s2.cpu.mem_read(LIGHT + 0x3C, 3)),
                                 bytes.fromhex("34 12 07"))
                self.assertEqual(s2.record()[0:4], b"\0\0\0\0")
                self.assertEqual(s2.record()[19], 0)
                pages = s2.tx(1, 12)
                self.assertFalse(any(p[0] == 0x12 for p in pages),
                                 "unexpected page 0x12 response")
                first = next(p for p in pages if p[0] == 1)
                self.assertEqual((first[1], first[4]), (index, 10))
                s2.ant(1, 0x80, settings(index, 11, 7))
                self.assertEqual(s2.word(MODE), 5)
                other = 2 if index == 1 else 1
                s2.ant(1, 0x80, settings(other, 12, 4))
                self.assertEqual(s2.word(MODE), 5)
                self.assertEqual(s2.byte(LIGHT + 15), 12)
                s2.ant(1, 0x80, settings(0, 13, 4))
                self.assertEqual(s2.word(MODE), 0)

    def test_accepted_sequence_tracking(self):
        s = V2Stock()
        s.join(connect(1, 2, seq=8))
        self.assertEqual(s.byte(WORK + 0), 8)
        self.assertEqual(s.byte(WORK + 1), 1)
        s.ant(1, 0x80, settings(1, 9, 7))
        self.assertEqual((s.byte(WORK + 0), s.word(MODE)), (9, 5))
        s.ant(1, 0x80, settings(1, 10, 4))
        self.assertEqual((s.byte(WORK + 0), s.word(MODE)), (10, 0))
        # Wrong target is ignored by policy but stock echoes L+0x0F.
        s.ant(1, 0x80, settings(2, 12, 7))
        self.assertEqual(s.word(MODE), 0)
        self.assertEqual(s.byte(LIGHT + 15), 12)
        self.assertEqual(s.byte(WORK + 0), 10)
        # Unsupported mode code is not tracked as accepted.
        s.ant(1, 0x80, settings(1, 13, 0))
        self.assertEqual(s.byte(WORK + 0), 10)
        # Broadcast supported command is tracked.
        s.ant(1, 0x80, settings(0, 14, 7))
        self.assertEqual((s.byte(WORK + 0), s.word(MODE)), (14, 5))
        # Wrong-target echo must not be restored as accepted sequence.
        s.ant(1, 0x80, settings(0, 15, 4))
        s.ant(1, 0x80, settings(2, 16, 7))
        self.assertEqual(s.byte(WORK + 0), 15)
        self.assertEqual(s.byte(LIGHT + 15), 16)
        s.idle(301)
        rec = s.record()
        self.assertEqual(rec[14], 15)
        s.fire(0x2E740)
        s.tx(3, 1)
        s.fire(0x301B0)
        for ch in (0, 1, 3):
            s.ant(ch, 7)
        s.call(0x2D9C4, 8)
        s.pump()
        s2 = V2Stock(retained=s.record())
        first = next(p for p in s2.tx(1, 12) if p[0] == 1)
        self.assertEqual((first[1], first[4]), (1, 15))
        self.assertEqual(s2.byte(WORK + 0), 15)

    def test_strict_save_preconditions(self):
        def check_reject(mutate):
            s = V2Stock()
            s.join(connect(1, 2))
            s.ant(1, 0x80, settings(1, 10, 4))
            mutate(s)
            s.idle(301)
            self.assertEqual(s.byte(POWER), 4)
            self.assertEqual(s.record()[0:4], b"\0\0\0\0",
                             "record saved unexpectedly")
            self.assertEqual(s.record()[19], 0)

        def check_accept(mutate):
            s = V2Stock()
            s.join(connect(1, 2))
            s.ant(1, 0x80, settings(1, 10, 4))
            mutate(s)
            s.idle(301)
            self.assertEqual(s.byte(POWER), 4)
            self.assertEqual(s.record()[0:4], b"L508",
                             "record not saved")
            self.assertEqual(s.record()[19], 1)

        # Reject only invalid/unaccepted/dirty membership.
        check_reject(lambda s: s.cpu.mem_write(LIGHT + 0x0c, b"\x00"))
        check_reject(lambda s: s.cpu.mem_write(LIGHT + 0x0c, b"\x06"))
        check_reject(lambda s: s.cpu.mem_write(LIGHT + 0x48, b"\x02"))
        check_reject(lambda s: s.cpu.mem_write(WORK + 2, b"\x01"))
        # Real-device tolerant: shared-state mirror/count/mirror/valid-seq
        # relaxations must not prevent saving accepted membership.
        check_accept(lambda s: s.cpu.mem_write(MAIN + 2, b"\x02"))
        check_accept(lambda s: s.cpu.mem_write(SECONDARY + 2, b"\x02"))
        check_accept(lambda s: s.cpu.mem_write(LIGHT + 1, b"\x05"))
        check_accept(lambda s: s.cpu.mem_write(LIGHT + 0x3C, b"\x99"))
        check_accept(lambda s: s.cpu.mem_write(WORK + 1, b"\x00"))

    def test_repeated_sleep_cycles(self):
        s = V2Stock()
        rec = s.sleep_to_reset(1, 2, 8)
        for cycle in range(3):
            s = V2Stock(retained=rec)
            self.assertEqual(s.byte(LIGHT + 12), 1)
            first = next(p for p in s.tx(1, 12) if p[0] == 1)
            self.assertEqual((first[1], first[4]), (1, 10))
            # Model the real ANT shared-channel open confirmation event.
            s.ant(3, 3)
            self.assertEqual(s.byte(MAIN + 2), 3)
            s.idle(301)
            self.assertEqual(s.record()[19], 1)
            s.fire(0x2E740)
            s.tx(3, 1)
            s.fire(0x301B0)
            for ch in (0, 1, 3):
                s.ant(ch, 7)
            s.call(0x2D9C4, 8)
            s.pump()
            rec = s.record()
            self.assertEqual((rec[19], rec[7], rec[14]), (2, 1, 10))

    def test_invalidation_hooks(self):
        rec = make_record(index=1, marker=2)
        s = V2Stock()
        s.set_record(rec)
        s.cpu.mem_write(WORK + 1, b"\x01")
        s.ant(1, 0x80, bytes((0x20, 1, 9, 0, 0, 0, 0, 0)))
        self.assertEqual(s.record()[0:4], b"\0\0\0\0")
        self.assertEqual((s.record()[19], s.byte(WORK + 1)), (0, 0))
        s = V2Stock()
        s.set_record(rec)
        s.call(0x2D8B0)
        self.assertEqual((s.record()[0:4], s.record()[19]),
                         (b"\0\0\0\0", 0))
        s = V2Stock()
        s.set_record(rec)
        s.call(0x2C816)
        self.assertEqual(s.reset, 0x05FA0004)
        self.assertEqual((s.record()[0:4], s.record()[19]),
                         (b"\0\0\0\0", 0))
        for power, expected in ((b"\x03", 2), (b"\x04", 2),
                                (b"\x02", 1)):
            s = V2Stock()
            s.set_record(make_record(index=1, marker=1))
            s.cpu.mem_write(POWER, power)
            s.call(0x2D874)
            self.assertEqual(s.record()[19], expected, power.hex())

    def test_live_reassignment_invalidates_until_disconnect(self):
        # Changed role/index while live still invalidates until explicit
        # disconnect/rejoin (no automatic cleanup assumed).
        for old_idx, new_idx in ((1, 2), (2, 1), (2, 3)):
            with self.subTest(old=old_idx, new=new_idx):
                s = V2Stock()
                s.join(connect(old_idx, 0, seq=8))
                s.ant(1, 0x80, settings(old_idx, 10, 4))
                s.ant(1, 0x80, connect(new_idx, 1, seq=11))
                self.assertEqual(s.byte(WORK + 2), 1)
                self.assertEqual(s.record()[0:4], b"\0\0\0\0")
                self.assertEqual(s.byte(WORK + 0), 11)
                s.idle(301)
                self.assertEqual(s.byte(POWER), 4)
                self.assertEqual(s.record()[0:4], b"\0\0\0\0")
        # Identical page-0x21 re-assertion (common Garmin retransmit) must
        # NOT set dirty and must still allow sleep save.
        s = V2Stock()
        s.join(connect(1, 0, seq=8))
        s.ant(1, 0x80, settings(1, 10, 4))
        s.ant(1, 0x80, connect(1, 1, seq=11))
        self.assertEqual(s.byte(WORK + 2), 0)
        self.assertEqual(s.byte(WORK + 0), 11)
        s.idle(301)
        self.assertEqual(s.byte(POWER), 4)
        self.assertEqual(s.record()[19], 1)
        self.assertEqual(s.record()[7], 1)
        self.assertEqual(s.record()[14], 11)
        # Explicit disconnect clears dirty; a fresh join can then save.
        s = V2Stock()
        s.join(connect(1, 0, seq=8))
        s.ant(1, 0x80, connect(2, 0, seq=11))
        self.assertEqual(s.byte(WORK + 2), 1)
        s.ant(1, 0x80, bytes((0x20, 2, 12, 0, 0, 0, 0, 0)))
        self.assertEqual(s.byte(WORK + 2), 0)
        self.assertEqual(s.byte(LIGHT + 12), 0)
        s.join(connect(1, 0, seq=13))
        self.assertEqual(s.byte(WORK + 2), 0)
        s.ant(1, 0x80, settings(1, 14, 4))
        s.idle(301)
        self.assertEqual(s.record()[19], 1)
        self.assertEqual(s.record()[7], 1)
        self.assertEqual(s.record()[14], 14)

    def test_exact_diff_bytes(self):
        # Only the eight 4-byte hook sites and four CRC bytes differ.
        expected_sites = [0x2C514, 0x2C816, 0x2C8E8, 0x2CA5A, 0x2CAEE,
                          0x2D874, 0x2D8B8, 0x2D8D2]
        allowed = set()
        for site in expected_sites:
            allowed.update(range(site, site + 4))
        allowed.update({0x2F7C6, 0x2F7C7, 0x2FE76, 0x2FE77})
        diff = {BASE + i for i in range(63196) if STOCK[i] != APP[i]}
        self.assertTrue(diff <= allowed, [hex(x) for x in diff - allowed])
        for site in expected_sites:
            self.assertNotEqual(APP[site - BASE:site - BASE + 4],
                                STOCK[site - BASE:site - BASE + 4], hex(site))
        for addr in (0x2F7C6, 0x2F7C7, 0x2FE76, 0x2FE77):
            self.assertNotEqual(APP[addr - BASE], STOCK[addr - BASE])

    def test_long_press_power_cycle_preserves_membership(self):
        s = V2Stock()
        s.join(connect(1, 2, seq=8))
        s.ant(1, 0x80, settings(1, 10, 4))
        # Button-off transition saves snapshot marker 1 before shutdown.
        s.call(0x2D8B0)
        rec = s.record()
        self.assertEqual(rec[19], 1)
        self.assertEqual(rec[7], 1)
        self.assertEqual(rec[8], 2)
        self.assertEqual(rec[14], 10)
        # State-3 long-press wake reset marks marker 2.
        s.cpu.mem_write(POWER, b"\x03")
        s.call(0x2D874)
        self.assertEqual(s.reset, 0x05FA0004)
        rec2 = s.record()
        self.assertEqual(rec2[19], 2)
        s2 = V2Stock(retained=rec2)
        self.assertEqual(s2.byte(LIGHT + 12), 1)
        self.assertEqual(s2.byte(LIGHT + 1), 2)
        first = next(p for p in s2.tx(1, 12) if p[0] == 1)
        self.assertEqual((first[1], first[4]), (1, 10))
        # Button-off with no live membership still clears any stale record.
        s3 = V2Stock()
        s3.set_record(make_record(index=1, marker=2))
        s3.call(0x2D8B0)
        self.assertEqual(s3.record()[0:4], b"\0\0\0\0")

    def test_invalid_records_rejected(self):
        good = bytearray(make_record(index=1, count=0, marker=2))
        variants = {
            "marker_1": lambda r: r.__setitem__(19, 1),
            "marker_0": lambda r: r.__setitem__(19, 0),
            "marker_3": lambda r: r.__setitem__(19, 3),
            "bad_magic": lambda r: r.__setitem__(0, ord("X")),
            "bad_version": lambda r: r.__setitem__(4, 2),
            "bad_length": lambda r: r.__setitem__(5, 19),
            "bad_page": lambda r: r.__setitem__(6, 0x22),
            "index_0": lambda r: r.__setitem__(7, 0),
            "index_6": lambda r: r.__setitem__(7, 6),
            "bad_crc": lambda r: r.__setitem__(15, r[15] ^ 1),
        }
        for name, mutate in variants.items():
            with self.subTest(name=name):
                rec = bytearray(good)
                mutate(rec)
                s = V2Stock(retained=bytes(rec))
                self.assert_unassigned(s)
                self.assertEqual((s.record()[0:4], s.record()[19]),
                                 (b"\0\0\0\0", 0))
                self.assertEqual(s.byte(WORK + 1), 0)

    def test_explicit_disconnect_prevents_restore(self):
        s = V2Stock()
        s.join(connect(1, 2))
        s.ant(1, 0x80, bytes((0x20, 1, 9, 0, 0, 0, 0, 0)))
        self.assertEqual(s.byte(LIGHT + 12), 0)
        s.idle(301)
        self.assertEqual(s.record()[0:4], b"\0\0\0\0")
        s.fire(0x2E740)
        for ch in (0, 1):
            s.ant(ch, 7)
        s.call(0x2D9C4, 8)
        s.pump()
        s2 = V2Stock(retained=s.record())
        self.assert_unassigned(s2)


if __name__ == "__main__":
    unittest.main(verbosity=2)
