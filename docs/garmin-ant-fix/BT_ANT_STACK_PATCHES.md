# L508 0.116 Bluetooth and ANT+ fix candidates

**Recommendation** — Keep the sealed unit on stock firmware. For a supported
firmware build, test a sleep-only membership snapshot and an explicit shared
channel lifecycle. Do not assume index 1. The stock controller workaround is
a fresh network join. Confirm whether the Garmin actually sends one.

This is an offline behavioral study. [The regression harness](../../tools/test_bt_ant_stack.py)
runs selected stock Thumb routines in Unicorn. It includes a host-side model of
a local reconnect. There is no modified application, DFU package, flash procedure
or integrity correction. No BLE, ANT radio, device, or network access was used.

## Reproduction and scope

Run from the project root with Unicorn 2.1.4.

```sh
.venv-emu/bin/python -B tools/test_bt_ant_stack.py
```

All 12 tests passed. The harness is self-contained apart from Unicorn and two
local inputs. It adapts the project’s scratch `ant_emu/emu_ant.py` and checks
both inputs by SHA-256 before running tests.

| Artifact | SHA-256 |
|---|---|
| `stock_firmware/nrf52/L508_NRF52832_S313_APP.bin` (git-ignored) | `e3b1161bb37e53262ef745346682d483b72cb7ab0d401af3ee24c4a4823d356d` |
| [Reconstructed initial data](../../decompilation/nrf52/ram-20003310.bin) | `61e80b88dfbf81969a363ee1b61b91c021930bab1313a6b8ebc33af928f12e29` |
| [Offline test](../../tools/test_bt_ant_stack.py) | `f70dda6b0555a9a52fad88cbcf857f477e59e3cfd358f64e355ca865c8141fe1` |

The stock app occupies `[0x26000, 0x356DC)`, 63,196 bytes, CRC32
`0x1C4C60E0`. Initial SP is `0x20009688` and the Thumb reset vector is
`0x000263C1`. The emulator maps the app read/execute only and compares all
bytes to stock through the sleep and modeled reconnect tests. Zero changed
pages, including the vectors. This verifies the test input only. There is
no candidate binary to size, diff, hash or qualify for installation.

The emulator runs application initialization, message dispatch, state transitions,
packet formatting, battery conversion after the voltage stub, and channel logic.
It supplies elapsed time, a synthetic device number, empty radar reports, timer
expirations, scheduler delivery, and ANT events. Driver calls are stubbed.
SVCs return success. TX observations are buffers submitted to those calls.
The AIRCR write ends execution. A fresh emulator with initialized data and zeroed
RAM models the next boot. Neither the real reset path, bootloader, S313 scheduler,
flash persistence, physical voltage, current, RF delivery nor Garmin behavior was
exercised. The advertising gate test simulates a connection handle only.

## What breaks

The [prior analysis](GARMIN_ANT_SLEEP_WAKE_BUG.md) traces the reset and
startup clear. With a joined main light the harness observed the following.

1. Matching page `0x22` selected QuickFlash, then Solid. At the sleep check
   after 301 s of simulated stillness, state 4 stopped battery measurement and
   requested advertising stop. The radio timer ran after 16,384 ticks. The main
   shared channel queued a disconnect (`00 20 …`) before the 8,192-tick timer
   cleared membership. Those delays are 1 s and 0.5 s at the inferred timer rate.
2. Closing completed and the live index became zero. Motion and short-button
   wake each requested `SYSRESETREQ` (`0x05FA0004`). The normal startup model
   reopened radar and light with measurement enabled and index zero.
3. A new index-1 QuickFlash command with sequence 11 left the mode Solid.
   The app still submitted `01 00 4a 00 0b ff 10 28`. A fresh connect followed
   by a matching settings command worked. Sequence echo alone is a poor success
   criterion. A secondary status slot can also carry an older sequence.
4. Both channels continued submitting battery pages. The Garmin’s source for
   displayed battery, its reconnect policy and the cause of any persistent
   missing battery indication remain unknown. The transient stale battery
   payload below is a separate finding.

### What a valid membership must represent

Use the last accepted network assignment and current validity together.
Page offsets below include the page number as byte 0. In stock RAM
`L = 0x200066C0`. These are observed data fields, not a retained memory layout.

