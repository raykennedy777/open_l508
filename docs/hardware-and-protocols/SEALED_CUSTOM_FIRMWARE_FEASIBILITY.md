# Sealed Magene L508 — Custom Firmware Feasibility Audit

Audit of the intended update paths, MCU/protocol architecture, configuration
capabilities, and firmware engineering options for a **sealed L508** (IPX7
preserved). Based on static analysis of the stock binaries and offline tooling.

Primary sources:

- `decompilation/nrf52/L508.c`, `thumb.txt`, `events.csv`,
  `stock_firmware/nrf52/L508_NRF52832_S313_APP.bin` (nRF52832 app 0.116, base `0x26000`)
- `decompilation/at32/AT32.c`, `thumb.txt`,
  `stock_firmware/at32/dfu_L508_Radar_AT32_M263_V0.112_overseas_online.bin`
  (AT32F403A app 0.112, base `0x08005000`, 133,128 bytes, SHA-256 `60a02bd7…c16a9`)
- Magene Utility 1.9.1 Dart AOT snapshot (`lib/arm64-v8a/libapp.so`,
  `MMCU` state machine `0x7d6fb0`–`0x7d9490`)
- `docs/nrf52-security-and-dfu/PROBE_NOTES.md` (live signed-DFU rejection probe), `docs/hardware-and-protocols/BLE_PROTOCOL.md`,
  `docs/at32-radar/AT32_RADAR_AND_MMCU.md`, `docs/at32-radar/AT32_TUNING_AND_POWER.md`
- Offline helper: `tools/mmcu_offline.py` (packet builders, chunk planner,
  AT32 image safety checks)

---

## 0. Executive verdict

| Goal | Sealed (BLE only)? | Verdict |
|---|---|---|
| Flash **custom nRF52832 firmware** | **No** | Only Nordic Secure DFU exists (signed, ECDSA P-256 enforced — live probe returned `0x05 INVALID_OBJECT`). No UART/USB DFU, no unsigned/dev path, no other boot path in app. Strictly requires physical SWD (`GND1`/`CLK1`/`DIO1`) + opening the shell. |
| Flash **custom AT32F403A (radar DSP) firmware** | **Yes** | nRF `CC03` `Q 0x23`…`Q 0x29` → UART `MG 0x01`…`MG 0x07` is a raw, unencrypted, **unsigned** image stream (only 8-bit additive UART checksums; no signature/hash reaches the bootloader). |
| Full custom control of radar RF + DSP + tracker + idle power | **Yes, via AT32** | Custom AT32 app controls BGT24 `PB4`/`PB5`, DAC/TMR8 FMCW chirp, ADC I/Q capture, 2D FFT/CFAR/tracker, target report shaping over `AT 0xAA`, plus the `W 0x20/0x21/0x23` ↔ `MG 0xAB/0xAC/0xAE` 240-byte BLE tunnel. |
| Custom control of tail-light LEDs, BLE/ANT+ stack, battery/NTC ADC, accelerometer, button, nRF power policy | **No** | All reside in the stock nRF52832 app (SoftDevice S313 + application). Only reachable through existing BLE `W` commands (light modes, brightness, quiet dim, warning masks, sleep timer, telemetry) — not custom code. |
| Practical "max sealed control" | **Hybrid** | Custom AT32 firmware + stock nRF52832 tuned via BLE `8ce5cc01` (`W 0x0D`, `W 0x44`, brightness/intervals, `W 0x0B`, sleep). Covers essentially all **radar tuning** and most **battery-life** levers (~80–90 % of those goals), but not full firmware freedom. |

---

## 1. nRF52832 audit — every update / DFU / boot path

### 1.1 "UART DFU ON/OFF" events (`0x34308`–`0x3431A`) — **NOT a DFU path**

Finding: these are **UI status-LED pattern events**, not a firmware-update or
UART-DFU mechanism.

Evidence:

1. `events.csv` rows 3 and 4 (`UART DFU ON`, `UART DFU OFF`) are entries in the
   `status` event table (`0x200034f0`, 12 descriptors), whose callbacks are
   `0x3431a`/`0x34314` and `0x3430e`/`0x34308`.
2. Those four callbacks (`L508.c` lines 20497–20536) call only
   `FUN_0002f744(0x1b)` / `FUN_0002f750(0x1b)`.
   - `FUN_0002f744(pin)` at `0x2f744`: `_DAT_5000050c = 1 << (pin & 0xff)` →
     nRF GPIO **OUTCLR** (clear P0.27).
   - `FUN_0002f750(pin)` at `0x2f750`: `OUTSET = bit & ~OUT; OUTCLR = bit & OUT`
     → **toggle** P0.27.
   - `0x1b` = **P0.27**, one of three RGB status-LED pins (`0x19,0x1a,0x1b` =
     P0.25/26/27 from the 3-byte table at flash `0x3503c`, also used by
     `bat_critical_callback_14`, `idle_blink`, `power_blink`, `charging`, …).
3. The events are requested by the **AT32 bootloader lifecycle**, not by the
   nRF bootloader:
   - `dispatch_uart_frame` (`0x304fc`) case **`AT 0x01`** calls
     `request_status(3)` = `UART DFU ON` (plus radar/light state reset,
     `0x2CD7C`/`0x2C860`/`0x2D7D4`, `0x2E1FC`).
   - case **`AT 0x07`** calls `request_status(4)` = `UART DFU OFF`.
   - After `MG 01` the AT32 app writes `"TAGM"` at `0x08004800` and resets into
     its bootloader; the bootloader announces itself with `AT 0x01`.
     `AT 0x07` is the AT32 app's reply to `MG 07` (confirm/erase TAGM).
4. There is **no flash-programming or UART-DFU implementation** in the app
   image (`L508.c` contains no NVMC erase/write path for code; the only flash
   writes are FDS settings via `0x2f63c`, record IDs 1–17) and no second
   UART/USB: the sole UARTE0 is wired to the AT32 (`P0.02`/`P0.03`,
   `MRX`/`MTX`), USB-C is charge-only.
5. Even if the (unavailable) Nordic bootloader had a UART-DFU transport on
   those pins, the same ECDSA init-packet enforcement applies (live probe
   `60 04 05` = `INVALID_OBJECT`), so it would not be an unsigned path.

**Verdict:** `UART DFU ON/OFF` = status-LED patterns for the *AT32* radar-MCU
bootloader mode. They are unrelated to nRF52832 firmware programming.

### 1.2 Complete `CC03` (`'Q'`) opcode map (`0x30280` write handler, `0x339e4` timer response builder)

