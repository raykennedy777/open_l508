# L508 open firmware starter (nRF52832 + SoftDevice S313)

A clean, buildable starting point for replacing the Magene L508 application
while keeping the stock **SoftDevice S313** and **secure bootloader** in place
and leaving the **Artery AT32F403A** radar DSP untouched (we only speak its
UART protocol). See [`docs/hardware-and-protocols/HARDWARE_AND_PROTOCOL.md`](../../docs/hardware-and-protocols/HARDWARE_AND_PROTOCOL.md) for the full recovered
hardware/protocol reference.

> **Status:** Core protocol, tracker, and battery logic are host-tested; hardware
> drivers cross-compile for Cortex-M4F into a ~4 KB raw image at `0x26000`,
> but **have not been run on hardware yet**. The scaffold is bare-metal and
> does **not** initialise the SoftDevice (no BLE/ANT yet); see "SoftDevice /
> BLE / ANT" below. Do not flash without a full SWD backup first (see
> [`docs/hardware-and-protocols/FLASHING_AND_RECOVERY.md`](../../docs/hardware-and-protocols/FLASHING_AND_RECOVERY.md)).

## What is implemented

| Module | Files | Status |
|---|---|---|
| Radar UART protocol | `include/l508/radar_protocol.h`, `src/radar_protocol.c` | AT frame parser (`'A','T',type,len,seq,payload,checksum,CR,LF`), 0xAA target report parsing, MG frame builder with additive checksum. Host-tested against observed stock frame bytes (`MG 00`/`MG AC`). |
| Target tracker / warning fix | `include/l508/target_tracker.h`, `src/target_tracker.c` | Projects ranges by `closing * 0.125`/frame, 13-frame TTL, 22-empty presence clear (stock timing), but **per-track `warned` flag**; a following vehicle gets its own warning even while the stock presence flag is still set. Host-tested. |
| Battery | `include/l508/battery.h`, `src/battery.c`, `include/l508/battery_table.h` | 100-entry stock lookup table (3.2454–4.2048 V), `(sum + n/2)/n` averaging; reports the table value **without the stock +5 percentage-point offset** (`stock_offset` argument available if needed). Host-tested. |
| LED PWM | `include/l508/led_pwm.h`, `src/led_pwm.c` | PWM0 (base `0x4001C000`), four channels on P0.16–P0.19, countertop 1600 matching stock compare values (`0x640`). |
| Radar UART driver | `include/l508/radar_uart.h`, `src/radar_uart.c` | UARTE0 (base `0x40002000`), PSELTXD=P0.02 / PSELRXD=P0.03, 115200 8N1, EasyDMA RX/TX polling. |
| Board / ADC / bootloader entry | `include/l508/board.h`, `src/board.c` | Radar power/reset P0.11 (64 ms low pulse), button P0.20, SAADC pins battery AIN4=P0.28 / NTC AIN6=P0.30, `board_enter_bootloader()` (GPREGRET=0xB1 + SYSRESETREQ). |
| Startup / linker | `src/startup.S`, `linker/nrf52832_s313.ld` | Vector table at `0x26000`, initial SP `0x20009688`, RAM `0x20003310–0x20009688`, flash `0x26000–0x78000` (max app region before inferred bootloader base). |
| Minimal libc | `src/libc_stubs.c` | `memcpy`/`memmove`/`memset` for `-nostdlib` build. |
| Main loop | `src/main.c` | Boots radar, sends `MG 00`, parses reports, drives tracker/light, samples battery every N ticks, button toggles light. |

## Build & test

The Makefile cross-compiles with `clang --target=arm-none-eabi` and `ld.lld`
by default. On systems with `arm-none-eabi-gcc`, override `TARGET_CC` (or use
`CMakeLists.txt` with a toolchain file).

```sh
cd firmware/open_nrf52
make test    # host unit tests (C core logic)
make all     # cross build -> build/l508_firmware.elf + build/l508_firmware.bin
make clean
```

Output of `make all`:

- `build/l508_firmware.elf` (Cortex-M4F, hard-float, `-Os`)
- `build/l508_firmware.bin`: **4,048 bytes**, base `0x26000`, end `0x26FD0`;
  first words `SP = 0x20009688`, `Reset = 0x26DC5` (Thumb) — matches the
  stock application entry layout.
- `build/test_core` host tests cover: AT parser/resync/checksum rejection,
  target report decode, MG frame bytes, per-track warning fix (including
  "second vehicle while presence still set"), 12-frame projection/merge,
  13-frame expiry, 22-frame presence clear, battery table + no-+5% offset.

`CMakeLists.txt` is provided for hosts with a proper arm-none-eabi toolchain
file (`-DCMAKE_TOOLCHAIN_FILE=...`); host test target `test_core` works with
plain CMake.

## SoftDevice / BLE / ANT

The scaffold intentionally does **not** enable SoftDevice S313.  It runs as a
plain bare-metal app from `0x26000` (it sets `SCB->VTOR = 0x26000`), using
only peripherals the SoftDevice is not currently driving.  The linker script
reserves the S313 flash/RAM regions so it can coexist with the stock
SoftDevice and bootloader.

To add BLE (GATT services, buttonless DFU `FE59`/`8EC90003`, Magene
`8CE5CC01` service) or ANT+ later:
- link against the Nordic S313 headers/SDK (`sd_softdevice_enable`,
  `sd_ble_enable`, `sd_ble_cfg_set`, `sd_ble_uuid_vs_add`,
  `sd_ble_gatts_*`, `sd_power_gpregret_set/clr` via SVC 0x3C/0x3D) and keep the
  same RAM/flash layout;
- or enable them only after the radar/light/battery bring-up is validated.
- `board_enter_bootloader()` writes `POWER->GPREGRET = 0xB1` directly; when
  SoftDevice is enabled, use `sd_power_gpregret_clr/set` (SVC 0x3D/0x3C)
  instead because SoftDevice blocks direct writes.

## Board / hardware notes (from FCC photos, see HARDWARE_AND_PROTOCOL.md)

- nRF52832 `N52832 QFAAE0 2116SZ` (Rev E0 / Rev 2), SWD pads `GND1`, `CLK1`,
  `DIO1` on PCB back.
- Radar DSP: Artery `AT32F403ACGT7` with SWD pads `SWDCLK`, `SWDIO`, `RST`,
  `GND`; inter-MCU UART pads `MRX`/`MTX`; SPI pads `MOSI`/`MISO`/`CLK2`/
  `CS_N`/`GND5`; power pads `TP_USB_VBUS`, `VSYS_3V3`, `TP_VLOAD_3V3_A`,
  `VBAT_TEST`.
- 1500 mAh 3.7 V Li-Po; PCB `E50100178 VER.A`; 12 red LEDs + 24 GHz patch
  array on front.
- The AT32 radar firmware is kept separate; the stock UART protocol (`AT`
  reports, `MG` commands) is preserved. See
  [`docs/at32-radar/AT32_RADAR_AND_MMCU.md`](../../docs/at32-radar/AT32_RADAR_AND_MMCU.md) for the
  AT32 side.

## Known limitations / TODO before hardware bring-up

- UART poll timings/delay loop (`board_delay`) need calibration (stock used
  64 ms via a timer); measure with a scope before driving the radar reset.
- `led_pwm.c` uses common-load sequence mode; verify polarity/compare values
  on the board and add the stock 21-event priority/blink state machine if
  needed.
- SAADC `L508_ADC_VOLTS_PER_LSB` (`0.002344`) is a calculated default from
  the assumed divider; calibrate against a bench supply.  NTC temperature
  conversion (`0x2E534`) and charge control (P0.22/P0.31, P0.05/P0.29) are
  not implemented yet.
- Radar handshake replies for `AT 0x01`/`0x07`/`0xAB–0xAE` (stock `MG 03`/
  `MG 04` payloads) must be captured live and added; the scaffold only sends
  `MG 00` and logs/ignores other frames.
- Button long-press → `board_enter_bootloader()` is not yet wired (only light
  toggle on press).
- No BLE/ANT stack yet (see above).