| Meaning | Source and behavior |
|---|---|
| Role and light index | Connect byte 1. Live `L+0x0C`, mirrored to `L+0x30` for page 2. Zero means unassigned. Main is 1, secondaries 2–5. |
| Sub-light count | Byte 2, copied into `L+1` for main only. Four seven-byte status slots begin at `L+0x13`. Initialize from current status and allow peer data to refresh. |
| Sequence | Byte 3 is the join sequence. `L+0x0F` subsequently changes even for a wrong target. Track the latest accepted command separately, including legitimate forwards as appropriate. Do not infer acceptance from that byte. |
| Other payload | Preserve byte 4 as opaque. Bytes 5–6 give the little-endian shared device number, byte 7 gives transmission type. Mirrored at `L+0x3C…0x3E`. The shared device number differs from the local ANT channel number. |
| Channel lifecycle | Main requests channel 3, secondary requests channel 2. Both used device type `0x24`, number `0x1234`, transmission type 7 in the fixture. Channel 3 reaches open on TX and channel 2 on RX. Recreate assignments and event state on boot. |

**Two hazards for a restore implementation**

- An addressed disconnect cleared the live index but left the complete old
  seven-byte connect payload at `L+0x48` for both roles. A check for plausible
  bytes or a valid checksum alone could resurrect a disconnected network.
- A new connect while already open changed the outgoing page `0x12` to
  `12 ff ff ff ff 78 56 09` without another channel-ID, close or open call.
  Changing roles then left one shared channel open and the other opening.
  Serialize reassignment. A fresh controller assignment must supersede the
  local snapshot, with the prior channel closed and unassigned before reuse.
  The experiment deliberately changed assignments without a disconnect.
  Whether the Garmin ever uses that ordering is unknown.

## Ranked designs

1. **Stock baseline and controller recovery.** Observe whether forming the light
   network produces a new `0x21`. This is the least intrusive recovery.
   Extending the sleep timeout can avoid a reset during a ride but prolongs
   awake time and does not fix membership loss.
2. **Preferred firmware design for sleep.** Capture a verified live membership
   at entry to automatic sleep, before any channel teardown. Keep one versioned,
   length-checked record in a linker-reserved retained region, with an integrity
   check and a one-shot sleep/wake marker. Require confirmed sleep origin and
   wake event. A software reset flag alone is ambiguous. Invalidate on explicit
   disconnect including deferred broadcast disconnect, user reset, button-off,
   invalid data or an unrelated boot. Consume once before publication. Preserve
   ordinary startup clearing and reconstruct volatile state. No retained region
   has been qualified across bootloader and S313 startup. Do not skip clearing
   the entire light object or retain pointers, queues or open flags.
3. **Persistent assignment if power-cycle recovery is required.** A vendor build
   could use a versioned settings record with explicit invalidation, torn-write
   handling and migration. Coalesce unchanged assignments. Per-command sequence
   writes would add flash traffic. This design adds stale-network and durability
   concerns beyond a sleep-only fix.
4. **Resume without reset.** Requires reinitializing battery, advertising, radar,
   UART, timers and channel state after asynchronous closure. The existing
   shutdown already clears the index. Removing the reset alone cannot restore
   it. Treat this as a broader redesign.
5. **Reject unconditional index 1, relaxing target matching, or preserving only
   the live index.** These approaches risk false membership on cold boot,
   commands for unrelated lights, stale page 2 data and missing shared channels.
   They cannot represent a secondary. Altering only startup clearing also
   misses the earlier disconnect.

### Modeled result and acceptance criteria

The host keeps the original join payload for a known test network, checks the
live index before shutdown and supplies the known accepted sequence 10 instead
of join sequence 8. It injects a synthetic connect event **before** opening the
light channel in a fresh instance. This tests the existing dispatcher with
reconstructed inputs. It does not demonstrate retained RAM, a real pre-open
receive, or an autonomous fix. In particular the fixture requests the shared
channel first and queues page `0x12` before the first page 1. That side effect
needs controller validation. Prefer a dedicated restore operation in source
that separates state reconstruction from unsolicited join responses.

| Fixture | Observed result |
|---|---|
| Main 1, counts 0 and 3, motion and short-button cases respectively | Channel 3 requested. First page 1 contained index 1, sequence 10. |
| Secondary 2, 3, 4 and 5, motion | Channel 2 requested with the supplied ID and type. First page 1 contained the assigned index and sequence 10. |
| Settings after modeled restore | Matching command selected QuickFlash. Wrong target left it unchanged but echoed the sequence. Broadcast target 0 selected Solid. |
| Secondary search timeout then closure | Delayed cleanup removed the restored index. Peer availability still matters. |

A real fix must pass without any synthetic or external reconnect. Verify both
the first status and sustained mode control, accurate page 2 and battery data,
no stale peer statuses, appropriate role and radio configuration, controller
takeover, explicit disconnect, repeated sleeps and unassigned cold boot.
Confirm secondary lights actually rejoin after the main sends its sleep
disconnect. A successful channel-open request cannot establish that.

## Efficiency and reliability