Request layout: `51 <op> <u16_le len> <body…>` (`len` = body length = total−4).
The nRF copies up to `0xFE` bytes of the write into `0x20007320`
(`FUN_00030280`, registered as CC03 write callback via `0x200037e0+4` = `0x30281`).
Responses are notifications built by the timer callback `FUN_000339e4`
(pointer at `0x30274`) from `0x2000741e`: `51 <op> <u16_le len> <echo node3> <status> [data]`.

The dispatch table is the TBB at flash `0x302aa` (opcodes `0x20`–`0x2B`):

| Op | nRF handler | Meaning / nRF action | Notes |
|---|---|---|---|
| `0x20` | `0x302b6` → status 0 | status/battery query | response body 6 bytes: `00 00 00 00 <u16 f1e0>`; `0x2f1e0` = `*(u16*)(0x20003810+4)`; live value `00 f8` |
| `0x21` | `0x302b6` → status 0; response built by `0x33a42` | node directory (9-byte payload: `02 01 00 00 01 ff 01 33 ff` live) | copied from RAM node table |
| `0x22` | `0x302ba`; response by `0x33a5c` | node info: `req[4]==0` → local nRF (node `0x0140`/hw1/fw `0.116`); `req[4]==1` → AT32 from cached `AT 0x00` (`0x303dc`) = node `0x0107`/hw1/fw `0.112` | does not require node selector |
| `0x23` | `0x302c8` | requires `FUN_00030430` (node `01 33 xx`); sets pending request **1** → **`MG 01 07`** (AT32 app erases/writes `"TAGM"` @`0x08004800`, `NVIC_SystemReset` into bootloader) | **this is the Start/Enter-BL step** (see §1.8 correction) |
| `0x24` | `0x302d2` | node check; pending **2** → **`MG 02 07`** (bootloader replies `AT 0x02`) | Ready handshake |
| `0x25` | `0x302dc` → `0x303bc` | node check; parses `req[8]`=flag, `req[13..14]`=total_packets (u16 LE), `req[15..18]`=file_size (u32 LE); pending **3** → **`MG 03 0E`** (big-endian fields) | `req[7]`=fw_type, `req[9..12]` (hw/fw version) are ignored |
| `0x26` | `0x302ec` → `0x30390` | node check; stores `pkt_idx` (LE u16 @req[7..8]) at `0x200067fc+2`, `chunk_len` (LE u16 @req[9..10]) at +0, adds to byte counter +4, copies `0xF0` bytes from req+11 to +8; pending **4** → **`MG 04`** (`idx_be16`, `clen_be16`, data) | no ordering/range validation on nRF |
| `0x27` | `0x302fc` | node check; pending **5** → **`MG 05 07`** | **CRC-16 bytes at req[7..8] are ignored/not forwarded** |
| `0x28` | `0x30306` | node check; pending **6** → **`MG 06 07`** (app replies `AT 0x06`; status byte @AT[4]) | |
| `0x29` | `0x30320` → `0x30380` | node check; stores `maj=req[7]`, `min=req[8]`; pending **7** → **`MG 07 09 <maj> <min>`** | AT32 app erases TAGM, checks version `(0, 0x70)`, replies `AT 0x07` |
| **`0x2A`** | `0x3032c` | **Write FDS record 6**: 24-bit value assembled `req[7]<<16 \| req[9]<<8 \| req[8]` (i.e. payload bytes after node are `[high, low, mid]`); requires `len==6`; calls `FUN_0002d964` (= `fds_record_update` id 6, 4-byte record via `0x2f63c(6, ptr, 4)`). Status 6 if `len != 6`. | value only read back by Q 0x2B; **never referenced by any other app logic** |
| **`0x2B`** | `0x3034a` | **Read FDS record 6**: requires `len==3`; status 0; timer response (`0x33b0a`) calls `FUN_0002d940` (`0x2f5f0(6)` → FDS id 6) and returns 3 data bytes: `[b16..23, b0..7, (val & 0xFF00)!=0]` (body len 11 if status 0) | node bytes ignored (app sends `ff ff ff` broadcast) |

`Q 0x2A`/`Q 0x2B` FDS record 6 — what is it? A single isolated 24-bit persistent
value. Only `0x2d940` (read) and `0x2d964` (write) touch FDS id 6, and those are
called only from the Q 0x2A/0x2B paths (`0x30280` and `0x339e4`). No boot, radar,
or light logic reads it. Its byte layout (`[hi, lo]` plus a "mid byte != 0"
flag) matches a factory/production or activation code consumed by Magene
Utility; functionally it is just an inert 24-bit BLE-writable setting and **has
no role in firmware update or boot**.

### 1.3 Complete `CC02` (`'W'`) opcode map (`0x2c650`, `0x2e33c`)

The W dispatcher (jump tables at `0x2c67a` and `0x2e38c`) handles **only**:

- `0x00`–`0x14` (FDS records 1–17 / radar snapshot / ANT+ stream / soft reset /
  accel / NTC / light test): all already documented in `BLE_PROTOCOL.md`
  (`0x00/01` sleep timeout, `0x02/03` mode mask, `0x04–07` flash/pulse periods,
  `0x08` live snapshot, `0x09` ANT+ stream, `0x0A–0x0F` light mode/brightness,
  `0x10` accel, `0x11` NTC, `0x12` status event 2, `0x13` AIRCR `SYSRESETREQ`
  soft reset `0x05FA0004`, `0x14` light test override)
- `0x20`–`0x23`: 240-byte AT32 tunnel (`0x20`→`MG AB`, `0x21`→`MG AC`,
  `0x22`→`MG AD`, `0x23`→`MG AE`); `0x20`/`0x23` require payload ≥ 0xF2, else
  status 5; each sets pending request and calls `FUN_0002e66c(4)` (ensures
  radar power P0.11 enabled + update mode)
- `0x40`–`0x45`: flashing/pulse/rotation peak-valley, rotation step, quiet
  brightness multiplier, quick-flash brightness (FDS 12–17)
- `0x55`: **read-only** UICR `CUSTOMER[2]` (`0x10001088`, lower 16 bits)
- everything else → status 6 (unknown opcode)

No other configuration/power/update opcode exists. There is **no W command that
writes flash code** (only FDS settings records via `0x2f63c`).

### 1.4 Complete `AT` frame dispatch (`0x304fc`) — radar → nRF

Frame: `'A' 'T' <type> <len> <seq> <payload[len−8]> <checksum> '\r' '\n'`;
`checksum = sum(bytes 0..len−4)`. Dispatch switch on `<type>`:

