# L508 AT32F403A: adaptive power and live tuning

Scope: stock AT32 image `0.112` (`ea64fb9`, SHA-256 `60a02bd7…16a9`), sealed `MMCU` path only.
All work is offline. Nothing in this document has been flashed or measured on a radar.

Each value has one of these evidence levels:

| Level | Meaning |
|---|---|
| **Binary** | Read from the stock image |
| **Emulated** | The real image ran in `tools/emu_at32.py` with synthetic echoes |
| **Datasheet** | Artery DS AT32F403A V2.04, RM V2.06, ES0002 V2.0.10; Infineon BGT24LTR11N16 V1.33 |
| **Estimate** | Calculated from the other levels. Measure it before you rely on it |

## 1. Results

1. Stock runs at **8.0 Hz** (125 ms), not 8–10 Hz. The CPU is awake for 96 ms of each frame.
2. `--adaptive-idle` works in the emulator: 4.1 Hz on an empty road, 8.0 Hz with a target.
   Estimated saving on an empty road: **17 mA** of about 94 mA. With `--warmup-wfi`: 20 mA.
3. **`CFAR_MULT = 3.0` is not the detection threshold.** The firmware replaces it before each
   CFAR run with 16.0 dB (factor 6.31). A patch of the `.data` value has no effect.
4. **A magnitude table limits sensitivity.** It holds one dB value per metre (RAM
   `0x20000204`). An echo below the table value cannot start a track. No earlier document lists it.
   `--mag-offset-db` moves the whole table.
5. The short-TTC filter has a **third SNR tier (25.0 dB) in an instruction**. The old tool
   could not change it, so lower tiers 1 and 3 still left a gap.
6. No spare code space exists in the image. Live tuning through `W 0x23` needs a clean-room image
   or proof that a stock function is unused.

## 2. Frame timing

### 2.1 Budget of one stock frame

| Phase | Time | PB5 | PB4 | CPU | Evidence |
|---|---|---|---|---|---|
| RF warm-up, states 2–3 | 25 ms | on | off | awake, polls at 240 MHz | Binary: `0x08009ad8` writes 25 to `0x200028bc` |
| Capture, 128 chirps | 12.75 ms | on | on | awake, polls | Binary: 99.59 µs per chirp (`0x08007e64`). Emulated: 11.75 ms |
| FFT, noise, CFAR, tracker | about 50 ms | off | off | awake | Emulated, static cost model |
| `AT 0xAA` transmit, 88 bytes | 7.6 ms | off | off | awake, polls | Binary: UART5 `BAUDR = 0x412` |
| Idle, 30 × 1 ms `WFI` | 29.2 ms | off | off | asleep | Binary: `0x0800deac`, `0x0800960c` |
| **Total** | **124–125 ms** | 36.75 ms | 11.75 ms | 96 ms awake | Emulated |

Details:

- One chirp is 164 ADC samples at 2.0 MSPS (TMR8: PSC 7, ARR 14), so 82 µs of samples.
- 34 samples of each chirp are skipped (17 × 2). The rest gives 64 range bins of 2.4 m and
  128 Doppler bins of 0.49 m/s.
- The emulator does not model the full interrupt overhead between chirps. This explains 11.75 ms
  against 12.75 ms. The power table uses 12.75 ms.
- The nRF52832 code uses a fixed 0.125 s per report. This agrees with 8.0 Hz.
- A 100 ms timer (`0x2000001c`) also exists. It never waits, because CPU work plus sleep is
  always more than 100 ms. It does not set the frame rate.

Earlier documents gave a 10 ms warm-up and a frame of 100–115 ms. Both were wrong.

### 2.2 Effect of `sleep_ms`

Period = 95.8 ms + `sleep_ms`. The emulator confirmed all five rows.

