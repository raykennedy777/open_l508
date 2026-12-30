"""Offline stock event traces plus the host Policy. No candidate image runs.

The host supplies revocation, reset provenance and local reconnect. A stock
channel request is observable here, actual peer availability is not.
"""
import unittest
from zlib import crc32

import test_bt_ant_stack as stock
from test_bt_ant_stack import LIGHT, MODE, POWER, STATE, Stock, connect, settings, u32
from test_retained_membership_spec import Policy, encode


def shared_channel(index):
    return 3 if index == 1 else 2


def disconnect(target):
    return bytes((0x20, target, 9, 0, 0, 0, 0, 0))


def lifecycle(s, start):
    return [(svc, args[0]) for svc, args in s.services[start:]
            if svc in (0xC5, 0xC3, 0xC2, 0xD3, 0xC4)]


class RetainedEdges(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        stock.StackTests.setUpClass()

    def joined(self, page):
        s, policy = Stock(), Policy()
        s.join(page)
        policy.assign(page)
        self.assertEqual(s.byte(STATE[shared_channel(page[1])]), 3)
        return s, policy

    def finish_shutdown(self, s, channel):
        self.assertEqual(s.fire(0x2E740), 16384)
        if channel == 3:
            self.assertEqual(s.tx(3, 1)[0][:2], b"\x00\x20")
            self.assertEqual(s.fire(0x301B0), 8192)
        for ch in (0, 1, channel):
            s.ant(ch, 7)
        self.assertEqual([s.byte(a) for a in STATE], [0] * 4)
        self.assertEqual(s.byte(LIGHT + 12), 0)

    def test_broadcast_revokes_before_delayed_cleanup(self):
        for index in range(1, 6):
            with self.subTest(index=index):
                p = connect(index)
                s, policy = self.joined(p)
                s.idle(301)
                policy.sleep(s)
                self.assertEqual(policy.record, encode(p, 8, 1))
                start = len(s.services)
                s.ant(1, 0x80, disconnect(0))
                policy.invalidate()  # inbound broadcast during pending teardown
                self.assertIsNone(policy.record)
                self.assertEqual(s.byte(LIGHT + 12), index)
                self.assertEqual(lifecycle(s, start), [])
                policy.sleep(s)  # old index and open channels still look eligible
                self.assertIsNone(policy.record)
                policy.wake(4, 8)
                self.assertIsNone(policy.boot(True))
                # Independently let the original stock instance finish its delay.
                self.assertEqual(s.fire(0x301B0), 8192)
                self.assertEqual(lifecycle(s, start), [(0xC5, shared_channel(index))])
                self.assertEqual(s.byte(LIGHT + 12), 0)
                self.assertEqual(s.cpu.mem_read(LIGHT + 0x48, 7), p[1:])

    def test_secondary_timeout_revokes_before_close_and_timer(self):
        for index in range(2, 6):
            with self.subTest(index=index):
                policy = Policy()
                policy.record = encode(connect(index), 15, 2)
                s = Stock(local_join=policy.boot(True))
                self.assertEqual(s.byte(STATE[2]), 2)  # searching, no peer RX
                s.ant(2, 1)
                policy.invalidate()
                self.assertEqual(s.byte(STATE[2]), 1)
                self.assertIsNone(policy.page)
                s.ant(2, 7)
                self.assertEqual(s.byte(STATE[2]), 0)
                self.assertEqual(s.byte(LIGHT + 12), index)
                s.idle(301)
                policy.sleep(s)
                self.assertIsNone(policy.record)
                self.assertEqual(s.fire(0x301B0), 8192)
                self.assertEqual(s.byte(LIGHT + 12), 0)
                policy.wake(4, 3)
                self.assertIsNone(policy.boot(True))

    def test_live_reassignment_needs_confirmed_channel_replacement(self):
        for index in (1, 2):
            with self.subTest(index=index):
                ch = shared_channel(index)
                s, policy = self.joined(connect(index))
                changed = connect(index, seq=9)[:5] + bytes.fromhex("78 56 09")
                start = len(s.services)
                s.ant(1, 0x80, changed)
                policy.invalidate()  # withhold replacement until actual reconfiguration
                self.assertEqual(s.cpu.mem_read(LIGHT + 0x3C, 3), changed[5:])
                self.assertEqual(s.byte(STATE[ch]), 3)
                self.assertEqual(lifecycle(s, start), [])  # stock only changed RAM
                s.idle(301)
                policy.sleep(s)
                self.assertIsNone(policy.record)

                # Positive control with explicit controller disconnect and new join.
                s, policy = self.joined(connect(index))
                start = len(s.services)
                s.ant(1, 0x80, disconnect(index))
                policy.invalidate()
                s.ant(ch, 7)
                s.join(changed)
                self.assertEqual(lifecycle(s, start),
                                 [(svc, ch) for svc in (0xC5, 0xC3, 0xC2, 0xD3, 0xC4)])
                self.assertIn((0xD3, (ch, 0x5678, 0x24, 9)), s.services[start:])
                self.assertEqual(s.byte(STATE[ch]), 3)
                policy.assign(changed)
                s.idle(301)
                policy.sleep(s)
                self.assertEqual(policy.record, encode(changed, 9, 1))

    def test_role_change_during_open_leaves_two_stock_channels(self):
        for old, new in ((1, 5), (5, 1)):
            with self.subTest(old=old, new=new):
                s, policy = self.joined(connect(old))
                start = len(s.services)
                s.ant(1, 0x80, connect(new, seq=9))
                policy.invalidate()
                self.assertEqual(s.byte(STATE[shared_channel(old)]), 3)
                self.assertEqual(s.byte(STATE[shared_channel(new)]), 2)
                self.assertNotIn((0xC5, shared_channel(old)), lifecycle(s, start))
                s.idle(301)
                policy.sleep(s)
                self.assertIsNone(policy.record)

    def test_button_off_and_long_press_reset_do_not_restore(self):
        for index in (1, 5):
            with self.subTest(index=index):
                p = connect(index)
                s, policy = self.joined(p)
                s.call(0x2D9C4, 2)
                s.pump()
                self.assertEqual(s.byte(POWER), 3)
                self.assertIsNone(s.reset)
                policy.invalidate()
                self.finish_shutdown(s, shared_channel(index))
                policy.record = encode(p, 9, 1)  # even a stale prepared record must fail
                policy.wake(s.byte(POWER), 2)
                s.call(0x2D9C4, 2)
                s.pump()
                self.assertEqual(s.reset, 0x05FA0004)
                self.assertIsNone(policy.record)
                cold = Stock(local_join=policy.boot(True))
                self.assertEqual(cold.byte(LIGHT + 12), 0)
                self.assertEqual([a[0] for n, a in cold.services if n == 0xC4], [0, 1])

    def test_mixed_wakes_all_indices_and_connect_counts(self):
        for index in range(1, 6):
            for count in range(5):
                with self.subTest(index=index, count=count):
                    p = connect(index, count)
                    ch = shared_channel(index)
                    s, policy = self.joined(p)
                    for event, seq in ((8, 254), (3, 255), (8, 0)):
                        cmd = settings(index, seq, 7)
                        s.ant(1, 0x80, cmd)
                        self.assertEqual(s.word(MODE), 5)
                        policy.command(cmd)
                        s.idle(301)
                        policy.sleep(s)
                        self.assertEqual(policy.record, encode(p, seq, 1))
                        self.finish_shutdown(s, ch)
                        policy.wake(s.byte(POWER), event)
                        s.call(0x2D9C4, event)
                        s.pump()
                        self.assertEqual(s.reset, 0x05FA0004)
                        self.assertEqual(policy.record, encode(p, seq, 2))
                        s = Stock(local_join=policy.boot(True))
                        self.assertIsNone(policy.record)
                        self.assertEqual(policy.page, p)
                        self.assertEqual([a[0] for n, a in s.services if n == 0xC4], [ch, 0, 1])
                        self.assertIn((0xD3, (ch, 0x1234, 0x24, 7)), s.services)
                        self.assertEqual(s.byte(LIGHT + 1), count if index == 1 else 0)
                        self.assertEqual(s.byte(LIGHT + 0x30), index)
                        s.tx(0, 1)
                        s.tx(1, 14)
                        first = next(b for c, b in s.pages if c == 1 and b[0] == 1)
                        self.assertEqual((first[1], first[4]), (index, seq))
                        if ch == 3:
                            s.tx(3, 1)
                        else:
                            s.ant(2, 0x80, bytes.fromhex("02 01 4a 00 08 ff 10 28"))
                        self.assertEqual(s.byte(STATE[ch]), 3)
                    s.ant(1, 0x80, settings(index, 1, 7))
                    self.assertEqual(s.word(MODE), 5)

    def test_stock_wrong_target_echo_is_not_policy_acceptance(self):
        for index in (1, 5):
            with self.subTest(index=index):
                p = connect(index)
                s, policy = self.joined(p)
                for target, seq, mode, expected in ((index, 254, 7, 5), (0, 255, 4, 0),
                                                     (2 if index == 1 else 1, 0, 7, 0)):
                    cmd = settings(target, seq, mode)
                    s.ant(1, 0x80, cmd)
                    policy.command(cmd)
                    self.assertEqual(s.word(MODE), expected)
                self.assertEqual(s.byte(LIGHT + 15), 0)
                self.assertIn((index, 0), [(b[1], b[4]) for b in s.tx(1, 14) if b[0] == 1])
                self.assertEqual(policy.accepted, 255)
                s.idle(301)
                policy.sleep(s)
                self.assertEqual(policy.record, encode(p, 255, 1))
                policy.wake(4, 3)
                restored = Stock(local_join=policy.boot(True))
                first = next(b for b in restored.tx(1, 14) if b[0] == 1)
                self.assertEqual((first[1], first[4]), (index, 255))

    def test_bad_records_clear_even_with_plausible_fields(self):
        good = encode(connect(5, 4), 19, 2)
        bad = {f"length {n}": good[:n] for n in range(len(good))}
        bad["trailing data"] = good + b"\x00"
        for version in (0, 2):
            body = good[:4] + bytes([version]) + good[5:15]
            bad[f"version {version} with valid CRC"] = body + u32(crc32(body)) + good[-1:]
        for pos in range(15):
            bad[f"corrupt byte {pos}"] = good[:pos] + bytes([good[pos] ^ 1]) + good[pos+1:]
        bad["damaged checksum"] = good[:15] + u32(crc32(good[:15]) ^ 1) + good[-1:]
        for marker in (0, 1, 3, 255):
            bad[f"marker {marker}"] = good[:-1] + bytes([marker])
        for case, record in bad.items():
            with self.subTest(case=case):
                policy = Policy()
                policy.assign(connect(1))
                policy.record = record
                self.assertIsNone(policy.boot(True))
                self.assertEqual((policy.record, policy.page, policy.accepted), (None, None, None))
                self.assertIsNone(policy.boot(True))

    def test_pending_marker_requires_provenance_and_is_one_shot(self):
        for confirmed in (False, True):
            with self.subTest(confirmed=confirmed):
                policy = Policy()
                policy.record = encode(connect(2), 23, 2)
                self.assertEqual(policy.boot(confirmed), connect(2, seq=23) if confirmed else None)
                self.assertIsNone(policy.record)
                self.assertIsNone(policy.boot(True))
                self.assertIsNone(policy.page)


if __name__ == "__main__":
    unittest.main(verbosity=2)