| Type | Handler | Effect |
|---|---|---|
| `0x00` | `0x30360` | copies 10 bytes (from offset 5) of AT32 node info into `0x200067f0`; used to answer `Q 0x22` node 1 |
| `0x01` | `0x2cd7c`, `0x2c860`, `0x2d7d4`, enqueue 9, `request_status(3)` = "UART DFU ON", `FUN_0003020c(0)`, `0x2e1fc` | **AT32 bootloader running**; ack pending MG 01 (transaction expected type 1) |
| `0x02`–`0x05` | `FUN_0003020c(0)` | unconditional success acks for MG 02..MG 05 (status byte ignored) |
| `0x06` | `FUN_0003020c(byte@4)` | app update-result status for MG 06 (status byte = AT[4]) |
| `0x07` | `FUN_0003020c(byte@4)`, `request_status(4)` = "UART DFU OFF", enqueue 10 | app confirm ack for MG 07 |
| `0xAA` | `handle_target_frame` (`0x2e88c`) | target report: 80 bytes payload from offset 5: 4 B header, `u8 count` @+4, up to 8 × (`f32 range_m`, `f32 closing_speed_mps`) from +8 |
| `0xAB` | `FUN_0002e2a0(0,0)` + enqueue `0x0B` | ACK for W 0x20 (`MG AB` write) |
| `0xAC` | `FUN_0002e2a0(0, frame+4, 0xF0)` | 240-byte readback → W 0x21 response |
| `0xAD` | `FUN_0002e2a0(0,0)` + enqueue `0x0C` | ACK for W 0x22 (`MG AD`) |
| `0xAE` | `FUN_0002e2a0(0,0)` | ACK for W 0x23 (`MG AE`) |
| anything else (`0x08`–`0xA9`, `0xAF`–`0xFF`) | returns `0xFF` | ignored |

### 1.5 Complete `MG` command set (nRF → AT32)

`send_pending_request` (`0x30478`, TBB `0x3048c`) maps pending id → MG builder:
`0`→`MG 00 07`, `1`→`MG 01 07`, `2`→`MG 02 07`, `3`→`MG 03 0E`, `4`→`MG 04`,
`5`→`MG 05 07`, `6`→`MG 06 07`, `7`→`MG 07 09 <maj> <min>`,
`0xAB`→`MG AB F7`+240 B, `0xAC`→`MG AC 07`, `0xAD`→`MG AD 07`,
`0xAE`→`MG AE F7`+240 B. All frames are `'M' 'G' <cmd> <len> <payload…> <sum> '\r' '\n'`.

AT32 app v0.112 dispatcher (`0x0800e044`, TBB `0x0800e13e`):

- `MG 00` → `AT 0x00` (18-byte node identity: `node_id=0x0107`, hw 1, fw 0.112)
- `MG 01` → `0x0800e1f6`: flash-erase page `0x08004800`, program word
  `0x4D474154` (`"TAGM"`), verify readback; if OK → `AIRCR = 0x05FA0004`
  (`SYSRESETREQ`); if write fails → sends `AT 0x01 08 01 00 <sum>` error frame
- `MG 02` → `AT 0x02 08 00 <sum> \r\n` (ready)
- `MG 03`, `MG 04`, `MG 05` → **not handled by the app** (return silently) —
  these are handled by the AT32 bootloader at `0x08000000` (binary not in our
  possession)
- `MG 06` → `AT 0x06 08 00 <sum> \r\n`
- `MG 07` → `0x0800e266`: flash-erase `0x08004800` (clears TAGM); compares
  `<maj>,<min>` from MG frame bytes 4/5 against `(0, 0x70)`; replies
  `AT 0x07 08 <status> <sum> \r\n` (status 0 only if match)
- `MG AB` → copies 240 B into mode-1 self-test config buffer (`0x0800dc58`)
- `MG AC` → sets readback flag (`0x0800dc90`)
- `MG AD` → exits mode 1 (`0x0800dc80`), replies `AT 0xAD`
- `MG AE` → replies `AT 0xAE` and **ignores the 240-byte payload** in v0.112
  (reserved/unused; still a valid BLE→AT32 240-byte downlink only if you
  replace the app)

### 1.6 Boot / reset paths in the nRF app, and other update modes

- `W 0x13` → `AIRCR = 0x05FA0004` (`SYSRESETREQ`), no GPREGRET (plain reboot).
- BLE `FE59` buttonless characteristic (`8ec90003-…`): handler `0x2a198` /
  `0x2a180` → SVC clears GPREGRET and sets **`0xB1`**, then resets → Nordic
  Secure DFU bootloader (live-verified: it advertises as `L508-XXXXX` with
  `FE59` `8ec90001`/`8ec90002`). The bootloader enforces ECDSA P-256:
  a 137-byte rejecting init packet returned **`60 04 05`**
  (`NRF_DFU_RES_CODE_INVALID_OBJECT`) before any erase (`PROBE_NOTES.md`).
- No other boot/update path: no USB data, no UART DFU code, no second UART, no
  flash-write path in the app, no test-mode command in `W`/`Q`/`MG`/`AT`.
- The app has **no stock copies** of SoftDevice S313, Secure bootloader, or
  bootloader settings; only app 0.116 (and its `.dat`) is held.

### 1.7 Definitive verdict on nRF52832 sealed custom firmware

**There is no legitimate/intended sealed path to flash custom nRF52832
firmware.** The only update channel is Nordic Secure DFU over BLE `FE59`, which
rejects unsigned/foreign app images with `INVALID_OBJECT` (verified live). The
`UART DFU ON/OFF` events are status-LED UI patterns for the AT32's bootloader.
Custom nRF52832 firmware **strictly requires physical SWD** (`GND1`/`CLK1`/`DIO1`)
and opening the IPX7 shell — plus a full backup (APPROTECT state unknown; if
enabled, mass erase would wipe S313/bootloader/settings for which no stock
images are held).

### 1.8 Corrections to earlier project docs

1. **`Q 0x23` and `Q 0x24` were swapped** in `BLE_PROTOCOL.md` /
   `AT32_RADAR_AND_MMCU.md` / `AT32_TUNING_AND_POWER.md`:
   - `Q 0x23` → pending 1 → **`MG 01 07`** = *Start / Enter bootloader*
     (AT32 writes `"TAGM"`, resets; AT32 bootloader replies `AT 0x01`).
   - `Q 0x24` → pending 2 → **`MG 02 07`** = *Ready handshake* (replies `AT 0x02`).
   Confirmed by nRF TBB `0x302aa` / pending table `0x3048c` / AT32 handlers
   `0x0800e1f6` (`MG 01`) vs `0x0800e242` (`MG 02`), and by the Dart app
   sending Q 0x23 before Q 0x24 in the state machine (`0x7d6ce0` then `0x7d6e64`).