| `sleep_ms` | Period | Rate | PB5 duty | CPU awake | AT32 mA | RF mA | Saving vs stock | Runtime |
|---|---|---|---|---|---|---|---|---|
| 30 (stock) | 125 ms | 8.0 Hz | 30.2% | 77% | 34.3 | 13.6 | – | 16.0 h |
| 80 | 175 ms | 5.7 Hz | 21.6% | 55% | 28.1 | 9.7 | 10 mA, 37 mW | 17.9 h |
| 120 | 215 ms | 4.7 Hz | 17.6% | 45% | 25.2 | 7.9 | 15 mA, 55 mW | 18.9 h |
| 180 | 275 ms | 3.6 Hz | 13.7% | 35% | 22.4 | 6.2 | 19 mA, 71 mW | 20.1 h |
| 240 | 335 ms | 3.0 Hz | 11.3% | 29% | 20.7 | 5.1 | 22 mA, 82 mW | 20.9 h |
| Adaptive idle 150 | 245 ms | 4.1 Hz | 15.4% | 39% | 23.6 | 6.9 | 17 mA, 64 mW | 19.6 h |
| Adaptive idle 150 + warm-up WFI | 245 ms | 4.1 Hz | 15.4% | 29% | 20.7 | 6.9 | 20 mA, 75 mW | 20.4 h |
| Stock 30 + warm-up WFI | 125 ms | 8.0 Hz | 30.2% | 57% | 28.7 | 13.6 | 6 mA, 21 mW | 17.0 h |

The mA, mW and runtime columns are **estimates**. Their inputs:

- AT32 at 240 MHz: Run 41.0 mA, Sleep 12.5 mA, with peripheral clocks off (Datasheet, tables 18
  and 19). With all peripheral clocks on, the values are 93.8 and 78.3 mA. The Run-to-Sleep step
  is then 15.5 mA instead of 28.5 mA, so the CPU part of the saving can be lower.
- RF: 45 mA while PB5 is on (Datasheet, BGT24LTR11N16). The exact BGT24 type is not confirmed, and
  the amplifier current on PB5 is unknown.
- Pack: 94 mA in RadarOnly mode, from the rated 16 h and 1500 mAh. Rail mA is taken as pack mA.
- The adaptive rows are for an empty road. With traffic the rate and the current are as stock.

### 2.3 Side effects of a fixed long sleep

- A track needs 5 hits. That is 0.6 s at 8 Hz and 1.4 s at 3.6 Hz.
- The nRF moves each target by 0.125 s per report. At 3.6 Hz its projection is too slow.
- The nRF expires a target after 13 empty reports and clears its presence state on the 22nd.
  At 3.6 Hz that is 6 s, not 2.8 s.

For these reasons a fixed sleep above about 40 ms is a compromise. Adaptive idle is not, because
it keeps 8 Hz while the nRF holds a target.

## 3. Adaptive idle (`--adaptive-idle`, opt-in)

### 3.1 Rule

At the end of each report:

1. If the report has a target, or the tracker has any live track, set the counter to 0.
2. If the counter is below 40, add 1 and sleep 30 ms (`--sleep-ms`).
3. If the counter is 40, sleep 150 ms (`--idle-sleep-ms`).

A live track exists from the first hit, before confirmation. So the rate goes up during the first
frame that sees the vehicle, and the other hits come at 8 Hz.

### 3.2 Why these values

| Value | Reason |
|---|---|
| Hold of 40 reports (5 s) | The nRF needs 22 empty reports to clear. The tool refuses less than 25 |
| Idle sleep of 150 ms | The first look comes at most 245 ms late. At 20 m/s that is 5 m |
| Watchdog margin | The nRF resets the AT32 after 30 checks without a new report (`0x2E9A4`). Each report counts, also an empty one. At 4.1 Hz a new report arrives each 0.25 s |

The check rate of the nRF equals its ANT+ radar page rate, which is not proven from the binary.
At 8 pages per second, 30 checks are 3.75 s, so the margin is still 15 times.

### 3.3 Patch

Source: [`firmware/at32_patches/adaptive_idle.s`](../../firmware/at32_patches/adaptive_idle.s).
No code cave is necessary. Region A gets its space from a tighter form of the stock header code.

| Region | Address | Size | Change |
|---|---|---|---|
| A | `0x0800de44`–`0x0800deaf` | 108 bytes, 94 used | Same 88-byte report, then the rule above |
| B | `0x0800960c`–`0x08009627` | 28 bytes, 24 used | `sleep(ms)`: 1 ms `WFI` steps, returns when UART5 has a byte |

Checks on the stock image:

- Region B has one caller, the loop in region A.
- No branch from other code goes into the replaced parts. A scan decoded each halfword.
- The counter is RAM byte `0x20000003`. It is padding: it is zero after start-up, and no code uses it.
- The stack frame, the epilogue and both literals stay as in stock.

### 3.4 Emulator results

