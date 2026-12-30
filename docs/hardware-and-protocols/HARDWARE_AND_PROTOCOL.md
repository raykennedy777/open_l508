# Magene L508 (model 320) — hardware & protocol reference

Compiled from static analysis of the official 0.116 app image
(`L508_NRF52832_S313_APP.bin`, 63,196 bytes, base `0x26000`), the Ghidra
decompilation (`L508.c`), Thumb disassembly (`thumb.txt`), startup-initialised
RAM reconstruction (`ram-20003310.bin`), Magene Utility 1.9.1, and public
Magene/nRF5 SDK evidence.  Addresses are absolute flash/RAM addresses of the app
image.  Where something is inferred rather than read directly, it is marked
**(inferred)**.

## 1. Device & software identity

| Item | Value | Evidence |
|---|---|---|
| Product | Magene L508 smart radar tail light | prior BLE session, FCC `2ALZG-320` |
| Model ID | 320 (`0x140`) | BLE broadcast `4001`; DIS model; app defaults to `0x140` at `0x30630` |
| Hardware revision (BLE) | 1 | BLE DIS |
| Firmware | 0.116 | BLE DIS; string built at `0x2F020` as `"%d.%03d", 0, 0x74` |
| Radio SoC | Nordic nRF52832, 512 KB flash, 64 KB RAM | FCC / Nordic case study; app image |
| SoftDevice | S313 (BLE+ANT), FWID `0xD0` | `.dat` `sd_req=[0xD0]`; S313 SVC usage |
| App flash base | `0x26000` | linker image / initial SP; `.dat app_size=63196` |
| App flash end | `0x356DC` | `0x26000 + 0xF6DC` |
| App initial SP | `0x20009688` | vector table word 0 (`0x26000`) |
| Reset handler | `0x263C0` (Thumb) | vector table |
| Real `main` | `0x2C498` | `functions.tsv` |
| Bootloader | not included; Nordic Secure DFU (advertises as `L508-XXXXX`, service `FE59`, control `8EC90001`, packet `8EC90002`) | app buttonless handler; live DFU probe |
| Radar processor | **Artery AT32F403ACGT7** (`SN51N-060 2150BK`), ARM Cortex-M4F up to 240 MHz, next to the nRF52832; drives the 24 GHz RF front end | FCC `2ALZG-320` internal photos (PCB back) |
| Radar RF | 24 GHz patch antenna array + Infineon BGT24 front-end IC on PCB front | FCC internal photos (PCB front) |
| Battery | 3.7 V, 1500 mAh Li-Po pouch (~5.55 Wh) | FCC internal photos |
| PCB | `E50100178 VER.A`; 12 red SMD tail-light LEDs in a ring around the 24 GHz patch array | FCC internal photos |
| Enclosure | two-piece bonded/welded shell (black rear + translucent red front), internal PCB posts; opening breaks IPX7 seal | FCC internal photos |

## 1b. Board hardware, MCUs and test pads (FCC internal photos)

High-resolution internal photos from FCC ID `2ALZG-320` (Cerpass report 2207032,
MRT report 2207RSU011-UE; exhibits 6054364 and 6054368, git-ignored under
`pics/` when stored locally) show the full board layout:

- **Wireless MCU:** Nordic `N52832 QFAAE0 2116SZ` — nRF52832 QFN48, 512 KB
  flash / 64 KB RAM, **silicon revision E0 (nRF52832 Rev 2, pre-Rev 3
  APPROTECT hardware revision)** on the PCB back.
- **Radar DSP MCU:** Artery `AT32F403ACGT7` (`SN51N-060 2150BK`), ARM
  Cortex-M4F, 240 MHz, directly beside the nRF52832. It handles the 24 GHz
  radar signal processing and sends the processed target list to the nRF52832
  over UART. Its firmware (`0.112`, `node_id=263`) is updated separately over
  Magene's `MMCU` protocol — see [AT32_RADAR_AND_MMCU.md](../at32-radar/AT32_RADAR_AND_MMCU.md).
- **Front side:** 24 GHz patch antenna array + Infineon BGT24 front-end IC, 12
  red SMD tail-light LEDs in a ring, silkscreen `E50100178 VER.A`.
- **Battery:** 3.7 V 1500 mAh Li-Po pouch (`~5.55 Wh`).
- **Enclosure:** two-piece bonded/welded black rear housing + translucent red
  front cover; opening the shell breaks the IPX7 seal.

