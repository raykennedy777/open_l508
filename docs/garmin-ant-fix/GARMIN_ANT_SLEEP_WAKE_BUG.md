# Garmin loses L508 light control and battery after sleep (firmware 0.116)

Scope: static analysis of `L508_NRF52832_S313_APP.bin`, plus offline emulation of
the same Thumb code. No BLE or ANT+ radio was used. No device was touched.

## 1. Root cause

**The L508 holds its ANT+ light-network membership only in RAM, and each wake
from sleep is a full MCU reset.**

1. The Garmin joins the light to its network with ANT+ page `0x21` (connect). The
   L508 stores the assigned **light index** at RAM `0x200066CC`. The index is 1
   when the L508 is the main light.
2. Sleep closes both ANT+ channels and sets the light index to 0.
3. Motion wakes the L508. The wake action writes `SYSRESETREQ` to `AIRCR`
   (`0x2D874`). The boot code clears the RAM. No flash record holds the index.
4. After the wake, the light channel transmits again, but as an unassigned light
   (index 0). The radar channel has no membership state, so radar works at once.
5. A light-settings command (page `0x22`) for index 1 no longer matches index 0.
   The L508 **ignores the command**, but it **still echoes the sequence number**
   in page 1. To the controller, the command can look accepted.
6. Only a new page `0x21` restores the index. A re-pair makes the Garmin send one.

### What is proven, and what is inferred

| Claim | Status |
|---|---|
| Each wake is a reset, and the index is lost | **Proven**: disassembly and emulation |
| `0x22` for index 1 is ignored after a wake, with the sequence number echoed | **Proven**: emulation of the original code |
| Battery sampling and battery pages restart after a wake, on both channels | **Proven**: emulation |
| A new `0x21` restores control with no other action | **Proven**: emulation |
| The Garmin does not send a new `0x21` by itself after the wake | **Inferred** from the reported symptom |
| The Garmin takes the displayed battery value from the light channel | **Inferred**: battery and light control fail together, but the L508 transmits both |

The Garmin firmware was not available, so its side needs the test in section 7.

### Corrections to the starting hypotheses

- `0x2D7D4` does **not** disable the battery permanently. It clears the enable flag
  `0x2000349A` at sleep entry. The wake reset runs `main`, which calls
  `init_battery_measurement` (`0x2D6AC`) again.
- `0x2D8EA` is not a sleep function. It always returns 1.
- The light channel does open again after a wake. It opens with the wrong
  membership (index 0), not with a wrong channel ID, period or key.
- The battery **is** still broadcast after a wake. The Garmin does not use it.

## 2. ANT+ channel architecture

| ANT ch. | Role | Device type | Assign type | State struct | Config |
|---:|---|---|---|---|---|
| 0 | Bike Radar master | `0x28` (40) | `0x10` | `0x20006798` | `0x200037F6` |
| 1 | Bike Light main-channel master | `0x23` (35) | `0x10` | `0x200066C0` | `0x200037D0` |
| 2 | Shared light channel, when L508 is a secondary light (index ≥ 2) | from page `0x21` | slave | `0x20007574` | `0x20003818` |
| 3 | Shared light channel master, when L508 is the main light (index 1) | `0x24` (36) | `0x30` | `0x200075F8` | `0x20003824` |

- Channels 0, 1 and 3 use RF 57, transmission type 5 and period `0x0FF4` (4084),
  which is 8.02 Hz.
- The device number is `FICR[0x10000060] & 0xFFFF` (`0x305DC`), so it is the same
  after each reset.
- Channels 0 and 1 are assigned once per boot, from `0x2CEC8` and `0x2C928`.
- Channels 2 and 3 open only from the page `0x21` handler, and are unassigned when
  they close.

### SoftDevice calls

The numbers and operands are read from the code. The names are matched from the
operands and the public Nordic ANT API order, because the S313 header is not here.