| Check | Result |
|---|---|
| Report bytes, empty road, patched against stock | Identical |
| Period: idle, first target, hold, idle again | 245, 125, 125, 245 ms |
| Return to idle | 5.0 s after the last target report |
| First report of a 20 m/s target at 80 m | Stock 570–635 ms, adaptive 605–790 ms |
| `MG 00/02/06/07/AD/AE` during the long sleep | All answered, 1–22 ms |
| `MG 01` during the long sleep | `TAGM` written and reset requested after 1 ms |
| Mode 1 (`MG AB`, `AC`, `AD`) | Replies identical to stock |

`MG 01` latency is better than stock, because region B stops its sleep on the first byte. During
the 50 ms DSP block both images wait. The 256-byte RX ring holds the longest frame (247 bytes).

### 3.5 Warm-up WFI (`--warmup-wfi`, opt-in)

Stock polls two millisecond timers for 25 ms while the RF part warms up. The patch puts one `WFI`
in this wait. It changes 10 bytes in states 2 and 3 (`0x08007c70`, `0x08007ca2`, `0x08007cd2`,
`0x08007cda`). The rate, PB4 and PB5 do not change. CPU awake time goes from 95 to 70 ms (Emulated).

The patch does not sleep during the capture. CPU sleep there could change the supply noise while
the ADC samples.

Open risk: supply load during the warm-up changes a little. Compare the Mode 1 SNR before and after.

## 4. Deeper sleep and clock scaling (design only)

### 4.1 Stock clocks (`0x08009b20`)

HICK 8 MHz / 2 × 60 = 240 MHz. `CRM_CFG` sets APB1 = APB2 = HCLK / 2 = 120 MHz. SysTick reload
is 240000. UART5 is on APB1.

### 4.2 Options for the idle gap

Sleep current comes from datasheet table 19 with peripheral clocks off. The saving is for the 150 ms gap
of a 245 ms idle frame, on top of adaptive idle.

| Option | Sleep current | Extra saving | UART5 | Decision |
|---|---|---|---|---|
| 240 MHz `WFI` (now) | 12.5 mA | – | Safe | In use |
| AHB / 2 and APB1 / 1 | 8.1 mA | 2.7 mA, 10 mW | PCLK1 stays 120 MHz, no new baud value | **Best next step** |
| AHB / 16 | about 3.4 mA | 5.6 mA, 21 mW | `BAUDR` 1042 → 65; a byte in transit is lost | Not for sealed use |
| Deepsleep | 1.4 mA | 6.8 mA, 25 mW | UART clock stops; the first byte is lost | Rejected |

The nRF does not repeat a lost `MG` command. A lost `MG 01` would stop a recovery flash, so the
UART must stay correct at all times.

Deepsleep has two more problems (errata ES0002):

- It cannot wake if the AHB divider is active.
- A running SysTick wakes it, so SysTick must stop first.

### 4.3 Register sequence for AHB / 2

`CRM_CFG` = `0x40021004`, `CRM_MISC3` = `0x40021054`. Enter only when PB4 = PB5 = 0.

```text
Enter
  1. Wait for UART5_STS bit 6 (transmit complete) = 1.
  2. CPSID i
  3. CRM_CFG = (CRM_CFG & ~0x7F0) | 0x080      AHBDIV = /2, APB1DIV = /1, in one write
  4. SysTick LOAD = 119999, VAL = 0            the tick stays 1 ms
  5. DSB; CPSIE i; WFI loop from region B
Exit
  6. CPSID i
  7. CRM_MISC3 |= 0x30                         auto step, necessary above 108 MHz
  8. CRM_CFG = the saved value; 20 × NOP
  9. CRM_MISC3 &= ~0x30
 10. SysTick LOAD = 239999, VAL = 0; CPSIE i
```

Open points before anyone writes this patch:

- The manual does not say that both dividers change in the same clock cycle. A byte on the wire at step 3 or 8
  could be damaged.
- NVIC interrupts wait during the auto step. The manual says that they are kept.
- The emulator does not model the clock tree, so it cannot prove this sequence.
- The code needs about 80 bytes. Regions A and B have 18 free bytes.

The gain is small (10 mW). Do it in a clean-room image, not as a patch.

## 5. Detection chain and its real limits

An echo must pass four gates, in this order:

| Gate | Address | Stock value | Acts when | Flag |
|---|---|---|---|---|
| 1. CFAR | `0x08007ada` (`vmov.f32 s0, #16.0`) | 16 dB over the noise of the range bin | High noise. At low noise (σ = 3) only above about 110 m | `--cfar-db` |
| 2. Start magnitude | table, RAM `0x20000204`, 151 floats | see below | Low noise. Only for a new track | `--mag-offset-db` |
| 3. Confirmation | `0x0800c858` | 5 hits | Always | – |
| 4. Short-TTC filter | `0x08010770` | 52 m; 22.5 / 25.0 / 26.5 dB | High noise and a fast target under 52 m | `--ttc-range`, `--snr-tier1/2/3` |