### Exposed labelled test pads (PCB back)

| Pad label | Belongs to | Use |
|---|---|---|
| `GND1`, `CLK1`, `DIO1` | nRF52832 SWD | SWDIO/SWDCLK/GND for the Nordic app MCU (directly above the nRF52832) |
| `SWDCLK`, `SWDIO`, `RST`, `GND` | AT32F403A SWD | SWD debug/programming of the radar DSP; can dump/interrogate the radar MCU if its read protection permits |
| `MRX`, `MTX` | Inter-MCU UART | Radar ↔ nRF52 serial link; corresponds to nRF UARTE0 P0.02/P0.03 (nRF TX → MRX, nRF RX ← MTX).  Check silkscreen orientation with a scope before driving |
| `MOSI`, `MISO`, `CLK2`, `CS_N`, `GND5` | Serial peripheral bus | Likely AT32 ↔ radar RF front-end / companion SPI (possibly also AT32 programming); **not** used by the nRF52832 app |
| `TP_USB_VBUS` | USB 5 V input test point | Charging input measurement |
| `VSYS_3V3` | 3.3 V system rail | Main supply rail |
| `TP_VLOAD_3V3_A` | Switched/load 3.3 V rail | Radar/load rail test point |
| `VBAT_TEST` | Battery rail | Battery voltage test point |

These pads make both MCUs directly accessible without probing fine-pitch QFN
pins; only the sealed enclosure must be opened. See
[FLASHING_AND_RECOVERY.md](FLASHING_AND_RECOVERY.md) for APPROTECT and backup
implications.

## 2. Memory map

### Flash (512 KiB, `0x00000`–`0x7FFFF`)

| Range | Use | Confidence |
|---|---|---|
| `0x00000`–`0x00FFF` | MBR | nRF5 SoftDevice layout |
| `0x01000`–`0x25FFF` | SoftDevice S313 (151,552 bytes = `0x25000`) | app base `0x26000`; SD FWID `0xD0` |
| `0x26000`–`0x356DB` | Stock application 0.116 (63,196 bytes) | image / `.dat` |
| `0x356DC`–`0x77FFF` | free/application extension and app FDS pages | app max region (inferred from standard bootloader start) |
| `0x78000`–`0x7DFFF` | Secure bootloader (typical nRF52832 SDK layout, `0x6000` bytes) | **inferred**; actual Magene bootloader address unknown |
| `0x7E000`–`0x7EFFF` | MBR params/bootloader settings backup page | standard SDK layout (inferred) |
| `0x7F000`–`0x7FFFF` | Bootloader settings page (`BOOTLOADER_SETTINGS_ADDRESS=0x7F000` for nRF52832) | SDK default for nRF52832 targets |

UICR: `BOOTLOADERADDR` at `0x10001014`; `CUSTOMER[0]` at `0x10001080`;
`CUSTOMER[1]` at `0x10001084`; `CUSTOMER[2]` at `0x10001088`; APPROTECT at
`0x10001200` (nRF52832).  The app reads:
- `0x10001084 & 0xFFFF`: if `0x118` use it otherwise model = `0x140` (320)
  (`0x30630`).
- `0x10001080`: used in the DIS model string (`0x2F020`).
- `0x10001088`: read by Magene command `W 0x55` (`0x2C650`).
- `0x10001014` / flash word at `0xFF8`: bootloader address probe
  (`0x30B50`, `0x2BBB8`).

### RAM (64 KiB, `0x20000000`–`0x2000FFFF`)

| Range | Use |
|---|---|
| `0x20000000`–`0x2000330F` | SoftDevice RAM (S313) |
| `0x20003310`–`0x2000393F` | App initialised data (1,584 bytes, expanded by startup at `0x26B3A`) |
| `0x20003940`–`0x20009687` | App BSS / heaps / buffers (incl. init buffers at `0x200067FC`, `0x20007210`) |
| top `0x20009688` | initial MSP |

Startup copies 1,584 bytes from flash to `0x20003310` and zero-fills the next
region (`0x26A74`/`0x26B3A`, reproduced in prior `ram_init.py`).

## 3. Peripherals & pinout

