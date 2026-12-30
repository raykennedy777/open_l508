"""Executable sleep-only membership spec. No firmware, files or radios.

Inputs include confirmed channel events and independent reset provenance.
The candidate revision is v2, the retained record format is still v1.
"""
import struct
import unittest
from copy import deepcopy
from zlib import crc32


AWAKE, BUTTON_OFF, SLEEP = 2, 3, 4
SHORT_PRESS, MOTION = 3, 8
PREPARED, PENDING = 1, 2
OPENING, OPEN = 2, 3


def connect(index, count=0, seq=8, number=0x1234, transmission=7):
    return struct.pack("<BBBBBHB", 0x21, index, count, seq, 0xA5, number, transmission)


def settings(target, seq, mode, flags=0):
    return bytes((0x22, target, 0xFF, seq, 0xFF, 0xFF, mode << 2 | flags, 0xFF))


def valid_connect(page):
    """Record syntax only. Byte 4 is opaque, channel support is checked at setup."""
    return (len(page) == 8 and page[0] == 0x21
            and 1 <= page[1] <= 5 and page[2] <= 4)


def shared(index):
    return 3 if index == 1 else 2


class Policy:
    """Model only membership fields and the observable light-page outputs."""

    def __init__(self):
        self.record = None
        self.startup()

    def startup(self):
        self.power = AWAKE
        self.dirty = self.ble_connected = False
        self.assignment = self.accepted = None
        self.index = self.mirror = self.count = self.echo = 0
        self.last_connect = self.identity = b""
        self.mode = self.channel_id = None
        self.state = [0] * 4
        self.opens = []
        self.pages = []

    def request_open(self, channel):
        self.opens.append(channel)
        self.state[channel] = OPENING

    def confirm(self, channel, event):
        if self.state[channel] == OPENING and event == ("rx" if channel == 2 else "tx"):
            self.state[channel] = OPEN

    def publish(self, page, seq):
        self.assignment = self.last_connect = page
        self.index = self.mirror = page[1]
        self.count = page[2] if self.index == 1 else 0
        self.identity = page[5:8]  # L+0x3C..0x3E
        self.accepted = self.echo = seq
        channel = shared(self.index)
        if self.state[channel]:
            return  # RAM can change while the old radio configuration stays live.
        self.channel_id = (channel, int.from_bytes(page[5:7], "little"), 0x24, page[7])
        self.request_open(channel)

    def invalidate(self):
        self.record = self.assignment = self.accepted = None

    def cleanup(self):
        # The last connect buffer can outlive channel closure.
        self.index = self.mirror = self.count = 0
        self.state[2:] = [0, 0]
        self.channel_id = None

    def receive(self, page):
        if len(page) != 8:
            return
        if page[0] == 0x21:
            if self.index:
                self.dirty = True
            self.invalidate()
            if not valid_connect(page):
                return
            self.publish(page, page[3])
            self.pages.append(b"\x12\xff\xff\xff\xff" + self.identity)
        elif page[0] == 0x22:
            self.echo = page[3]  # stock L+0x0F changes before target filtering
            mode = page[6] >> 2
            if (page[1] in (0, self.index)
                    and (mode in (4, 5, 6, 7, 62, 63) or page[6] & 3 == 1)):
                self.mode = page[6]
                self.accepted = page[3]
        elif page[0] == 0x20 and page[1] in (0, self.index):
            self.invalidate()
            self.dirty = False
            if page[1]:  # broadcast cleanup runs later
                self.cleanup()

    def secondary_timeout(self):
        if self.index >= 2:
            self.invalidate()
            self.state[2] = 1  # closing, index still visible until cleanup

    def button_off(self):
        self.invalidate()
        self.power = BUTTON_OFF

    def user_reset(self):
        self.invalidate()

    def sleep(self):
        if self.power != AWAKE or self.ble_connected:
            return
        self.record = None
        page = self.assignment
        self.power = SLEEP
        expected, other = (3, 2) if self.index == 1 else (2, 3)
        if (not self.dirty and self.accepted is not None
                and page and valid_connect(page) and self.last_connect == page
                and 1 <= self.index <= 5 and self.index == page[1]
                and 0 <= self.count <= 4 and (self.index != 1 or self.count == page[2])
                and self.identity == page[5:] and self.state[1] == OPEN
                and self.state[expected] == OPEN and self.state[other] == 0):
            body = b"L508\x01\x14" + page + bytes([self.accepted])
            self.record = body + struct.pack("<IB", crc32(body), PREPARED)

    def wake(self, event):
        if (self.power == SLEEP and event in (MOTION, SHORT_PRESS)
                and self.record and self.record[-1] == PREPARED):
            self.record = self.record[:-1] + bytes([PENDING])
        else:
            self.invalidate()

    def boot(self, confirmed, configure=lambda page: True):
        record = self.record
        self.record = None  # consume even if validation or channel setup fails
        self.startup()
        if (confirmed and record and len(record) == 20 and record[19] == PENDING
                and record[:6] == b"L508\x01\x14" and valid_connect(record[6:14])
                and int.from_bytes(record[15:19], "little") == crc32(record[:15])
                and configure(record[6:14])):
            self.publish(record[6:14], record[14])  # no inbound connect or reply
        for channel in (0, 1):
            self.request_open(channel)
        # Only the relevant fields of the first light status are modeled.
        self.pages.append(bytes((1, self.index, 0, 0, self.echo, 0, 0, 0)))


