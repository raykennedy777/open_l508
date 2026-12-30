# Magene L508 — Complete BLE Control & Telemetry Protocol (`8CE5CC01`)

Reverse-engineered from `L508_NRF52832_S313_APP.bin` (firmware `0.116`, functions
`0x2E33C`, `0x2C650`, `0x2E904`, `0x2E30C`, `0x2DDBC`, `0x2F898`, `0x2B1B8`–`0x2B69C`,
and `0x339E4`).

All multi-byte integers on `8CE5CC02` are **little-endian** (`FUN_000346d8` /
`FUN_000346e2`).

## Service & Characteristics

- Service UUID: `8ce5cc01-0a4d-11e9-ab14-d663bd873d93`
  - `8ce5cc02-0a4d-11e9-ab14-d663bd873d93` (`[write, write-without-response, notify]`):
    Primary command & live radar telemetry channel (`'W'` frames).
  - `8ce5cc03-0a4d-11e9-ab14-d663bd873d93` (`[write, write-without-response, notify]`):
    Secondary control channel (`0x20`–`0x2B` opcodes at `0x339E4`, including device info
    and battery/light status).
  - `8ce5cc04-0a4d-11e9-ab14-d663bd873d93` (`[read]`): Protocol version ASCII `"0x50"`.

## Light Modes (`W 0x0A`, values `0..6`)

| Mode | Name | PWM Callback | Key Settings |
|---:|---|---|---|
| `0` | Solid | `0x2B540` | Brightness `W 0x0E` (`0..200`, default `50`) |
| `1` | Flashing | `0x2B1B8` | Peak/valley `W 0x40` (`(valley<<16)\|peak`, each `0..5`), period `W 0x04`/`0x05` (`100..4000` ms, default `2000`) |
| `2` | Pulse (Breathing) | `0x2B290` | Peak/valley `W 0x41` (`0..5` each), period `W 0x06`/`0x07` (`1000..8000` ms, default `4000`) |
| `3` | Peloton (Low Solid) | `0x2B5EC` | Brightness `W 0x0F` (`0..100`, default `50`) |
| `4` | Rotation (4-ch ring) | `0x2B3B0` | Peak/valley `W 0x42` (`0..5` each), step period `W 0x43` (`50..300` ms, default `100`) |
| `5` | Quick Flash | `0x2B480` | Brightness `W 0x45` (`0..200`, default `50`) |
| `6` | Radar Only (Light OFF) | `0x2F84C` | Always enabled (bit 6 forced on in `W 0x02`/`0x0B`) |

*(Internal transient modes: `7` low-battery blink, `8` radar warning flash, `9` brake light 60% solid, `10` dim test.)*

## `'W'` Command Reference (`8CE5CC02`)

Request format: `0x57 ('W') <opcode> [payload...]`
Response format (notification on `8CE5CC02`): `0x57 ('W') <opcode> <status> [payload...]`
(`status == 0x00` means OK; `0x01` mismatch/check fail; `0x05` bad length; `0x06` unknown opcode).

