#!/usr/bin/env python3
"""Core non-membership regression tests run against the v2 candidate image.

Loads builds/nrf_membership_v2_l508.bin + page36 at 0x36000 in Unicorn and
checks battery/advertising/sleep/cadence behavior unchanged from stock.
Strictly offline; no hardware, BLE, SWD or live service is used.
"""
from pathlib import Path
import struct
import sys
import unittest

sys.path.insert(0, str(Path(__file__).resolve().parent))
from test_nrf_membership_v2 import V2Stock, connect, u32  # noqa: E402

ROOT = Path(__file__).resolve().parents[1]
STOCK = (ROOT / "stock_firmware/nrf52/L508_NRF52832_S313_APP.bin").read_bytes()
APP = (ROOT / "builds/nrf_membership_v2_l508.bin").read_bytes()
POWER = 0x2000767C


class V2CoreRegression(unittest.TestCase):
    def test_battery_pipeline(self):
        s = V2Stock()
        self.assertEqual(s.reads, 15)
        self.assertEqual(s.levels, [80, 80, 80])
        for channel, length, expected in ((1, 14, [7, 13]),
                                          (0, 320, [127, 319])):
            pages = s.tx(channel, length)
            self.assertEqual(
                [i for i, p in enumerate(pages) if p[0] == 0x52], expected)
            self.assertEqual([pages[i].hex() for i in expected],
                             ["52ff010000004c94", "52ff01080000e6a3"])
        self.assertEqual(s.reads, 15)
        s.volts = (4.10,)
        s.call(0x2D6F0)
        s.pump()
        self.assertEqual(s.reads, 20)
        self.assertEqual(
            [p[-2:].hex() for p in s.tx(1, 12) if p[0] == 0x52],
            ["e6a3", "1994"])

    def test_open_samples_can_differ(self):
        s = V2Stock(volts=(3.90, 3.90, 4.10))
        self.assertEqual(s.levels, [80, 80, 100])
        self.assertEqual(
            [p[-2:].hex() for p in s.tx(1, 14) if p[0] == 0x52],
            ["4c94", "1994"])

    def test_light_battery_spacing_depends_on_count(self):
        for count in range(5):
            with self.subTest(count=count):
                s = V2Stock()
                s.join(connect(1, count))
                positions = [i for i, p in enumerate(s.tx(1, 36))
                             if p[0] == 0x52]
                self.assertGreaterEqual(len(positions), 3)
                self.assertEqual(
                    {b - a for a, b in zip(positions, positions[1:])},
                    {5 + max(1, count)})

    def test_advertising_gate(self):
        s = V2Stock()
        for handle, expected in ((0xFFFF, [0x74, 0x73]), (1, [])):
            s.cpu.mem_write(0x20003812, struct.pack("<H", handle))
            before = len(s.services)
            s.call(0x2EEB4)
            self.assertEqual([n for n, _ in s.services[before:]], expected)

    def test_sleep_gate(self):
        for minutes, elapsed, handle, expected in (
                (5, 299, 0xFFFF, 2), (5, 300, 0xFFFF, 4),
                (5, 301, 1, 2), (0, 10**6, 0xFFFF, 2)):
            with self.subTest(minutes=minutes, elapsed=elapsed, handle=handle):
                s = V2Stock()
                s.cpu.mem_write(0x20003470, u32(minutes))
                s.cpu.mem_write(0x20003812, struct.pack("<H", handle))
                s.idle(elapsed)
                self.assertEqual(s.byte(POWER), expected)

    def test_radar_empty_report_and_mode_paths(self):
        s = V2Stock()
        s.cpu.mem_write(0x20001000, bytes(96))
        s.call(0x2E88C, 0x20001000)
        # Non-membership light mode set/restore path still works.
        s.call(0x2E000, 0)
        self.assertEqual(s.word(0x200033D4), 0)

    def test_only_documented_hook_bytes_differ(self):
        # Every byte outside the eight hooks and four CRC correction slots is
        # byte-identical to stock across the full app region.
        allowed = set()
        for site in (0x2C514, 0x2C816, 0x2C8E8, 0x2CA5A, 0x2CAEE,
                     0x2D874, 0x2D8B8, 0x2D8D2):
            allowed.update(range(site - 0x26000, site - 0x26000 + 4))
        allowed.update(x - 0x26000 for x in
                       (0x2F7C6, 0x2F7C7, 0x2FE76, 0x2FE77))
        diff = {i for i in range(len(STOCK)) if STOCK[i] != APP[i]}
        self.assertTrue(diff <= allowed)


if __name__ == "__main__":
    unittest.main(verbosity=2)