2. **`UART DFU ON/OFF` are not a DFU mechanism** (see §1.1) — they are RGB
   status-LED events on P0.27 requested by `AT 0x01` / `AT 0x07`.
3. `AT 0x02`–`AT 0x05` are treated as **unconditional success** by the nRF
   (`FUN_0003020c(0)`); only `AT 0x06` and `AT 0x07` carry a status byte from
   the AT32 app.
4. `W 0x23` → `MG AE` is **acknowledged but ignored** by AT32 v0.112 (not a
   second config channel unless custom AT32 firmware implements it).
5. `AT 0x01` is emitted by the AT32 **bootloader** when it starts DFU mode (and
   by the app only on a `"TAGM"` write failure).

---

## 2. AT32F403A sealed custom firmware feasibility & `MMCU` verification

### 2.1 Verified wire protocol (nRF `L508.c` + Dart `libapp.so`)

Node selector for `Q 0x23`–`Q 0x29`: **`01 33 00`** (nRF `FUN_00030430` checks
`req[4]==0x01`, `req[5]==0x33`). `Q 0x2A/0x2B` do not check node bytes
(the app sends `ff ff ff`).

Handshake: the nRF keeps a single "pending request" byte
(`0x20003816`; set by `FUN_00030464`, cleared after sending) whose value equals
the expected **AT reply type**:
pending 1↔AT 0x01, 2↔AT 0x02, 3↔AT 0x03, 4↔AT 0x04, 5↔AT 0x05, 6↔AT 0x06,
7↔AT 0x07. When an AT frame of that type arrives, `dispatch_uart_frame` calls
`FUN_0003020c(status)` which stores the status and starts the 16-tick timer that
runs `FUN_000339e4` to notify the CC03 response. nRF also starts a 5 s timer
(0x28000 RTC ticks @32768 Hz) per transaction.

| Step | BLE `CC03` request (exact) | nRF → AT32 | AT32 reply | AT32 action |
|---|---|---|---|---|
| 1 | **`Q 0x23`** (12 B): `51 23 08 00 01 33 00 <5 bytes>` | `MG 01 07` | `AT 0x01` (from bootloader) | app erases page `0x08004800`, writes `4D474154` "TAGM", verifies, `SYSRESETREQ` → bootloader; bootloader announces `AT 0x01` |
| 2 | **`Q 0x24`** (7 B): `51 24 03 00 01 33 00` | `MG 02 07` | `AT 0x02 08 00 <sum> 0D 0A` | bootloader ready |
| 3 | **`Q 0x25`** (19 B): `51 25 0F 00 01 33 00 <fw_type> <flag> <hw> <maj> <minor_le16> <total_packets_le16> <file_size_le32>` | `MG 03 0E <flag> <packets_be16> <size_be32> <sum> 0D 0A` | `AT 0x03` | bootloader accepts info (only `flag=0`, `total_packets`, `file_size` sent) |
| 4 | **`Q 0x26`** (11+chunk B): `51 26 <len_le16=7+chunk> 01 33 00 <pkt_idx_le16> <chunk_len_le16> <chunk>` | `MG 04 <len=chunk+11> <idx_be16> <clen_be16> <chunk> <sum> 0D 0A` | `AT 0x04` | bootloader writes chunk |
| 5 | **`Q 0x27`** (9 B): `51 27 05 00 01 33 00 <crc16_ibm_le16>` | `MG 05 07` | `AT 0x05` | bootloader finalises & boots `0x08005000` (CRC-16 **not** forwarded) |
| 6 | **`Q 0x28`** (7 B): `51 28 03 00 01 33 00` | `MG 06 07` | `AT 0x06 08 <status> <sum> 0D 0A` | app replies update result; nRF returns `status=AT[4]` |
| 7 | **`Q 0x29`** (10 B): `51 29 06 00 01 33 00 <maj> <min> <pad>` | `MG 07 09 <maj> <min> <sum> 0D 0A` | `AT 0x07 08 <status> <sum> 0D 0A` | app erases `"TAGM"` page, checks `(maj,min)==(0,0x70)`; status 0 only if match |

Details:

- **Chunk sizing (Dart `0x7d7018`–`0x7d7098`):**
  `chunk_size = min(240, floor((W − 11) / 4) * 4)` where `W` is the BLE write
  payload budget (`ATT_MTU − 3`; the Dart value loaded at `0x7d6bc4`). The
  complete Q 0x26 frame is exactly `11 + chunk_size` bytes, so it always fits
  one write. `total_packets = ceil(file_size / chunk_size)` (u16).
  With MTU 247 → `chunk=232`, 574 packets for stock 133,128 B; with MTU 517 →
  capped 240 → 555 packets.
- **`Q 0x26` `pkt_idx` is 1-based** — Dart loop counter `i=0..N−1` sends
  `i + 1` (`0x7d7470: add x11, x10, #1` → stored `[x29,#-0x58]` → arg x3 at
  `0x7d75c8` → `0x7d84dc`): packet 1 covers bytes `[0, chunk)`, packet `k`
  covers `[(k−1)·chunk, min(k·chunk, file_size))`. The last packet is shorter
  (`chunk_len` = remaining bytes in the second u16).
- **CRC-16/IBM** (reflected poly 0x8005→0xA001, init 0x0000; Dart `0x7d8fbc`):
  computed over the entire file and put in Q 0x27 bytes 7–8; **the nRF drops
  it** (`MG 05 07` is 7 bytes). No integrity check beyond per-frame 8-bit
  additive UART checksum.
- **Timeouts / retries:** Dart awaits a CC03 notification after every Q step
  with timeout constant `0x2710` (10 s; final Q 0x29 uses `0x4e20` = 20 s) and
  aborts on `status != 0` or timeout — **there is no retry** in the official
  app and no automatic retransmission on the nRF side. The nRF transaction timer
  is 5 s. `Q 0x26` responses come only after the AT32/bootloader `AT 0x04` ack.
  For our own tooling: wait for a response per packet, and on failure restart
  cleanly from Q 0x23 (or Q 0x24 if already in the bootloader) — do **not**
  assume the hidden AT32 bootloader accepts duplicate/out-of-order `pkt_idx`
  until a stock-to-stock test proves it.
- **Q 0x23 5 trailing bytes** are informational and ignored by the nRF; zeros
  are acceptable (`tools/mmcu_offline.py`).