GPIO helpers set `PIN_CNF[n]` at `0x50000700 + 4*n`; GPIO OUT/OUTSET/OUTCLR/IN
are `0x50000504`/`0x508`/`0x50C`/`0x510`.  Pin numbers below are firmware
values; board net names (except LEDs/UART/radar/button/ADC) are inferred from
function use, not silkscreen.

| Pin | Function | Direction / config | Evidence |
|---|---|---|---|
| **P0.02** | UARTE0 TXD → radar (AT32) RX; inter-MCU pad `MRX` | UART PSELTXD=2 (PIN_CNF=2 per app) | UART config at `0x35054`: `{2, 3, -1, -1, 0, 0x01D7E000}`; `0x2EE80` sets PIN_CNF 2 & 3; `l508_5.png` pads `MRX`/`MTX` |
| **P0.03** | UARTE0 RXD ← radar (AT32) TX; inter-MCU pad `MTX` | UART PSELRXD=3 | same |
| **P0.11** | Radar power/enable & reset | Output (PIN_CNF=3), input buffer connected, active high; read back through GPIO IN bit 11 | `0x2E66C` drives low/high; `0x2E9A4` pulses low 64 ms then high on stale radar; `0x2E7E0` reads IN bit 11 |
| **P0.16–P0.19** | 4× LED PWM channels (PWM0) | Outputs; PWM0 base `0x4001C000` | `reset_light_outputs` `0x2F8C4` configures pins `0x10..0x13`; RAM `0x20003774` = `0x4001C000`; 4 compare values at `0x2B69C`/light modes |
| **P0.20** | User button input | Input, GPIOTE/IRQ callback `0x2F570`; debounce/long-press `0x2B150` reads GPIO IN bit 20 | `0x2D818` configures pin from RAM `[0x20003748]=0x14`; `0x2B150` tests `(GPIO IN>>20)&1`; timers `0x2B118`/`0x2B150` |
| **P0.05** | Charger/USB status input A | Input no pull, GPIOTE `0x2E788`/`0x32D04` | `0x2E7F4` reads IN bit 5; `0x2E788` sets pins 5 & 29 as inputs; state machine states 1..4 |
| **P0.29** | Charger/USB status input B | Input no pull, GPIOTE | `0x2E7F4` reads IN bit 29 (selects charging branch); `0x2E788` |
| **P0.22** | Charger/temperature control output | Output in `0x2EBDC`/`0x2EC1C`; driven high/low by temperature routine `0x2E534` | `0x2E534` sets/clears `OUTSET` bit 22; `0x2EC1C` drives pin 22 high |
| **P0.31** | Aux control output (charge/thermistor related) | Output in `0x2EBDC`; restored to input in `0x2EC1C` | `0x2EBDC`/`0x2EC1C` configure pins 31 & 22 |
| **P0.28** | Battery voltage ADC input (SAADC ch 0 = AIN4) | Analog single-ended, PSELP=5 (AIN4), PSELN disabled | ADC channel config in RAM at `0x2000349B` (`+7=5`, `+8=0`), `init_battery_measurement` `0x2D6AC` → `0x2F1EC(0, 0x2000349B)`; SAADC base `0x40007000` |
| **P0.30** | NTC / temperature ADC input (SAADC ch 1 = AIN6) | Analog single-ended, PSELP=7 (AIN6), PSELN disabled | channel config at `0x20003488` (`+7=7`); `0x2EBDC` → `0x2F1EC(1, 0x20003488)`; `0x2E534` samples ch 1 |
| **P0.08** | TWIM0 SCL (accelerometer) | Output/input, pull-up, bus-clear enabled | TWIM config at `0x350A4`: `{SCL=8, SDA=7, freq=0x01980000 (100 kHz), prio=6, recover=1}`; TWIM0 base `0x40003000` (`0x35098`); recovery `0x33D74` |
| **P0.07** | TWIM0 SDA (accelerometer) | Bidirectional, pull-up | same |

### Accelerometer (I²C on TWIM0)

- Controller: **TWIM0** base `0x40003000` (shared address block with SPIM0),
  IRQ 3 handler `0x26DB0`.  Bus recovered at boot via bit-banged SCL pulsing
  (`0x33D74`, pins 8/7).
