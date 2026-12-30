# L508 0.116 battery and radio candidates

**Stock baseline and future experiments only.** Efficiency changes are outside
the [v2 membership patch](../garmin-ant-fix/OFFLINE_NRF_PATCH_V2.md). Its non-membership
gate is the [candidate core suite](../../tools/test_v2_core_regression.py)
(7/7), including the existing sample lag, cadence and sleep gates.

The [battery tests](../../tools/test_battery_efficiency_candidates.py) (10/10)
run the [stock fixture](../../tools/test_bt_ant_stack.py) in Unicorn 2.1.4 and
compare host models. Drivers, time, connection handles and radio events are
simulated. TX means a submitted buffer. No energy, on-air delivery or Garmin
display result was measured. No binary patch is included.

## 1. Publish the latest sample on the next battery page

The [stock builders](../garmin-ant-fix/BT_ANT_STACK_PATCHES.md) serialize before refreshing
the payload (`0x335B4`, light `0x2D026`, radar `0x2CE42`). Both channels show
one battery page of lag. With 3.90 V followed by a 4.10 V step after page two,
the fixture gives these last two bytes of page `0x52`.

| Stream | First | Second | First after step | Second after step |
|---|---|---|---|---|
| Stock | `4c 94` | `e6 a3` | `e6 a3` | `19 94` |
| Latest cached voltage/status model | `e6 a3` | `e6 a3` | `19 94` | `19 94` |

Use one consistent sample for voltage, fraction and status from light
`0x200037CC` or radar `0x200037E8`. Keep the resolution bit, bytes 0–5 and
scheduler intact. The modeled counter at bytes 3–5 advances 0, 8, 16, 24.
The benefit is one page less delay after acquisition. A stale sample can
still persist between acquisitions, and the Garmin's battery source is unknown.

**Risk and acceptance.** A binary reorder could double-advance the counter,
mix two samples or delay TX. Compare complete streams around startup, wake,
sample steps and rollover under load. Require unchanged non-battery traffic,
counter, resolution, timing and low-power events, with the next eligible
page reflecting the latest complete sample. Verify against BLE level and
Garmin separately. The host model changes payload bytes only. Seeding both
stock counters at `0xFFFFF8` gave `0xFFFFF8 → 0 → 8` at the original spacing.
The host substitution preserved bytes 0–5 and the resolution bit across
that wrap. Extended operation under load remains untested.

## 2. Share one acquisition between paired opens

[Stock sampling](../../decompilation/nrf52/L508.c) at `0x2D6F0` takes five
reads (`0x2F314`), averages with integer `(sum + 3) / 5` and converts at
`0x2F214`. Startup samples at init (`0x2D6DE`), radar open (`0x2CF22`) and
light open (`0x2C986`). Keep init independent. Replay the first open's fresh
five readings for the second open only, preserving all three consumers.
**15 → 10 driver reads saves five.** The [earlier model](../../tools/test_retained_membership_spec.py)
shares across all three passes (15 → 5), whereas the paired reuse saves five
reads. The [v2 design](../garmin-ant-fix/OFFLINE_NRF_PATCH_V2.md) retains stock sampling.

The [gauge](BATTERY_AND_POWER_ANALYSIS.md) adds five points from raw 5%
upward, capped at 100. Raw 5–15 also requests warning status 5. Below 5,
the awake path calls `0x2CFB4(1)` and starts a `0x28000`-tick timer. Startup
can take a different status path before state 2. Holding a sample through
a 3.57 → 3.56 V drop can miss the reported 10% → 4% transition. A rise from
3.90 to 4.10 V can leave BLE at 80% instead of 100%.

**Risk and acceptance.** ADC settling, radar startup and lamp load can
change between opens. The tests feed synthetic millivolt readings through
the stock average and stub conversion. They compare BLE, both ANT caches,
light status, state, requests and timers. Reject sharing on unsettled input,
changed load, threshold disagreement or output drift. This comparison needs
both traces and cannot establish a safe reuse interval. Measure the actual
open separation, voltage and integrated current across loads, charge states
and warning boundaries before considering a source change. Verify independent
later samples and check warning and shutdown timing. Skipping a sampler
call could skip those actions.

In both traces, simulated tick 300 took no sample. Tick 301 queued event 2
and took five fresh readings (4.10 V, 100%). Injecting charger-removal
action 5 at the pending-action dispatcher then took five more (3.56 V, 4%)
and armed the critical timer. This covers software dispatch and sampling.
Physical charger detection, elapsed shutdown time and current remain untested.

## 3. Keep radio scheduling stable

- **Page scheduling.** Light `0x307E8` gives gaps of 6, 6, 7, 8, 9 TX events
  for main counts 0–4 outside special responses. The [v2 core test](../../tools/test_v2_core_regression.py)
  measures these gaps after a main join. On [emulated restore](../garmin-ant-fix/OFFLINE_NRF_PATCH_V2.md),
  only main applies the saved count at `LIGHT + 1`. Secondary lights keep
  the original count at record offset 8 and set the live count to zero.
  Secondary post-wake cadence remains unmeasured. Radar `0x30756` gives 192
  with empty frames. Initial zero-based positions excluding preload are 7/13
  on light and 127/319 on radar. The [sleep analysis](../garmin-ant-fix/GARMIN_ANT_SLEEP_WAKE_BUG.md)
  reports suppression at five or more targets, outside this fixture. Page
  generation adds no ADC reads. Fewer common pages may save formatting work
  but leave fixed-period RF activity unchanged and delay battery updates.
  Compare CPU time, current, page order and target latency with 0–5+ targets
  before any change. Preserve target priority and channel period.
- **Advertising and sleep.** At `0x28870`, interval 200 and duration 10,000
  imply 125 ms and 100 s under the [inferred SDK layout](../garmin-ant-fix/BT_ANT_STACK_PATCHES.md).
  Shorter advertising could reduce airtime but impair discovery and reconnect.
  At `0x2EEB4` only a disconnected handle requested stop/start. Direct
  five-minute sleep checks (`0x2D520`, `0x2D85C`) stay awake at 299 s and
  sleep at 300 s only when disconnected. Zero disables timeout. Nine-tick
  polling and battery-event priority affect actual entry time. Measure
  advertising duty, discovery latency, reconnect success, idle current and
  sleep/wake timing with and without BLE before changing any window.
- **Channel races.** Re-enabling radar while closing can leave P0.11 high
  and both ordinary channels closed. The stock fixture reproduces this
  ordering and the late re-enable control, which leaves both opening.
  Both orders take ten more ADC reads (15 → 25), even when the channels
  stay closed. Sleep before shared TX/RX can leave
  that channel opening. Reconciling requested state after completion could
  prevent stalls and wasted power. An obsolete reopen during sleep could
  keep radios active. Any future fix must test both event orders, cancel pending opens on
  shutdown and verify channel state, peer rejoin, radar operation and
  sleep current. Stubbed service success cannot establish hardware timing.

For any later bench comparison, match supply, temperature, mode, brightness,
radar traffic, peer count and BLE state. Compare energy over repeated equal
windows, including startup and sleep. Driver counts alone cannot establish
runtime savings. Run the offline checks from the project root with
`.venv-emu/bin/python -B tools/test_battery_efficiency_candidates.py`.