- **Q 0x25** fields `fw_type/hw/maj/minor` are ignored by the nRF; only
  `flag=0` (raw `.bin`), `total_packets`, `file_size` reach the bootloader.
- `Q 0x29` `<maj>,<min>` must equal the version the running AT32 app expects:
  stock 0.112 compares against `(0, 0x70)`; a custom image should either report
  `0.112` (or patch that check) so confirm returns status 0.

### 2.2 What custom AT32 firmware can and cannot control

**Custom AT32 app can fully control:**

- BGT24 front end: `PB4` (TX/RF enable), `PB5` (baseband/power enable) —
  `0x0800d8c4/d8d4/d8e4/d8f4`; RF on/off duty cycle per frame.
- FMCW chirp: `TMR8` → `DMA2_Ch3` → `DAC` VTUNE ramp (`0x08007a34`–`0x08007a4c`;
  stock 0.60→1.19 V "0.7" mode, idle 1.30 V, alt "2.0" 2.60 V) — bandwidth,
  sweep shape, chirp count/rate, frame geometry (stock 128 chirps × 164 ADC
  samples, 34 settling samples skipped → 64 range × 128 Doppler bins).
- I/Q acquisition: `ADC1`+`ADC2` via `DMA1_Ch1` (`0x08008638`), windowing,
  2D FFT, CFAR (16 dB, immediate at `0x08007ada`; the `3.0f` at `0x200000f8` is replaced at run time), clutter
  map, Doppler/range processing.
- Detection/tracker/filters (`0x08010770`): short-range TTC/SNR tiers
  (22.5/25.0/26.5, 6.5/5.0/4.0 s, 52 m), far clutter gates (100/110/130 m),
  closing-speed and duplicate suppression, motorbike sensitivity — everything
  deciding which targets are reported.
- Target-report shaping: AT 0xAA frame (`0x0800dcb0`) is built by the AT32 with
  its own one-target "hold/decay" injection (range −0.125 m/frame, speed 1.0f)
  before sending; a custom app can emit any count/range/speed/seq/frames it
  wants — including working around nRF-side target-hold/expiry quirks, the
  13-empty-report expiry, or sending synthetic/held targets.
- Power management: stock only runs 30 × 1 ms `WFI` at 240 MHz between frames
  (`0x0800dcb0` loop, constant `0x1e` at 0x0800deac) and runs 8.0 Hz
  continuously. Custom app can adapt frame rate on empty roads (e.g. 3–5 Hz
  idle, instant high rate on first detection), gate `PB4`/`PB5`, scale PLL /
  use Sleep/Stop with SysTick/RTC/UART5 wake (must keep UART5 RX wake working).
- Custom BLE↔AT32 tunnel: the 240-byte `W 0x20`→`MG AB` and `W 0x23`→`MG AE`
  channels plus readback `W 0x21`↔`AT 0xAC` (240 B) can be repurposed as custom
  configuration/telemetry pipes (subject to the stock nRF bridge, which only
  routes these exact opcodes). `MG 0xAB` also drives the stock Mode 1 RF
  self-test; `MG 0xAE` is currently ignored, so it is a free 240-byte downlink
  if you replace the app (and keep the nRF bridge).
- Must keep in custom AT32: `UART5` 115200 init + MG parser early in boot,
  `MG 01` (`TAGM` write + reset), `MG 00`, `MG 02`, `MG 06`, `MG 07` replies so
  stock nRF update/confirm and recovery keep working.

**Custom AT32 app cannot control (all on nRF52832 + SoftDevice S313):**

- Tail-light LEDs: 4-channel PWM0 on `P0.16`–`P0.19`, 7 light modes, brightness,
  flash/pulse/rotation timings, warning flash mode 8, brake-light mode 9,
  quiet dimming (`W 0x44`) — nRF-side.
- Battery / power: battery ADC `P0.28` (SAADC AIN4, +5 % display shift),
  NTC `P0.30`, charge control `P0.22`/`P0.31`, auto-sleep timeout (`W 0x00/01`),
  power-off logic, `P0.11` radar power/reset control (the nRF can hard-reset the
  AT32), `VDD`/UI policy.
- Accelerometer (I²C `0x6C` TWIM0 on `P0.07/0.08`), brake detection.
- User button `P0.20` and its event handlers.
- BLE stack & GATT (`8ce5cc01`), ANT+ Bike Radar pages, BLE settings/FDS
  records, DIS/battery/name, DFU bootloader, warning-counter logic (stock bug
  at `0x2ddbc`), target-history filtering/projection in the nRF app.
- Note: nRF's radar freshness watchdog (`0x2e9a4`) checks the last report
  vs. current and, at 30 unchanged checks, clears state and pulses `P0.11` low
  for 64 ms (hard-resets the AT32) in one operating state. Keep AT 0xAA frames
  flowing with changing content (idle ≥ ~3–5 Hz is comfortable); a custom
  AT32 that stops sending will be reset by the nRF.

### 2.3 Bricking / recovery risk of flashing AT32 over BLE `MMCU` (no SWD backup)

What is known:

- The AT32 **bootloader** (`0x08000000`–`0x080047FF`, 18 KB, plus magic page
  `0x08004800`–`0x08004FFF`) is **not** in the stock `.bin` (app only, at
  `0x08005000`) and is never written by MMCU — the bootloader implements
  `MG 03/04/05` and writes the app region.
- The image is unsigned/unencrypted, only per-frame 8-bit additive UART
  checksums, no signature/hash; MG 03 carries only `flag`, `total_packets`,
  `file_size`; MG 05 carries no CRC.
- `"TAGM"` (`0x4D474154`) at `0x08004800`: AT32 app `MG 01` erases the page,
  writes TAGM, verifies readback, then `SYSRESETREQ`; the bootloader uses this
  page to stay in DFU mode instead of jumping to the app. AT32 app `MG 07`
  erases it after the new app boots and verifies version.
- **Unknowns (bootloader binary not available):** exact `MG 03/04/05` handling,
  whether a bad image/payload length is rejected, whether `MG 05` clears TAGM
  before the new app runs, and how duplicate/out-of-order `pkt_idx` is handled.

Risk matrix:

