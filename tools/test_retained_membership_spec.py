"""Offline policy model. Only the imported Stock harness executes firmware."""
import struct
import unittest
from zlib import crc32

import test_bt_ant_stack as stock
from test_bt_ant_stack import LIGHT, MODE, POWER, STATE, Stock, connect, settings


def valid(page):
    return (len(page) == 8 and page[0] == 0x21 and 1 <= page[1] <= 5
            and page[2] <= 4)


def encode(page, accepted, marker):
    body = b"L508" + bytes((1, 20)) + page + bytes((accepted,))
    return body + struct.pack("<I", crc32(body)) + bytes((marker,))


class Policy:
    """Inputs are confirmed events. Assignment history is independent of RX buffers."""
    def __init__(self):
        self.invalidate()

    def invalidate(self):
        self.record = self.page = self.accepted = None

    def assign(self, page):
        self.invalidate()
        if valid(page):
            self.page, self.accepted = page, page[3]

    def command(self, page):
        if self.page and page[0] == 0x22 and page[1] in (0, self.page[1]):
            self.accepted = page[3]  # fixture uses supported modes only

    def sleep(self, s):
        p = self.page
        self.record = None
        if (p and s.byte(POWER) == 4 and s.byte(LIGHT + 12) == p[1]
                and s.byte(STATE[1]) == 3 and s.byte(STATE[3 if p[1] == 1 else 2]) == 3
                and s.cpu.mem_read(LIGHT + 0x3C, 3) == p[5:]
                and (p[1] != 1 or s.byte(LIGHT + 1) == p[2])):
            self.record = encode(p, self.accepted, 1)

    def wake(self, state, event):
        if (state == 4 and event in (3, 8) and self.record
                and self.record[-1] == 1):
            self.record = self.record[:-1] + b"\x02"
        else:
            self.invalidate()

    def boot(self, confirmed):
        r = self.record
        self.invalidate()
        if not confirmed or not r or len(r) != 20 or r[-1] != 2:
            return None
        p = r[6:14]
        if not valid(p) or r != encode(p, r[14], 2):
            return None
        self.assign(p)
        self.accepted = r[14]
        return p[:3] + r[14:15] + p[4:]  # synthetic input to stock only


class SharedADC(Stock):
    """Model one acquisition by caching the first five driver return values."""
    def __init__(self, **kwargs):
        self.cache = []
        self.requests = 0
        super().__init__(**kwargs)

    def driver(self, cpu, addr, size, data):
        if addr == 0x2F314:
            self.requests += 1
            if 5 < self.requests <= 15:
                cpu.reg_write(stock.ARGS[0], self.cache[(self.requests - 1) % 5])
                cpu.reg_write(stock.arm.UC_ARM_REG_PC, cpu.reg_read(stock.arm.UC_ARM_REG_LR))
                return
        super().driver(cpu, addr, size, data)
        if addr == 0x2F314 and self.requests <= 5:
            self.cache.append(cpu.reg_read(stock.ARGS[0]))


class MembershipTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        stock.StackTests.setUpClass()

    def test_two_cycles_per_role(self):
        for i in range(1, 6):
            with self.subTest(index=i):
                s, policy = Stock(), Policy()
                p = connect(i, 3 if i == 1 else 0)
                s.join(p)
                policy.assign(p)
                ch = 3 if i == 1 else 2
                for seq, event in ((10, 8), (11, 3)):
                    for command in (settings(i, seq, 7), settings(2 if i == 1 else 1, 99, 4)):
                        s.ant(1, 0x80, command)
                        policy.command(command)
                    self.assertEqual(s.word(MODE), 5)
                    self.assertEqual(s.byte(LIGHT + 15), 99)
                    s.idle(301)
                    policy.sleep(s)
                    self.assertEqual(policy.record, encode(p, seq, 1))
                    s.fire(0x2E740)
                    if ch == 3:
                        s.tx(3, 1)
                        s.fire(0x301B0)
                    for channel in (0, 1, ch):
                        s.ant(channel, 7)
                    self.assertEqual(s.byte(LIGHT + 12), 0)
                    policy.wake(s.byte(POWER), event)
                    s.call(0x2D9C4, event)
                    s.pump()
                    self.assertEqual(s.reset, 0x05FA0004)
                    s = Stock(local_join=policy.boot(True))
                    self.assertIsNone(policy.record)
                    self.assertEqual(policy.page, p)
                    self.assertEqual([a[0] for n, a in s.services if n == 0xC4], [ch, 0, 1])
                    self.assertIn((0xD3, (ch, 0x1234, 0x24, 7)), s.services)
                    s.tx(0, 1)
                    s.tx(1, 14)
                    first = next(b for c, b in s.pages if c == 1 and b[0] == 1)
                    self.assertEqual((first[1], first[4]), (i, seq))
                    self.assertEqual((s.byte(LIGHT + 0x30), s.byte(LIGHT + 1)), (i, p[2]))
                    if ch == 3:
                        s.tx(3, 1)
                    else:
                        s.ant(2, 0x80, bytes.fromhex("02 01 4a 00 08 ff 10 28"))
                    self.assertEqual(s.byte(STATE[ch]), 3)
                s.ant(1, 0x80, settings(i, 12, 7))
                self.assertEqual(s.word(MODE), 5)

    def test_disconnect(self):
        for i in (1, 2):
            for target in (0, i):
                s, policy = Stock(), Policy()
                s.join(connect(i))
                policy.assign(connect(i))
                s.idle(301)
                policy.sleep(s)
                self.assertIsNotNone(policy.record)
                s.ant(1, 0x80, bytes((0x20, target, 9, 0, 0, 0, 0, 0)))
                policy.invalidate()
                policy.sleep(s)
                self.assertIsNone(policy.record)
                if not target:
                    self.assertEqual(s.byte(LIGHT + 12), i)
                    self.assertEqual(s.fire(0x301B0), 8192)
                self.assertEqual(s.byte(LIGHT + 12), 0)
                self.assertEqual(s.cpu.mem_read(LIGHT + 0x48, 7), connect(i)[1:])
                policy.wake(4, 8)
                self.assertIsNone(policy.boot(True))

    def test_boot_origin_and_consumption(self):
        policy = Policy()
        for marker, confirmed in ((0, True), (1, True), (2, False)):
            policy.record = encode(connect(1), 8, marker)
            self.assertEqual(Stock(local_join=policy.boot(confirmed)).byte(LIGHT + 12), 0)
            self.assertIsNone(policy.record)
        policy.record = encode(connect(1), 8, 1)
        policy.wake(3, 2)
        self.assertIsNone(policy.boot(True))
        policy.record = encode(connect(1), 8, 2)
        self.assertEqual(policy.boot(True), connect(1))
        self.assertEqual(Stock(local_join=policy.boot(True)).byte(LIGHT + 12), 0)

    def test_invalid_records(self):
        policy = Policy()
        r = encode(connect(2), 10, 2)
        bad = [r[:-1], r + b"x", encode(connect(0), 10, 2), encode(connect(6), 10, 2),
               encode(connect(1, 5), 10, 2), encode(settings(1, 8, 4), 10, 2)]
        for offset in range(len(r)):
            b = bytearray(r)
            b[offset] ^= 1
            if offset < 6:  # independently test header even with matching CRC
                b[15:19] = struct.pack("<I", crc32(b[:15]))
            bad.append(bytes(b))
        for record in bad:
            policy.record = record
            self.assertIsNone(policy.boot(True))
            self.assertIsNone(policy.record)

    def test_timeout_and_reassignment(self):
        policy = Policy()
        policy.record = encode(connect(2), 10, 2)
        s = Stock(local_join=policy.boot(True))
        s.ant(2, 1)
        policy.invalidate()
        s.ant(2, 7)
        s.fire(0x301B0)
        self.assertEqual(s.byte(LIGHT + 12), 0)
        self.assertIsNone(policy.page)
        policy.record = encode(connect(2), 10, 1)
        policy.assign(connect(1))
        self.assertIsNone(policy.record)
        self.assertEqual(policy.accepted, 8)

    def test_battery_freshness(self):
        s = Stock(local_join=connect(1))
        def tails():
            result = []
            for _ in range(24):
                for page in s.tx(1, 1):
                    if page[0] == 0x52:
                        result.append(page[-2:].hex())
                if len(result) == 2:
                    return result
            self.fail("missing battery pages")
        self.assertEqual(tails(), ["4c94", "e6a3"])
        s.volts = (4.10,)
        s.call(0x2D6F0)
        s.pump()
        self.assertEqual(tails(), ["e6a3", "1994"])

    def test_shared_acquisition(self):
        baseline, shared = Stock(), SharedADC()
        self.assertEqual((baseline.reads, shared.requests, shared.reads), (15, 15, 5))
        self.assertEqual(shared.levels, baseline.levels)
        for ch, n in ((1, 14), (0, 320)):
            self.assertEqual(shared.tx(ch, n), baseline.tx(ch, n))
        shared.call(0x2D6F0)
        self.assertEqual(shared.reads, 10)
        # Voltage is injected downstream of driver reads. Model the held input separately.
        changing = Stock(volts=(3.90, 3.90, 4.10))
        self.assertEqual(changing.levels, [80, 80, 100])
        self.assertNotEqual(changing.levels, SharedADC(volts=(3.90,)).levels)


if __name__ == "__main__":
    unittest.main(verbosity=2)