| SVC | Address | Function |
|---|---|---|
| `0xC1` | `0x3124C` | event get |
| `0xC2` | `0x28968` | channel assign |
| `0xC3` | `0x28DB6`, `0x28F3E` | channel unassign (ch. 3, ch. 2) |
| `0xC4` | `0x28A5A`, `0x28D66`, `0x28E6E`, `0x2931A` | channel open |
| `0xC5` | `0x28C74`, `0x28F38`, `0x29256` | channel close |
| `0xC7` / `0xC8` | `0x28FCE` / `0x28FC2` and others | broadcast TX / acknowledged TX |
| `0xCC` | `0x2905A` | network key set |
| `0xCD` / `0xD1` / `0xD3` | `0x28980` / `0x28994` / `0x28976` | RF frequency / period / channel ID |
| `0xFA` | `0x3121C` | ANT enable (4 channels) |

`HARDWARE_AND_PROTOCOL.md` section 6 calls `0x7A`–`0x7C` ANT calls. They are BLE GAP
calls. The ANT calls are the numbers above.

### Light-network state (base `L = 0x200066C0`)

| Address | Field |
|---|---|
| `L+0x01` | sub-light count |
| `L+0x02` | channel state: 0 closed, 1 closing, 2 opening, 3 open |
| `L+0x0C` | **light index**, sent as page 1 byte 1 |
| `L+0x0D` | light properties; bits 5–7 hold the battery status |
| `L+0x0F` | last command sequence number, echoed in page 1 byte 4 |
| `L+0x48` | last page `0x21`: index, sub count, sequence, shared channel ID |
| `L+0x50` | last page `0x22`: target index, sequence, mode |

### Pages from the Garmin on channel 1 (dispatch `0x2CFFC`)

| Page | Handler | Effect |
|---|---|---|
| `0x20` | `0x2C8E4` | Disconnect: closes ch. 2/3 and sets the index to 0 through `0x2C89C` |
| `0x21` | `0x28A60` → `0x2CAEC` | Connect: stores the index, opens ch. 3 (index 1) or ch. 2 (index 2–5) |
| `0x22` | `0x2CA18` | Settings: applies the mode only if the target index equals `L+0x0C`, or is 0 |

Mode values in page `0x22` (`byte 6 >> 2`) map to L508 modes: 4→Solid, 5→Peloton,
6→Flashing, 7→QuickFlash, `0x3E`→Pulse, `0x3F`→Rotation. If the low two bits equal 1,
the mode is Radar Only.

## 3. Battery path

- **Driver:** `periodic_tick` (`0x2EC68`) runs each second (`0x4000` ticks at
  16,384 Hz; the RTC1 prescaler is set to 1 at `0x295A2`). Each 301 ticks it queues
  event 2, and `0x33B70` branches to `sample_battery` (`0x33B7E` → `0x2D6F0`).
- **Other calls:** boot (`0x2D6DE`), radar channel open (`0x2CF22`), light channel
  open (`0x2C986`), and charger removal (`0x2DA4C`).
- **Outputs:**

| Destination | Written at | Used by |
|---|---|---|
| `0x200037E8` [volts, status, fraction] | `0x2CF2C` | ch. 0 page `0x52` (`0x2CE42`) |
| `0x200037CC` [volts, status, fraction] | `0x2C994` | ch. 1 page `0x52` (`0x2D026`) |
| `0x200066CD` bits 5–7 | `0x2C9EE` | ch. 1 page 1 |
| BLE battery level | `0x2EFD4` | BLE `0x180F` |

- **Page order:** ch. 1 repeats `1, 1, 2, 0x50, 0x51, 0x52` (`0x307E8`), so page
  `0x52` goes out about each 0.75 s. Ch. 0 sends one common page in each 64 messages
  (`0x30756`), so page `0x52` goes out about each 24 s with fewer than 5 targets. With
  5 or more targets, ch. 0 sends no common page.

## 4. Sleep and wake

The power state is at `0x2000767C`. The 30-entry transition table is at `0x20003834`,
and `0x2D97C` dispatches it. State 2 is awake, 3 is button-off, 4 is sleep.

### Sleep entry

1. `0x2D4AC` sets the still flag `0x20003319` after 50 s with no motion.
2. `0x2D520` runs each 9 s. It compares the still time with `minutes * 60`
   (`0x2D8F4`; the default is 5 minutes). A value of 0 skips the check (`0x2D538`).
3. `0x2D85C` posts event 7 only if **no BLE client is connected** (`0x2F128`).
4. State 2 goes to state 4, and `0x2D8CA` calls the shutdown routine `0x33828`:
   - `0x2E66C(3)`: radar power P0.11 goes low, radar page 1 requests a shutdown, and
     a 1 s timer starts.
   - `0x2DFE0`: saves the light mode to flash record 2.
   - `0x2D7D4`: stops battery sampling.
   - `0x2EEE4`: stops BLE advertising.