| What you flash | Failure mode | Recovery sealed? |
|---|---|---|
| Stock 0.112 → stock 0.112 (test round-trip) | should be zero (same bytes) | BLE recoverable (same path) |
| Constant-only patched AT32 (e.g. `tools/tune_at32.py`: sleep byte, float thresholds) | execution path/vector table/UART5/MG handlers identical; only a few bytes differ | Practical risk ~0; if something misbehaves, re-run Q 0x23→0x29 with stock `.bin` (Q 0x23/MG 01 still intact) |
| Full custom AT32 build | if it crashes before UART5 init or breaks `MG 01`/`MG 07` | **Bricks radar over BLE** unless (a) `"TAGM"` is still set in `0x08004800` so the bootloader stays in DFU mode at next power-up (then re-drive `Q 0x24`→`Q 0x29` directly, skipping Q 0x23), or (b) `MG 07` was never sent so the confirm step never cleared TAGM. If TAGM got cleared and the app is dead → only SWD (`SWDCLK/SWDIO/RST/GND`) after opening the case. |
| Power loss mid-flash | TAGM was set by MG 01 and no app has run to erase it → bootloader stays in DFU on next power-up | Excellent: re-drive Q 0x24…Q 0x29 (or full Q 0x23…Q 0x29 flow) over BLE |
| AT32 SWD unlock | unknown RDP state; if RDP enabled, mass erase wipes the AT32 bootloader too (not held anywhere) | Then you must flash full custom code at `0x08000000` via SWD — no stock AT32 bootloader image to restore; still leaves nRF MMCU path gone unless you re-implement it. Avoid unless opening the case. |

**Mandatory safeguards (sealed AT32 work):**

1. **Do a stock-to-stock MMCU reflash first** (same 133,128-byte stock `.bin`):
   validates our Q 0x23→Q 0x29 implementation, chunking, ack/timeout handling,
   that the bootloader accepts the stock image, and that the radar returns to
   normal reporting/version. Use `tools/mmcu_offline.py plan` to generate exact
   frames; write the BLE write flash tool only after that plan is reviewed.
2. **Start with constant-only patches** (`tools/tune_at32.py` already patches
   verified slots only: sleep immediate `0x08eac` [flash `0x0800deac`], float
   thresholds at `0x08010bcc`–`0x08010be0`) — identical code/vector/UART5/MG
   handlers, reversible.
3. **Never change the vector table, entry code, UART5 init, or MG 00/01/02/06/07
   handlers**; keep `0x0800e1f6` MG 01 TAGM-write path byte-identical in
   place; keep image size ≤ 133,128 bytes (keep layout at `0x08005000`).
   `tools/mmcu_offline.py inspect-at32` checks: SP/Reset vector, `0x08004800`
   pointer, TAGM/AIRCR/SYSRESETREQ literals, MG 01 handler entry, AT 0x02/06/07
   literals and version string. Run it before every flash.
4. **After any full custom build, first flash a "stock + identifiable version"
   image** (e.g. change node descriptor version bytes only) and confirm via
   `Q 0x22` that it boots and answers; then iterate. Always keep stock `.bin`
   and a known-good patched `.bin` ready.
5. **Keep UART5 + MG parsing at the very start of `main()`**, before risky init;
   add a watchdog/hardfault→reset; never disable the UART5 RX path.
6. **Test with a method that can recover from the bootloader:** if a flash
   finishes but the new app doesn't answer `AT 0x06`/`AT 0x07`, do **not**
   power-cycle blindly expecting TAGM to remain; if the bootloader cleared
   TAGM on MG 05, power-cycle selects the dead app → only SWD. Perform first
   trials while `"TAGM"` state can still be re-entered over BLE.
7. Avoid relying on undetected UART errors (8-bit checksum alone): verify after
   boot by version readback and behavior; re-flash on anomaly.

### 2.4 Hybrid sealed architecture vs one-time SWD open

**Hybrid "sealed max-control"** = patched/custom **AT32F403A** firmware
flashed over the unsigned `MMCU` BLE path + stock nRF52832 tuned over BLE
`8ce5cc01` (`W 0x0D` fixing warning suppression, `W 0x44` quiet dimming,
brightness/intervals, `W 0x0B` radar per mode, `W 0x00/01` sleep, `W 0x08/0x09`
telemetry, `W 0x20–0x23` ↔ AT32 tunnel).

- Meets the **radar-tuning** goal almost completely: RF power, chirp/waveform,
  CFAR, tracker thresholds, motorbike sensitivity, adaptive idle frame rate,
  target shaping, custom 240-byte config/telemetry channel.
- Meets **most battery-life** goals that live in the radar front end/DSP
  (adaptive frame rate + RF gating + sleep) and in the LEDs via stock BLE
  settings (quiet dim, mode brightness, flash periods, disable radar in light
  modes, sleep timeout).
- Does **not** give: custom LED patterns/curves, custom BLE/ANT+ protocol or
  services, removal of nRF target projection/hold behavior (AT32 can shape
  inputs to mitigate), fixing nRF-side battery +5 % artifact, custom
  accelerometer/brake/button logic, nRF deep-sleep/power optimization, or
  replacing SoftDevice/bootloader. Estimated **~80–90 %** of radar-tuning +
  battery-life goals; much less for "full custom firmware" in the generic
  sense.
- Risk: low if staged (stock round-trip → constant-only patches → minimal custom
  app that keeps MG handlers). Fully sealed (IPX7 untouched).

**One-time SWD open + custom Nordic bootloader/app:**

- Requires breaking the bonded/welded shell (destroys IPX7) to reach
  `GND1`/`CLK1`/`DIO1`; check APPROTECT first. If disabled: back up full 512 KB
  + UICR, then replace app at `0x26000` (keep S313+bootloader) or write own
  bootloader+app. If APPROTECT enabled: mass erase wipes S313/bootloader/
  settings for which we hold no stock copies → must obtain/rebuild them;
  not safe today.
- Gives full control: LEDs, BLE/ANT+ (with SoftDevice S313 or own stack), power
  management, sensors, custom telemetry, bootloader policy; can also drive the
  AT32 over UART/MMCU from custom nRF firmware.
- Cost/risk: permanent IPX7 loss, APPROTECT unknown, no stock recovery images,
  high effort; only worth it if true full-device custom firmware is required.

**Recommendation:** if the priority is maximizing radar performance and
battery life on a sealed unit, do the **staged AT32 path** (constant-only
patches first, then custom AT32 app retaining the MG handlers, with all
safeguards in §2.3); keep the nRF stock and tune it via BLE. Only open the shell
if you accept IPX7 loss and need features that physically live on the nRF52832.

---

## 3. Offline helper added

`tools/mmcu_offline.py` (pure offline, no `bleak`/device I/O):

