# L508 Flashing & Recovery Matrix

Reference covering what images exist, how the stock bootloaders validate
updates, and what recovery paths are available on a sealed vs. opened L508.
Grounded in stock nRF52832 `0.116`, stock AT32F403A `0.112`, Magene Utility
1.9.1, public nRF5 SDK 17.1 sources, and live BLE probes.

## What stock images exist

| Image | Available? | Notes |
|---|---|---|
| nRF52832 App `0.116` (`L508_NRF52832_S313_APP.bin/.dat`) | Yes (user-supplied) | 63,196 bytes, base `0x26000`, unencrypted; app only, signed with ECDSA P-256. |
| SoftDevice S313 | **No** | FWID `0xD0` in `sd_req`; app link base implies SD region `0x1000`–`0x26000` (`0x25000` bytes). |
| nRF Secure Bootloader & settings | **No** | Not in ZIP, APK, or API. Standard nRF5 SDK layout puts bootloader at ~`0x78000`–`0x7E000`, MBR params at `0x7E000`, settings at `0x7F000` (inferred). |
| AT32F403A Radar App `0.112` | Yes (user-supplied) | 133,128 bytes, base `0x08005000`, raw unsigned `.bin` (`node_id=263`, `MMCU`). |
| AT32F403A Bootloader (`0x08000000`–`0x080047FF`) | **No** | 18 KB (inferred); entered by writing `0x4D474154` (`"TAGM"`) to `0x08004800` and resetting. |

**Bottom line:** mass-erasing the nRF52832 without a full SWD backup cannot be
reversed back to stock, because SoftDevice S313 and the stock bootloader are
not publicly distributed. Do not mass-erase without a verified full flash + UICR
dump first.

## Bootloader / DFU facts from the app binary

- Service `FE59` (Nordic Buttonless Secure DFU), characteristic
  `8EC90003-F315-4F60-9FB8-838830DAEA50` (`0x2A1E8`/`0x2A198`): accepts opcode
  `0x01` (enter bootloader) and `0x02` (20-byte context payload, `0x2A2D8`).
- Enter-bootloader (`0x2A154`/`0x2A180`): sets `GPREGRET0 = 0xB1` via SoftDevice
  SVCs (`0x3D`/`0x3C`), sends an indication, and resets. The bootloader then
  advertises as `L508-XXXXX` (not `DfuTarg`) with `FE59` control/packet
  characteristics (`8EC90001`/`8EC90002`).
- `MCU reset` (`W 0x13` at `0x2C650`) writes `0x05FA0004` to `AIRCR`
  (`SYSRESETREQ`) without setting `GPREGRET`.
- **AT32 radar OTA (`MMCU`):** `CC03` `Q 0x23`–`Q 0x29` bridges unsigned raw
  AT32 binaries over UART (`MG 0x01`–`0x07`). See
  [AT32_RADAR_AND_MMCU.md](../at32-radar/AT32_RADAR_AND_MMCU.md).

## Secure DFU validation order (nRF5 SDK 17.1, `nrf_dfu_validation.c`)

`nrf_dfu_validation_init_cmd_execute()`:

1. `stored_init_cmd_decode()` — parse `signed_command.command.init` from RAM
   buffer (`s_dfu_settings.init_command`); comment in SDK: init command is not
   written to flash until after validation.
2. `nrf_dfu_validation_prevalidate()`:
   a. If `NRF_DFU_REQUIRE_SIGNED_APP_UPDATE` (SDK default **1** for
      `APPLICATION`): `nrf_dfu_validation_signature_check()` first.
      - bad ECDSA signature → `NRF_DFU_RES_CODE_INVALID_OBJECT` (**0x05**)
      - missing signature → ext error `SIGNATURE_MISSING` **0x08**
      - wrong type → ext `WRONG_SIGNATURE_TYPE` **0x0B**
   b. `nrf_dfu_ver_validation_check()`:
      - `fw_type_ok`, `fw_hash_type_ok` (SHA256 only)
      - `has_hw_version` else `INIT_COMMAND_INVALID` (0x04)
      - `hw_version != NRF_DFU_HW_VERSION` → ext `HW_VERSION_FAILURE` (**0x06**;
        top-level result 0x0B = EXT_ERROR)
      - `sd_req_ok`: if SoftDevice present, requires a matching
        `_SD_FWID_GET(MBR_SIZE)` at MBR+0x0C; L508's `0xD0` = S313
      - `fw_version_ok` vs stored `bootloader_settings` app version
        (`NRF_DFU_APP_DOWNGRADE_PREVENTION` default 1)
