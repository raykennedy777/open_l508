# Open AT32F403A radar firmware

Source: [`firmware/open_at32/`](../../firmware/open_at32/README.md). Image: `build/open_at32.bin`, 25,420 bytes, version 0.112,
tag `open001`.

**This image never ran on hardware.** All results here come from disassembly, host unit tests and Unicorn emulation.

## 1. Evidence classes

| Class | Meaning |
|---|---|
| **Binary** | Read in the disassembly of stock AT32 0.112 or nRF 0.116 |
| **Emulated** | Seen when the real `.bin` ran in Unicorn. Stock ran in the same model where a comparison is given |
| **Unit test** | Host test of the C code with sanitizers |
| **Unverified** | No evidence without a real unit |

**Origin of the code.** The C and assembly code is new, and no stock code is copied. The same author read the stock
disassembly for register values, protocol and calibration. The start magnitude table uses points that were measured in stock.
Thus this is a new implementation, but not a strict two-team clean-room process.

## 2. Architecture

```text
Reset -> VTOR, FPU -> clock 240 MHz -> UART5 -> 250 ms boot window (UART and recovery only)
      -> radar set-up -> frame loop:
   RF power on, 25 ms warm-up (WFI) -> ADC2 temperature -> DAC2 VCO bias
   -> 128 chirps (TMR8 + DMA) -> RF off -> FFT, CFAR, tracks -> AT 0xAA -> WFI until the frame period ends
```

| Interrupt | Priority | Function |
|---|---|---|
| UART5 | `0x00` | 512-byte ring buffer. It also finds the 7 bytes of `MG 01` and starts the recovery |
| DMA1 channel 1 | `0x40` | Copies one chirp and starts the next one |
| SysTick | `0xF0` | 1 ms time, and the main loop watchdog |
| All others, all faults | - | Recovery: `TAGM` and reset |

### Signal processing

- Capture: 128 chirps of 164 samples, 2.0 MHz sample rate, first 34 samples not used (Binary).
- One real ADC channel goes in. The 128-point range FFT gives 64 range bins of 2.4 m.
- The 128-point Doppler FFT gives bins of 0.49 m/s. Both FFTs are radix-2 float32 with a Hann window, in place.
- OS-CFAR (default) or CA-CFAR, a magnitude table for each range, then 2D clusters.
- Alpha-beta tracker: 16 tracks, 8 reports, nearest target first. Confirmation needs 4 hits by default.
- The TTC filter examines the current SNR in each frame. A weak first echo does not hide a vehicle permanently, as it does in stock.

### Adaptive idle

The period is 125 ms, as in stock. After 40 empty frames it becomes 245 ms. The first hit of a track restores 125 ms, before
the track is confirmed. The hold must be 25 frames or more, because the nRF needs 22 empty reports to clear a target (Binary).

## 3. Recovery

`MG 01` is the only way back on a sealed unit. The design rules are:

1. The UART5 interrupt finds `4D 47 01 07 9C 0D 0A` without the parser and without `main()`.
2. The interrupt can stop the DMA interrupt, the FFT, a transmission and the idle sleep.
3. The recovery switches the RF off, erases page `0x08004800`, writes `TAGM`, reads it back and sets `SYSRESETREQ`.
4. It makes 3 attempts. If all fail, it sends `AT 01` with status 1 and the radar continues.
5. A fault, an unexpected interrupt, a PLL failure or a main loop stop of more than 2 s starts the same recovery.

**Emulated.** `MG 01` was correct in: the boot window, warm-up, 16 positions in the capture (main and DMA interrupt), 5
positions in the FFT/DSP, a transmission, adaptive idle sleep, Mode 1, during the `MG 07` erase, after noise, and with a dead
capture. The flash register writes have the same order and values as stock. The one extra write clears old control bits.

**Limits:**

- Rule 5 leaves the radar in the bootloader until a new image is loaded. It gives no radar function in that time.
- There is no hardware watchdog. The software watchdog cannot act if an interrupt handler of a higher priority stops.
- `MG 01` does not operate in the first millisecond after reset, because UART5 is not on.
- The fault tests stop at the reset request. The bootloader itself is not available, so its reaction is Unverified.

## 4. Budget

| Item | Open image | Stock 0.112 |
|---|---|---|
| Flash | 25,420 bytes | 133,128 bytes |
| RAM | 79,140 bytes, with an 8 KB stack | needs the 224 KB RAM mode |
| Signal processing for one frame | 14.8 ms, 3.55 M cycles | about 50 ms from the last chirp to the report, 58 ms with transmission |
| CPU awake in a 125 ms frame | 35 ms, 28 % | 76 % |
| RF power on | 38 ms per frame | 37 ms per frame |

