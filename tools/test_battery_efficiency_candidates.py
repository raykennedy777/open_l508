"""Offline stock traces and host-only battery candidates. Run with Unicorn 2.1.4."""
import struct
import unittest

import test_bt_ant_stack as stock
from test_bt_ant_stack import ARGS, LIGHT, POWER, RADAR, STATE, Stock, arm, connect, u32


CACHE = {0: 0x200037E8, 1: 0x200037CC}


def latest_payload(s, channel, page):
    """Only substitute voltage and status. Preserve the resolution bit and counter."""
    volts, status, fraction = s.cpu.mem_read(CACHE[channel], 3)
    return page[:6] + bytes((fraction, (page[7] & 0x80) | status << 4 | volts))


class PairedOpens(Stock):
    """Synthetic ADC units of 1 mV at the pack. Replay pass 2 for pass 3 only.

    The stock averaging loop runs on every pass. Drive conversion from its
    actual result, since Stock normally injects voltage independently of reads.
    """
    def __init__(self, samples, share):
        self.samples, self.share = samples, share
        self.requests = 0
        self.paired = []
        self.averages = []
        self.decisions = []
        super().__init__()

    def driver(self, cpu, addr, size, data):
        if addr == 0x2F314:
            acquisition, offset = divmod(self.requests, 5)
            self.requests += 1
            if self.share and acquisition == 2:
                cpu.reg_write(ARGS[0], self.paired[offset])
                cpu.reg_write(arm.UC_ARM_REG_PC, cpu.reg_read(arm.UC_ARM_REG_LR))
                return
            value = self.samples[acquisition] + offset - 2
            if acquisition == 1:
                self.paired.append(value)
            super().driver(cpu, addr, size, data)
            cpu.reg_write(ARGS[0], value)
            return
        if addr == 0x2F214:
            mv = cpu.reg_read(ARGS[1])
            self.averages.append(mv)
            self.volts = (mv / 1000,)
        if addr in (0x2DA18, 0x2D9C4, 0x2CFB4):  # status, power event, low battery
            self.decisions.append((self.requests, addr, cpu.reg_read(ARGS[0])))
        super().driver(cpu, addr, size, data)

    def outputs(self):
        return (self.averages, self.levels, self.decisions, self.active,
                self.byte(POWER), self.byte(LIGHT + 13) >> 5,
                tuple(bytes(self.cpu.mem_read(addr, 3)) for addr in CACHE.values()))


def qualifies(reference, shared, *, settled=True, same_load=True):
    """Offline comparison of paired traces, not a predictor for a live ADC."""
    return settled and same_load and reference.outputs() == shared.outputs()