Start magnitude table (dB, stock):

| Range | 0 m | 10 m | 20 m | 40 m | 60 m | 80 m | 100 m | 120 m | 150 m |
|---|---|---|---|---|---|---|---|---|---|
| Minimum | 61.1 | 77.6 | 80.1 | 77.6 | 73.7 | 68.3 | 62.8 | 54.9 | 42.7 |

### 5.1 CFAR

`0x0800f95c` writes `CFAR_MULT = 10^(dB / 20)` to `0x200000f8` before each CFAR run. The dB value is
the immediate at `0x08007ada`. Permitted values are steps of 0.5 up to 16 and steps of 1 above 16.

### 5.2 Start magnitude table

`0x0800ebcc` compares each detection with the table and sets flag 8 when it is weaker. Such a detection does
not start a track. A track that already exists continues with a weaker echo (Emulated).

The table is in the compressed `.data` (`0x080254f4`–`0x08025808`). 592 of its 604 bytes are plain
literals. The tool changes literals only, decompresses the result, and refuses the image if

- another `.data` byte changed, or
- a table value is more than 0.26 dB from the target.

### 5.3 Short-TTC filter

| Tier | Condition (range under 52 m) | SNR location | TTC location |
|---|---|---|---|
| 1 | TTC < 6.5 s and SNR < 22.5 dB | literal `0x08010bd0` | `0x0801083c` |
| 2 | TTC < 5.0 s and SNR < 25.0 dB | **immediate `0x0801085c`** | `0x0801086a` |
| 3 | TTC < 4.0 s and SNR < 26.5 dB | literal `0x08010bd4` | `0x0801089c` |

The filter uses the range **at confirmation**, not the current range. It never clears the suppress flag. So a
motorbike that is first confirmed at 40 m with a weak echo stays hidden until its track ends.

### 5.4 Emulated effect of the motorbike preset

| Scene | Stock | Motorbike preset |
|---|---|---|
| Low noise (σ = 3), 8 m/s from 60 m, amplitude 2.0 | Never reported | Reported from 55 m |
| Same, amplitude 2.8 | Reported from 55 m | Reported from 55 m |
| High noise (σ = 40), 12 m/s from 45 m, SNR 23.5 dB | Never reported | Reported from 38 m |
| Same, SNR 21.3 dB | Never reported | Never reported |
| Noise only, 3 seeds | 0 false reports (2 seeds) | 0 false reports in 320 frames |

The noise is white. It has no road clutter, rain or guard rails. The noise level of the real radar is
unknown, so it is not known which gate limits a real motorbike. The preset opens both.

## 6. Presets

`.venv/bin/python tools/tune_at32.py patch --list-presets`

| Preset | sleep | mag offset | CFAR | TTC range | SNR tiers | Use |
|---|---|---|---|---|---|---|
| stock | 30 | 0 | 16 | 52 | 22.5 / 25 / 26.5 | Reference |
| `motorbike` | 30 | −3 dB | 15 | 40 | 18 / 20 / 22 | Maximum warning. More false alerts |
| `balanced` | 40 | −1.5 dB | 16 | 52 | 20 / 22 / 24 | Daily use |
| `eco` | 80 | −1.5 dB | 16 | 52 | 20 / 22 / 24 | Moderate saving |
| `max-battery` | 180 | 0 | 16 | 52 | stock | Longest runtime, slow response |

A flag on the command line replaces the preset value. Presets change constants only. The two code
patches always need their own flag.

Recommended first test image: `--preset balanced`. Recommended power image after that:
`--preset balanced --adaptive-idle`.

## 7. Live tuning through `W 0x23` → `MG 0xAE`

### 7.1 Stock behaviour

- `W 0x23` sends 240 bytes to the AT32. `0x0800e044` checks the frame, then `0x0800e17c` sends a
  short `AT 0xAE`. **The payload is not used.**
- `MG 0xAC` gives an `AT 0xAC` reply only in Mode 1. In Mode 0 the radar is silent (Emulated), so
  `l508_ctl.py radar-cfg` must time out in normal use.
- So stock has no live tuning and no readback of thresholds.

### 7.2 What a handler could change

