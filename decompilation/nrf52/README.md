# Inside the Magene L508, firmware 0.116

> **Note:** This is the initial nRF52832 static/emulator analysis written
> before the upstream radar processor was identified. The radar MCU was later
> confirmed to be an Artery `AT32F403ACGT7` driving an Infineon BGT24 front end
> (see [`docs/hardware-and-protocols/HARDWARE_AND_PROTOCOL.md`](../../docs/hardware-and-protocols/HARDWARE_AND_PROTOCOL.md)
> and [`docs/at32-radar/AT32_RADAR_AND_MMCU.md`](../../docs/at32-radar/AT32_RADAR_AND_MMCU.md)).

**The strongest lead for an open-source replacement is the serial connection to the radar.** The nRF52832 application consumes reports containing a target count and pairs of floating-point values consistent with range and closing speed. The code predicts missing targets, controls the lamp and prepares compact radio reports.

The analysis covers the 63,196-byte application from Magene's download server. The device reported the same version number. There was no flash readback to establish a byte-for-byte match. The archive checksum discrepancy is recorded in the parent directory's L508 notes. The application matches its packaged SHA-256. I did not verify the signer. No code was sent to the radar.

## What I verified in the emulator

I ran the original Thumb code beginning at 0x2e88c in a Cortex-M4 emulator with flash and RAM mapped. I supplied synthetic reports after serial frame validation and kept physical light output disabled. I tested the PWM callback separately by reading its output buffer in RAM. All nine tests passed.

| Test input | Observed behavior |
|---|---|
| One target at range 60, closing rate 8, followed by empty reports | The predicted range fell by one per report for 12 reports. The 13th empty report removed the target. |
| Continuing the empty reports | The presence flag cleared on the 22nd empty report. The warning counter reset to six. |
| Two targets at 30 and 50 with rates 8 and 4, then reports containing only the first | The missing second target was carried forward at 49.5 and 49.0, then matched a new observation at 48.0. |
| Three ranges of 30, 31 and 60 | The compressed report used range codes 10, 11 and 19, separating the first two even though both round to 10. |
| Configured quiet brightness of 60% | The internal multiplier was 1.0 for a filtered target and 0.6 as soon as the filtered count reached zero. This happened before the presence flag cleared. |

The replay CSV records the first two cases. Step 1 is the initial detection. Step 14 is the 13th empty input. An empty report differs from a broken link. If the controller stops sending reports, a separate freshness check applies. The 0.125 multiplier suggests 125 ms per update if the fields use metres and metres per second. Actual timing and units need a capture.

## Why a second vehicle might not restart the warning

A counter and the target history interact. At 0x2ddbc the light mode selects two eligibility bits and a separate limit bit. The code decrements a shared counter and, in the limited setting, stops before requesting a warning when the counter reaches zero. At 0x2e1d4 the quiet-state transition restores the counter to six. I found no per-vehicle reset in this path.

With the limit bit set, five of eight consecutive eligible inputs passed the counter check in the emulator. After 15 empty inputs a new target still failed that check. After 22 empty inputs a new target passed. With the bit clear, all eight inputs passed and both later targets passed. These counts measure visits to the instruction at 0x2ddf4. **They do not measure physical flashes.** A live lamp changes modes and runs timers that this isolated test did not simulate.