5. The timer runs `0x2E740`. It closes ch. 0 (`0x2CD7C`) and ch. 1 (`0x2C860`).
6. If the index is 1, ch. 3 sends page `0x20` to the secondary lights. After 0.5 s,
   `0x2C89C` closes ch. 2/3 and **clears the index** (`0x2C8AE`).

The light channel gives the Garmin no disconnect page. It only goes silent. The MCU
then idles with RAM powered. This is not System OFF.

### Wake

| State | Event | Action |
|---|---|---|
| 4 (sleep) | 8, motion | `0x2D874`: reset |
| 4 (sleep) | 3, short button press | `0x2D874`: reset |
| 3 (button-off) | 2, long button press | `0x2D874`: reset |

```
0002d878  ldr  r0, =0xE000ED0C      ; AIRCR
0002d87c  ldr  r2, =0x05FA0004      ; VECTKEY | SYSRESETREQ
0002d884  str  r1, [r0]
0002d88c  b    0x2d88a              ; wait for the reset
```

Startup then clears `0x20003940`–`0x20009687`, which includes `L`. The only flash
write helper is `0x2F63C`. Its 17 callers write records 1–17, which are all settings.
**No record holds the light index or the shared channel ID.**

`BLE W 0x13` writes the same `AIRCR` value (`0x2C816`), with the same result.

### Why light control fails

```
0002ca1c  ldrb   r1, [r0, #0xc]     ; own light index: 0 after a wake
0002ca1e  ldrb.w r0, [r0, #0x50]    ; target index in page 0x22: 1
0002ca22  cmp    r1, r0
0002ca24  beq    0x2ca28            ; match: apply
0002ca26  cbnz   r0, 0x2ca5e        ; no match and not 0: skip the mode change
```

Before this check, `0x28CFC`–`0x28D00` already copied the sequence number to `L+0x0F`.

## 5. Emulation result

The original code ran in Unicorn 2.1.4. The ANT calls returned success, and drivers
for the ADC, PWM, flash, UART and accelerometer were stubs. Address page 0 was mapped,
because `0x292EA` writes through a null pointer at each boot.

| Step | Index | Mode | Result |
|---|---:|---|---|
| Cold power-on | 0 | Solid | ch. 0 and ch. 1 open |
| Page `0x21`, index 1 | 1 | Solid | ch. 3 opens |
| Page `0x22`, index 1, QuickFlash | 1 | QuickFlash | applied |
| Page `0x22`, index 1, Solid | 1 | Solid | applied |
| 301 s still | 0 | Solid | ch. 0, 1 and 3 closed |
| Motion | 0 | Solid | `AIRCR = 0x05FA0004`, boot, ch. 0 and 1 open |
| Page `0x22`, index 1, QuickFlash, seq `0x0B` | 0 | **Solid** | **ignored**; page 1 = `01 00 4a 00 0b ff 10 28` |
| Button mode step | 0 | Flashing | mode changes, index stays 0 |
| Page `0x21`, index 1 | 1 | Flashing | ch. 3 opens |
| Page `0x22`, index 1, Solid | 1 | Solid | applied |

- The first 800 pages after the wake are **byte-identical** to the first 800 after a
  cold power-on. A button power cycle gives the same stream.
- Ch. 1 battery page after the wake: `52 ff 01 08 00 00 e6 a3`. This is 3.90 V, status
  "good". Ch. 0 also sends it.

The reproducible Unicorn regression harness for these traces is in
[`tools/test_bt_ant_stack.py`](../../tools/test_bt_ant_stack.py).

### Other triggers for the same loss

1. **A light mode with its radar bit clear.** `0x2E66C` powers the radar down and also
   closes ch. 1, so the index goes to 0 with no sleep. The default mask (`0x7F`) does
   not trigger this.
2. **The L508 as a secondary light.** If the shared channel search times out,
   `0x30678` starts the timer that clears the index.

**Mask labels:** `BLE_PROTOCOL.md` has two masks the wrong way round. `W 0x02/0x03`
(record 3, `+0x28`) is the radar-per-mode mask used by `0x2E66C`. `W 0x0B` (record 7,
`+0x24`) is the enabled-modes mask used by `0x2E20C`.