class FullMembershipTests(unittest.TestCase):
    def joined(self, page):
        p = Policy()
        p.boot(confirmed=False)
        p.confirm(1, "tx")
        p.receive(page)
        if page[1] == 1:
            p.confirm(3, "tx")
        else:
            p.confirm(2, "rx")
        return p

    def prepared(self, index=1):
        p = self.joined(connect(index, 3))
        p.sleep()
        self.assertEqual(p.record[-1], PREPARED)
        return p

    def assert_unassigned(self, p):
        self.assertIsNone(p.record)
        self.assertIsNone(p.assignment)
        self.assertIsNone(p.accepted)
        self.assertIsNone(p.channel_id)
        self.assertEqual((p.index, p.mirror, p.count), (0, 0, 0))
        self.assertEqual(p.opens, [0, 1])
        self.assertEqual(p.state[2:], [0, 0])
        self.assertEqual(p.pages[0][:2], b"\x01\x00")
        self.assertNotIn(0x12, [page[0] for page in p.pages])

    def test_echo_and_accepted_sequence_are_independent(self):
        for index in (1, 5):
            p = self.joined(connect(index, seq=253))
            self.assertEqual(p.accepted, 253)
            for target, seq, mode, accepted, applied in (
                    (index, 254, 7, 254, 7), (0, 255, 4, 255, 4),
                    (3, 0, 6, 255, 4), (index, 0, 5, 0, 5),
                    (index, 1, 8, 0, 5), (0, 2, 8, 0, 5)):
                with self.subTest(index=index, target=target, seq=seq):
                    p.receive(settings(target, seq, mode))
                    self.assertEqual((p.echo, p.accepted, p.mode), (seq, accepted, applied << 2))
            p.sleep()
            self.assertEqual((p.record[9], p.record[14]), (253, 0))

    def test_repeated_wakes_without_reconnect(self):
        for index in range(1, 6):
            for count in range(5):
                number, transmission = 0xB100 + 17 * index + count, 9 + count
                page = connect(index, count, 253, number, transmission)
                p = self.joined(page)
                self.assertEqual(p.pages[-1][0], 0x12)  # real join positive control
                channel, event = (3, "tx") if index == 1 else (2, "rx")
                for wake, target, seq in ((MOTION, index, 254), (SHORT_PRESS, 0, 255),
                                          (MOTION, index, 0)):
                    with self.subTest(index=index, count=count, wake=wake, seq=seq):
                        p.receive(settings(target, seq, 7))
                        p.receive(settings(1 if index != 1 else 2, 91, 4))
                        self.assertEqual((p.mode, p.echo, p.accepted), (28, 91, seq))
                        p.sleep()
                        body = b"L508\x01\x14" + page + bytes([seq])
                        saved = body + crc32(body).to_bytes(4, "little")
                        self.assertEqual(p.record, saved + b"\x01")
                        p.cleanup()  # normal shutdown preserves snapshot
                        self.assertEqual(p.index, 0)
                        p.wake(wake)
                        self.assertEqual(p.record, saved + b"\x02")
                        p.boot(confirmed=True)
                        self.assertIsNone(p.record)
                        self.assertEqual(p.assignment, page)
                        self.assertEqual((p.index, p.mirror, p.accepted), (index, index, seq))
                        self.assertEqual(p.count, count if index == 1 else 0)
                        self.assertEqual(p.identity, page[5:])
                        self.assertEqual(p.channel_id, (channel, number, 0x24, transmission))
                        self.assertEqual(p.opens, [channel, 0, 1])
                        self.assertEqual([b[0] for b in p.pages], [1])
                        self.assertEqual((p.pages[0][1], p.pages[0][4]), (index, seq))
                        p.confirm(1, "tx")
                        p.confirm(channel, event)

    def test_special_modes_and_radar_only_flag(self):
        for mode, flags in ((62, 0), (63, 0), (8, 1)):
            for target in (0, 1):
                with self.subTest(mode=mode, flags=flags, target=target):
                    p = self.joined(connect(1))
                    p.receive(settings(target, 11, mode, flags))
                    for invalid in (0, 2, 3):
                        p.receive(settings(1, 12, 8, invalid))
                    self.assertEqual((p.mode, p.accepted, p.echo), (mode << 2 | flags, 11, 12))
                    p.sleep()
                    self.assertEqual(p.record[14], 11)

    def test_unassigned_settings_cannot_create_membership(self):
        p = Policy()
        p.boot(False)
        p.confirm(1, "tx")
        p.receive(settings(1, 22, 4))
        self.assertEqual((p.echo, p.mode, p.accepted), (22, None, None))
        p.receive(settings(0, 23, 7))  # Broadcast mode control works even at index zero.
        self.assertEqual((p.echo, p.mode, p.accepted), (23, 7 << 2, 23))
        p.receive(settings(1, 24, 4))
        self.assertEqual((p.echo, p.mode, p.accepted), (24, 7 << 2, 23))
        self.assertEqual(p.index, 0)
        self.assertIsNone(p.assignment)
        self.assertEqual(p.opens, [0, 1])
        p.sleep()
        self.assertIsNone(p.record)
        p.wake(MOTION)
        p.boot(True)
        self.assert_unassigned(p)

    def test_cold_boot_sleep_and_wake_stay_unassigned(self):
        for event in (MOTION, SHORT_PRESS):
            p = Policy()
            p.boot(False)
            self.assert_unassigned(p)
            p.confirm(1, "tx")
            p.sleep()
            self.assertEqual((p.power, p.record), (SLEEP, None))
            p.wake(event)
            p.boot(True)
            self.assert_unassigned(p)

    def test_duplicate_sleep_preserves_prepared_record(self):
        for state in (SLEEP, BUTTON_OFF):
            p = self.prepared()
            saved = p.record
            p.power = state  # Inject a stale record. Actual button-off revokes it.
            p.sleep()
            self.assertEqual((p.power, p.record), (state, saved))
            p.wake(MOTION)
            p.boot(True)
            self.assertEqual(p.index, 1 if state == SLEEP else 0)

    def test_ble_connection_blocks_automatic_sleep(self):
        p = self.joined(connect(1))
        p.ble_connected = True
        p.sleep()
        self.assertEqual((p.power, p.record), (AWAKE, None))
        p.ble_connected = False
        p.sleep()
        self.assertEqual((p.power, p.record[-1]), (SLEEP, PREPARED))

    def test_invalid_live_fields_clear_previous_snapshot(self):
        for index in (1, 4):
            page = connect(index, 3)
            faults = [
                ("index", 0), ("index", 6), ("index", 2),
                ("count", 5), ("last_connect", connect(2, 3)),
                ("last_connect", b"\x22" + page[1:]), ("assignment", None),
                ("accepted", None),
            ]
            if index == 1:
                faults.append(("count", 2))
            for offset in range(3):
                identity = bytearray(page[5:])
                identity[offset] ^= 1
                faults.append(("identity", bytes(identity)))
            for field, value in faults:
                with self.subTest(index=index, field=field, value=value):
                    p = self.joined(page)
                    p.record = self.prepared().record
                    setattr(p, field, value)
                    p.sleep()
                    self.assertIsNone(p.record)

    def test_bad_connect_cannot_seed_membership(self):
        for page in (connect(0), connect(6), connect(1, 5), connect(5, 5),
                     connect(1)[:-1], connect(3) + b"\x00"):
            with self.subTest(page=page):
                p = self.joined(page)
                self.assert_unassigned(p)
                p.sleep()
                self.assertIsNone(p.record)

    def test_opaque_byte_and_zero_channel_fields_are_structurally_valid(self):
        for opaque, number, transmission in ((0, 1, 7), (255, 0, 7), (165, 1, 0), (0, 0, 0)):
            page = bytearray(connect(1, number=number, transmission=transmission))
            page[4] = opaque
            page = bytes(page)
            with self.subTest(page=page):
                self.assertTrue(valid_connect(page))
                p = self.joined(page)
                p.sleep()
                self.assertEqual(p.record[6:14], page)
                p.wake(MOTION)
                p.boot(True, configure=lambda saved: any(saved[5:7]) and saved[7] != 0)
                if number and transmission:
                    self.assertEqual(p.assignment, page)
                else:
                    self.assert_unassigned(p)  # Simulated setup rejection.

    def test_same_channel_reassignment_changes_ram_only_and_blocks_save(self):
        for old, new in ((1, 1), (2, 2), (2, 3)):
            with self.subTest(old=old, new=new):
                p = self.joined(connect(old))
                p.record = self.prepared(old).record
                original = p.channel_id
                replacement = connect(new, 2, 77, 0x5678, 9)
                p.receive(replacement)
                self.assertIsNone(p.record)
                self.assertTrue(p.dirty)
                self.assertEqual(p.assignment, replacement)
                self.assertEqual((p.accepted, p.echo), (77, 77))
                self.assertEqual(p.identity, replacement[5:])
                self.assertEqual(p.channel_id, original)
                self.assertEqual(p.opens, [0, 1, shared(old)])
                self.assertEqual(p.state[shared(old)], OPEN)
                p.sleep()
                self.assertIsNone(p.record)

    def test_identical_connect_still_revokes_pending_record(self):
        for index in (1, 5):
            page = connect(index, 3)
            p = self.joined(page)
            stale = self.prepared(index)
            stale.wake(MOTION)
            p.record = stale.record
            self.assertEqual(p.record[-1], PENDING)
            p.receive(page)
            self.assertTrue(p.dirty)
            self.assertIsNone(p.record)
            p.sleep()
            self.assertIsNone(p.record)

    def test_role_change_leaves_old_channel_open(self):
        for old, new in ((1, 5), (5, 1)):
            p = self.joined(connect(old))
            p.record = self.prepared(old).record
            p.receive(connect(new))
            self.assertTrue(p.dirty)
            self.assertIsNone(p.record)
            self.assertEqual(p.state[shared(old)], OPEN)
            self.assertEqual(p.state[shared(new)], OPENING)
            p.confirm(shared(new), "tx" if new == 1 else "rx")
            self.assertEqual(p.state[2:], [OPEN, OPEN])
            p.sleep()
            self.assertIsNone(p.record)
            p.wake(MOTION)
            p.boot(True)
            self.assert_unassigned(p)

    def test_role_change_recovers_after_disconnect_cleanup_and_rejoin(self):
        p = self.joined(connect(1))
        p.receive(connect(5, seq=9))
        p.confirm(2, "rx")
        self.assertTrue(p.dirty)
        self.assertEqual(p.state[2:], [OPEN, OPEN])
        p.receive(b"\x20\x00" + bytes(6))
        self.assertFalse(p.dirty)
        self.assertIsNone(p.assignment)
        self.assertEqual(p.index, 5)  # Broadcast cleanup is still pending.
        p.cleanup()
        self.assertEqual((p.index, p.state[2:]), (0, [0, 0]))
        fresh = connect(5, seq=10, number=0x5678, transmission=9)
        p.receive(fresh)
        self.assertEqual(p.state[2:], [OPENING, 0])
        p.confirm(2, "rx")
        self.assertEqual(p.state[2:], [OPEN, 0])
        self.assertFalse(p.dirty)
        p.sleep()
        self.assertEqual(p.record[6:15], fresh + b"\x0a")
        p.wake(MOTION)
        p.boot(True)
        self.assertEqual(p.assignment, fresh)
        self.assertEqual(p.channel_id, (2, 0x5678, 0x24, 9))
        self.assertEqual(p.opens, [2, 0, 1])

    def test_dirty_alone_blocks_save_after_old_channel_closes(self):
        replacement = connect(5, seq=9, number=0x5678)
        p = self.joined(connect(1))
        p.receive(replacement)
        p.confirm(2, "rx")
        p.state[3] = 0  # Old channel closed independently, no inbound 0x20.
        self.assertTrue(p.dirty)
        self.assertEqual(p.state[1:], [OPEN, OPEN, 0])
        self.assertEqual(p.channel_id, (2, 0x5678, 0x24, 7))
        # Isolate the dirty guard with an otherwise identical positive control.
        clean = deepcopy(p)
        clean.dirty = False
        clean.sleep()
        self.assertEqual(clean.record[6:15], replacement + b"\x09")
        p.sleep()
        self.assertEqual(p.power, SLEEP)
        self.assertIsNone(p.record)

    def test_connect_before_broadcast_cleanup_marks_dirty_again(self):
        for cleanup_first in (False, True):
            with self.subTest(cleanup_before_sleep=cleanup_first):
                p = self.joined(connect(1))
                p.receive(b"\x20\x00" + bytes(6))
                self.assertIsNone(p.assignment)
                self.assertFalse(p.dirty)
                self.assertEqual(p.index, 1)
                replacement = connect(1, seq=9, number=0x5678)
                p.receive(replacement)
                self.assertTrue(p.dirty)
                self.assertEqual(p.assignment, replacement)
                self.assertEqual(p.channel_id, (3, 0x1234, 0x24, 7))
                if cleanup_first:
                    p.cleanup()
                    self.assertTrue(p.dirty)
                    self.assertEqual(p.index, 0)
                    p.receive(replacement)
                    p.confirm(3, "tx")
                    self.assertEqual(p.channel_id, (3, 0x5678, 0x24, 7))
                    self.assertTrue(p.dirty)
                p.sleep()
                self.assertIsNone(p.record)
                p.wake(SHORT_PRESS)
                p.boot(True)
                self.assert_unassigned(p)

    def test_only_explicit_disconnect_then_reconfiguration_restores_eligibility(self):
        for index in (1, 2):
            for target in (0, index):
                p = self.joined(connect(index))
                replacement = connect(index, seq=9, number=0x5678, transmission=9)
                p.receive(replacement)
                p.receive(b"\x20\x05" + bytes(6))
                self.assertTrue(p.dirty)
                p.receive(bytes((0x20, target)) + bytes(6))
                self.assertFalse(p.dirty)
                self.assertIsNone(p.assignment)
                if target == 0:
                    p.cleanup()  # Deferred closure completes before reconfiguration.
                p.receive(replacement)
                p.confirm(shared(index), "tx" if index == 1 else "rx")
                self.assertEqual(p.channel_id, (shared(index), 0x5678, 0x24, 9))
                p.sleep()
                self.assertEqual(p.record[6:15], replacement + b"\x09")

    def test_open_light_and_correct_shared_channel_required(self):
        for index, channel, other in ((1, 3, 2), (5, 2, 3)):
            for bad_channel in (1, channel, other):
                for state in range(5):
                    if state == (0 if bad_channel == other else OPEN):
                        continue
                    with self.subTest(index=index, channel=bad_channel, state=state):
                        p = self.joined(connect(index))
                        p.state[bad_channel] = state
                        p.sleep()
                        self.assertIsNone(p.record)

    def test_restored_channel_needs_fresh_tx_or_peer_rx_to_resave(self):
        for index, channel, wrong_event in ((1, 3, "rx"), (3, 2, "tx")):
            p = self.prepared(index)
            p.wake(MOTION)
            p.boot(True)
            p.confirm(1, "tx")
            p.confirm(channel, wrong_event)
            self.assertEqual(p.state[channel], OPENING)
            p.sleep()
            self.assertIsNone(p.record)

    def test_inbound_disconnect_revokes_before_cleanup(self):
        for index in range(1, 6):
            for target in (0, index):
                with self.subTest(index=index, target=target):
                    p = self.prepared(index)
                    p.receive(bytes((0x20, target, 9, 0, 0, 0, 0, 0)))
                    self.assertIsNone(p.record)
                    self.assertIsNone(p.assignment)
                    self.assertEqual(p.index, index if target == 0 else 0)
                    self.assertEqual(p.last_connect, connect(index, 3))
                    p.wake(MOTION)
                    p.boot(True)
                    self.assert_unassigned(p)

    def test_deferred_disconnect_blocks_save_despite_open_channels(self):
        p = self.joined(connect(1))
        p.receive(b"\x20\x04" + bytes(6))
        self.assertIsNotNone(p.assignment)
        p.receive(b"\x20\x00" + bytes(6))
        self.assertEqual((p.index, p.state[1], p.state[3]), (1, OPEN, OPEN))
        p.sleep()
        self.assertIsNone(p.record)
        p.cleanup()
        self.assertEqual(p.index, 0)

    def test_secondary_timeout_revokes_before_delayed_close(self):
        for index in range(2, 6):
            p = self.prepared(index)
            p.secondary_timeout()
            self.assertEqual(p.index, index)
            self.assertIsNone(p.record)
            self.assertIsNone(p.assignment)
            p.wake(SHORT_PRESS)
            p.boot(True)
            self.assert_unassigned(p)

    def test_timeout_during_secondary_rejoin_blocks_next_sleep(self):
        p = self.prepared(2)
        p.wake(MOTION)
        p.boot(True)
        p.confirm(1, "tx")
        self.assertEqual(p.state[2], OPENING)
        p.secondary_timeout()
        self.assertIsNone(p.assignment)
        self.assertEqual((p.state[2], p.index), (1, 2))
        p.confirm(2, "rx")  # late peer event cannot revive a revoked assignment
        p.sleep()
        self.assertIsNone(p.record)
        p.cleanup()
        p.wake(SHORT_PRESS)
        p.boot(True)
        self.assert_unassigned(p)

    def test_button_off_and_user_reset(self):
        for index in (1, 5):
            p = self.prepared(index)
            p.button_off()
            self.assertIsNone(p.record)
            self.assertIsNone(p.assignment)
            p.wake(2)  # long press
            p.boot(True)
            self.assert_unassigned(p)
            p = self.prepared(index)
            p.wake(MOTION)
            p.user_reset()
            self.assertIsNone(p.record)
            self.assertIsNone(p.assignment)
            p.boot(confirmed=False)
            self.assert_unassigned(p)

    def test_unassigned_sleep_discards_stale_record(self):
        p = Policy()
        p.record = self.prepared().record
        p.sleep()
        self.assertIsNone(p.record)
        p.wake(MOTION)
        p.boot(True)
        self.assert_unassigned(p)

    def test_wake_requires_sleep_event_and_prepared_marker(self):
        for state, event, marker in ((BUTTON_OFF, 2, 1), (AWAKE, MOTION, 1),
                                     (SLEEP, 2, 1), (SLEEP, MOTION, 2)):
            with self.subTest(state=state, event=event, marker=marker):
                p = self.prepared()
                p.power = state
                p.record = p.record[:-1] + bytes([marker])
                p.wake(event)
                p.boot(True)
                self.assert_unassigned(p)

    def test_pending_marker_without_confirmed_reset_is_discarded(self):
        p = self.prepared()
        p.wake(MOTION)
        p.boot(False)
        self.assert_unassigned(p)
        p.boot(True)
        self.assert_unassigned(p)

    def test_consume_before_configuration_and_publication_even_on_failure(self):
        for success in (True, False):
            p = self.prepared(4)
            p.wake(SHORT_PRESS)
            observed = []

            def configure(page):
                observed.append((page, p.record, p.index, list(p.opens), list(p.pages)))
                return success

            p.boot(True, configure)
            self.assertEqual(observed, [(connect(4, 3), None, 0, [], [])])
            if success:
                self.assertEqual(p.index, 4)
            else:
                self.assert_unassigned(p)
            p.boot(True)
            self.assert_unassigned(p)

    def test_bad_records_are_consumed_and_never_published(self):
        p = self.prepared(5)
        p.wake(MOTION)
        good = p.record
        cases = {f"size {n}": good[:n] for n in range(20)}
        cases["extra byte"] = good + b"\x00"
        for pos in range(19):
            damaged = bytearray(good)
            damaged[pos] ^= 1
            cases[f"bit flip at {pos}"] = bytes(damaged)
        for pos, value in ((0, 0), (4, 0), (4, 2), (5, 19), (6, 0x22),
                           (7, 0), (7, 6), (8, 5)):
            damaged = bytearray(good)
            damaged[pos] = value
            struct.pack_into("<I", damaged, 15, crc32(damaged[:15]))
            cases[f"valid CRC, byte {pos} = {value}"] = bytes(damaged)
        for marker in (0, 1, 3, 255):
            cases[f"marker {marker}"] = good[:-1] + bytes([marker])
        for case, record in cases.items():
            with self.subTest(case=case):
                p.record = record
                p.boot(True)
                self.assert_unassigned(p)
                p.boot(True)
                self.assert_unassigned(p)


if __name__ == "__main__":
    unittest.main(verbosity=2)