The times are **estimates**: a static cost for each instruction, with zero flash wait states. The comparison between the two
images is better than the absolute values. The current saving is Unverified. In adaptive idle the RF time falls from about 30 %
to about 15 %.

The image uses only the low 96 KB of RAM. It thus works in both RAM modes, and it never reads or writes the option bytes.

## 5. Protocol

- `MG 00`, `02`, `06`, `07`, `AD` and `AE` gave the same reply bytes as stock (Emulated). The version stays 0.112.
- `AT 0xAA` has 88 bytes. Stock has its git hash `ea64fb9` in the last 8 data bytes. This image has `open001` there.
- `AT 0xAC` in Mode 0 returns a status page. Stock is silent there.

### 5.1 Live tuning, `TUN1`

`W 0x23` sets values and `W 0x21` reads them. The block is the one in
[AT32_LIVE_TUNE_AND_PATCHES.md](AT32_LIVE_TUNE_AND_PATCHES.md#42-tun1-block), so `l508_ctl.py tune-live` has the correct format.
The nRF puts `57 23` before the payload (Binary, nRF `0x0002e522`). The firmware accepts `TUN1` at offset 2 and at offset 0.

Additions of this image:

| Offset | Content |
|---|---|
| Request 4 = 3 | Select the readback page in byte 5: 0 status, 1 spectrum, 2 tracks |
| 72 | `EXT1`: confirm hits, CFAR mode, flags, 0, f32 minimum speed, f32 SNR beyond 110 m, f32 shadow distance, CRC-16 |
| Page 0, 96 | Tag (8 bytes), then u32: uptime, frames, capture errors, UART errors, DSP us, awake us, period, tracks, DAC2 |
| Page 1, `DIA1` | u32 frame, u16 ADC minimum, maximum, clipped samples, detections, f32 mean, f32 VCO reference, then 64 bytes each at 32, 96, 160: noise, peak (0.5 dB steps), Doppler bin |
| Page 2, `TRK1` | 16 tracks of 14 bytes from offset 16: state, hits, f32 range, speed, SNR |

`tune-live` reads page 0 only. Select page 0 again after a diagnostic read. A reset of the AT32 clears all values.

### 5.2 Mode 1 self-test

The pass result and the error code were the same as stock in 4 cases (Emulated). **Three fields have a different meaning than
in the existing documents and in `l508_ctl.py self-test`:**

| Field | Existing name | Meaning in stock (Binary, Emulated) |
|---|---|---|
| Offset 24 | minimum hit rate | Expected echo level, 60 to 100 dB |
| Offset 28 | SNR threshold | Level tolerance, 3.5 to 6 dB |
| Result values | range, speed, level | Mean, minimum and maximum **error** against the target |

The hit rate limit is fixed at 85 %. The tool defaults 60 and 4 thus accept only an echo of 56 to 64 dB. Stock selects a wide
factory ramp (to 2.60 V) with a valid second block. This image always uses the normal ramp, so levels can differ.

## 6. Results

| Test | Result | Class |
|---|---|---|
| FFT against a reference DFT | error 1.6e-7 of the peak | Unit test |
| Range and speed of one target | error up to 0.04 m and 0.008 m/s | Unit test |
| 40 noise frames | 0 false peaks with OS and CA | Unit test |
| Empty road, 45 frames | 0 false targets | Emulated |
| Car, 60 m, 8 m/s | reported from 54.7 m, error 0.02 m, 0.03 m/s | Emulated |
| Two vehicles | both reported, nearest first | Emulated |
| Weak motorbike, 25 m/s | reported from 58.6 m. Stock: 59.3 m | Emulated |
| Idle | 125 to 245 ms after 40 empty frames, back on frame 2 | Emulated |

`make test`: 1380 checks. `make emu`: 526 checks in 28 groups. Both had 0 failures. Five deliberate defects (UART rate, interrupt
priority, `TAGM` value, chirp period, RF off) each caused a failure in the emulator tests.

The synthetic echoes are clean sine waves with constant amplitude and white noise. They do not show the real detection range.

## 7. Proven and unverified

| Subject | Evidence |
|---|---|
| Peripheral registers | Emulated: 61 of 69 equal to stock, 8 intended differences (appendix) |
| UART5 pins are **PB9 (TX) and PB8 (RX)**, remap 6 | Binary, Emulated. Not PC12 and PD2 |
| DAC1 ramp (164 samples), RF switch order, 25 ms warm-up | Emulated: equal to stock |
| DAC2 bias against temperature | Emulated: equal to stock in 3 temperature cases |
| Image format: size, vectors, CRC-16, packet split | Emulated. `check_image.py` uses `mmcu_offline.py` for the split |
| **Chirp period** | Unverified. This image sets 99.6 us, the value that agrees with 0.49 m/s per bin. The period of a real stock unit is not measured, and the zero-wait model gives 91.5 us |
| ADC DC offset, saturation, clutter from the case and road | Unverified |
| Magnitude table and CFAR limits on real echoes | Unverified |
| Flash wait states, PLL and clock switch, DMA bus delays | Unverified. The register values are equal to stock |
| Bootloader checks on size, content or version of the image | Unverified. No smaller image was ever loaded |
| Bootloader action on `TAGM` after a completed update | Unverified |
| Battery saving, RF emissions, temperature drift | Unverified |

`mmcu_offline.py inspect` reports 7 problems for this image. They are checks for fixed addresses and strings of stock (for
example `0x0800e1f6`). `check_image.py` lists them apart, and any other problem is an error.

## 8. Stages before a flash

Do the stages in this order. Stop at the first failure. **Do not start with the sealed L508.**

1. **Offline.** `make check` has 0 failures, and a second person has read `at32_hw.c`, `startup.S` and `mg_proto.c`.
2. **AT32F403A board, no radar.** Load the image at `0x08005000` with a test bootloader. Measure 240 MHz, 115200 baud, the 1 ms
   tick, the DAC ramp and the chirp period. Send `MG 01` 1000 times at random times. Each one must give `TAGM` and a reset.
   Cause a fault, a main loop stop and a flash failure.
3. **Opened L508 with SWD access.** Save the full flash and the option bytes first. Load by SWD, then through `MMCU`. Measure the
   current, the ADC range and the noise in page 1. Compare detections with stock on the same road.
4. **Sealed L508, stock only.** Send the stock 0.112 image to itself through `MMCU`, 3 times. This proves the way back.
5. **Sealed L508, open image.** Only after stages 1 to 4, and only if loss of the unit is acceptable.

Conditions for stages 4 and 5:

- The battery is above 80 %, the phone or computer is within 1 m, and the stock `.bin` with its SHA-256 is ready.
- After the open image starts, first examine `W 0x08`, `W 0x21` and the reports.
- Then prove `MG 01` and load stock again. Do this before the image has a long run.
- Go back to stock if capture errors or UART errors increase, if ADC samples clip, or if a false target stays on an empty road.
- Do not use this image as a safety device in traffic. Ride with a second radar until the detection range is measured.

## Appendix: registers at the start of a chirp

The values are from the start of chirp 1 in frame 2. The test group `registers` makes this comparison again on each run.

| Register | Address | Stock 0.112 | Open | Result |
|---|---|---|---|---|
| UART4_BAUDR | `0x40004c08` | `0x30d4` | `0x30d4` | equal |
| UART4_CTRL1 | `0x40004c0c` | `0x202c` | `0x200c` | UART4 RX interrupt is off: this firmware does not use UART4 |
| UART4_CTRL2 | `0x40004c10` | `0x0` | `0x0` | equal |
| UART4_CTRL3 | `0x40004c14` | `0x0` | `0x0` | equal |
| UART5_BAUDR | `0x40005008` | `0x412` | `0x412` | equal |
| UART5_CTRL1 | `0x4000500c` | `0x202c` | `0x202c` | equal |
| UART5_CTRL2 | `0x40005010` | `0x0` | `0x0` | equal |
| UART5_CTRL3 | `0x40005014` | `0x0` | `0x0` | equal |
| DAC_CTRL | `0x40007400` | `0x3d100d` | `0x3d100d` | equal |
| DAC_D2DTH12R (VCO bias) | `0x40007414` | `0x64d` | `0x64d` | equal |
| IOMUX_REMAP | `0x40010004` | `0x1000000` | `0x1000000` | equal |
| IOMUX_REMAP6 | `0x40010028` | `0x1` | `0x1` | equal |
| IOMUX_REMAP8 | `0x40010030` | `0x20` | `0x20` | equal |
| GPIOA_CFGLR | `0x40010800` | `0x44444004` | `0x44444004` | equal |
| GPIOA_CFGHR | `0x40010804` | `0x44444444` | `0x44444444` | equal |
| GPIOB_CFGLR | `0x40010c00` | `0x44124404` | `0x44124404` | equal |
| GPIOB_CFGHR | `0x40010c04` | `0x444444a4` | `0x444444a4` | equal |
| GPIOC_CFGLR | `0x40011000` | `0x44444444` | `0x44444444` | equal |
| GPIOC_CFGHR | `0x40011004` | `0x4444aa44` | `0x4444aa44` | equal |
| GPIOE_CFGLR | `0x40011800` | `0x44444244` | `0x44444244` | equal |
| GPIOE_CFGHR | `0x40011804` | `0x44444444` | `0x44444444` | equal |
| ADC1_CTRL1 | `0x40012404` | `0x100` | `0x100` | equal |
| ADC1_CTRL2 | `0x40012408` | `0x1c0101` | `0x1c0101` | equal |
| ADC1_SPT1 | `0x4001240c` | `0x0` | `0x0` | equal |
| ADC1_SPT2 | `0x40012410` | `0x0` | `0x0` | equal |
| ADC1_OSQ1 | `0x4001242c` | `0x0` | `0x0` | equal |
| ADC1_OSQ2 | `0x40012430` | `0x0` | `0x0` | equal |
| ADC1_OSQ3 | `0x40012434` | `0x1` | `0x1` | equal |
| ADC2_CTRL1 | `0x40012804` | `0x0` | `0x0` | equal |
| ADC2_CTRL2 | `0x40012808` | `0x5e0001` | `0x5e0001` | equal |
| ADC2_SPT1 | `0x4001280c` | `0x0` | `0x0` | equal |
| ADC2_SPT2 | `0x40012810` | `0x8000000` | `0x8000000` | equal |
| ADC2_OSQ1 | `0x4001282c` | `0x0` | `0x0` | equal |
| ADC2_OSQ2 | `0x40012830` | `0x0` | `0x0` | equal |
| ADC2_OSQ3 | `0x40012834` | `0x9` | `0x9` | equal |
| TMR8_CTRL1 | `0x40013400` | `0x81` | `0x81` | equal |
| TMR8_CTRL2 | `0x40013404` | `0x20` | `0x20` | equal |
| TMR8_SWEVT | `0x40013414` | `0x1` | `0x1` | equal |
| TMR8_DIV | `0x40013428` | `0x7` | `0x7` | equal |
| TMR8_PR | `0x4001342c` | `0xe` | `0xe` | equal |
| TMR8_RPR | `0x40013430` | `0x0` | `0x0` | equal |
| DMA1_C1CTRL | `0x40020008` | `0x25a3` | `0x25a3` | equal |
| DMA1_C1DTCNT | `0x4002000c` | `0xa4` | `0xa4` | equal |
| DMA1_C1PADDR | `0x40020010` | `0x4001244c` | `0x4001244c` | equal |
| DMA1_C1MADDR | `0x40020014` | `0x20001844` | `0x20012eda` | RAM address of the ADC buffer |
| DMA2_C3CTRL | `0x40020430` | `0x25b3` | `0x25b3` | equal |
| DMA2_C3DTCNT | `0x40020434` | `0xa4` | `0xa4` | equal |
| DMA2_C3PADDR | `0x40020438` | `0x40007408` | `0x40007408` | equal |
| DMA2_C3MADDR | `0x4002043c` | `0x2000201c` | `0x20012d8c` | RAM address of the ramp |
| DMA2_C5CTRL | `0x40020458` | `0x60d1` | `0x0` | DMA2_CH5 copy: this firmware copies with the CPU |
| DMA2_C5DTCNT | `0x4002045c` | `0x100` | `0x0` | DMA2_CH5 copy |
| DMA2_C5PADDR | `0x40020460` | `0x20002e18` | `0x0` | DMA2_CH5 copy |
| DMA2_C5MADDR | `0x40020464` | `0x20001888` | `0x0` | DMA2_CH5 copy |
| CRM_CTRL | `0x40021000` | `0x3000083` | `0x3000083` | equal |
| CRM_CFG | `0x40021004` | `0xe42c640a` | `0xe42c640a` | equal |
| CRM_CLKINT | `0x40021008` | `0x9f0000` | `0x9f0000` | equal |
| CRM_AHBEN | `0x40021014` | `0x17` | `0x17` | equal |
| CRM_APB2EN | `0x40021018` | `0x265d` | `0x265d` | equal |
| CRM_APB1EN | `0x4002101c` | `0x20180000` | `0x20180000` | equal |
| CRM_MISC1 | `0x40021030` | `0xa0000000` | `0xa0000000` | equal |
| CRM_MISC3 | `0x40021054` | `0x0` | `0x0` | equal |
| SYSTICK_CTRL | `0xe000e010` | `0x7` | `0x7` | equal |
| SYSTICK_LOAD | `0xe000e014` | `0x3a97f` | `0x3a97f` | equal |
| NVIC_ISER0 | `0xe000e100` | `0x800` | `0x800` | equal |
| NVIC_ISER1 | `0xe000e104` | `0x4300000` | `0x200000` | NVIC enable 32..63: no UART4 and DMA2_CH3 interrupt |
| SCB_VTOR | `0xe000ed08` | `0x8005000` | `0x8005000` | equal |
| SCB_SCR | `0xe000ed10` | `0x0` | `0x0` | equal |
| SCB_SHPR3 | `0xe000ed20` | `0xf0000000` | `0xf0000000` | equal |
| SCB_CPACR | `0xe000ed88` | `0xf00000` | `0xf00000` | equal |