3. `update_data_size_get()`, then `update_data_addr_get()` →
   `nrf_dfu_cache_prepare()` — this is where flash may be erased; only runs
   after prevalidation succeeds.
4. Data objects written to bank 1; `postvalidate()` verifies SHA-256 (stored
   little-endian, `fw_hash_ok(..., little_endian=true)`) and ECDSA signature
   again where required; activation swaps banks.

So a test init packet with invalid `hw_version` + bad/omitted signature can
never reach flash erase on a standard bootloader; see `PROBE_NOTES.md`.

## Outcome matrix

| Path | Requirement | Result / risk |
|---|---|---|
| **Official nRF BLE DFU (signed, Magene)** | Valid Magene ECDSA P-256 signature; `hw_version=52`; `sd_req=[0xD0]`; app start `0x26000`. | Works on a healthy unit (`0.116` → `0.116` verified via `tools/restore_l508_0116.py`), but only for Magene-signed apps. |
| **Custom nRF app via BLE DFU** | Magene private key (unavailable). | **Blocked.** Live probe (`PROBE_NOTES.md`) returned `0x05` (`INVALID_OBJECT`), proving ECDSA signature enforcement is enabled. |
| **Custom AT32 radar firmware via BLE `MMCU`** | `CC03` `Q 0x23`–`0x29` → UART `MG 0x01`–`0x07`. | **Works sealed and unsigned.** Tested with `tools/mmcu_flash.py`. Any custom image must keep `MG 0x01` (`TAGM` + reset) working so you can always re-enter the AT32 bootloader and restore stock `0.112`. |
| **SWD, APPROTECT disabled** | Physical SWDIO/SWDCLK pads; debug port accessible; backup first. | Cleanest full-access path: read the entire 512 KB flash + UICR as a golden backup, then flash custom app code at `0x26000`. Requires opening the bonded enclosure (breaks IPX7). |
| **SWD, APPROTECT enabled** | nRF52832 APPROTECT blocks debug reads/writes. | Unlocking requires a mass erase, wiping S313, the bootloader, and settings. Without a golden backup this bricks stock operation. |
| **UART DFU** | Event labels `UART DFU ON/OFF` (`0x34308`–`0x3431A`). | **Not a DFU path** — these only blink status LED `P0.27` during AT32 `MMCU` updates. See [SEALED_CUSTOM_FIRMWARE_FEASIBILITY.md](SEALED_CUSTOM_FIRMWARE_FEASIBILITY.md). |

## SWD / APPROTECT details (from FCC internal photos)

The FCC ID `2ALZG-320` internal photos (Cerpass 2207032, MRT 2207RSU011-UE;
exhibits 6054364 and 6054368, kept locally in `pics/` and git-ignored) show
both MCUs and **labelled, exposed test pads** on the back of the PCB:

- **nRF52832 SWD:** `GND1`, `CLK1`, `DIO1` (directly above the Nordic MCU).
- **AT32F403A SWD:** `SWDCLK`, `SWDIO`, `RST`, `GND`.
- **Inter-MCU UART:** `MRX`, `MTX` (radar ↔ nRF; corresponds to nRF UARTE0
  P0.02/P0.03).
- **Serial peripheral bus:** `MOSI`, `MISO`, `CLK2`, `CS_N`, `GND5` (AT32 ↔
  RF front end / companion; not used by the nRF app).
- **Power:** `TP_USB_VBUS`, `VSYS_3V3`, `TP_VLOAD_3V3_A`, `VBAT_TEST`.