class BatteryCandidates(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        stock.StackTests.setUpClass()

    def test_latest_payload_preserves_24_bit_counter_rollover(self):
        for channel, counter, first, gap in ((1, LIGHT + 0x7C, 7, 6),
                                             (0, RADAR + 0x48, 127, 192)):
            with self.subTest(channel=channel):
                s = Stock()
                s.cpu.mem_write(counter, bytes.fromhex("f8 ff ff"))
                frames = s.tx(channel, first + 2 * gap + 1)
                pages = [(i, p) for i, p in enumerate(frames) if p[0] == 0x52]
                self.assertEqual([i for i, _ in pages], [first, first + gap, first + 2 * gap])
                for (_, page), expected in zip(pages, (0xFFFFF8, 0, 8)):
                    modeled = latest_payload(s, channel, page)
                    self.assertEqual(modeled[:6], page[:6])
                    self.assertEqual(int.from_bytes(modeled[3:6], "little"), expected)
                    self.assertEqual(modeled[7] & 0x80, page[7] & 0x80)
                self.assertEqual(s.reads, 15)

    def test_periodic_event_and_charger_removal_always_sample_again(self):
        samples = (3850, 3900, 3900, 4100, 3560)
        ref, shared = (PairedOpens(samples, share) for share in (False, True))
        for s in (ref, shared):
            initial = s.reads
            s.cpu.mem_write(0x20003494, u32(299))
            s.call(0x2EC68)  # tick 300
            s.pump()
            self.assertEqual(s.reads, initial)
            s.call(0x2EC68)  # tick 301 schedules battery event 2
            self.assertEqual(list(s.queue), [(0x33B70, b"\x02")])
            s.pump()
            self.assertEqual((s.reads, s.averages[-1], s.levels[-1]), (initial + 5, 4100, 100))
            s.call(0x2DA58, 5)  # inject the charger-removal action after GPIO handling
            s.call(0x2DA24)
            s.pump()
            self.assertEqual((s.reads, s.averages[-1], s.levels[-1]), (initial + 10, 3560, 4))
            self.assertIn((0x28000, 0), s.active.values())
        self.assertEqual(ref.outputs(), shared.outputs())

    def test_radar_reenable_before_and_after_channel_closure(self):
        for early in (False, True):
            with self.subTest(early=early):
                s = Stock()
                s.join(connect(1))
                s.radar_mask(0x40)
                s.fire(0x2E740)
                s.fire(0x301B0)
                self.assertEqual([s.byte(a) for a in STATE[:2]], [1, 1])
                self.assertEqual(s.reads, 15)
                if early:
                    s.radar_mask(0x7F)
                self.assertEqual(s.reads, 25 if early else 15)
                for channel in (0, 1, 3):
                    s.ant(channel, 7)
                if not early:
                    s.radar_mask(0x7F)
                self.assertTrue(s.word(0x50000504) & (1 << 11))
                self.assertEqual([s.byte(a) for a in STATE[:2]], [0, 0] if early else [2, 2])
                self.assertEqual(s.reads, 25)  # Both requests sample even if reopening fails.

    def test_lag_and_current_payload_on_both_channels(self):
        for channel, first, gap in ((1, 7, 6), (0, 127, 192)):
            with self.subTest(channel=channel):
                s = Stock()
                before = s.tx(channel, first + gap + 1)
                modeled = [latest_payload(s, channel, p) if p[0] == 0x52 else p
                           for p in before]
                s.volts = (4.10,)
                s.call(0x2D6F0)
                s.pump()
                after = s.tx(channel, 2 * gap)
                modeled.extend(latest_payload(s, channel, p) if p[0] == 0x52 else p
                               for p in after)
                for stream, tails in ((before + after, ["4c94", "e6a3", "e6a3", "1994"]),
                                      (modeled, ["e6a3", "e6a3", "1994", "1994"])):
                    pages = [(i, p) for i, p in enumerate(stream) if p[0] == 0x52]
                    self.assertEqual([i for i, _ in pages], [first + gap * k for k in range(4)])
                    self.assertEqual([int.from_bytes(p[3:6], "little") for _, p in pages],
                                     [0, 8, 16, 24])
                    self.assertEqual([p[6:].hex() for _, p in pages], tails)
                self.assertEqual(s.reads, 20)

    def test_paired_opens_preserve_low_power_paths_and_later_sampling(self):
        # A different init voltage catches accidental reuse of the boot sample.
        for mv, level, status, warning in ((4100, 100, 1, None), (3900, 80, 2, None),
                                           (3670, 21, 4, None), (3660, 19, 4, 5),
                                           (3570, 10, 4, 5), (3560, 4, 5, 1)):
            with self.subTest(mv=mv):
                samples = (3850, mv, mv, 3700)
                ref, shared = (PairedOpens(samples, share) for share in (False, True))
                self.assertEqual((ref.reads, shared.reads, shared.requests), (15, 10, 15))
                self.assertTrue(qualifies(ref, shared))
                self.assertEqual(shared.averages, list(samples[:3]))
                self.assertEqual(shared.levels[1:], [level, level])
                self.assertEqual(shared.byte(LIGHT + 13) >> 5, status)
                self.assertEqual([v for _, fn, v in shared.decisions if fn == 0x2DA18],
                                 [] if warning is None else [warning, warning])
                for s in (ref, shared):
                    s.call(0x2D6F0)
                    s.pump()
                    self.assertEqual(s.averages[-1], 3700)
                self.assertEqual((ref.reads, shared.reads), (20, 15))
                self.assertEqual(ref.outputs(), shared.outputs())

    def test_awake_critical_timer_still_uses_a_fresh_sample(self):
        for mv, critical in ((3570, False), (3560, True)):
            with self.subTest(mv=mv):
                samples = (3900, 3900, 3900, mv)
                ref, shared = (PairedOpens(samples, share) for share in (False, True))
                for s in (ref, shared):
                    self.assertEqual(s.byte(POWER), 2)
                    s.call(0x2D6F0)
                    s.pump()
                    self.assertEqual((20, 0x2CFB4, 1) in s.decisions, critical)
                    self.assertEqual((0x28000, 0) in s.active.values(), critical)
                self.assertEqual(ref.outputs(), shared.outputs())

    def test_reject_unsettled_or_changed_load_even_with_equal_results(self):
        ref, shared = (PairedOpens((3850, 3900, 3900), share) for share in (False, True))
        self.assertEqual(ref.outputs(), shared.outputs())
        self.assertFalse(qualifies(ref, shared, settled=False))
        self.assertFalse(qualifies(ref, shared, same_load=False))

    def test_reject_missed_voltage_and_threshold_changes(self):
        for start, end in ((3900, 4100), (3670, 3660), (3570, 3560), (3560, 3570)):
            with self.subTest(start=start, end=end):
                ref, shared = (PairedOpens((3900, start, end), flag) for flag in (False, True))
                self.assertNotEqual(ref.levels[-1], shared.levels[-1])
                if start != 3900:
                    self.assertNotEqual(ref.decisions, shared.decisions)
                self.assertFalse(qualifies(ref, shared))

    def test_light_cadence_by_main_count(self):
        for count, gap in enumerate((6, 6, 7, 8, 9)):
            with self.subTest(count=count):
                s = Stock()
                s.join(connect(1, count))
                frames = s.tx(1, 54)
                positions = [i for i, p in enumerate(frames) if p[0] == 0x52]
                self.assertGreaterEqual(len(positions), 5)
                self.assertEqual(positions, list(range(positions[0], len(frames), gap)))
                self.assertEqual(s.reads, 15)

    def test_advertising_and_sleep_boundaries(self):
        for handle in (0xFFFF, 1):
            for minutes, seconds in ((5, 299), (5, 300), (0, 300)):
                with self.subTest(handle=handle, minutes=minutes, seconds=seconds):
                    s = Stock()
                    s.cpu.mem_write(0x20003812, struct.pack("<H", handle))
                    s.cpu.mem_write(0x20003470, u32(minutes))
                    start = len(s.services)
                    s.call(0x2EEB4)
                    self.assertEqual([n for n, _ in s.services[start:]],
                                     [0x74, 0x73] if handle == 0xFFFF else [])
                    start = len(s.services)
                    s.idle(seconds)
                    sleep = handle == 0xFFFF and minutes == 5 and seconds >= 300
                    self.assertEqual(s.byte(POWER), 4 if sleep else 2)
                    self.assertEqual(s.byte(0x2000349A), 0 if sleep else 1)
                    self.assertEqual([n for n, _ in s.services[start:] if n in (0x73, 0x74)],
                                     [0x74] if sleep else [])


if __name__ == "__main__":
    unittest.main(verbosity=2)