```sh
# verify an AT32 image preserves all sealed-recovery invariants
.venv/bin/python tools/mmcu_offline.py inspect-at32 [image.bin]

# show chunking + exact Q 0x23..Q 0x29 frames for stock or patched image
.venv/bin/python tools/mmcu_offline.py plan --mtu 247 --check-at32
```

It encodes:

- `q23_start`, `q24_ready`, `q25_file_info`, `q26_file_data` (1-based idx),
  `q27_file_done`, `q28_update_result`, `q29_end`
- `chunk_size_for_mtu(mtu)` = `min(240, ((mtu-3-11)//4)*4)`,
  `split_packets()` (1-based), `crc16_ibm()` (matches Dart `0x7d8fbc`)
- `parse_q_response()` for CC03 notifications
  (`51 <op> <u16_le len> <echo node3> <status> [data]`)
- `check_at32_image()` safety checks (vectors, `0x08004800` pointer, TAGM/AIRCR
  literals, MG 01 entry, AT 0x02/06/07 literals, version string)

---

## 4. Address quick-reference

nRF52832 app 0.116 (base `0x26000`):

| Item | Address |
|---|---|
| `uart_dfu_*` status callbacks | `0x34308`, `0x3430e`, `0x34314`, `0x3431a` |
| GPIO helpers (OUTCLR / toggle) | `0x2f744`, `0x2f750`; pin `0x1b`=P0.27, table `0x3503c`=P0.25/26/27 |
| CC03 write handler / Q dispatch | `0x30280`, TBB `0x302aa` |
| CC03 response builder (timer cb) | `0x339e4`, TBB `0x33a26` |
| Q 0x2A / Q 0x2B handlers | `0x3032c`, `0x3034a`; FDS rec 6 read/write `0x2d940`/`0x2d964` (accessors `0x2f5f0`/`0x2f63c`) |
| Node selector check | `0x30430` (requires `req[4]=1`, `req[5]=0x33`) |
| Pending-id set / MG table | `0x30464`; `0x30478` TBB `0x3048c` |
| AT frame dispatch | `0x304fc` |
| MG frame builders | `0x2fe78`(00), `0x2fea8`(01), `0x2fee8`(02), `0x2ffc8`(03), `0x2ff48`(04), `0x2ff18`(05), `0x3004c`(06), `0x3007c`(07), `0x3010c`(AB/AD), `0x30180`(AC), `0x300c0`(AE) |
| W handler(s) | `0x2c650`, `0x2e33c` (tables `0x2c67a`, `0x2e38c`) |
| FE59 buttonless → GPREGRET 0xB1 + reset | `0x2a180` (called from `0x2a198` on FE59 opcode `0x53`) |
| Freshness watchdog / P0.11 reset | `0x2e9a4` (30 unchanged checks; pulses P0.11 low 64 ms) |
| MMCU update mode / radar power | `0x2e66c(4)`; P0.11 bit via `0x50000508/0x5000050c` |

AT32F403A app 0.112 (file offset = flash addr − `0x08005000`):

| Item | Flash addr | File offset |
|---|---|---|
| Vector table | `0x08005000` | `0x00000` |
| Node descriptor (node 263/hw1/fw 0x70) | `0x08011de0` | `0x0cde0` |
| Version string `HW--V1.0APP-V0.9BOOT-0.9ea64fb9` | `0x08011e5a` | `0x0ce5a` |
| MG 01 handler (TAGM + reset) | `0x0800e1f6` | `0x091f6` |
| `"TAGM"` literal / AIRCR / SYSRESETREQ | `0x0800e300` / `0x0800e304` / `0x0800e308` | `0x09300`… |
| `0x08004800` page pointer literal | `0x0800e2f0` | `0x092f0` |
| MG 07 confirm handler (erase TAGM, version check) | `0x0800e266` | `0x09266` |
| AT 0xAA frame builder + 30 ms WFI loop | `0x0800dcb0` (sleep imm `0x0800deac`) | `0x08cb0` / `0x08eac` |
| Tunable thresholds (TTC range, SNR tiers, clutter) | `0x08010bcc`–`0x08010be0` | `0x0bbcc`–`0x0bbe0` |
| Mode 1 self-test (`MG AB/AC/AD`) | `0x0800dc58`, `0x0800dc90`, `0x0800dc80` | `0x08c58`… |

---

## 5. Follow-up audit after the "sealed custom firmware" claim

A colleague reportedly got "custom firmware onto a sealed unit". Re-audit of the
nRF52832 image (0.116), the Magene APK and the FCC photos found **no missed
legitimate nRF52832 update path**. What the re-audit did establish:

### 5.1 Second-pass nRF52832 checks

| Check | Result |
|---|---|
| Complete GATT service list (SDK `sd_ble_gatts_service_add` call sites `0x2a232`, `0x2a45c`, `0x2a8de`, `0x29faa`) | Only **4 services**: Battery `0x180F` (0x2A19), DIS `0x180A` (0x2A23/24/25/26/27/28/29/2A/50), Magene `8ce5cc01` (`cc02/cc03/cc04` only), Nordic **unbonded** Buttonless DFU `FE59` (`8EC90003` only — UUID value `0x0003` set at `0x2a1a6`). No hidden/extra characteristics, no NUS/UART service. |
| Bootloader/DFU entry code | Only `FUN_0002a154`/`FUN_0002a180` (SVC `0x3D`/`0x3C` → `GPREGRET0 = 0xB1` + reset), reachable only via `FE59` opcode 0x01. The only `svc 0x3c/0x3d` occurrences in the whole image are at `0x2a15c`/`0x2a164`. `FE59` opcode 0x02 is standard `SET_ADV_NAME` (20-byte name only; compare SDK `ble_dfu_unbonded.c`). |
| Nordic DFU SDK source (`nrf_dfu_validation.c:318`) | `signature_required()`: `APPLICATION` (and `SOFTDEVICE` when applicable) → `NRF_DFU_REQUIRE_SIGNED_APP_UPDATE`; **`BOOTLOADER`, `EXTERNAL_APPLICATION` always require signature**. All firmware types therefore require ECDSA P-256 with Magene's key. `prevalidate()` runs the signature check before `nrf_dfu_ver_validation_check()`, matching the live `60 04 05` probe. |
| Flash / NVMC writes in app | Only (a) FDS settings records 1–17 via `0x2f63c` (same settings as `W` opcodes) and (b) the standard SDK `system_init` (`0x26dd4` → NVMC) programming `UICR.PSELRESET[0..1] = 0x15` when unset (reset-pin-to-GPIO config, `0x270c2`–`0x27120`). Neither touches code/bootloader/settings pages. **No firmware-code write path and no BLE command that writes flash code.** |
| Other boot/reset paths | `W 0x13` AIRCR reset (`0x2c858` region), `AT 0x01`/`AT 0x07` only drive status LEDs (`0x34308`–`0x3431a` on P0.27 RGB LED), no GPREGRET write from AT frames. No UART/USB DFU implementation. |
| Strings in app image | Only the 21 event labels (`UART DFU ON/OFF`, `RADAR DANGER`, …), `Qingdao Magene Intelligence Technology Co., Ltd`, and protocol version `"0x50"`. No hidden "factory"/"OTA"/"debug" mode string. |
| Physical access (FCC `2ALZG-320` internal photos) | Two-piece plastic housing (glued/welded), battery glued in, USB-C cut-out only. All SWD pads (`GND1/CLK1/DIO1`, `SWDCLK/SWDIO/RST/GND`) are on the internal PCB back; nothing is externally accessible. Opening/resealing is the only physical route. |
| `stock_firmware` / API images | Only nRF app `.bin/.dat` 0.100/0.116 (signed DFU) and AT32 app 0.112 (unsigned MMCU) exist publicly; no bootloader/SoftDevice/signing key. |

