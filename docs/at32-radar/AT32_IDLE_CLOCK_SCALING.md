# L508 AT32F403A: Inter-Frame Idle Clock Scaling (AHB/2 + APB1/1)

**State: implemented, built, and verified strictly offline. Nothing has been flashed or measured on hardware.**

This note documents the offline implementation and Unicorn emulation results for the
AT32F403A idle clock-scaling optimization described in
[`AT32_ADAPTIVE_POWER_AND_LIVE_TUNE.md`](AT32_ADAPTIVE_POWER_AND_LIVE_TUNE.md#4-deeper-sleep-and-clock-scaling-design-only)
section 4, applied on top of the current `trka1` + nodeinfo configuration
(`builds/at32_trka1_nodeinfo.bin`).

## 1. Feasibility and Placement

Section 4 of `AT32_ADAPTIVE_POWER_AND_LIVE_TUNE.md` originally noted that Regions A and B
had only 18 free bytes. The subsequent dead-code audit in
[`AT32_LIVE_TUNE_AND_PATCHES.md`](AT32_LIVE_TUNE_AND_PATCHES.md#22-the-cave-0x080060a80x08006753)
proved 1,708 bytes of unused CMSIS FFT code (`arm_cfft_radix8by4_f32`) at
`0x080060a8..0x08006753`, of which `live_tune.s` uses 876 bytes (`0x080060a8..0x08006413`),
leaving **832 bytes free** inside the same cave.

The clock-scaling patch lives cleanly in that remaining cave space without modifying
`live_tune.s`, stock recovery code, or image size (133,128 bytes):

| Item | Address (Flash) | File Offset | Size | Purpose |
|---|---|---|---|---|
| `defaults` flags byte | `0x080060ac` | `0x010ac` | 1 B | Sets bit 2 (`CAVE_IDLE_CLOCK = 0x04`; `0x03 -> 0x07`), exposed in `W 0x21` / `AT 0xAC` |
| `live_sleep_ahb2` | `0x08006420..0x08006537` | `0x01420..0x01537` | 280 B | Adaptive-idle sleep + guarded AHB/2 + APB1/1 clock scaling (540 B remain free in cave) |
| `hook_sleep` | `0x0800dea0..0x0800dea3` | `0x08ea0..0x08ea3` | 4 B | `b.w 0x08006420` (was `b.w 0x08006278` in `trka1`) |

Compared to `builds/at32_trka1_nodeinfo.bin`, only **278 bytes** differ (all within those
three regions). All `trka1` radar parameters, build tag (`trka1`), custom nodeinfo descriptor
(`20 00 df 94 02 00 00 00 00 00` at `0x0cde0` -> nRF Q 0x22 `r4=0x20006813`, `LR=0x000294df`),
`live_tune.s` code, warmup WFI, sticky-suppression fix, and all stock MMCU/recovery ranges
remain bit-for-bit unchanged.

## 2. Register Sequence and Runtime Guards

Source: [`firmware/at32_patches/idle_clock_scale.s`](../../firmware/at32_patches/idle_clock_scale.s).

Before touching `CRM_CFG`, `live_sleep_ahb2` enforces six runtime preconditions (failing any
precondition skips clock scaling and falls back to stock 240 MHz WFI or returns immediately):

1. `sleep_ms > 0`.
2. UART5 RX ring count (`[0x20000832]`) is `0` (if a byte arrived during DSP/TX, return immediately).
3. `GPIOB_ODT` (`0x40010c0c`) bits 4 and 5 (`0x30`) are both `0` (`PB4 = PB5 = 0`).
4. `UART5_STS` (`0x40005000`) bit 6 (`TDC`, transmit complete) is `1` (bounded poll, 100,000 reads max).
5. Re-check UART5 RX ring count is `0` after `cpsid i`.
6. `(CRM_CFG & 0x07fc) == 0x0408` (PLL active, `AHBDIV = /1`, `APB1DIV = /2`).

When all guards pass:
- **Enter** (under `cpsid i`): writes `CRM_CFG = (saved & ~0x7f0) | 0x080` (`AHBDIV = /2` ->
  HCLK = 120 MHz, `APB1DIV = /1` -> PCLK1 = 120 MHz unchanged for UART5 `BAUDR = 0x412`),
  sets `SYST_LOAD = 119999`, `SYST_VAL = 0`, `dsb; isb; cpsie i`, then runs the 1 ms WFI loop
  with immediate exit on any UART5 RX byte.
- **Exit** (under `cpsid i`): enables `CRM_MISC3 |= 0x30` (auto-step for >108 MHz), `dsb`,
  restores `CRM_CFG = saved`, `dsb`, runs a 20-iteration `nop` delay loop, clears
  `CRM_MISC3 &= ~0x30`, restores `SYST_LOAD = 239999`, `SYST_VAL = 0`, `dsb; isb; cpsie i`,
  and branches to `report_epilogue` (`0x0800deb0`).

## 3. Output Artifact

Built reproducibly via:
```sh
.venv-emu/bin/python -B tools/build_at32_power_variant.py build
.venv-emu/bin/python -B tools/build_at32_power_variant.py verify
```

| Field | Value |
|---|---|
| Artifact | `builds/at32_trka1_power.bin` |
| Size | `133,128` bytes |
| SHA-256 | `69293ad387484ff945c4bafab32dd79208bd8aa177a852d7c2b2c62e0b24a3c9` |
| CRC-16/IBM | `0xdaaf` |
| Build tag | `trka1` (`0x0ce72`) |
| Node descriptor | `20 00 df 94 02 00 00 00 00 00` (`0x0cde0`) |
| nRF Q 0x22 priming | `saved r4 = 0x20006813`, `saved LR = 0x000294df` |
| MMCU / Recovery checks | `mmcu_offline.check_at32_image` PASS; `tune_at32.recovery_problems` PASS |

## 4. Emulated Measurements (`tools/emu_at32.py`)

`tools/emu_at32.py` was extended to model `CRM_CFG` (`AHBDIV`/`APB1DIV` -> `HCLK`/`PCLK1`),
`CRM_MISC3` auto-step checks, `SYST_VAL` tick reload, `GPIOB_ODT`, `PRIMASK` masking, and
per-divider WFI accounting.

| Image | Mode | Period (ms) | Rate (Hz) | PB5 (ms) | PB4 (ms) | CPU awake (ms) | CPU WFI total (ms) | CPU WFI @ AHB/2 (ms) |
|---|---|---:|---:|---:|---:|---:|---:|---:|
| Stock `0.112` | Active (fast) | 125.00 | 8.00 | 36.75 | 11.75 | 95.84 | 29.16 | 0.00 |
| Stock `0.112` | Active (exact) | 124.00 | 8.06 | 36.75 | 11.75 | 94.83 | 29.17 | 0.00 |
| `at32_trka1_nodeinfo.bin` | Active (fast) | 125.00 | 8.00 | 36.75 | 11.75 | 71.87 | 53.13 | 0.00 |
| `at32_trka1_nodeinfo.bin` | Active (exact) | 124.00 | 8.06 | 36.75 | 11.75 | 69.88 | 54.12 | 0.00 |
| `at32_trka1_nodeinfo.bin` | Idle (fast) | 245.00 | 4.08 | 36.75 | 11.75 | 71.90 | 173.10 | 0.00 |
| `at32_trka1_power.bin` | Active (fast) | 125.84 | 7.95 | 36.75 | 11.75 | 71.88 | 53.96 | **29.99** |
| `at32_trka1_power.bin` | Active (exact) | 124.83 | 8.01 | 36.75 | 11.75 | 69.88 | 54.94 | **29.99** |
| `at32_trka1_power.bin` | Idle (fast) | 245.84 | 4.07 | 36.75 | 11.75 | 71.93 | 173.91 | **149.94** |

Notes on emulated behavior:
- Period increases by **+0.84 ms** per frame (`125.00 -> 125.84 ms`, `245.00 -> 245.84 ms`)
  because writing `SYST_VAL = 0` on AHB/2 entry rounds the first partial millisecond up to a
  full 1.0 ms tick (30.0 ms vs 29.16 ms stock WFI).
- `PB5` (36.75 ms) and `PB4` (11.75 ms) on-times are **bit-identical** across all images.
- Zero clock violations across all transitions: every AHB/2 entry occurs with `PB4=PB5=0`,
  `PRIMASK=1`, `PCLK1=120 MHz`; every AHB/1 exit enables `CRM_MISC3` auto-step (`0x30`)
  under `PRIMASK=1` and clears it afterwards.
- UART5 RX/TX (`MG 00/02/06/07/AD/AE/AC`, Mode 1 `AB/AC/AD`, `W 0x23`/`W 0x21` live-tune)
  all run at constant `PCLK1 = 120 MHz` (`BAUDR = 0x412`, 115,163 baud).
- `MG 01` injected at 0, 1, 50, and 120 ms into the 150 ms AHB/2 sleep wakes immediately,
  restores 240 MHz + clears auto-step, writes `TAGM` to `0x08004800`, and triggers
  `SYSRESETREQ` in ~1–2 ms.

## 5. Estimated Efficiency Savings and Real-Life Battery Impact

All power and runtime figures below are **estimates** combining Emulated WFI duty cycles
with AT32F403A Datasheet V2.04 Table 19 (peripheral clocks off: Sleep @ 240 MHz = 12.5 mA,
Sleep @ 120 MHz = 8.1 mA -> **−4.4 mA** while in AHB/2 WFI) and the 3.7 V / 1500 mAh pack
baseline (~94 mA stock RadarOnly, ~74 mA empty-road `trka1_nodeinfo` after adaptive idle +
warmup WFI).

| Scenario | AHB/2 WFI duty | Incremental saving vs `trka1_nodeinfo` | Estimated pack draw (before -> after) | Estimated runtime (1500 mAh) |
|---|---:|---:|---:|---:|
| **RadarOnly, empty road** (idle 4.1 Hz) | 61.0% (150/246 ms) | **~2.7 mA (~10 mW)** | ~74.0 -> ~71.3 mA | **20.3 h -> 21.0 h (+45 min, +3.6%)** |
| **RadarOnly, continuous traffic** (active 8 Hz) | 23.8% (30/126 ms) | **~1.1 mA (~4 mW)** | ~88.4 -> ~87.4 mA | **17.0 h -> 17.2 h (+12 min, +1.2%)** |
| **RadarOnly, mixed 70% empty / 30% traffic** | 49.8% | **~2.2 mA (~8 mW)** | ~78.3 -> ~76.1 mA | **19.2 h -> 19.7 h (+30 min, +2.8%)** |
| **QuickFlash / Peloton + mixed radar** (~120 mA) | 49.8% | **~2.2 mA (~8 mW)** | ~120.0 -> ~117.8 mA | **12.5 h -> 12.7 h (+13 min, +1.8%)** |
| **Flashing / Pulse + mixed radar** (~170 mA) | 49.8% | **~2.2 mA (~8 mW)** | ~170.0 -> ~167.8 mA | **8.8 h -> 8.9 h (+7 min, +1.3%)** |
| **Solid tail light + mixed radar** (~260 mA) | 49.8% | **~2.2 mA (~8 mW)** | ~260.0 -> ~257.8 mA | **5.8 h -> 5.8 h (+3 min, +0.8%)** |

**Key takeaway:** Most of the AT32 power win (~17 mA adaptive idle + ~3–6 mA warmup WFI =
~20 mA on an empty road) is already captured by `at32_trka1_nodeinfo.bin`. Adding AHB/2
clock scaling yields a modest **~1.1–2.7 mA** (~4–10 mW) additional saving on the datasheet
peripheral-clocks-off model (potentially ~3–5 mA if enabled DMA/APB2 clocks also save
dynamic power at half speed, which can only be confirmed on a bench ammeter). With a tail
light active, the real-life battery life increase is roughly **3–13 minutes** per full charge
(~0.8–1.8%), or **~30–45 minutes** (+2.8–3.6%) in RadarOnly mode.

## 6. Remaining Hardware Risks (Unverified Offline)

Emulation cannot verify silicon-level clock-tree behavior. Before any owner decides to flash
`builds/at32_trka1_power.bin` to a sealed L508:

1. **Divider synchronization during UART5 RX:** RM V2.06 does not explicitly guarantee that
   `AHBDIV` and `APB1DIV` update on the exact same clock edge with zero `PCLK1` glitch, nor
   how `PCLK1` behaves during the `CRM_MISC3` auto-step transition on exit. Because exit runs
   right after byte 1 of an incoming `MG` frame wakes `WFI`, byte 2 of `MG 01` (or another
   `MG` command) may be mid-start-bit during the `CRM_CFG` restore. A corrupted byte 2 on
   `MG 01` would require retrying `Q 0x23` (or catching the radar during its 96 ms active
   phase, where HCLK is 240 MHz and no clock switch occurs).
2. **`AUTO_STEP_EN` with `AHBDIV` transitions:** Stock only toggles `CRM_MISC3` around the
   boot-time `SCLKSEL` HICK->PLL switch, not runtime `AHBDIV` `/2 -> /1` switches. The exact
   settling time and interrupt-hold duration during `AHBDIV` step-up are unverified on silicon.
3. **Supply rail step / ADC baseline:** Switching AT32 current by ~4–10 mA on exit happens
   just before the 25 ms RF warm-up, so the 25 ms warm-up window provides generous settling
   time before chirp capture; however, Mode 1 SNR and empty-road false-alarm behavior remain
   unverified on hardware.
4. **Actual current delta:** Real mA savings depend on how many peripheral clocks remain
   enabled (`CRM_AHBEN`, `CRM_APB1EN`, `CRM_APB2EN`) and LDO efficiency; only a bench battery
   log (`l508_ctl.py battery-log`) or ammeter measurement can confirm the real delta.
5. **Small gain vs sealed-unit risk:** Given the modest ~1–3 mA real-world gain on top of
   `trka1_nodeinfo`, an open/SWD test board or bench-tested unit is strongly preferred before
   deploying clock scaling on a sealed radar.