| Parameter | Location at run time | Live change possible |
|---|---|---|
| Start magnitude table | RAM `0x20000204` | Yes, direct write |
| CFAR dB | RAM `0x200028d4` | Yes, after state 0 wrote its start value |
| Adaptive counter | RAM `0x20000003` | Yes |
| Sleep times, SNR tiers, TTC gates | Flash immediates and literals | No, the code must first read them from RAM |

### 7.3 Protocol for a custom image

> **Superseded by [`AT32_LIVE_TUNE_AND_PATCHES.md`](AT32_LIVE_TUNE_AND_PATCHES.md):** the nRF52832
> prepends `57 23` before the 240-byte payload, so `'T' 'U' 'N' '1'` starts at payload offset **2**
> (not 0), and live tuning is now implemented directly in stock-base patches (`--live-tune`) as well
> as in [`firmware/open_at32/`](../../firmware/open_at32/).

```text
W 0x23 payload (240 bytes; see AT32_LIVE_TUNE_AND_PATCHES.md for final offset-2 wire layout)
  0  'T' 'U' 'N' '1'
  4  u8  operation: 0 = read, 1 = set until reset
  5  u8  sleep_ms, u8 idle_sleep_ms, u8 hold_frames
  8  f32 mag_offset_db, cfar_db, ttc_range_m, snr1, snr2, snr3
 32  u16 CRC-16/IBM of bytes 0..31
Reply: AT 0xAC, 240 bytes: the same structure with the active values
```

Rules: check the range of each value, keep the values in RAM only, and let each reset restore the image values.
A bad setting can then not outlive a power cycle.

The nRF copies the `AT 0xAC` payload into its buffer (`0x2E2A0`), and `W 0x21` returns it. So the
readback can use the stock nRF path.

### 7.4 Code space update

A later dead-code audit (see [`AT32_LIVE_TUNE_AND_PATCHES.md`](AT32_LIVE_TUNE_AND_PATCHES.md))
proved **1,708 bytes** of unused FFT code (lengths 32/256/2048) at `0x080060a8..0x08006753`, which
now hosts `--live-tune` and `--fix-sticky-suppress` while keeping the image at the exact stock
133,128 bytes.

## 8. Patch or clean-room image

| | Patch of stock | Clean-room image |
|---|---|---|
| Presets, table offset, adaptive idle | Ready | Must be written |
| Live tuning, clock scaling | No space | Yes |
| Radar quality | Stock algorithm | New FFT, CFAR and tracker needed |
| Risk for the `MG 01` recovery path | Code unchanged | New code, must be proven |

Recommendation: use patches now. Start a clean-room image only for live tuning.

## 9. Test plan for the first flash

`mmcu_flash.py` is a dry-run by default. A live flash is a separate decision.

1. Let the stock battery log finish (2 h or more), then stop it.
2. Take a stock capture: `benchmark_l508.py capture --label stock -o logs/bench_stock.json`.
3. Build `--preset balanced`. Run `inspect` and the `mmcu_flash.py` dry-run.
4. After the flash, capture again with `--image`, then run `compare`.
5. Record a second battery log with the same light mode and brightness.
6. Only then test `--adaptive-idle`.

A tuned image reports the stock version string and hash. Only the `--image` record shows which image was
flashed.

## 10. Limits of this work

- CPU time comes from a static cost model with zero wait states. Real DSP time can be longer.
- The emulator has no analogue model. It gives no detection range in metres and no current.
- The Mode 1 test ran in the emulator with 0 hits, on stock also. It proves the protocol, not the RF test.
- The preset values come from the structure of the filter. No road data supports them yet.

## 11. Reproduce

```sh
.venv/bin/python tools/test_at32_tuning.py          # 22 cases, about 40 s
.venv/bin/python tools/test_mmcu_flash.py
.venv-emu/bin/python tools/emu_at32.py --exact      # frame budget
.venv/bin/python tools/benchmark_l508.py dry-run    # synthetic data
```

Sources: [DS AT32F403A V2.04](https://www.arterychip.com/download/DS/DS_AT32F403A_V2.04_EN.pdf),
[RM AT32F403A/407 V2.06](https://arterychip.com/download/RM/RM_AT32F403A_407_EN_V2.06.pdf),
[ES0002 V2.0.10](https://www.arterychip.com/download/Errata/ES0002_AT32F403A_407_Errata_Sheet_EN_V2.0.10.pdf),
[BGT24LTR11N16 datasheet](https://www.infineon.com/assets/row/public/documents/30/49/infineon-bgt24ltr11n16-datasheet-en.pdf).