| Opcode | Request | Response | FDS Rec / RAM | Meaning |
|---|---|---|---|---|
| `0x00` | `57 00` | `57 00 00 <u32>` | FDS 1 / `0x20003470` | Read auto-sleep timeout (minutes, default `5`) |
| `0x01` | `57 01 <u32>` | `57 01 <st> <u32>` | FDS 1 | Write auto-sleep timeout |
| `0x02` | `57 02` | `57 02 00 <u32>` | FDS 3 / `+0x28` | Read radar-enabled-per-mode bitmask (`bits 0..6`, bit 6 forced 1; clearing a mode's bit powers off AT32 & closes ANT+ ch. 1 when entering that mode) |
| `0x03` | `57 03 <u32>` | `57 03 <st>` | FDS 3 | Write radar-enabled-per-mode bitmask |
| `0x04` | `57 04` | `57 04 00 <u32>` | FDS 4 / `+0x2C` | Read Mode 1 (Flashing) period (`100..4000` ms, default `2000`) |
| `0x05` | `57 05 <u32>` | `57 05 <st>` | FDS 4 | Write Mode 1 period |
| `0x06` | `57 06` | `57 06 00 <u32>` | FDS 5 / `+0x30` | Read Mode 2 (Pulse) period (`1000..8000` ms, default `4000`) |
| `0x07` | `57 07 <u32>` | `57 07 <st>` | FDS 5 | Write Mode 2 period |
| **`0x08`** | `57 08` | `57 08 00 <26 bytes>` | `0x2E904` | **Live high-res radar snapshot**: `u8 count`, then 8×`(u8 range_m, u8 speed_0p2mps)`, then 8 trailing status bytes |
| **`0x09`** | `57 09 <0\|1>` | `57 09 00` + async `57 09 00 <8 bytes>` | `0x29064` → `0x2E30C` | **Live ANT+ radar page stream**: mirrors every 8-byte ANT+ Bike Radar page over BLE `CC02` |
| `0x0A` | `57 0A [00\|01]` | `57 0A 00 <u32>` | FDS 2 / `+0x38` | Read active light mode (`0..6`); `01` cycles to next enabled mode |
| `0x0B` | `57 0B 00` / `57 0B 01 <u32>` | `57 0B <st> <u32>` | FDS 7 / `+0x24` | Read/write enabled-modes bitmask (`bits 0..6 \| 0x40`, controls which modes the button cycles through) |
| `0x0C` | `57 0C 00` / `57 0C 01 <u32>` | `57 0C <st> <u32>` | FDS 8 / `+0x20` | Read/write brake-light-enabled-per-mode bitmask (`bits 0..6`) |
| **`0x0D`** | `57 0D 00` / `57 0D 01 <u32>` | `57 0D <st> <u32>` | FDS 9 / `+0x1C` | **Warning-light control bitmask**: low 16 bits (`0..6`) = enable warning flash per mode; **high 16 bits (`16..22`) = 5-flash limit mode per mode** (clearing high bits disables the shared-counter suppression bug in `0x2DDBC`) |
| `0x0E` | `57 0E 00` / `57 0E 01 <u32>` | `57 0E <st> <u32>` | FDS 10 / `+0x04` | Read/write Mode 0 (Solid) brightness (`0..200`, default `50`) |
| `0x0F` | `57 0F 00` / `57 0F 01 <u32>` | `57 0F <st> <u32>` | FDS 11 / `+0x08` | Read/write Mode 3 (Peloton) brightness (`0..100`, default `50`) |
| `0x10` | `57 10` | `57 10 <st>` | `0x2D2B0` | Accelerometer level check (`status 0` = upright/level, `1` = tilted) |
| `0x11` | `57 11` | `57 11 <st> <u8>` | `0x2EB3C` | NTC thermistor temperature readout (`byte - 0x80` signed/offset; `st=0` if stable) |
| `0x12` | `57 12` | `57 12 00` | `0x2D9C4(2)` | Trigger status event 2 (identify / blink) |
| `0x13` | `57 13` | *(reboots)* | AIRCR | Soft MCU reset (`SYSRESETREQ`) |
| `0x14` | `57 14` | `57 14 00` | `0x2E014` | Light test override |
| `0x20` | `57 20 <240 bytes>` | `57 20 <st>` | `MG AB F7` | Send 240-byte chunk to AT32F403A radar DSP (write — do not send unknown data) |
| `0x21` | `57 21` | `57 21 00 <240 bytes>` | `MG AC 07` | Read 240-byte `AT 0xAC` block from AT32F403A radar DSP |
| `0x22` | `57 22` | `57 22 <st>` | `MG AD 07` | Send `MG AD` control frame to AT32 |
| `0x23` | `57 23 <240 bytes>` | `57 23 <st>` | `MG AE F7` | Send 240-byte `MG AE` chunk to AT32 |
| `0x40` | `57 40 00` / `57 40 01 <u32>` | `57 40 <st> <u32>` | FDS 12 / `+0x0C` | Mode 1 (Flashing) `(valley<<16)\|peak`, each `0..5` (default `0x00010005`) |
| `0x41` | `57 41 00` / `57 41 01 <u32>` | `57 41 <st> <u32>` | FDS 13 / `+0x10` | Mode 2 (Pulse) `(valley<<16)\|peak`, each `0..5` (default `0x00010005`) |
| `0x42` | `57 42 00` / `57 42 01 <u32>` | `57 42 <st> <u32>` | FDS 14 / `+0x14` | Mode 4 (Rotation) `(valley<<16)\|peak`, each `0..5` (default `0x00020005`) |
| `0x43` | `57 43 00` / `57 43 01 <u32>` | `57 43 <st> <u32>` | FDS 15 / `+0x34` | Mode 4 (Rotation) step period (`50..300` ms, default `100`) |
| **`0x44`** | `57 44 00` / `57 44 01 <u32>` | `57 44 <st> <u32>` | FDS 16 / `+0x00` | **Quiet-state (no-vehicle) brightness multiplier (`50..100%`, default `100%`)** — lowers LED duty when no car is present while jumping back to `100%` on vehicle approach |
| `0x45` | `57 45 00` / `57 45 01 <u32>` | `57 45 <st> <u32>` | FDS 17 / `+0x18` | Mode 5 (Quick Flash) brightness (`0..200`, default `50`) |
| `0x55` | `57 55` | `57 55 00 <u16>` | UICR `0x10001088` | Read UICR `CUSTOMER[2]` (lower 16 bits if `< 0x10000`) |

## Key Sealed-Device Wins

1. **Fix the stock warning-light suppression bug over BLE (`W 0x0D`):**
   In `consider_radar_warning` (`0x2DDBC`), the shared 6-count warning counter only blocks subsequent cars when the mode's bit is set in `W 0x0D >> 16`. Clearing the upper 16 bits (`val & 0xFFFF`) keeps warning flashes active for every approaching vehicle, persisted in FDS flash.
2. **Extend battery life over BLE (`W 0x44`, `W 0x0E`/`0x0F`/`0x45`, `W 0x05`, `W 0x02`/`0x03`):**
   Setting `W 0x44` to `50` halves LED brightness during quiet road periods while automatically snapping back to `100%` brightness whenever a car approaches. You can also lower per-mode brightness, stretch flash intervals, or disable the radar in modes where you only want a tail light.
3. **Full open-source live radar telemetry without Magene Utility (`W 0x08` & `W 0x09`):**
   `W 0x08` provides 1-metre range and 0.2 m/s closing-speed resolution for up to 8 vehicles (plus the AT32 radar firmware git hash `"ea64fb9"` in its 8 trailing bytes); `W 0x09 01` streams raw 8-byte ANT+ Bike Radar pages over BLE (~8 Hz verified live: 33 pages in 4 s).

## `CC03` (`'Q'`) Multi-MCU Protocol & AT32F403A Firmware Discovery

Requests on `8ce5cc03`: `0x51 ('Q') <opcode> <u16_le len> <body...>` (min 7 bytes).

Live responses verified on firmware `0.116`:
- `Q 0x20` (status/batt): `5120060000000000f800`
- `Q 0x21` (node directory): `51210d0000000000 02 01000001ff 0133ff` (2 nodes: Node 0 `0x01` = nRF52832, Node 1 `0x33` = AT32F403A)
- `Q 0x22` Node 0 (`body=00 01 00`): `node_id=320 (0x0140)`, `hw=1`, `fw=0.116 (0x74)`
- `Q 0x22` Node 1 (`body=01 03 00`, triggers `MG 00 07` → `AT 0x00`): **`node_id=263 (0x0107)`**, `hw=1`, `fw=0.112 (0x70)`
- `Q 0x23`–`0x28` (`byte4=0x01, byte5=0x33`): Multi-MCU (`MMCU`) BLE→UART update bridge (`MG 01`–`MG 06`) for the Artery AT32F403A radar DSP.

Querying `https://rfs-utility.rfsvr.net/service/v1/mmcu/fireware/version`
(`POST` JSON with headers `App-Name: utility`, `App-Language: en`,
`Platform: android`, `App-Version: 1.9.1`, `Version: 1.9.1`, no auth required)
with **`node_id=263`** returned the official AT32F403A radar DSP firmware:
- URL: `https://static.magene.cn/firmwares/dfu_L508_Radar_AT32_M263_V0.112_overseas_online.bin` (`ota_method: "MMCU"`)
- Expected local path (git-ignored): `stock_firmware/at32/dfu_L508_Radar_AT32_M263_V0.112_overseas_online.bin` (133,128 bytes = `0x20808`, SHA-256 `60a02bd705312ff5bb5cbabd26582254384320d7a5d1799fb83a6cb6068c16a9`)
- **Raw, unencrypted, unsigned ARM Cortex-M4F binary** linked at `0x08005000` (initial SP `0x20026fd8`, Reset_Handler `0x0800531d`).
- Contains strings: `www.weye-tech.com_RadarCopyRightSTM32-INFI-BGT24` (confirming Infineon BGT24 24 GHz RF front end + Weye-Tech bicycle radar DSP stack) and `HW--V1.0APP-V0.9BOOT-0.9ea64fb9` (matching the live `ea64fb9` reported by `W 0x08`).