- 7-bit I²C address **0x6C** (written to `TWIM->ADDRESS` at `+0x588` from the
  port's second byte `0x6C`; `0x2B730`/`0x2B748` generic read/write wrappers).
- Data read: 6 bytes from register **0x02** → three signed 16-bit axes
  (`0x2FB5C` → `0x2D2E4` filters 7 samples and computes averages/min/max).
- Configuration write sequences observed (`0x2F938`, `0x2F9F8`, `0x2FA1A`,
  `0x2FA2C`): write reg `0x10`; read/write reg `0x09`; write reg `0x17`;
  indexed writes `reg 0x14 = index (1,2,3,5,6,7,0,8)` then `reg 0x13 = value`;
  a read of reg **0x18** compared with **`0x71`** (`'q'`).
- The register map (data at `0x02`–`0x07`, indexed config pairs at
  `0x13/0x14`, ID-like register `0x18 == 0x71`) matches a Memsic-class
  3-axis accelerometer (part marking not verified; **candidate: MC3419-class,
  unconfirmed**).  Motion is used for the `ACC BRAKE` event (`0x29A58`), and
  `0x2D0A4` does the thresholding.
- Interrupt/timer: acceleration polled via timer callback `0x32CA0`
  (`0x2FB5C` read → `0x2D2E4` → `0x2D4AC`/`0x2D0A4`).

### UART (radar link)

- Controller **UARTE0** base `0x40002000`, IRQ 2 handler `0x27180`.
- Config struct `0x35054`: PSELTXD=2, PSELRXD=3, CTS/RTS disabled, HWFC=0,
  baudrate register `0x01D7E000` = **115200 baud**, 8N1.
- RX ring buffer at `0x20004A88` (256 bytes, `receive_serial_byte`
  `0x342E0`); frame parser `0x2ED18`, dispatch `0x304FC`, TX `0x2FB84`.
- `reset_serial_buffer` at `0x2EE5C`, `init_serial_link` at `0x2EE24`.

### ADC / battery / temperature

- SAADC base `0x40007000`; irq handler `0x26C68`.
- Channel 0: battery voltage on P0.28 (AIN4).  `sample_battery` (`0x2D6F0`):
  5 samples → `(sum + 3) / 5` → convert/calibrate → ×4.0 → scan 100 descending
  thresholds (`battery.csv`, 4.2048 V @100% down to 3.2454 V @1%).
  **Stock adds +5 percentage points** for results ≥5% and caps at 100% before
  reporting (`uVar6 = uVar6 + 5`), so displayed value is shifted (e.g. 50% →
  55%).  Low-battery decision is made **before** that +5 adjustment.  The
  battery table is reproduced in [`firmware/open_nrf52/include/l508/battery_table.h`](../../firmware/open_nrf52/include/l508/battery_table.h).
- Channel 1: NTC thermistor on P0.30 (AIN6).  `0x2E534` converts ADC count to
  temperature using float Steinhart-Hart-like math with constants around
  `0x2E610`–`0x2E638`, stores centi-degrees/quarter units, and switches
  charging enable pin P0.22 off/on around a range near `0x40800000` (4.0 V? /
  temperature limit).  Exact constants and units need bench calibration.
- Battery temperature/charging logic also uses event table entries
  (`0x2E758`, `0x2E66C`).

### LED PWM

- **PWM0** base `0x4001C000`, IRQ 28 handler `0x26C34`.
- Four channels on P0.16–P0.19, reset to compare `0x0640` (1600),
  `reset_light_outputs` (`0x2F8C4`) drives them low and restores PIN_CNF.
- Light mode functions `0x2B1B8`–`0x2B69C` write four 16-bit compare values
  (mode 8 warning at `0x2B69C` uses 960/1600 values; mode table indexed by
  `select_light_output` `0x2F7D0`).  Brightness factor at `0x2F898` scales by
  user brightness (`1.0` for filtered target, `0.6` when filtered count = 0
  per prior Unicorn test).
- 21 event descriptors in `events.csv` (status/blink/light groups) with
  priorities: LIGHT RECOVERY 0, ACC BRAKE 1, RADAR DANGER 2, POWER DANGER 5,
  POWER OFF 0, etc.  Warning event = id 15 `RADAR DANGER`, mode 8, callback
  `0x32F90` restores saved mode.

### Button

- P0.20, active-low to ground (pressed = 0).  GPIOTE callback `0x2F570`
  starts debounce timer `0x19A` (410 ticks); long-press logic `0x2B150`
  requires 0xA0 (160) consecutive samples (5 ms timer) → `0x2F5B0` / callback
  `0x2B118`.  Used for power/light/DFU entry at runtime.

### Other peripherals

- RTC1 (`0x40011000`, IRQ 17) is the app tick; `0x26C44` clears compare
  events; timer abstraction `timer_create/start/stop` (`0x29548`–`0x29658`).
- GPIOTE base `0x40006000` used by the generic pin/event driver
  (`0x316D8`/`0x32D04`).
- `FICR` word `0x10000060` used to derive the device serial/name
  (`0x305DC`: if <1000 add 12345) and `"%d-%d"` name formatting
  (`0x305C4` with suffix 5 → BLE name `L508-XXXXX`).
- `0x10001080`/`0x10001084`/`0x10001088` UICR reads as above.

## 4. Radar UART protocol

Two distinct framing styles are used: radar→nRF `AT...` frames and nRF→radar
`MG...` frames.  Both use an **additive 8-bit checksum** over all bytes before
the checksum, followed by `0x0D 0x0A` (CR LF).  The length byte is the total
frame length including header, length, payload, checksum and CRLF.

### 4.1 Radar → nRF: `AT` frames

Frame layout (`parse_uart_frame` `0x2ED18`, dispatch `0x304FC`):

```
'A' 'T'  type  len  seq  payload[len-8]  checksum  '\r' '\n'
 ^0  ^1   ^2    ^3   ^4   ^5 ...          ^(len-3) ^(len-2) ^(len-1)
checksum = (sum of bytes 0 .. len-4) & 0xFF   (for target report len=88 → bytes 0..84)
```

The parser scans for `'A','T'`, checks `buf[len-2]=='\r' && buf[len-1]=='\n'`
and compares `buf[len-3]` with the additive checksum; bad frames are dropped
and the buffer reset.  `seq` is a sequence counter at offset 4; the payload
starts at offset 5.

Observed report types (dispatch at `0x304FC`):

| Type | Handler | Payload / meaning |
|---|---|---|
| `0x00` | `0x30360` | Copies 10 bytes (4+4+2) from offset 5 into a state struct — radar info/version/serial fragment. |
| `0x01` | `0x304FC` → `0x2CD7C`, `0x2C860`, `0x2D7D4`, `0x2D9C4(9)`, `request_status(3)`, `0x3020C(0)`, `0x2E1FC` | Radar ready/boot notification; resets radar state/lights and requests follow-up (`MG 03` handling context). |
| `0x02`–`0x05` | dispatch returns 0 (ignored) | reserved/ack. |
| `0x06` | `0x3020C(byte@4)` | Echo/ack byte. |
| `0x07` | `0x3020C(byte@4)` + `request_status(4)` | Status/notification → triggers `MG 04` reply. |
| `0x0AA` | `handle_target_frame` (`0x2E88C`) | **Target report**: payload 80 bytes from offset 5: 4 bytes header, `u8 count` at payload offset 4 (frame offset 9), then up to 8 entries at payload offset 8 + 8*n: `float range_m`, `float closing_speed_mps` (IEEE-754 little-endian). Remaining bytes reserved/zero. |
| `0xAB` | `0x2E2A0(0,0)` + `0x2D9C4(0x0B)` | Radar status/ack; state event. |
| `0xAC` | `0x2E2A0(0, frame+4)` | Copies up to 0xF0 bytes payload into radar config buffer. |
| `0xAD` | `0x2E2A0(0,0)` + `0x2D9C4(0x0C)` | Status/error notification. |
| `0xAE` | `0x2E2A0(0,0)` | Status/notification. |
| other | returns `0xFF` | ignored / unknown. |

**Target report structure** (80 bytes at frame offset 5):

| Payload offset | Size | Field |
|---|---|---|
| 0x00 | 4 | unknown header (preserved; maybe timestamp/status) |
| 0x04 | 1 | target count (0..8) |
| 0x05–0x07 | 3 | padding/unknown |
| 0x08 + 8·n | 4 | `float range` (metres in prior Unicorn model) |
| 0x0C + 8·n | 4 | `float closing rate` (m/s in prior model) |
| up to 8 entries (0x08..0x47) | | remaining bytes reserved |

Prior Unicorn verification reproduces this exact layout: count at payload+4,
float pairs from payload+8; missing targets are projected as
`range -= closing_rate * 0.125 * age_frames`; target expires after 13 empty
reports (12-entry lookback) and presence clears after 22 empty reports.
`check_radar_freshness` (`0x2E9A4`) monitors the report sequence byte: after
30 unchanged report preparations in radar-on state it resets the serial
buffer and pulses radar power pin P0.11 low for ~64 ms (reset) then high; after
50 unchanged checks it zeroes cached target fields.

### 4.2 nRF → radar: `MG` frames

Frame layout (`0x2FB84` sends bytes; builders at `0x2FE78`–`0x30180`):

```
'M' 'G'  cmd  len  payload[len-5]  checksum  '\r' '\n'
checksum = (sum of bytes 0 .. len-3) & 0xFF   (includes MG, cmd, len, payload)
```

`send_pending_request` (`0x30478`) maps pending request IDs to commands:

| Request | Command frame | Exact short frame (hex) | Notes |
|---|---|---|---|
| 0 | `MG 00 07` | `4d 47 00 07 9b 0d 0a` | short handshake |
| 2 | `MG 01 07` | `4d 47 01 07 9c 0d 0a` | also clears 0x108 buffer |
| 1 | `MG 02 07` | `4d 47 02 07 9d 0d 0a` | |
| 3 | `MG 03 0E` + 7-byte payload | header `4d 47 03 0e` | payload from device config struct `0x20003808` etc. |
| 4 | `MG 04 len` + variable payload | header `4d 47 04` | payload from RAM `0x200067FC` (first byte = count); len = count+11; includes two BE u16 fields; used for configuration/response bulk |
| 5 | `MG 05 07` | `4d 47 05 07 a0 0d 0a` | |
| 6 | `MG 06 07` | `4d 47 06 07 a1 0d 0a` | |
| 7 | `MG 07 09` + 2-byte payload | header `4d 47 07 09` | payload from `0x20003804`/`0x20003808` |
| `0xAB` | `MG AB F7` + 240-byte payload | header `4d 47 ab f7` | long config/OTA chunk from RAM `0x20007210`; triggered by BLE `W 0x20` (`0x2E33C`) |
| `0xAC` | `MG AC 07` | `4d 47 ac 07 47 0d 0a` | triggered by BLE `W 0x21` |
| `0xAD` | `MG AD 07` (short) or `MG AD F7` long | `4d 47 ad 07 48 0d 0a` | triggered by BLE `W 0x22` |
| `0xAE` | `MG AE F7` + 240-byte payload | header `4d 47 ae f7` | long chunk from RAM `0x20007210`; triggered by BLE `W 0x23` |

`0xAB`/`0xAE` long payload buffers (`0x20007210`) are populated by BLE
`W 0x20`/`W 0x23` writes (`0x2E33C` copies 0xF0 bytes from the BLE frame into
RAM) — the mechanism looks like a chunked radar configuration/update path
kept intact for the upstream radar module.  `W 0x21`/`0x22` send the short
control commands `MG AC`/`MG AD` and power on the radar (`0x2E66C(4)`).

### 4.2b Radar MCU (AT32F403A) bridge and multi-MCU update path

- The radar DSP is the **Artery AT32F403ACGT7** linked to the nRF52832 over
  115200 8N1 UART (`AT`/`MG` frames).
- BLE `W 0x20`–`0x23` bridge to `MG 0xAB`–`0xAE` for AT32 Mode 1 factory RF
  self-test and custom live tuning (`TUN1` over `W 0x23`/`W 0x21`).
- BLE `CC03` `Q 0x23`–`0x29` bridge to `MG 0x01`–`0x07` for unsigned AT32
  firmware updates (`MMCU`, `node_id=263`). See
  [AT32_RADAR_AND_MMCU.md](../at32-radar/AT32_RADAR_AND_MMCU.md) for the complete decoded
  protocol and AT32 DSP architecture.

### 4.3 What the nRF does with target reports

- `handle_target_frame` (`0x2E88C`) copies 80-byte report, calls
  `reconcile_target_history` (`0x33028`, 40-entry history), then
  `update_presence` (`0x2EA30`) and `consider_radar_warning` (`0x2DDBC`).
- `update_presence`: when count>0 → presence=1, reset empty count, call
  `consider_radar_warning`, brightness factor 0.  When count==0 → increment
  empty count; after 10 empty reports presence=0 and `recover_after_quiet`
  (`0x2E1D4`) restores the warning counter to 6; brightness factor 1.
- **Warning bug (stock)**: `consider_radar_warning` at `0x2DDBC` decrements a
  single shared counter for each eligible target/warning and, in the limited
  mode, suppresses warning event 15 until the counter reaches zero or
  `recover_after_quiet` resets it to 6.  There is no per-venue/per-vehicle
  re-arm, so a second vehicle shortly after the first can be suppressed.
  Prior Unicorn tests: with limit bit set 5/8 consecutive eligible inputs
  passed; after 15 empty inputs a new target still failed; after 22 empties
  it passed. The fix is implemented in [`firmware/open_nrf52/src/target_tracker.c`](../../firmware/open_nrf52/src/target_tracker.c)
  (per-track warned flags + re-arm when the approach clears, keeping stock
  timeout constants configurable).
- `prepare_radar_report` (`0x2CF8C`) copies filtered list into a radio report;
  `quantize_target_ranges` (`0x32FA4`) rounds range in 3.125 m steps, masks to
  6 bits, adjusts adjacent codes to preserve order; `pack_target_fields`
  (`0x2B7F4`) packs up to 8 entries into 4×32-bit words (range 4-bit nibbles
  per entry + 2-bit flags/levels per entry, closing rate quantized via
  `3.04` divisor).  `handle_radio_page` (`0x2CE08`) handles ANT page numbers
  `1, 2, 0x30, 0x31, 0x46, 0x50, 0x51, 0x52` and calls
  `prepare_radar_report` for most.

## 5. BLE GATT services & commands

| Service | Characteristics | Source |
|---|---|---|
| `0x180F` Battery Service | Battery Level (`0x2A19`) | `0x29F80`–`0x29FB0` (service add 0x180F) |
| `0x180A` Device Information | Manufacturer `"Qingdao Magene Intelligence Technology Co., Ltd"`, Model (`0x2A24`, from UICR 0x10001080 default 320), firmware `"0.116"`, hardware `"1"`, etc. | `0x2F020` / `0x2A444` |
| `0xFE59` Nordic Buttonless Secure DFU | characteristic `8EC90003-F315-4F60-9FB8-838830DAEA50` (base `8EC90000` + alias `0x0003`), notify/write | `0x2A1E8`, `0x2A198`, handler `0x2A258`/`0x2A2D8` |
| `8CE5CC01-0A4D-11E9-AB14-D663BD873D93` Magene custom | `CC02` (write/notify), `CC03` (write/notify), `CC04` (read-only, initial value ASCII `"0x50"` = bytes `30 78 35 30`) | base UUID at `0x34E60`, builder `0x2A8A8` |

- Base UUIDs registered with `sd_ble_uuid_vs_add` (SVC 0x62):
  - `8EC90000-F315-4F60-9FB8-838830DAEA50` (`0x35018`), alias 0x0003 for The
    buttonless characteristic; service UUID 0xFE59 is standard 16-bit.
  - `8CE50000-0A4D-11E9-AB14-D663BD873D93` (`0x34E60`), aliases
    `0xCC01` service, `0xCC02`/`0xCC03`/`0xCC04` characteristics.
- GATT construction helpers wrap SoftDevice SVCs: `0xA8` service add,
  `0xAA` characteristic add (`0x2AB68`), `0xAD` value_get, `0xAE` hvx
  (`0x2A3F0`), `0xB0` rw_authorize_reply; `0x62` uuid_vs_add; `0x60`
  ble_enable (`0x29058`); `0x69` ble_cfg_set; `0x3C/0x3D` power gpregret
  set/clr.
- Advertising/scanning name `"L508-XXXXX"` (built from serial + suffix 5),
  manufacturer data contains model 320 LE (`0x4001`), as observed previously.
- Magene custom command protocol (cc02/cc03): frames start with `'W'` +
  opcode; device responds on cc02/cc03 with `0xFF`/CRC frames
  (`0x2F14C`/`0x2F17C`).  Summary of opcodes from `0x2C650`/`0x2E33C`:
  - `0x10` status gate, `0x11` read motion/position value, `0x12` enqueue
    status event 2, `0x13` system reset (AIRCR), `0x14` light test/override,
    `0x20`→`MG AB` long chunk, `0x21`→`MG AC`, `0x22`→`MG AD`, `0x23`→`MG AE`
    long chunk, `0x40`–`0x45` configuration writes, `0x55` read UICR
    `0x10001088`.
  - `0xE33C` handles `W 0x20..0x23` and calls `FUN_0002E66C(4)` (power radar on)
    before setting pending request; `0x2E30C` sends `W 09` responses.

## 6. ANT+ / radio

> **Note:** An earlier draft of this section mislabelled SVCs `0x7A`–`0x7C` as
> ANT calls; they are BLE GAP calls. The actual S313 ANT SVCs (`0xC1`–`0xD3`,
> `0xFA`) and all four ANT+ channels (ch. 0 Bike Radar master, ch. 1 Bike Light
> master, ch. 2/3 shared light channels) are fully mapped in
> [GARMIN_ANT_SLEEP_WAKE_BUG.md](../garmin-ant-fix/GARMIN_ANT_SLEEP_WAKE_BUG.md).

- Radio page handler `handle_radio_page` (`0x2CE08`) responds to page numbers
  `1, 2, 0x30, 0x31, 0x46, 0x50, 0x51, 0x52`; pages `0x50/0x51` trigger
  radar report preparation, page `0x52` increments a 24-bit counter and fills
  bytes `+0x4b/+0x4c` with radar status bytes. `pack_target_fields`
  (`0x2B7F4`) + `quantize_target_ranges` (`0x32FA4`) build the compact target
  payload (up to 8 targets, 4-bit range codes in 3.125 m steps, 2-bit
  flag/level bits, closing speed quantized by 3.04).
- Functions `0x2C860`/`0x2C89C` handle radio/light state and `0x2C538`
  builds radio responses.

## 7. Startup / scheduling summary

`main` (`0x2C498`): SoftDevice check (`0x2A11C`) → scheduler/queue init →
radio/antenna config (`0x2EEF0`, includes `0x2BDE6` ANT and GATT services
`0x2F008`/`0x2F1A4`/`0x2EFA0`/`0x2F020`) → light/PWM/event tables
(`0x2F5CC`, `0x2D904`, `0x2E788`, etc.) → `init_battery_measurement` →
button input `0x2D818` → `init_serial_link` / `0x2EEB4` → `0x2BB78` → loop:
`dispatch_scheduled_events`, `service_uart_transactions`,
`dispatch_pending_action`, `idle_wait` (`0x31138`, WFE/SEV idle).

## 7b. FCC / hardware evidence

- FCC ID `2ALZG-320`: internal photos (exhibits 6054364 and 6054368), external
  photos, label, test reports including ANT, and user manual (Cerpass report
  `2207032`, MRT report `2207RSU011-UE`). No schematic or block diagram is
  public.
- When stored locally under `pics/` (git-ignored), the six reference photos
  cover: disassembled shell and battery (`l508_1.png`), PCB front with 24 GHz
  patch array and LEDs (`l508_2.png`–`l508_4.png`), PCB back with nRF52832,
  AT32F403A, and labelled test pads (`l508_5.png`), and the 1500 mAh Li-Po
  pack (`l508_6.png`).

## 8. Key reference addresses

| Address | Item |
|---|---|
| `0x26000` | app base / vector table |
| `0x263C0` | Reset_Handler |
| `0x2C498` | main |
| `0x2E88C` | handle_target_frame |
| `0x2E9A4` | check_radar_freshness (radar reset pulse P0.11) |
| `0x2EA30` | update_presence |
| `0x2DDBC` | consider_radar_warning (buggy shared counter) |
| `0x2E1D4` | recover_after_quiet (counter reset to 6) |
| `0x2D6F0` | sample_battery (+5% offset) |
| `0x2B69C` | light_mode_8_pwm |
| `0x2A1E8`/`0x2A198` | FE59 buttonless DFU setup |
| `0x2A8A8` | Magene 8CE5CC01 service setup |
| `0x2A154`/`0x2A180` | GPREGRET=0xB1 + reset (enter bootloader) |
| `0x2ED18`/`0x304FC` | AT frame parser / dispatcher |
| `0x2FB84` | UART TX |
| `0x2FE78`–`0x30180` | MG frame builders |
| `0x2B730`/`0x2B748` | I²C accelerometer read/write |
| `0x2D818` | button GPIOTE setup |
| `0x35054` | UART config {tx=2, rx=3, 115200} |
| `0x350A4` | TWIM0 config {SCL=8, SDA=7, 100 kHz} |
| `0x20003488`/`0x2000349B` | SAADC ch1 (P0.30) / ch0 (P0.28) configs |