This gives a specific bench test for the reported first-car symptom. Compare the same pair of approaches with the per-mode warning setting enabled and disabled, varying the time between them. Record the light and bike computer together. [Magene describes a five-flash fallback](https://www.magene.com/en/blog/15_major-updates-for-l508-radar-tail-light-bette.html) when warning mode is disabled. The setting-to-bit mapping and the cause of any malfunction on this unit remain unconfirmed.

## How the application works

1. **Boot and scheduling.** Flash starts at 0x26000. The initial stack is 0x20009688. The reset vector points at 0x263c0 in Thumb state. Startup expands 1,584 bytes of initial data into RAM at 0x20003310 and zeros the next region. A Python reconstruction matched the original startup routine byte-for-byte in emulation. Main at 0x2c498 sets up peripherals and services, then repeatedly drains scheduled work, services the serial transaction, dispatches an action and enters the idle routine. The idle routine at 0x31138 chooses a supervisor call or a WFE/SEV/WFE sequence.
2. **Serial input.** The receive callback at 0x342e0 appends bytes to a buffer at 0x20004a88. At 0x2ed18 the parser looks for an AT prefix, a frame length, an additive checksum and CR/LF. The dispatch at 0x304fc selects the target handler for report 0xaa. The UART configuration copied from 0x35054 contains pin numbers 2 and 3 and baud setting 0x01d7e000, which [Nordic documents as 115200 baud](https://docs.nordicsemi.com/r/bundle/ps_nrf52832/page/uart.html). The pin numbers are firmware values, not identified board pads. The [nRF52832 peripheral map](https://docs.nordicsemi.com/r/bundle/ps_nrf52832/page/memory.html?section=memory) supports the peripheral identifications.
3. **Target processing.** The normal path at 0x2e88c copies 80 bytes from frame offset 5 and preserves a raw copy. Within those 80 bytes the count is at offset 4, followed by float pairs at offset 8 with stride 8. The meaning of the first word and trailing bytes remains unresolved. At 0x33028 the filter searches 40 historical entries, preferring the most recent entry with the largest target count. An empty input uses a shorter 12-entry lookback before clearing history. When targets drop out it projects their range as previous range minus closing rate times 0.125 times age in frames, then merges observations. The filtered report is stored at 0x20004c1c.
4. **Bike computer data.** The report builder at 0x2cf8c copies the filtered list. At 0x32fa4 the range conversion rounds in steps of 3.125, masks to six bits and adjusts adjacent codes upward to preserve ordering. At 0x2b7f4 the packer handles up to eight entries in two groups of four. The code also quantizes a second value using a 3.04 divisor. I have not validated the resulting radio packets against an ANT+ receiver.
5. **Light and status.** The 21 named records in events.csv form three independent tables. In each table, smaller priority numbers can preempt larger ones. LIGHT RECOVERY has priority 0, ACC BRAKE 1 and RADAR DANGER 2. A repeated request for the active event can return without restarting its timer. The warning path selects mode 8 and requests event 15. Its completion callback at 0x32f90 restores the saved mode. The mode-8 PWM routine at 0x2b69c writes four compare values. The test verified 960 at counter 1, 1600 at 500, 960 at 1000 and 1600 at 8001 for a positive budget. The table's interval field is stored as a raw value, not a measured duration.
6. **Missing data.** At 0x2e9a4 a report sequence counter is checked during report preparation. In one operating state, 30 unchanged checks trigger buffer clearing and a GPIO pulse. More than 50 unchanged checks clear cached report fields. The purpose of the GPIO pulse is unconfirmed. These are check counts, not elapsed seconds.

## Battery life and power

The routine at 0x2d6f0 takes five ADC samples, uses integer division of the sum plus three by five, converts the result and scales by four. It scans 100 descending voltage thresholds. For a nominal result of at least 5%, the reporting path adds five percentage points and caps at 100%. For example, a table result of 50% becomes 55%. The low-power decision occurs before that adjustment. The table spans about 4.205 to 3.245 V. See battery.csv.

This can affect the displayed percentage. It does not establish how much energy the unit uses. The idle wait makes a continuously spinning main loop unlikely. The software brightness multiplier, warning duty cycle, radio activity and upstream radar power are better measurement targets. Compare time to shutdown from the same full charge in radar-only mode and a fixed light mode under repeatable conditions. Use elapsed time or current measurements to evaluate changes independently of the reported percentage.

## Files and confidence

- L508.c contains 713 Ghidra function and thunk entries as C-like pseudocode. Analyst names are in scripts/seeds.txt. Original names, compiler types, comments and project files are unavailable. Ghidra reports 38 unresolved jump-table sites. Some are ordinary callback dispatches. Check the instructions before relying on a branch or inferred function signature.
- thumb.txt contains the Thumb instructions grouped by recovered function. functions.tsv indexes entry addresses, body sizes and direct calls. Coverage is partial. The real main entry is 0x2c498. The earlier main label at 0x26208 is a thunk.
- events.csv records the 24-byte event descriptors with Thumb state bits cleared from callback addresses. The group names are inferred. The labels are embedded in the firmware.
- ram-20003310.bin is the reconstructed initialized region, not a dump from the device. The firmware and generated decompilation should be kept separate from any original open-source implementation.

## Reproducing the checks

Run from the repository root with your own copy of stock `0.116` at
`stock_firmware/nrf52/L508_NRF52832_S313_APP.bin` (Python 3 and Unicorn 2.1.4):

```sh
python3 -m venv .venv-emu
.venv-emu/bin/pip install -r requirements-emu.txt
.venv-emu/bin/python decompilation/nrf52/scripts/ram_init.py
.venv-emu/bin/python decompilation/nrf52/scripts/tables.py
.venv-emu/bin/python decompilation/nrf52/scripts/test_replay.py
.venv-emu/bin/python decompilation/nrf52/scripts/replay.py > decompilation/nrf52/replay.csv
```

To regenerate the pseudocode and assembly, set `GHIDRA_HOME` to a Ghidra 12.x installation with a working native decompiler and run `bash decompilation/nrf52/scripts/run.sh`. This creates a temporary project and overwrites the generated text files. The scripts use a fixed application base (`0x26000`) for this image only.
