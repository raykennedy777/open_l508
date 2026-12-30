"""Offline regression tests for L508 0.116. No hardware or writable app image.

Adapted from the project's scratch ant_emu/emu_ant.py. Only selected stock
application functions run. The host supplies events, time, ADC readings and SVC
results. The optional reconnect fixture is a *model*, not a firmware change.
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
APP = (ROOT / "stock_firmware/nrf52/L508_NRF52832_S313_APP.bin").read_bytes()
DATA = (ROOT / "decompilation/nrf52/ram-20003310.bin").read_bytes()
BASE, RETURN = 0x26000, 0x35FF0
LIGHT, RADAR, SECONDARY, MAIN = 0x200066C0, 0x20006798, 0x20007574, 0x200075F8
POWER, MODE, MASK = 0x2000767C, 0x200033D4, 0x200033C4
STATE = (RADAR + 5, LIGHT + 2, SECONDARY + 2, MAIN + 2)
ARGS = (arm.UC_ARM_REG_R0, arm.UC_ARM_REG_R1, arm.UC_ARM_REG_R2, arm.UC_ARM_REG_R3)
# Driver boundaries from the offline scratch harness. No host peripheral access.
STUBS = {
    0x2F1EC, 0x2F2F0, 0x2F200, 0x2F63C, 0x2F5F0, 0x2F8C4, 0x2F7D0,
    0x2D45C, 0x2EE24, 0x2FC28, 0x2721A, 0x27256, 0x30F66, 0x2F744,
    0x2F750, 0x2D554, 0x2F754,
}


def u32(value):
    return struct.pack("<I", value)


def connect(index, count=0, seq=8):
    return bytes((0x21, index, count, seq, 0xFF, 0x34, 0x12, 7))


def settings(index, seq, mode):
    return bytes((0x22, index, 0xFF, seq, 0xFF, 0xFF, mode << 2, 0xFF))


def sleep_record(join, last_accepted, live_index):
    """Host policy for known test networks. Never infer membership from old RX data."""
    if not join or len(join) != 8 or join[0] != 0x21 or join[1] != live_index:
        return None
    if not 1 <= live_index <= 5 or join[2] > 4:
        return None
    # Model a local connect-equivalent event with the last accepted sequence.
    return join[:3] + bytes([last_accepted]) + join[4:]


class Stock:
    def __init__(self, *, local_join=None, volts=(3.90, 3.90, 3.90)):
        self.queue = deque()
        self.timers, self.active = {}, {}
        self.pages, self.services, self.levels = [], [], []
        self.volts = volts
        self.reads = 0
        self.reset = None
        self.cpu = cpu = uc.Uc(uc.UC_ARCH_ARM, uc.UC_MODE_THUMB | uc.UC_MODE_MCLASS)
        cpu.ctl_set_cpu_model(arm.UC_CPU_ARM_CORTEX_M4)
        # Page zero accommodates a stock init store. Peripherals are local memory.
        for addr, size in ((0, 0x1000), (BASE, 0x10000), (0x20000000, 0x10000),
                           (0x10000000, 0x2000), (0x40000000, 0x20000),
                           (0x50000000, 0x1000), (0xE000E000, 0x1000)):
            cpu.mem_map(addr, size)
        cpu.mem_write(BASE, APP)
        cpu.mem_protect(BASE, 0x10000, uc.UC_PROT_READ | uc.UC_PROT_EXEC)
        cpu.mem_write(0x20003310, DATA)
        cpu.mem_write(0x10000060, u32(27711))
        cpu.mem_write(0x10001080, b"\xff" * 12)
        cpu.reg_write(arm.UC_ARM_REG_C1_C0_2, 0xF00000)
        cpu.reg_write(arm.UC_ARM_REG_FPEXC, 0x40000000)
        cpu.hook_add(uc.UC_HOOK_INTR, self.service)
        cpu.hook_add(uc.UC_HOOK_CODE, self.driver)
        for addr, end in ((0x50000508, 0x5000050F), (0xE000ED0C, 0xE000ED0F)):
            cpu.hook_add(uc.UC_HOOK_MEM_WRITE, self.mmio, begin=addr, end=end)
        for fn in (0x305DC, 0x30630, 0x2CEC8, 0x2C928, 0x2D9DC, 0x2D9A0):
            self.call(fn)
        # Supply the two radio timers without running the GPIO driver.
        ptr = self.word(0x2E7D8)
        self.timers[self.word(ptr)] = self.word(0x2E7D4) & ~1
        self.timers[self.word(ptr + 4)] = 0x2E740
        if local_join is not None:
            self.ant(1, 0x80, local_join)  # synthetic event before channel 1 opens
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
            cpu.mem_write(0x50000504, u32(old | value if addr == 0x50000508 else old & ~value))

    def driver(self, cpu, addr, size, _):
        if addr == 0x2F314:
            self.reads += 1
        elif addr == 0x2F214:
            voltage = self.volts[min(len(self.levels), len(self.volts) - 1)]
            cpu.reg_write(arm.UC_ARM_REG_S0, int.from_bytes(struct.pack("<f", voltage / 4), "little"))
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
            raise RuntimeError(f"app error from {cpu.reg_read(arm.UC_ARM_REG_LR):#x}")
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
            if channel == 0:  # supply empty radar frames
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
        else:  # secondary enters open state on shared RX, not TX
            self.ant(2, 0x80, bytes.fromhex("02 01 4a 00 08 ff 10 28"))

    def radar_mask(self, value):
        self.cpu.mem_write(MASK, u32(value))
        self.call(0x2E20C)
        self.pump()


class StackTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        if (len(APP) != 63196 or crc32(APP) != 0x1C4C60E0
                or sha256(APP).hexdigest() != "e3b1161bb37e53262ef745346682d483b72cb7ab0d401af3ee24c4a4823d356d"
                or sha256(DATA).hexdigest() != "61e80b88dfbf81969a363ee1b61b91c021930bab1313a6b8ebc33af928f12e29"):
            raise ValueError("unexpected firmware or RAM fixture")

    def sleep_wake(self, index, count=0, event=8):
        s = Stock()
        joined = connect(index, count)
        s.join(joined)
        s.ant(1, 0x80, settings(index, 9, 7))
        self.assertEqual(s.word(MODE), 5)
        s.ant(1, 0x80, settings(index, 10, 4))
        self.assertEqual(s.word(MODE), 0)
        self.assertEqual(s.byte(LIGHT + 15), 10)
        s.idle(301)
        self.assertEqual(s.byte(POWER), 4)
        self.assertIn(0x74, [svc for svc, _ in s.services])
        self.assertEqual(s.byte(0x2000349A), 0)
        record = sleep_record(joined, 10, s.byte(LIGHT + 12))
        self.assertIsNotNone(record)
        self.assertEqual(s.fire(0x2E740), 16384)
        shared = 3 if index == 1 else 2
        if shared == 3:
            self.assertEqual(s.tx(3, 1)[0][:2], b"\x00\x20")
            self.assertEqual(s.fire(0x301B0), 8192)
        self.assertEqual([r[0] for svc, r in s.services if svc == 0xC5], [0, 1, shared])
        for channel in (0, 1, shared):
            s.ant(channel, 7)
        self.assertEqual([s.byte(a) for a in STATE], [0] * 4)
        self.assertEqual(s.byte(LIGHT + 12), 0)
        s.call(0x2D9C4, event)
        s.pump()
        self.assertEqual(s.reset, 0x05FA0004)
        self.assertEqual(s.cpu.mem_read(BASE, len(APP)), APP)
        return record

    def test_stock_wake_and_controller_rejoin(self):
        self.sleep_wake(1)
        s = Stock()
        self.assertEqual(s.byte(0x2000349A), 1)
        self.assertEqual(s.byte(LIGHT + 12), 0)
        s.ant(1, 0x80, settings(1, 11, 7))
        self.assertEqual(s.word(MODE), 0)
        self.assertIn(bytes.fromhex("01 00 4a 00 0b ff 10 28"), s.tx(1, 14))
        s.ant(1, 0x80, connect(1, seq=12))
        s.ant(1, 0x80, settings(1, 13, 7))
        self.assertEqual(s.word(MODE), 5)

    def test_local_reconnect_model(self):
        for index, count, event in [(1, 0, 8), (1, 3, 3), (2, 0, 8),
                                    (3, 0, 8), (4, 0, 8), (5, 0, 8)]:
            with self.subTest(index=index, count=count, event=event):
                record = self.sleep_wake(index, count, event)
                s = Stock(local_join=record)
                shared = 3 if index == 1 else 2
                self.assertEqual([r[0] for svc, r in s.services if svc == 0xC4], [shared, 0, 1])
                self.assertIn((0xD3, (shared, 0x1234, 0x24, 7)), s.services)
                self.assertEqual(s.byte(LIGHT + 1), count)
                self.assertEqual(s.byte(LIGHT + 0x30), index)
                self.assertEqual(s.cpu.mem_read(LIGHT + 0x3C, 3), record[5:])
                self.assertEqual(next(p[0] for ch, p in s.pages if ch == 1), 0x12)
                first = next(p for p in s.tx(1, 12) if p[0] == 1)
                self.assertEqual((first[1], first[4]), (index, 10))
                s.ant(1, 0x80, settings(index, 11, 7))
                self.assertEqual(s.word(MODE), 5)
                s.ant(1, 0x80, settings(2 if index == 1 else 1, 12, 4))
                self.assertEqual(s.word(MODE), 5)
                self.assertEqual(s.byte(LIGHT + 15), 12)  # wrong target still echoed
                s.ant(1, 0x80, settings(0, 13, 4))
                self.assertEqual(s.word(MODE), 0)
                self.assertEqual(s.cpu.mem_read(BASE, len(APP)), APP)

    def test_disconnect_leaves_old_connect_payload(self):
        for index in (1, 2):
            s = Stock()
            s.join(connect(index))
            s.ant(1, 0x80, bytes((0x20, index, 9, 0, 0, 0, 0, 0)))
            self.assertEqual(s.byte(LIGHT + 12), 0)
            stale = bytes(s.cpu.mem_read(LIGHT + 0x48, 7))
            self.assertEqual(stale, connect(index)[1:])
            self.assertIsNone(sleep_record(b"\x21" + stale, 9, s.byte(LIGHT + 12)))
        for invalid in (None, b"", connect(0), connect(6), connect(1, 5), settings(1, 2, 4)):
            self.assertIsNone(sleep_record(invalid, 9, invalid[1] if invalid else 0))

    def test_secondary_timeout(self):
        s = Stock(local_join=connect(2))
        s.ant(2, 1)
        s.ant(2, 7)
        self.assertEqual(s.fire(0x301B0), 8192)
        self.assertEqual(s.byte(LIGHT + 12), 0)

    def test_changed_assignment_while_open(self):
        for index in (1, 2):
            with self.subTest(index=index):
                s = Stock()
                s.join(connect(index))
                s.tx(1, 14)
                before = len(s.services)
                changed = connect(index, seq=9)[:5] + bytes.fromhex("78 56 09")
                s.ant(1, 0x80, changed)
                self.assertEqual(s.tx(1, 1)[0], bytes.fromhex("12 ff ff ff ff 78 56 09"))
                self.assertFalse(any(n in (0xC5, 0xC4, 0xD3) for n, _ in s.services[before:]))
                s.ant(1, 0x80, connect(2 if index == 1 else 1, seq=10))
                self.assertEqual(sorted(s.byte(a) for a in STATE[2:]), [2, 3])
                self.assertFalse(any(n == 0xC5 for n, _ in s.services[before:]))

    def test_sleep_before_shared_channel_finishes_opening(self):
        for index, shared in ((1, 3), (2, 2)):
            s = Stock()
            s.tx(0, 1)
            s.tx(1, 1)
            s.ant(1, 0x80, connect(index))
            s.idle(301)
            s.fire(0x2E740)
            if shared == 3:
                s.fire(0x301B0)
            self.assertEqual(s.byte(LIGHT + 12), 0)
            self.assertEqual(s.byte(STATE[shared]), 2)
            self.assertEqual([r[0] for svc, r in s.services if svc == 0xC5], [0, 1])

    def test_advertising_gate(self):
        s = Stock()
        for handle, expected in ((0xFFFF, [0x74, 0x73]), (1, [])):
            s.cpu.mem_write(0x20003812, struct.pack("<H", handle))
            before = len(s.services)
            s.call(0x2EEB4)
            self.assertEqual([n for n, _ in s.services[before:]], expected)

    def test_battery_pipeline(self):
        s = Stock()
        self.assertEqual(s.reads, 15)
        self.assertEqual(s.levels, [80, 80, 80])
        for channel, length, expected in ((1, 14, [7, 13]), (0, 320, [127, 319])):
            pages = s.tx(channel, length)
            self.assertEqual([i for i, p in enumerate(pages) if p[0] == 0x52], expected)
            self.assertEqual([pages[i].hex() for i in expected],
                             ["52ff010000004c94", "52ff01080000e6a3"])
        self.assertEqual(s.reads, 15)  # TX scheduling itself does not resample
        s.volts = (4.10,)
        s.call(0x2D6F0)
        s.pump()
        self.assertEqual(s.reads, 20)
        self.assertEqual([p[-2:].hex() for p in s.tx(1, 12) if p[0] == 0x52],
                         ["e6a3", "1994"])

    def test_open_samples_can_differ(self):
        s = Stock(volts=(3.90, 3.90, 4.10))
        self.assertEqual(s.levels, [80, 80, 100])
        self.assertEqual([p[-2:].hex() for p in s.tx(1, 14) if p[0] == 0x52],
                         ["4c94", "1994"])

    def test_light_battery_spacing_depends_on_count(self):
        for count in range(5):
            s = Stock()
            s.join(connect(1, count))
            positions = [i for i, p in enumerate(s.tx(1, 36)) if p[0] == 0x52]
            self.assertGreaterEqual(len(positions), 3)
            self.assertEqual({b - a for a, b in zip(positions, positions[1:])}, {5 + max(1, count)})

    def test_sleep_gate(self):
        for minutes, elapsed, handle, expected in ((5, 299, 0xFFFF, 2), (5, 300, 0xFFFF, 4),
                                                   (5, 301, 1, 2), (0, 10**6, 0xFFFF, 2)):
            with self.subTest(minutes=minutes, elapsed=elapsed, handle=handle):
                s = Stock()
                s.cpu.mem_write(0x20003470, u32(minutes))
                s.cpu.mem_write(0x20003812, struct.pack("<H", handle))
                s.idle(elapsed)
                self.assertEqual(s.byte(POWER), expected)

    def test_reopen_while_closing(self):
        for early in (False, True):
            s = Stock()
            s.join(connect(1))
            s.radar_mask(0x40)
            s.fire(0x2E740)
            self.assertEqual([s.byte(a) for a in STATE[:2]], [1, 1])
            s.fire(0x301B0)
            self.assertEqual(s.byte(LIGHT + 12), 0)
            if early:
                s.radar_mask(0x7F)
            for ch in (0, 1, 3):
                s.ant(ch, 7)
            if not early:
                s.radar_mask(0x7F)
            self.assertTrue(s.word(0x50000504) & (1 << 11))
            self.assertEqual([s.byte(a) for a in STATE[:2]], [0, 0] if early else [2, 2])
            self.assertEqual(s.byte(LIGHT + 12), 0)


if __name__ == "__main__":
    unittest.main(verbosity=2)
