#!/usr/bin/env python3
"""Offline Unicorn tests for the retained-membership patch candidate.

Runs the actual patched stock 0.116 image (builds/nrf_membership_patch_crc_l508.bin)
in Unicorn 2.1.4 with the same driver/SVC stubs as tools/test_bt_ant_stack.py.
No BLE, ANT radio, hardware or live device is accessed.

Verifies: cold boot, save at automatic sleep, wake marker, restore on boot
(indices 1..5, sub-counts 0..4, motion and short-press wakes), first page 1
and sustained page 0x22 control without a new page 0x21, repeated sleep
cycles, record consumption, disconnect/button-off/user-reset invalidation,
invalid/corrupt record rejection, and CRC32 preservation.
"""
from collections import deque
from hashlib import sha256
from pathlib import Path
import struct
import unittest
from zlib import crc32

import unicorn as uc
from unicorn import arm_const as arm

ROOT = Path(__file__).resolve().parents[1]
STOCK = (ROOT / "stock_firmware/nrf52/L508_NRF52832_S313_APP.bin").read_bytes()
DATA = (ROOT / "decompilation/nrf52/ram-20003310.bin").read_bytes()
CAND_CRC = (ROOT / "builds/nrf_membership_patch_crc_l508.bin").read_bytes()
CAND_RAW = (ROOT / "builds/nrf_membership_patch_l508.bin").read_bytes()
APP = CAND_CRC
BASE, RETURN = 0x26000, 0x35FF0
LIGHT, RADAR, SECONDARY, MAIN = 0x200066C0, 0x20006798, 0x20007574, 0x200075F8
POWER, MODE, MASK = 0x2000767C, 0x200033D4, 0x200033C4
STATE = (RADAR + 5, LIGHT + 2, SECONDARY + 2, MAIN + 2)
REC = 0x20009700
MAGIC = 0x3830354C
def decode_bl(addr, data):
    hw1, hw2 = struct.unpack_from("<HH", data, addr - BASE)
    S = (hw1 >> 10) & 1
    imm10 = hw1 & 0x3FF
    J1 = (hw2 >> 13) & 1
    J2 = (hw2 >> 11) & 1
    imm11 = hw2 & 0x7FF
    I1 = (~(J1 ^ S)) & 1
    I2 = (~(J2 ^ S)) & 1
    off = (S << 24) | (I1 << 23) | (I2 << 22) | (imm10 << 12) | (imm11 << 1)
    if S:
        off -= 1 << 25
    return addr + 4 + off


# Restore hook is called by the patched BL at 0x2C4E8; decode it from image.
RESTORE_HOOK = decode_bl(0x2C514, CAND_CRC)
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


class PatchedStock:
    def __init__(self, *, image=APP, retained=None, volts=(3.90, 3.90, 3.90),
                 run_restore_hook=True):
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
                           (0x20000000, 0x10000),
                           (0x10000000, 0x2000), (0x40000000, 0x20000),
                           (0x50000000, 0x1000), (0xE000E000, 0x1000)):
            cpu.mem_map(addr, size)
        cpu.mem_write(BASE, image)
        cpu.mem_protect(BASE, 0x10000,
                        uc.UC_PROT_READ | uc.UC_PROT_EXEC)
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
        if run_restore_hook:
            # Execute the real patched BL at 0x2C514; restore_hook tail-calls
            # stock 0x2D6AC, and execution stops on return at 0x2C518.
            self.run_until(0x2C514, 0x2C518)
        else:
            self.call(0x2D6AC)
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
        self.cpu.mem_write(0x20003494,
                           u32(self.word(0x2000331C) + seconds))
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
        """Join, accept mode, sleep (save), teardown, wake reset (marker 2)."""
        self.join(connect(index, count, seq=seq_join))
        self.ant(1, 0x80, settings(index, seq_accept - 1, 7))
        if self.word(MODE) != 5:
            raise AssertionError("mode did not accept QuickFlash")
        self.ant(1, 0x80, settings(index, seq_accept, 4))
        if self.word(MODE) != 0:
            raise AssertionError("mode did not accept Solid")
        self.idle(301)
        if self.byte(POWER) != 4:
            raise AssertionError("did not enter sleep state")
        rec_sleep = self.record()
        # Save hook ran before teardown and committed marker 1.
        if rec_sleep[19] != 1:
            raise AssertionError(f"marker {rec_sleep[19]} != 1")
        expect = (b"L508" + bytes((1, 20, 0x21, index, count, seq_join,
                                    0xFF, 0x34, 0x12, 7, seq_accept)))
        if rec_sleep[:15] != expect:
            raise AssertionError((rec_sleep[:15].hex(), expect.hex()))
        if struct.unpack_from("<I", rec_sleep, 15)[0] != (
                crc32(rec_sleep[:15]) & 0xFFFFFFFF):
            raise AssertionError("saved CRC mismatch")
        # Teardown clears live membership but must keep the saved record.
        self.fire(0x2E740)
        shared = 3 if index == 1 else 2
        if shared == 3:
            if self.tx(3, 1)[0][:2] != b"\x00\x20":
                raise AssertionError("missing main sleep page 0x20")
            self.fire(0x301B0)
        for channel in (0, 1, shared):
            self.ant(channel, 7)
        if self.byte(LIGHT + 12) != 0:
            raise AssertionError("live index not cleared by teardown")
        if self.record() != rec_sleep:
            raise AssertionError("sleep teardown altered saved record")
        # Motion / short press transitions to reset and marks wake.
        self.call(0x2D9C4, event)
        self.pump()
        if self.reset != 0x05FA0004:
            raise AssertionError("wake did not reset")
        rec_wake = self.record()
        if rec_wake[:19] != rec_sleep[:19] or rec_wake[19] != 2:
            raise AssertionError("wake marker not set to 2")
        return rec_wake


class MembershipPatchTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        if sha256(STOCK).hexdigest() != (
                "e3b1161bb37e53262ef745346682d483b72cb7ab0d401af3ee"
                "24c4a4823d356d"):
            raise ValueError("unexpected stock firmware")
        if sha256(DATA).hexdigest() != (
                "61e80b88dfbf81969a363ee1b61b91c021930bab1313a6b8eb"
                "c33af928f12e29"):
            raise ValueError("unexpected RAM fixture")
        if len(CAND_CRC) != 63196 or crc32(CAND_CRC) & 0xFFFFFFFF != 0x1C4C60E0:
            raise ValueError("CRC-preserving candidate mismatch")
        if len(CAND_RAW) != 63196:
            raise ValueError("raw candidate size mismatch")

    def assert_unassigned(self, s):
        self.assertEqual(s.byte(LIGHT + 12), 0)
        self.assertEqual(s.byte(LIGHT + 0x30), 0)
        self.assertEqual([s.byte(a) for a in STATE[2:]], [0, 0])
        self.assertEqual([s.byte(a) for a in STATE[:2]], [2, 2])
        opens = [a[0] for n, a in s.services if n == 0xC4]
        self.assertEqual(opens, [0, 1], opens)

    def test_cold_boot_and_absent_record(self):
        s = PatchedStock()
        self.assert_unassigned(s)
        self.assertEqual(s.record()[0:4], b"\0\0\0\0")
        self.assertEqual(s.record()[19], 0)

    def test_indices_1_to_5_motion_and_button_wake(self):
        # Indices 1..5 with motion wake; index 1 also with short press,
        # and main/secondary counts varying.
        cases = [(1, 0, 8), (1, 3, 3), (2, 0, 8), (2, 2, 8),
                 (3, 0, 8), (4, 1, 8), (5, 4, 8)]
        for index, count, event in cases:
            with self.subTest(index=index, count=count, event=event):
                s = PatchedStock()
                rec_wake = s.sleep_to_reset(index, count, event)
                s2 = PatchedStock(retained=rec_wake)
                shared = 3 if index == 1 else 2
                # Shared channel requested before ordinary channels; saved
                # device number/type used on channel 2/3 (type 0x24).
                opens = [a[0] for n, a in s2.services if n == 0xC4]
                self.assertEqual(opens, [shared, 0, 1], opens)
                self.assertIn((0xD3, (shared, 0x1234, 0x24, 7)),
                              s2.services)
                self.assertEqual(s2.byte(LIGHT + 12), index)
                self.assertEqual(s2.byte(LIGHT + 0x30), index)
                self.assertEqual(s2.byte(LIGHT + 1), count)
                self.assertEqual(bytes(s2.cpu.mem_read(LIGHT + 0x3C, 3)),
                                 bytes.fromhex("34 12 07"))
                # Consumed before publication.
                self.assertEqual(s2.record()[0:4], b"\0\0\0\0")
                self.assertEqual(s2.record()[19], 0)
                # First page 1 carries old index and last accepted sequence.
                pages1 = s2.tx(1, 12)
                first = next(p for p in pages1 if p[0] == 1)
                self.assertEqual((first[1], first[4]), (index, 10))
                # Matching page 0x22 changes mode with no new page 0x21.
                s2.ant(1, 0x80, settings(index, 11, 7))
                self.assertEqual(s2.word(MODE), 5)
                # Wrong target ignored; stock still echoes sequence.
                other = 2 if index == 1 else 1
                s2.ant(1, 0x80, settings(other, 12, 4))
                self.assertEqual(s2.word(MODE), 5)
                self.assertEqual(s2.byte(LIGHT + 15), 12)
                # Broadcast target 0 applies.
                s2.ant(1, 0x80, settings(0, 13, 4))
                self.assertEqual(s2.word(MODE), 0)

    def test_repeated_sleep_cycles_without_new_connect(self):
        s = PatchedStock()
        rec = s.sleep_to_reset(1, 2, 8)
        for cycle in range(3):
            with self.subTest(cycle=cycle):
                s = PatchedStock(retained=rec)
                self.assertEqual(s.byte(LIGHT + 12), 1)
                self.assertEqual(s.byte(LIGHT + 1), 2)
                # First page 1 correct.
                first = next(p for p in s.tx(1, 12) if p[0] == 1)
                self.assertEqual((first[1], first[4]), (1, 10))
                # Sleep again without any new page 0x21 in this boot.
                s.idle(301)
                self.assertEqual(s.byte(POWER), 4)
                self.assertEqual(s.record()[19], 1)
                self.assertEqual(s.record()[0:4], b"L508")
                s.fire(0x2E740)
                self.assertEqual(s.tx(3, 1)[0][:2], b"\x00\x20")
                s.fire(0x301B0)
                for ch in (0, 1, 3):
                    s.ant(ch, 7)
                s.call(0x2D9C4, 8)
                s.pump()
                self.assertEqual(s.reset, 0x05FA0004)
                rec = s.record()
                self.assertEqual(rec[19], 2)
                self.assertEqual(rec[7], 1)
                self.assertEqual(rec[14], 10)

    def test_explicit_disconnect_invalidates_and_prevents_restore(self):
        s = PatchedStock()
        s.join(connect(1, 2))
        self.assertEqual(s.byte(LIGHT + 12), 1)
        # Disconnect addressed to our index: page 0x20 handler.
        s.ant(1, 0x80, bytes((0x20, 1, 9, 0, 0, 0, 0, 0)))
        self.assertEqual(s.byte(LIGHT + 12), 0)
        self.assertEqual(s.record()[0:4], b"\0\0\0\0")
        self.assertEqual(s.record()[19], 0)
        # Sleep without membership clears/keeps record invalid; wake reset
        # then boot must stay unassigned.
        s.idle(301)
        self.assertEqual(s.byte(POWER), 4)
        self.assertEqual(s.record()[0:4], b"\0\0\0\0")
        s.fire(0x2E740)
        for ch in (0, 1):
            s.ant(ch, 7)
        s.call(0x2D9C4, 8)
        s.pump()
        rec = s.record()
        self.assertEqual(rec[0:4], b"\0\0\0\0")
        s2 = PatchedStock(retained=rec)
        self.assert_unassigned(s2)

    def test_invalidation_hooks_clear_existing_record(self):
        rec = make_record(index=1, marker=2)
        # Page 0x20 disconnect hook.
        s = PatchedStock()
        s.set_record(rec)
        s.ant(1, 0x80, bytes((0x20, 1, 9, 0, 0, 0, 0, 0)))
        self.assertEqual(s.record()[0:4], b"\0\0\0\0")
        self.assertEqual(s.record()[19], 0)
        # Button-off transition handler 0x2D8B0.
        s = PatchedStock()
        s.set_record(rec)
        s.call(0x2D8B0)
        self.assertEqual(s.record()[0:4], b"\0\0\0\0")
        self.assertEqual(s.record()[19], 0)
        # User reset W 0x13 reset sequence at 0x2C816.
        s = PatchedStock()
        s.set_record(rec)
        s.call(0x2C816)
        self.assertEqual(s.reset, 0x05FA0004)
        self.assertEqual(s.record()[0:4], b"\0\0\0\0")
        self.assertEqual(s.record()[19], 0)
        # Wake hook only marks state 4; state 3 stays marker 1.
        s = PatchedStock()
        s.set_record(make_record(index=1, marker=1))
        s.cpu.mem_write(POWER, b"\x03")
        s.call(0x2D874)
        self.assertEqual(s.record()[19], 1)
        s = PatchedStock()
        s.set_record(make_record(index=1, marker=1))
        s.cpu.mem_write(POWER, b"\x04")
        s.call(0x2D874)
        self.assertEqual(s.record()[19], 2)

    def test_invalid_records_rejected_and_consumed(self):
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
            "count_5": lambda r: r.__setitem__(8, 5),
            "bad_crc": lambda r: r.__setitem__(15, r[15] ^ 1),
        }
        for name, mutate in variants.items():
            with self.subTest(name=name):
                rec = bytearray(good)
                mutate(rec)
                s = PatchedStock(retained=bytes(rec))
                self.assert_unassigned(s)
                self.assertEqual(s.record()[0:4], b"\0\0\0\0")
                self.assertEqual(s.record()[19], 0)

    def test_crc_preserved_and_no_unexpected_pages(self):
        self.assertEqual(crc32(CAND_CRC) & 0xFFFFFFFF, 0x1C4C60E0)
        self.assertEqual(len(CAND_CRC), 63196)
        # Candidate differs from stock in exactly three app pages.
        diff_pages = sorted({(0x26000 + i) >> 12
                             for i in range(63196)
                             if STOCK[i] != CAND_CRC[i]})
        self.assertEqual(diff_pages, [0x26, 0x2C, 0x2D])
        # First 0x100 vector table: only stock-zero slots changed.
        for word in range(64):
            a = struct.unpack_from("<I", STOCK, word * 4)[0]
            b = struct.unpack_from("<I", CAND_CRC, word * 4)[0]
            if a != b:
                self.assertEqual(a, 0)
                self.assertIn(word, (set(range(7, 11)) | {46, 47} |
                                     set(range(55, 64))))


if __name__ == "__main__":
    unittest.main(verbosity=2)