**Separate defect:** if the radar is enabled again while the channels are closing,
`0x29300` and `0x28D4C` return success and do not open them. Ch. 0 and ch. 1 then stay
closed. This also stops radar, so it is not the reported fault.

## 6. Workarounds for a sealed stock unit

### Prevent the loss (recommended)

1. **Set a long auto-sleep time before the ride.** It is stored in flash record 1.

   ```sh
   python3 tools/l508_ctl.py set --sleep-min 1440
   ```

   - `1440` is 24 hours. `0` disables auto-sleep. Emulation confirms both.
   - The L508 no longer turns itself off. Turn it off with the button, or the battery
     drains.
   - `battery-log --keep-awake` already writes `1440` on each connection. The logger
     that runs now has this flag, so the value is probably already set. Confirm it
     with a read of `W 0x00` when the logger is finished.
2. **Do not turn the L508 off during a ride.** A button power cycle also loses the index.
3. **Keep the radar on in all modes.** Leave the `W 0x02` mask at `0x7F`.

A connected BLE client also prevents sleep, but this is less practical on a ride.

### Recover after the loss

| Action | Recovers? | Reason |
|---|---|---|
| L508 button mode change | **No** | It changes only the local mode |
| L508 power cycle | **No** | Same boot state as a wake |
| `W 0x13` reset | **No** | Same reset as a wake |
| Garmin light off/on, or mode change | **No**, if it sends only page `0x22` | The index does not match |
| Garmin re-pair | **Yes** (reported) | It sends page `0x21` |
| Garmin "Form Light Network" | **Yes, if** it sends page `0x21` | Not testable offline |
| Garmin light sensor disable/enable, or Garmin restart | **Yes, if** it sends page `0x21` | Not testable offline |

The L508 does not force a re-pair. It accepts page `0x21` at any time. Try the
Garmin actions from the bottom of the table before a full re-pair.

During the fault, the L508 button and BLE `W 0x0A` still change the mode. BLE service
`0x180F` still gives the battery level.

## 7. Confirmation test for the Garmin side

This test needs no tools and takes about 10 minutes.

1. Pair the light and confirm that the Garmin can change its mode.
2. Turn the L508 off with a long press. Wait 10 s. Turn it on.
3. Try to change the mode from the Garmin.
   - **Control fails:** this confirms the lost index, with no sleep involved.
   - **Control returns:** the Garmin does send page `0x21` after a short gap. The fault
     then also needs a long gap, because the L508 transmits the same data in both cases.
4. If control failed, try "Form Light Network", then a light sensor disable/enable,
   then a Garmin restart. Record the first one that works.

An ANT+ capture of ch. 1 gives the final proof: look for page `0x21` after the wake.

## 8. Fix for the clean-room firmware

The open firmware has no ANT stack yet. When it gets one, use these requirements:

1. **Keep the membership through sleep.** Save the index, sub-light count, shared
   channel number, transmission type and last sequence number. Use retained RAM with
   a magic value and a CRC, and copy to flash only when the values change.
2. **Restore before the first page.** Load the membership before ch. 1 opens, so that
   the first page 1 has the correct index. Then open ch. 3 for index 1, or ch. 2 for
   index 2 or higher.
3. **Prefer a wake with no reset.** Stop the radar and the channels, keep the RAM,
   and open the channels again on motion. Requirement 1 is still necessary for a
   power cycle.
4. **Clear the membership only on a disconnect** (page `0x20`) or a user reset. Sleep
   and radar power changes must not clear it.
5. **Do not echo the sequence number of an ignored command.** Check the index first.
6. **Separate radar power from the light channel.** Radar-off must close only ch. 0.
7. **Queue an open request during a close.** Do the open on the channel-closed event.

**Acceptance test:** pair, set a mode, sleep for more than 5 minutes, and wake by
motion. The first page 1 must have the old index, and a page `0x22` for that index
must change the mode with no new page `0x21`. Then repeat the test on the Garmin: its
reaction to a light that returns with its old index is not yet known.

A sealed unit cannot get this fix, because the stock bootloader accepts only signed
nRF52 images. See `SEALED_CUSTOM_FIRMWARE_FEASIBILITY.md`.