### 5.2 So how can "custom firmware on a sealed unit" be true?

Ranked by plausibility and by what the evidence supports:

1. **Custom firmware on the AT32F403A radar MCU (confirmed possible, sealed).**
   The AT32 app image is raw/unsigned and flashed over BLE `CC03` `Q 0x23`–`Q 0x29`
   → `MG 0x01`–`MG 0x07` (see §2). Nothing needs to be opened and no exploit is
   involved. This is by far the most likely explanation: a modified AT32 image
   (constant patches, custom DSP/tracker, custom frame shape, or a full clean-room
   AT32 app) changes radar behaviour, warning-light triggering (via `AT 0xAA`
   frames), idle power, and can even expose a custom 240-byte config/telemetry
   channel via `W 0x20/W 0x21/W 0x23` ↔ `MG AB/AC/AE`. Everything needed for
   this is in this repo (`tools/tune_at32.py`, `tools/mmcu_offline.py`, §2).
2. **A Magene-signed nRF52832 image** (beta/development build or leaked/signing
   access). The bootloader would accept it because the signature is valid; that
   is not reproducible without Magene's private key.
3. **The unit was opened (and possibly re-sealed) for SWD** — APPROTECT state
   unknown; flashing custom app at `0x26000` (or full reflash) then glueing the
   shell back would look "sealed". If the friend's demo showed a changed **nRF**
   behaviour that the AT32 cannot touch (BLE service/name, LED patterns not
   reachable via `W`, battery/accel/button, ANT+ details), this is the likely
   route — or they resealed it.
4. **An exploit / fault injection** (memory corruption via BLE or via a custom
   AT32 sending crafted `AT` frames to the nRF UART, or nRF APPROTECT glitching).
   Out of scope for this project per the brief (no memory-corruption/signature-
   bypass exploits); would also be inconsistent with "legitimate/intended".

### 5.3 How to tell which one it was (cheap, offline/no hardware)

- Ask for the firmware artifact: ~133 KB raw `.bin` starting with
  `SP=0x20026fd8 / Reset=0x0800531d` → AT32 app; ~63 KB `.bin` at base
  `0x26000` → nRF app; `.dat`/`.zip` → nRF DFU package.
- Ask how it was flashed: Magene Utility "MMCU" flow / custom BLE `Q 0x25/0x26`
  traffic → AT32; Nordic DFU / `FE59` → nRF; SWD pads/pogo → physical.
- Observable signatures: `Q 0x22` node 1 (AT32 `fw`, normally `0.112`) vs
  node 0 (nRF `fw`, `0.116`); AT32 changes do not change BLE name/services/DIS.
- If they changed nRF behaviour visible only via GATT (new service, changed DIS
  model/name, changed battery/accel/button logic), then it is nRF firmware —
  which requires signed DFU, opened SWD, or an exploit as above.

**Bottom line:** the "something" is real but it is the **AT32F403A sealed MMCU
path** (or an opened/resealed SWD or a Magene-signed image) — the nRF52832 has
no legitimate/intended sealed update path beyond signed Nordic Secure DFU.

### 5.4 Note on the "something to do with memory" hint

If the hint refers to a **memory-corruption / arbitrary-write / ROP / signature-
bypass exploit** against the nRF52832 application or bootloader, that is
explicitly outside the agreed scope of this research (no memory-corruption
exploits, shellcode, ROP chains, or cryptographic signature-bypass exploits).
It is not investigated, designed, or reproduced here.

In-scope "memory" interpretations that remain consistent with the evidence:

- **AT32 flash memory** — the confirmed unsigned sealed path: patch/patch-build
  the AT32 application image (flash at `0x08005000`, size 133,128 B) and flash it
  via BLE `Q 0x23`–`Q 0x29` → `MG 0x01`–`MG 0x07` (§2). No nRF memory is touched.
- **nRF debug-port memory access (SWD)** — if APPROTECT is disabled, a debug
  probe can read/write nRF flash and RAM directly (`nrfjprog`/OpenOCD): back up
  full 512 KB + UICR, then write a custom app at `0x26000`. Requires opening the
  shell (pads are internal; photos confirm) and APPROTECT state is unknown.
- **FDS persistent memory** — `Q 0x2A/0x2B` write/read a single 24-bit FDS record
  (id 6, default `0x74`); isolated from boot/update logic in the app and not
  referenced by any other code path. No app write path to bootloader settings.
- **UICR** — `W 0x55` is read-only (`CUSTOMER[2]`); the only app UICR writes are
  the SDK `system_init` `PSELRESET` setup; APPROTECT cannot be changed over BLE.
- **AT32 bootloader flash writes** — `MG 03/04/05` handling is in the (not
  held) AT32 bootloader; any memory-write issue there affects only the AT32,
  not the nRF52832 (separate MCU, UART-only link).

**Scope note on "not an intended mechanism" + "memory":** a non-exploit way to
get custom nRF52832 firmware without the intended (signed) DFU is **SWD
debug-port memory access** — reading/writing nRF flash and RAM via the `GND1`/
`CLK1`/`DIO1` pads (APPROTECT permitting) after opening/resealing the shell.
That is a standard engineering debug interface (not a vulnerability), fits the
"memory" hint, and is the safe boundary-respecting route if the unit can be
opened. Any route that does not open the unit and does not use a Magene-signed
image would require a memory-corruption/security exploit against the nRF52832,
which is outside this project's scope and is not investigated here.