Only the bonded/welded enclosure must be opened (two-piece black + red shell);
that breaks IPX7 sealing.  No fine-pitch probing is needed.

### nRF52832

- Marking: `N52832 QFAAE0 2116SZ` — QFN48, 512 KB flash / 64 KB RAM,
  **silicon revision E0 = nRF52832 Rev 2**, a pre-Rev 3 hardware APPROTECT
  revision.
- APPROTECT is controlled by UICR (`0x10001200` on nRF52832).  If it is
  **disabled** on this unit, SWD gives full flash/RAM access:
  1. Read UICR (`0x10001000` page: `CUSTOMER[0..2]`, `BOOTLOADERADDR`,
     APPROTECT) and the full 512 KB flash (`0x00000`–`0x7FFFF`).
  2. Save that as the golden backup (contains MBR, S313, bootloader, settings,
     app 0.116).
  3. Then write custom app only at `0x26000` (leaving `0x0`–`0x25FFF` and
     `0x78000`+ untouched), or reflash everything deliberately.
- If APPROTECT is **enabled**, the debug port blocks reads/writes.  Standard
  recovery is SWD mass erase (`nrfjprog --recover` / OpenOCD unlock), which
  wipes MBR? (mass erase erases flash including S313/bootloader/settings) —
  with no stock S313+bootloader images this bricks stock operation until
  those images are obtained.  Rev E0 / Rev 2 is an older APPROTECT
  implementation; CVE-2020-27211 describes an APPROTECT bypass by glitching
  the debug/reset sequence on affected nRF52 revisions.  That could in
  principle be used to read the protected flash for backup, but it requires
  hardware fault-injection equipment and experimentation; do not rely on it
  as a first step.
- Always verify APPROTECT state with a non-destructive read attempt before
  deciding between "backup via SWD" and "mass erase only".

### Artery AT32F403A (radar DSP)

- The PCB back photo identifies `AT32F403ACGT7` (`SN51N-060 2150BK`), a 240 MHz
  Cortex-M4F with dedicated SWD pads (`SWDCLK`/`SWDIO`/`RST`/`GND`).
- It runs the 24 GHz radar DSP and sends `AT` target reports to the nRF52832
  over UART5. Stock firmware `0.112` is available via Magene's `MMCU` endpoint
  (`node_id=263`) and can be flashed unsigned over BLE using
  `tools/mmcu_flash.py` (see [AT32_RADAR_AND_MMCU.md](../at32-radar/AT32_RADAR_AND_MMCU.md)).
- The AT32 SWD pads are the hardware fallback if a broken custom AT32 image
  ever locks out UART5 `MG 0x01` recovery. As with other Cortex-M parts, check
  read protection before doing anything destructive.

## FCC filing `2ALZG-320` — what's public

Public exhibits for `2ALZG-320` include External Photos, **Internal Photos-1**
(exhibit 6054364), **Internal Photos-2** (6054368), Label/Label Location,
Test Reports (including ANT), Test Setup Photos, and User Manual. No schematic
or block diagram is public, but the internal photos clearly show PCB
`E50100178 VER.A`, both MCUs, the 24 GHz patch array, 12 red LEDs, the 1500 mAh
Li-Po pouch, and all labelled test pads.

## Practical guidance

1. **Sealed AT32 tuning:** safe to iterate over BLE using `tools/tune_at32.py`
   and `tools/mmcu_flash.py` (dry-run by default), provided you keep `MG 0x01`
   bootloader entry intact and keep stock `0.112` handy to restore.
2. **Sealed nRF52832 changes:** standard BLE DFU rejects unsigned images.
   Experimental nRF modifications carry one-way brick risk without an SWD
   backup or spare unit.
3. **Opened-case SWD work:** before erasing anything, connect to
   `GND1`/`CLK1`/`DIO1` (nRF52832) and `SWDCLK`/`SWDIO`/`RST`/`GND` (AT32) and
   check read protection. If readable, take a full flash + UICR backup first;
   only then flash custom firmware (`firmware/open_nrf52/` at `0x26000`).