**Battery data freshness.** At a constant simulated 3.90 V the first page
`0x52` on each channel was `52 ff 01 00 00 00 4c 94`. The second was
`52 ff 01 08 00 00 e6 a3`. The respective zero-based TX event positions
were 7 and 13 on light, 127 and 319 on radar with empty frames, excluding
the initial preloaded buffers. After a fresh simulated 4.10 V sample the next
light page still ended in `e6 a3`, then the following page ended in `19 94`.
The builders serialize the existing payload before the callbacks refresh it
(`0x335B4`, `0x2D026`, `0x2CE42`). This is a one-battery-page delay.
A source-level candidate is to publish current voltage/status before serialization
while preserving counter progression, channel timing and low-power checks.
That improves freshness only. It does not establish a Garmin battery fix.

**ADC work.** The modeled startup made three sampling passes, one at battery
init and one after each channel-open path. Each made five ADC-driver calls and
updated both ANT caches plus the BLE level routine. Constant input gave
`80, 80, 80` at the BLE boundary. With `3.90, 3.90, 4.10` V it gave
`80, 80, 100`. Sharing a single fresh acquisition between the paired channel
opens could avoid five driver calls per pair. First establish settling time,
load transients and equivalence of battery events and critical-low behavior.
The stock sampler also drives power decisions. Do not simply drop calls.
No current or runtime savings have been measured.

**Scheduling.** Light battery gaps were 6, 6, 7, 8 and 9 TX events for main
counts 0 through 4 respectively, outside special responses. Radar gaps were
192 events with no targets. The prior analysis describes suppression of common
pages with at least five targets. This suite did not exercise that case.
Transmitting these pages did not trigger more ADC calls. Slowing one page
inside a fixed-period channel need not save any RF events. Preserve the
existing cadence, target priority, pairing parameters and transmit power.

**Advertising and sleep.** The app sets interval 200 and duration 10,000 at
`0x28870`. Interpreting the local S132 SDK’s `ble_gap_adv_params_t` layout
gives nominal 125 ms and 100 s. This is an inference for S313. The examined
GAP handler returns on event `0x26` and usually restarts advertising after
disconnect, except reason `0x16`. The harness verified stop/start requests
when disconnected and neither when connected. No continuous advertising duty
cycle was measured. Shortening the window could impair discovery. A valid
connection handle blocked sleep. Direct checks at 299 and 300 s with a
five-minute timeout stayed awake and entered sleep respectively. Zero disabled
the check. Actual polling is normally every nine ticks, with the 301-tick
battery event taking precedence when both coincide.

**Channel races.** Clearing the current mode’s radar mask bit led to both
channels closing and membership loss. Re-enabling before close completion
left P0.11 high with both channel states closed. Waiting for completion allowed
both to reopen unassigned. In a separate forced ordering, starting sleep
before the shared channel's first TX or RX left it opening without a close
request. This establishes a state-machine gap, not a measured persistent radio
load. Track desired state separately from current state, reconcile after
open/close completion, and cancel pending reopen on real shutdown. Distinguish
radar-only changes from full sleep. Keeping a light channel alive while radar
is off may consume more power. None of these findings supports changing the
default mask or radio timing on the sealed unit.

## Qualification and recovery

The [flash preparation note](../nrf52-security-and-dfu/NRF_FLASH_WRITE_PREP.md) describes a constrained
single-page experiment. No image here has been evaluated for page fit or
delivery. A matching CRC32 is neither a signature nor evidence of recovery.
The [signed restore record](../nrf52-security-and-dfu/NRF_DFU_RESTORE_TEST.md) covers a healthy app only.
[The safety review](../nrf52-security-and-dfu/NRF_FLASH_SAFETY_REVIEW.md) advises against experimental
nRF writes on the only sealed unit. AT32 recovery does not restore the nRF.

For bench qualification, follow the safety gates in [NRF_FLASH_SAFETY_REVIEW.md](../nrf52-security-and-dfu/NRF_FLASH_SAFETY_REVIEW.md):

1. On stock at the bench with no connected BLE logger, record identity, settings,
   light role, battery display and control. Observe normal sleep and wake.
   Capture the order of `0x20/0x21/0x22`, status and both battery streams.
   Compare a fresh controller join. Determine whether the display recovers.
2. For firmware evaluation require a supported build and a recoverable spare
   with recovery independent of a working application. Repeat both wake
   sources, secondary search, controller reassignment, mode changes during
   close, ordinary power-on and explicit disconnect. Stop on missing radar,
   wrong light response, stalled channels, identity or recovery discrepancies.
3. Evaluate battery freshness and sample sharing separately. Compare current
   traces at equal supply, radar load, modes, brightness, peer count and
   connection state. Check low-voltage transitions, warnings and shutdown
   before drawing any efficiency conclusion. Keep the device off-road during
   qualification.
