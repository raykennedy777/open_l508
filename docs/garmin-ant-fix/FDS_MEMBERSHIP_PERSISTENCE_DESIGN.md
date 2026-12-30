# L508 nRF52832 — FDS Flash-Backed ANT+ Light Membership Persistence Design

**Classification:** Strictly offline defensive architecture and security design
review. No BLE, ANT+, hardware, SWD, live device, or network service was
accessed. Stock firmware (`L508_NRF52832_S313_APP.bin`) and existing build
artifacts were not modified.

**Context:** The deployed nRF52832 v2 membership patch stores a 20-byte ANT+
light-network record in retained RAM at `0x20009700`, surviving automatic
sleep, charging, and long-press button off/on (`builds/nrf_membership_v2_page36.bin`
and `tools/nrf_membership_v2_far.S`), but not a true power loss / battery
disconnect / full discharge. This document evaluates adding an FDS
flash-backed persistence tier so membership can survive true power loss
without weakening invalidation semantics, corrupting stock settings,
introducing flash-wear DoS, or requiring risky app-page rewrites.

**Status: PARKED — design only.** Owner decisions recorded: preserve membership through long-press off/on (no forget gesture); use the zero-allocation internal FDS delete primitive; keep page-`0x36`-only deferred secondary-timeout cleanup (secondary-light support/behavior still unverified); accept one reset when moving to a new Garmin; use this document as a design baseline only for now. No v3 implementation or live deployment is planned in this pass.

---

## Epistemic Status — Verified vs. Inferred / Unverified

Every claim in this design is grounded in offline analysis of
`stock_firmware/nrf52/L508_NRF52832_S313_APP.bin` (SHA-256
`e3b1161bb37e53262ef745346682d483b72cb7ab0d401af3ee24c4a4823d356d`),
`decompilation/nrf52/L508.c`, `decompilation/nrf52/thumb.txt`,
`builds/nrf_membership_v2_page36.bin`, and `tools/nrf_membership_v2_far.S`.

| Category | Verified offline (disassembly / binary / emulation) | Inferred or unverified without hardware / S313 / bootloader |
|---|---|---|
| Stock FDS layout & queues | 3 virtual pages (`0x3000` B = 2 data + 1 swap) placed directly below `BOOTLOADERADDR` (`0x2BBB8`); 5-slot `nrf_atfifo` queues (`0x8C / 0x1C`) in FDS and `nrf_fstorage_sd`; `FDS_MAX_USERS = 4` (1 used: `0x2BB75` no-op); `FDS_CRC_CHECK_ON_READ/WRITE = 0` (`0x348E8`, `0x2C070`, `0x2BCF4`). | Actual `BOOTLOADERADDR` value in MBR/UICR (`0x00000FF8` / `0x10001014`, inferred `0x78000`); bootloader `NRF_DFU_APP_DATA_AREA_SIZE` preservation across DFU. |
| Stock FDS keys & wrappers | Exactly 17 records (`id = 1..17`) using `file_id = id + 0x1111` (`0x1112..0x1122`) and `record_key = id + 0x2222` (`0x2223..0x2233`). Zero Peer Manager / BLE bond FDS callers exist. `FUN_0002f63c` clears only 10 bytes of static buffer `0x20006650`, drops writes on `0x8606`, and calls fatal `FUN_00029390` on other errors. | Whether any future official Magene firmware (> `0.116`) allocates additional keys above 17. |
| Stock FDS commit, delete & GC | `FUN_000349dc` writes `tl`, `record_id`, `p_data`, `ic` (commit), then dirties old record (`0xFFFF0000` via `0x33398`). `FUN_0002afe0` implements `FDS_OP_DEL_RECORD` (op=4) and `FDS_OP_DEL_FILE` (op=5) in the live FDS dispatch table (`0x32F74`), though public C wrappers were GC'd. `main()` calls `fds_gc()` (`0x2C51C`) on every boot, erasing any data page with `can_gc == 1`. | Physical flash write/erase timing under active BLE+ANT radio scheduling on S313; NVMC brownout behavior on real Li-Po cutoff. |
| Hook contexts & boot order | `main()` runs `fds_init` (`0x2C4D4`) -> settings load (`0x2C4D8`/`0x2C4DC`) -> ANT ch 0/1 assign -> `restore_hook` (`0x2C514`) -> BLE adv -> `fds_gc` (`0x2C51C`). `W 0x13` (`0x2C816`) runs in Thread mode via `app_timer` -> `app_scheduler` (`0x33D2C`), while `SWI2_IRQHandler` (`0x26DD0`, prio 6) dispatches SoftDevice/ANT/SoC events. | Live S313 `sd_flash_write`/`sd_evt_get` completion latency inside a Thread-mode drain loop before `W 0x13` reset. |
| Page `0x36` & RAM placement | Deployed `page_36.bin` uses `1,348 / 4,096` bytes (`2,748` B free). All 8 app hooks are in pages `0x2C` and `0x2D`; secondary search timeout (`0x30678`) is in page `0x30`. `0x20009700..0x2000977F` lies above initial MSP (`0x20009688`) and below `SCRATCH` (`0x2000A000`). | S313 runtime non-use of RAM above `0x20009688` (inferred from static map + observed v2 behavior, not S313 datasheet). |
| Garmin / controller behavior | Stock L508 does not deduplicate page `0x22` by sequence number (`0x2CA18` checks only `target == own_index || target == 0`). Stock accepts page `0x21` at any time (`0x2CAEC`). | How Garmin head units react to a cold-booted light reappearing with an old index after long power loss or battery swap, or to a light moved to a different Garmin network. |

---

## 0. Stock FDS Baseline Summary (Verified Offline)

Understanding the exact stock FDS build compiled into `L508_NRF52832_S313_APP.bin`
is essential because any custom persistence layer shares the same three flash
pages, the same `nrf_fstorage_sd` backend, and the same SoftDevice event pipe:

- **Flash region (`FUN_0002bbb8`, `0x2BBDA..0x2BC04`):**
  Reads bootloader start address from MBR `0x00000FF8` (fallback UICR
  `0x10001014`, fallback `FICR->CODESIZE * CODEPAGESIZE`). Configures
  `fs_config` (`0x2000392C`) with `end_addr = bootloader_addr` and
  `start_addr = bootloader_addr - 0x3000`: **3 pages × 4,096 B = 12 KiB**
  (**2 data pages + 1 swap page**, verified by `uVar2 < 2` loops in
  `0x34AEC`, `0x3320C`, `0x3329C`, `0x2BEEC`).
  Page `0x36` (`0x36000..0x36FFF`) is ~250 KiB below FDS (assuming standard
  `0x78000` bootloader) and cannot collide with FDS flash pages.
- **Usable capacity per data page:** `1,024 - 2` (page tag `0xDEADC0DE`,
  `0xF11E01FE`) = **1,022 words** per data page (`2,044` words across both data
  pages). All 17 stock settings records occupy `17 × (3-word header + 1-word
  value) = 68 words` (272 bytes, `3.3%` of FDS data capacity).
- **No FDS-level CRC (`0x348E8`, `0x2C070`, `0x2BCF4`):**
  `write_enqueue` (`0x349AC`) hardcodes `crc16 = 0` in the FDS record header.
  `header_check` (`0x2C070`) checks only `record_key != 0`, `file_id != 0xFFFF`,
  `record_id != 0xFFFFFFFF`, and page bounds. `fds_record_open` (`0x2BCF4`)
  performs **no CRC check**. Application-level CRC-32 inside the record payload
  is therefore **mandatory**.
- **Synchronous vs. asynchronous `fds_init()` (`0x2BBB8`):**
  When FDS pages are already formatted and clean (`pages_init()` `0x329E8`
  returns `6`), `fds_init()` sets `m_flags.initialized` (`*(uint8_t*)0x20003708`)
  to `1` **synchronously** before returning. When pages are erased or recovering
  from an interrupted GC/swap (`!= 6`), `m_flags.initialized` stays `0` until
  SoftDevice finishes async flash ops in the main loop; `fds_record_find`
  returns `0x8601` (`FDS_ERR_NOT_INITIALIZED`) in the meantime.
- **Stock FDS queues & users:**
  - FDS op queue (`0x20006148`, buffer `0x20006174`): `0x8C / 0x1C = 5` `nrf_atfifo` slots (4 usable).
  - `nrf_fstorage_sd` queue (`0x20006098`): `0x8C / 0x1C = 5` slots (4 usable).
  - `fds_register` (`0x2BD58`): supports up to `FDS_MAX_USERS = 4` callbacks in
    `0x20006164`; stock registers only slot 0 (`0x2BB75`, a bare `bx lr`).
  - `nrf_fstorage_sd` busy check: `0x2C314` returns `1` if `*(uint8_t*)(0x20006134 + 8) != 0`.
- **Why stock `FUN_0002f63c` MUST NOT be called for membership:**
  1. It clears only 10 bytes of `0x20006650` (`clear_bytes(0x20006650, 10)`)
     and shares that static buffer across all 17 settings (including
     `0x2DFE0`, which writes record 2 during `shutdown_33828`). Passing a
     20–24 byte membership record would overwrite adjacent RAM or race with
     record-2 writes at sleep entry.
  2. It hardcodes `file_id = id + 0x1111`, `record_key = id + 0x2222`.
  3. On `0x8606` (`FDS_ERR_NO_SPACE_IN_FLASH`) it calls `fds_gc()` and silently
     drops the write; on any other non-zero error (e.g. `0x8607` queue full,
     `0x8601` not initialized) it calls **`FUN_00029390` (`app_error_handler`)**,
     which disables IRQs and triggers an immediate MCU reset (`0x29360`),
     risking a boot/reset loop!
- **Stock already runs `fds_gc()` on every boot (`0x2C51C`):**
  `gc_get_next_page` (`0x2BEEC`) erases and compacts any data page with
  `can_gc == 1` (even a single dirty record) and `records_open == 0`. Because
  `shutdown_33828` calls `0x2DFE0` (record 2 mode save) on every sleep and
  button-off, stock already triggers ~1 FDS page erase per sleep/wake cycle.

---

## 1. Threat Model for FDS-Backed Membership Persistence

### 1.1 Assets, Trust Boundaries & Attacker Capabilities

- **Assets to protect:**
  1. Availability and integrity of the 17 stock FDS settings (`file_id 0x1112..0x1122`) and FDS filesystem metadata.
  2. Physical flash endurance of the 3 FDS pages (`10,000` erase cycles/page on nRF52832).
  3. Correctness and freshness of ANT+ light-network membership (tail-light safety control + Garmin battery/mode visibility).
  4. Bootability of the sealed single-unit device (no SWD backup, no proven dead-app recovery).
  5. Owner privacy regarding paired light-network identifiers at rest.
- **Attacker / fault profiles:**
  - **A1 (Unauthenticated local RF peer — ANT+ / BLE):** Any device within ~10–30 m can transmit ANT+ Bike Light Profile pages (`0x20`, `0x21`, `0x22`) on public ANT+ RF 57 with the public ANT+ network key, or connect to unauthenticated BLE GATT services `8CE5CC01` (`CC02`/`CC03`) and `FE59`. Neither protocol authenticates peers in stock `0.116`.
  - **A2 (Benign environmental / lifecycle actor):** Adjacent cyclists' ANT+ light networks, moving the L508 to a different Garmin head unit, selling/lending the unit, or installing stock `0.116` DFU.
  - **A3 (Physical / power fault):** Unexpected battery disconnect, deep Li-Po discharge/brownout during NVMC write/erase/GC, or physical resale/disassembly (Rev 2 `QFAAE0` silicon with exposed SWD pads, `docs/nrf52-security-and-dfu/SECURITY_AUDIT_MEMORY_AND_FAULT_INJECTION.md`).

### 1.2 Threat Matrix & Mitigations

| # | Threat | Impact | Likelihood | Overall Risk | Concrete Mitigations & Fail-Safe Defaults |
|---|---|---|---|---|---|
| **T1** | **Unauthenticated BLE / ANT+ control surface:** Any local peer can send ANT+ `0x20`/`0x21`/`0x22` or BLE `W 0x13` reset / `Q 0x26` (known stock RCE, `docs/nrf52-security-and-dfu/SECURITY_AUDIT_MEMORY_AND_FAULT_INJECTION.md`). Adding FDS upgrades transient RF messages into persistent flash state changes. | High (persistent hijack or DoS) | Medium (crowded rides / targeted RF) | **High** | Treat all RF inputs as untrusted. Never persist raw RF bytes without bounds validation. Gate FDS writes behind confirmed/clean membership + strict rate limit + per-boot write cap. Keep `W 0x13` strictly invalidating (never writing new membership). FDS persistence must never widen the BLE parser surface (no new BLE write opcode). |
| **T2** | **Stale membership resurrection / old-controller retention:** After moving the light to a new Garmin, lending/selling it, or months in storage, cold boot restores an obsolete `(index, shared_devnum)`. Light broadcasts old index (`1..5`) and ignores new controller's `0x22` until a fresh `0x21` arrives; worse, if a new Garmin sends a new `0x21` while live index is nonzero, v2's `reassignment_dirty` blocks saving the new assignment until explicit `0x20`. | Medium (loss of Garmin light control until reset/re-pair) | Medium–High (normal ownership/bike transitions) | **Medium–High** | Always allow `BLE W 0x13` and ANT+ `0x20` (self or broadcast) to durably delete the FDS record. On secondary role (`index 2..5`), clear FDS if secondary search times out (see §2.7). Document `W 0x13` as the guaranteed "clear stored light network" recovery action. Consider explicit user-reset / reassignment cleanup behavior (see §2.7 & §6). |
| **T3** | **Forged ANT+ join persistence:** A nearby attacker (or neighboring cyclist's Garmin forming a network) sends a forged page `0x21` on channel 1. In RAM-only v2 this disappears on power loss; with FDS it could become permanently latched across power cycles. | Medium–High (persistent DoS / hijacked light mode control across power loss) | Low–Medium (requires RF proximity while light is awake & unassigned, or reassignment) | **Medium** | **Do not write FDS immediately on bare `0x21`!** Require **confirmation** (either a subsequent accepted `0x22` control command targeting this index/broadcast, or clean sleep/button-off entry with valid open membership) AND reject FDS writes whenever `reassignment_dirty == 1` (preventing a drive-by `0x21` from overwriting an already-joined Garmin's FDS record!). |
| **T4** | **Flash wear / DoS from repeated triggers:** An unauthenticated ANT+ peer repeatedly alternates `0x21` + `0x22` + `0x20` (or BLE peer loops `W 0x13` after joins), forcing continuous FDS writes and `fds_gc()` page erases, eventually wearing out the 3 FDS pages (10,000 cycles) — which breaks **all 17 stock settings** too. | High (permanent NVMC wear affecting all device settings) | Low–Medium (requires sustained RF attack or buggy controller loop) | **Medium** | 1. **Diff-coalescing:** skip FDS write whenever the immutable network tuple already matches flash.<br>2. **Minimum write cooldown:** enforce `>= 60 s` between FDS writes (using stock 1 Hz monotonic counter at `0x20003494`).<br>3. **Per-boot write cap:** hard cap `<= 4` FDS mutations per boot (including deletes/writes; `W 0x13` delete always allowed once if active record exists).<br>4. **Zero writes on sleep/wake/mode-change** once synced. |
| **T5** | **Torn writes & GC failure (incl. duplicate-record resurrection):** Power loss mid-write or during `fds_gc()`, or **specifically between `FUN_000349dc` step 1 (commit `ic`) and step 5 (dirty old record)** during `fds_record_update`. In stock FDS, `fds_record_find` returns the *first* matching record in page order — resurrecting a stale/invalidated record! Also, `0x8606` (`NO_SPACE`) or `0x8607` (`NO_SPACE_IN_QUEUES`) during invalidation could leave an old record active or crash if routed to `FUN_00029390`. | High (stale/corrupt restore, failed invalidation, or boot loop) | Medium (battery pull / low-voltage cutoff is the exact target use case!) | **High** | 1. **Never call `FUN_00029390`** on any FDS error.<br>2. **Invalidate via `FDS_OP_DEL_FILE` (op=5, `file_id=0x4C35`)**: single 4-byte word overwrite (`0xFFFF0000`), requires **zero free flash**, cannot fail with `0x8606`, and deletes *all* duplicates.<br>3. **Multi-record scan at boot:** iterate `fds_record_find` to exhaustion, select highest `record_id` (`p_header + 8`), reject if newest is tombstoned (`flags == 0`), and ignore/clean older duplicates.<br>4. Check `*(uint8_t*)0x20003708 == 1` before any FDS call; fail-safe to unassigned (index 0) on any error. |
| **T6** | **FDS key collision & adjacent settings corruption:** Colliding with stock keys `1..17` (`file_id 0x1112..0x1122`, `key 0x2223..0x2233`), overflowing/racing stock `FUN_0002f63c`'s 10-byte-cleared buffer `0x20006650` (especially against `0x2DFE0` record-2 write at sleep entry), or leaving a record open (`records_open > 0`) so `fds_gc()` at `0x2C51C` permanently fails to reclaim the page. | High (corrupted sleep timeout / radar mask / brightness, or FDS exhaustion) | Low (if isolated properly); High (if `FUN_0002f63c` were reused) | **Low (mitigated)** | 1. Allocate completely disjoint `(file_id = 0x4C35, record_key = 0x0801)` outside stock `0x1112..0x1122` and Nordic Peer Manager `0xC000..0xFFFF`.<br>2. **Bypass `FUN_0002f63c`/`0x20006650` entirely**; use dedicated 4-byte-aligned static RAM buffer `FDS_BUF = 0x20009740` (24 B) protected by `fds_in_flight`.<br>3. Always pair `fds_record_open` with `fds_record_close` before returning from `restore_hook`.<br>4. Check FDS/fstorage busy state before enqueuing; never starve stock record-2 writes. |
| **T7** | **Malformed / versioned records:** Stock FDS disables CRC (`crc16 = 0` on write, unchecked on read). Flash bit-flip, partial word write, or schema change between patch versions could pass `fds_record_open` and feed garbage into `open_main_2cb78` / `open_secondary_2cc34` (which call fatal `FUN_00029390` on invalid ANT parameters!). | High (boot-loop brick if bad channel params hit `0x29390` every boot!) | Low–Medium | **High** | **Strict fail-closed validation BEFORE touching `LIGHT` or calling `0x2CB78`/`0x2CC34`:** check FDS `length_words == 6`, magic `L508`, `version == 2`, `length == 24`, `fw_gen == 3`, `flags == 1`, `page_id == 0x21`, `index in 1..5`, `sub_count in 0..4`, `shared_devnum != 0`, `shared_tx_type != 0`, `reserved == 0`, and full **CRC-32 over offsets `0..19`**. On any failure, leave index 0 and schedule `FDS_OP_DEL_FILE` cleanup so a bad record can never loop. |
| **T8** | **Recovery / stock-restore / DFU interactions:** Restoring stock `0.116` via signed DFU removes hooks in `0x2C`/`0x2D` while leaving the custom FDS record (`0x4C35/0x0801`) orphaned in FDS flash. Conversely, if bootloader `NRF_DFU_APP_DATA_AREA_SIZE < 0x3000` (unverified), a large DFU could wipe FDS. Also, future patch upgrades may change schema/semantics. | Low–Medium (36 B orphaned flash, or unexpected post-DFU restore) | Medium (whenever user restores stock or upgrades) | **Low** | **Verified safe on stock `0.116`:** stock `FUN_0002f5f0` queries only `0x1112..0x1122` and ignores `0x4C35`; stock `fds_gc()` (`0x2BE6C`) cleanly copies unknown valid records without crashing (36 bytes = `0.44%` of 2,044-word data space). Users restoring stock can run `W 0x13` *before* DFU to delete the record cleanly. `fw_gen` byte rejects stale records across incompatible future patch generations. |
| **T9** | **Privacy / data-at-rest:** FDS flash retains the paired ANT+ light network's 16-bit shared device number, transmission type, light index, and sub-light count across power loss. On device resale or physical capture (Rev 2 APPROTECT glitch or stock BLE `Q 0x26` readback), an adversary can correlate the light to a specific bike computer's light network ID. | Low (pseudonymous 16-bit ANT ID, no PII/location/keys) | Low | **Low** | Store the minimal protocol tuple only (no BLE addresses, no timestamps, no user data). Document `W 0x13` (and Garmin "Remove Light" / page `0x20`) as a durable flash wipe prior to resale/transfer. Note: deletion writes `0xFFFF0000` to the record header; payload bytes remain in flash until the next boot's `fds_gc()` (`0x2C51C`) erases the page — therefore a `W 0x13` reset triggers delete before reset, and the immediately following boot's `fds_gc()` physically erases the old page! |

---

## 2. Concrete Proposed Design

### 2.1 Dual-Tier Storage Model

Preserve the deployed v2 retained-RAM path as **Tier 1** and add FDS flash strictly as a **Tier 2 cold-boot fallback**:

- **Tier 1 — Retained RAM (`REC = 0x20009700`, 20 bytes, unchanged from v2):**
  - Handles normal automatic sleep/wake (state 4) and long-press button-off/on (state 3).
  - Retains the exact latest `last_accepted_seq` updated on every accepted page `0x22`, with **zero flash writes** on sleep, wake, or mode changes.
  - Also supports a distinct RAM-only **"explicitly cleared" sentinel** (`magic = "CLRD" = 0x44524C43`, `marker = 0xEE`, valid CRC-32) written on `W 0x13` reset so that even if the bounded FDS drain before `W 0x13` timed out (flash busy), the immediately following warm boot recognizes `"CLRD"`, stays unassigned, and finishes deleting the FDS record cleanly.
- **Tier 2 — FDS Flash (`file_id = 0x4C35`, `record_key = 0x0801`, 24 bytes / 6 words):**
  - Consulted at boot **only when Tier 1 RAM is absent/unarmed** (i.e., true power loss / battery disconnect / deep discharge where retained RAM is lost).
  - Written **only on confirmed, clean membership establishment or network-tuple change** (diff-coalesced + rate-limited).
  - Durably invalidated via `FDS_OP_DEL_FILE` (`file_id = 0x4C35`) on explicit disconnect, `W 0x13` user reset, or changed reassignment.

### 2.2 FDS Record Schema (`v2`, 24 Bytes / 6 Words)

All multi-byte fields are naturally aligned little-endian so the payload is a
multiple of 4 bytes (`length_words = 6`), matching Nordic FDS's word-alignment
requirement (`FUN_0002c368`). Total flash footprint per record = `3`-word FDS
header + `6`-word payload = **`9` words (`36` bytes)**.

| Byte Offset | Word | Type | Field | Valid Values / Semantics |
|---:|---:|---|---|---|
| `0..3` | W0 | `u32 LE` | `magic` | `0x3830354C` (ASCII `"L508"`) |
| `4` | W1.0 | `u8` | `schema_ver` | `2` (distinct from RAM v1; reject all others) |
| `5` | W1.1 | `u8` | `payload_len` | `24` (`0x18`; must also match FDS header `length_words == 6`) |
| `6` | W1.2 | `u8` | `fw_gen` | `3` (bump on any incompatible patch semantics/format) |
| `7` | W1.3 | `u8` | `flags` | `0x01` = active valid record; `0x00` = tombstoned/invalid (fallback if delete unavailable); bits `1..7` must be `0` |
| `8` | W2.0 | `u8` | `page_id` | `0x21` (accepted ANT+ connect page) |
| `9` | W2.1 | `u8` | `index` | `1..5` (`1` = main ch 3, `2..5` = secondary ch 2) |
| `10` | W2.2 | `u8` | `sub_count` | `0..4` (applied to `LIGHT+1` for main only; secondary live count forced `0`, preserved in record byte 10) |
| `11` | W2.3 | `u8` | `conn_seq` | Original page `0x21` connect sequence (`L+0x4A`) |
| `12..13` | W3.0–1 | `u16 LE` | `shared_devnum` | Shared channel device number (`L+0x4C..0x4D`); must be `!= 0` (ANT+ shared channel ID cannot be wildcard `0` on master/joined slave) |
| `14` | W3.2 | `u8` | `shared_tx_type` | Shared channel transmission type (`L+0x4E`); must be `!= 0` |
| `15` | W3.3 | `u8` | `opaque_b4` | Connect payload byte 4 (`L+0x4B`), preserved unchanged |
| `16` | W4.0 | `u8` | `last_seq` | Last accepted sequence at persist time (initially `conn_seq` or first accepted `0x22` seq) |
| `17` | W4.1 | `u8` | `reserved0` | `0x00` (must be `0` on read) |
| `18..19` | W4.2–3 | `u16 LE` | `reserved1` | `0x0000` (must be `0` on read) |
| `20..23` | W5 | `u32 LE` | `crc32` | IEEE 802.3 / Python `zlib.crc32` (poly `0xEDB88320`) over bytes `0..19` |

**Note on `last_seq` across cold boot:** Stock L508 does **not** filter or reject
duplicate page `0x22` sequence numbers (`0x2CA18` checks only `target == own_index || target == 0`).
Therefore, restoring the `last_seq` snapshot from the initial confirmed persist
does **not** require rewriting FDS on subsequent `0x22` mode changes; as soon as
the Garmin sends its next `0x22`, L508 applies it and echoes the new sequence in
page 1. On normal sleep/wake, Tier 1 RAM still provides the exact latest `last_seq`.

### 2.3 FDS Key Selection & Stock Allocator/GC Verification

- **Verified stock FDS key table (`L508.c` / `thumb.txt`):**
  Every FDS read/write in stock `0.116` goes through `FUN_0002f5f0(id)` and
  `FUN_0002f63c(id, ptr, len)` with `id in 1..17`:
  - `file_id = id + 0x1111` -> **`0x1112..0x1122`**
  - `record_key = id + 0x2222` -> **`0x2223..0x2233`**
  - Zero other callers of `fds_record_find` (`0x2BCE4`), `fds_record_write`
    (`0x2BD50`), `fds_record_update` (`0x2BD40`), or `fds_register` (`0x2BD58`)
    exist anywhere in `L508_NRF52832_S313_APP.bin`.
- **Verified stock FDS validation constraints (`FUN_000348e8`, `0x34900..0x34914`):**
  - `file_id != 0xFFFF` (SDK also reserves `0xC000..0xFFFF` for Peer Manager).
  - `record_key != 0x0000` (SDK also reserves `0xC000..0xFFFF` for Peer Manager).
  - `p_data` must be 4-byte aligned (`FUN_0002c368`).
  - `length_words + 3 <= 0x3FE` (`1,022` words max per record; ours is `6 + 3 = 9` words).
- **Chosen unused key pair:**
  - **`file_id = 0x4C35`** (ASCII `"L5"`)
  - **`record_key = 0x0801`** (`08` = L508, `01` = membership record)
- **Why this pair is safe:**
  1. Completely disjoint from stock `0x1112..0x1122` / `0x2223..0x2233` and any plausible future sequential Magene settings (`id = 18..255` -> `0x1123..0x1210`).
  2. Outside Nordic's `0xC000..0xFFFF` Peer Manager reserved range.
  3. Dedicated `file_id = 0x4C35` enables **`FDS_OP_DEL_FILE` (op=5)** to atomically delete *all* membership records (including torn-update duplicates) without ever risking any stock setting file.
- **Direct FDS API usage (never `FUN_0002f63c`):**
  Page `0x36` calls the verified stock FDS primitives directly:
  - `0x2BD58` (`fds_register`), `0x2BCE4` (`fds_record_find`), `0x2BCF4` (`fds_record_open`), `0x2BC9C` (`fds_record_close`), `0x2BD50` (`fds_record_write`), `0x2BD40` (`fds_record_update`), `0x2BB78` (`fds_gc`).
  - For zero-allocation deletion, enqueue `FDS_OP_DEL_FILE` (op=`5`, `step=1`, `file_id=0x4C35`) through the stock internal FDS queue helpers `0x32DCC` (`queue_write_alloc`), `0x32DE8` (`queue_write_commit`), `0x32F74` (`queue_process`), whose execution path `FUN_0002afe0` (`0x2B03C..0x2B064`) is verified present and live in `0x32EF0`!
  - **Public-API-only fallback:** If internal queue enqueueing is rejected during implementation review (e.g., to avoid coupling to internal `fds_op_t` struct offsets), fall back to `fds_record_update` with a 24-byte `flags = 0x00` tombstone record, relying on boot-time highest-`record_id` resolution (trade-off: requires 9 free words and can hit `0x8606`, whereas `FDS_OP_DEL_FILE` requires 0 free words).

### 2.4 Write Triggers, Coalescing & Rate-Limiting Strategy

**Core rule:** Never write to FDS on every sleep, every wake, every button-off, or every mode change.

1. **Confirmed-membership hybrid trigger (Recommended):**
   - On accepted clean page `0x21` (`connect_seq_hook` at `0x2CAEE` with `old_live_index == 0`): record live assignment in `WORK` and mark `fds_synced = 0`, **do not write flash yet**.
   - **Primary commit point — `accepted_seq_hook` (`0x2CA5A`, first accepted page `0x22`):** When a supported mode command targeting our index (or broadcast) is applied, if `WORK.valid == 1 && WORK.dirty == 0 && WORK.fds_synced == 0`, evaluate the coalescing/rate-limit gate and persist to FDS.
     - *Why this is superior to bare-`0x21` write:* Proves a live controller is actively controlling this light (eliminating drive-by single-frame forged `0x21` persistence), and on real Garmin light networks the head unit immediately follows `0x21` with an initial `0x22` mode command.
   - **Secondary commit point — `save_then_shutdown_v3` / `buttonoff_then_shutdown_v3` (`0x2D8D2` / `0x2D8B8`):** If the unit enters sleep or button-off with clean, valid live membership (`live_index in 1..5`, matches `L+0x48`, `WORK.dirty == 0`) AND `WORK.fds_synced == 0` (e.g., Garmin sent `0x21` without ever sending `0x22`), flush once to FDS before `shutdown_33828` (which runs `0x2DFE0` mode save; 2 queued ops fit comfortably inside the 4-slot FDS op queue).
2. **Diff-coalescing (zero-write steady state):**
   - Before enqueuing an FDS write/update, compare the 6 immutable network tuple bytes `(index, sub_count, opaque_b4, shared_devnum[0..1], shared_tx_type)` against `WORK.cached_fds_tuple` (populated on boot restore or prior FDS write; if uncached, peek FDS synchronously via `fds_record_find`/`open`/`close`).
   - If the active FDS record already matches all 6 tuple bytes, set `WORK.fds_synced = 1` and **skip the flash write completely**.
   - Result: Repeated rides with the same Garmin, identical `0x21` retransmits, mode changes, and hundreds of sleep/wake cycles perform **0 additional FDS writes**.
3. **Rate limiting & per-boot wear cap:**
   - **Cooldown:** Track `WORK.last_fds_write_tick` from stock's 1 Hz monotonic counter (`0x20003494`). Reject non-invalidation FDS writes if `(now - last_fds_write_tick) < 60` seconds.
   - **Per-boot cap:** Increment `WORK.fds_writes_this_boot` on every FDS persist; refuse further persists once `fds_writes_this_boot >= 4` (reset on reboot).
   - **Invalidation priority:** Explicit invalidation (`0x20` disconnect, `W 0x13` user reset, or reassignment-dirty) **bypasses the cooldown** (gated only by `fds_has_active_record == 1` so repeated stray `0x20` frames never spam flash!).

### 2.5 Atomic Commit Ordering, Torn-Write Handling & GC Strategy

1. **Dedicated static write buffer & completion tracking:**
   - Never pass stack memory to `fds_record_write`/`update`. Build the 24-byte payload in word-aligned static RAM `FDS_BUF = 0x20009740..0x20009757`.
   - Guard mutations with `WORK.fds_in_flight` (`0x20009724`): if `fds_in_flight != 0`, defer/skip (never overwrite `FDS_BUF` while SoftDevice is programming flash!).
   - Register a lightweight FDS user callback (`fds_cb_v3`) via `fds_register` (`0x2BD58`, user slot 1 of 4) once during boot at `restore_hook`. On `FDS_EVT_WRITE`, `FDS_EVT_UPDATE`, `FDS_EVT_DEL_FILE`, or `FDS_EVT_GC`:
     - Clear `WORK.fds_in_flight = 0`.
     - On `WRITE`/`UPDATE` success (`result == 0`): set `WORK.fds_synced = 1`, `WORK.fds_has_record = 1`, update `WORK.cached_fds_tuple`.
     - On `DEL_FILE` success (`result == 0`): set `WORK.fds_has_record = 0`, `WORK.fds_synced = 0`, zero `WORK.cached_fds_tuple`.
     - On `GC` success with `WORK.fds_gc_retry == 1`: clear `fds_gc_retry` and retry the pending persist **once** (no infinite retry loop).
2. **Stock FDS commit order (`FUN_000349dc`, verified):**
   - Step 0: Write `tl` (`record_key=0x0801`, `length_words=6`).
   - Step 2: Write `record_id` (monotonically incremented via `0x30948`).
   - Step 3: Write 24-byte `FDS_BUF` payload (including CRC-32).
   - Step 1: Write `ic` (`file_id=0x4C35`, `crc16=0`) — **atomic commit word**.
   - Step 5 (update only): Write `0xFFFF0000` over old record's `tl` — **dirty old record**.
3. **Torn-write & duplicate-record recovery rules:**
   - **Tear before Step 1:** `file_id` remains `0xFFFF`; stock `header_check` (`0x2C070`) classifies it `FDS_HEADER_DIRTY` and skips it. Old record (if any) remains intact.
   - **Tear between Step 1 and Step 5 (update only):** **Two valid records** exist with `(0x4C35, 0x0801)`. Because stock `fds_record_find` returns the first match in physical page order (usually the stale older record), our boot reader **MUST scan all matching records to exhaustion** and pick the record with the **maximum `record_id`** (`*(uint32_t*)(p_header + 8)`).
     - If the newest record is valid (`flags == 0x01`, CRC-32 valid) and duplicates exist (`match_count > 1`), use the newest record and ignore older ones (or delete older record IDs once booted).
     - If the newest record is a tombstone (`flags == 0x00`, CRC-32 valid), treat membership as **INVALID** even if an older `flags == 0x01` record exists!
   - **`0x8606` (`FDS_ERR_NO_SPACE_IN_FLASH`) handling:**
     - Never call `FUN_00029390`. On `0x8606` during persist, if `WORK.fds_gc_retry == 0`, set `fds_gc_retry = 1` and call `fds_gc()` (`0x2BB78`); if GC or the single retry fails, abort flash persist silently while keeping Tier 1 RAM intact.
     - Note: invalidation via `FDS_OP_DEL_FILE` never allocates flash and **cannot return `0x8606`**.
4. **Synchronous drain on `W 0x13` (`reset_hook` at `0x2C816`):**
   - Verified: `W 0x13` runs in **Thread mode** via `app_timer` -> `app_scheduler` (`0x33D2C` -> `0x294C8` -> `0x2C650`), so `SWI2_IRQHandler` (prio 6) can preempt and deliver `NRF_EVT_FLASH_OPERATION_SUCCESS`.
   - `reset_hook` sequence:
     1. Invalidate Tier 1 RAM (`REC`) and `WORK`, then write the `"CLRD"` RAM sentinel (`marker = 0xEE`, CRC-32) to `REC`.
     2. If `*(uint8_t*)0x20003708 == 1` and an active FDS record exists (check via `fds_record_find`), enqueue `FDS_OP_DEL_FILE` (`file_id = 0x4C35`).
     3. Wait in a **bounded drain loop** (max ~500 ms using RTC1 / iteration cap, calling `sd_app_evt_wait` `svc 0x41` or `0x314E8` `nrf_sdh_soc_evts_poll`) until `WORK.fds_in_flight == 0 && nrf_fstorage_is_busy(0x2C314) == 0`. (A single 4-byte flash word write typically completes in < 2 ms.)
     4. Execute `dsb sy` and return to `0x2C81A` (`AIRCR = 0x05FA0004`).
   - **Fail-safe:** If flash is busy and the 500 ms bound expires, the MCU still resets (no hang), and the `"CLRD"` RAM sentinel prevents the next warm boot from restoring the undeleted FDS record and finishes the `FDS_OP_DEL_FILE` asynchronously after boot!

### 2.6 Boot Read, Validation & Reconstruction Sequence (`restore_hook` at `0x2C514`)

Runs in `main()` **after** `fds_init()` (`0x2C4D4`), settings load (`0x2C4D8`/`0x2C4DC`), and ANT ch 0/1 assign (`0x2C4E0`/`0x2C4E4`), and **before** `init_battery_measurement` (`0x2C514`), BLE adv (`0x2C518`), `fds_gc()` (`0x2C51C`), and ordinary channel opens:

1. **Init `WORK` & register FDS callback:** Zero runtime flags in `WORK` (`valid=0, dirty=0, fds_synced=0, fds_in_flight=0, fds_writes_this_boot=0`). Call `fds_register(fds_cb_v3)` (`0x2BD58`) once (`if (*(uint8_t*)0x20003708 == 1)` or unconditionally since `fds_register` works before/after `fds_init` and uses slot 1 of 4).
2. **Check `"CLRD"` RAM sentinel:** If `REC` matches `"CLRD"` + `marker == 0xEE` + valid CRC-32:
   - Zero `REC`.
   - If FDS is initialized (`*(uint8_t*)0x20003708 == 1`) and `fds_record_find(0x4C35, 0x0801)` finds any leftover record, enqueue `FDS_OP_DEL_FILE(0x4C35)` to finish cleanup.
   - Skip restore -> jump to `boot_cont_2d6ac` (unassigned index 0).
3. **Tier 1 — Warm Wake (Retained RAM `REC` at `0x20009700`):**
   - Validate v2 RAM record (`marker == 2`, magic `L508`, header `0x00211401`, `index in 1..5`, `count in 0..4`, CRC-32).
   - Consume `REC` (`magic = 0`, `marker = 0`) immediately before publication.
   - If valid:
     - Reconstruct `LIGHT` (`0x200066C0`) fields, four 7-byte status slots (`+0x13..+0x2E`), `WORK.accepted_seq` / `WORK.valid = 1`, and open shared channel via stock `0x2CB78` (main ch 3) or `0x2CC34` (secondary ch 2) — **strictly bypassing `0x2CAEC` so no unsolicited page `0x12` connect response is queued**.
     - Optionally peek FDS (read + immediately `fds_record_close`!) to populate `WORK.cached_fds_tuple` / `WORK.fds_synced = 1` if matching, so subsequent sleeps don't rewrite FDS.
     - Tail-call `boot_cont_2d6ac`.
4. **Tier 2 — Cold Boot Fallback (FDS Flash):**
   - Reached only when Tier 1 RAM is absent/invalid (true power loss / cold boot).
   - Clear `REC` (`magic = 0`, `marker = 0`).
   - Require `*(uint8_t*)0x20003708 == 1` (FDS initialized synchronously; if `0`, fail-safe unassigned).
   - Loop `fds_record_find(0x4C35, 0x0801, &desc, &tok)` to exhaustion:
     - For each match, call `fds_record_open(&desc, &flash_rec)`, read `record_id = flash_rec.p_header->record_id` and `len_words = flash_rec.p_header->length_words`, copy 24 bytes to local stack buffer `tmp` if `record_id > best_id` (and `len_words == 6`), and **immediately call `fds_record_close(&desc)`** (mandatory so `records_open` returns to `0` before `0x2C51C` `fds_gc()`!).
   - If `match_count == 0`: stay unassigned -> `boot_cont_2d6ac`.
   - Validate `tmp` (the record with highest `record_id`):
     - `magic == 0x3830354C`, `schema_ver == 2`, `payload_len == 24`, `fw_gen == 3`, `page_id == 0x21`, `index in 1..5`, `sub_count in 0..4`, `shared_devnum != 0`, `shared_tx_type != 0`, `reserved0 == 0`, `reserved1 == 0`, and `crc32(tmp, 20) == tmp.crc32`.
     - Check `flags`: if `flags == 0x00` (tombstone) or any validation check fails:
       - Leave `LIGHT` unassigned (`index = 0`), enqueue `FDS_OP_DEL_FILE(0x4C35)` to purge corrupt/tombstoned record, and tail-call `boot_cont_2d6ac`.
   - On validation success (`flags == 0x01`):
     - Reconstruct `LIGHT` (`+0x48..+0x4E`, `+0x0F = last_seq`, `+0x01 = sub_count if index == 1 else 0`, `+0x0C = index`, `+0x30 = index`, `+0x3C..+0x3E`, four 7-byte status slots `+0x13..+0x2E`), identical to v2's no-page-`0x12` restore path.
     - Set `WORK`: `accepted_seq = last_seq`, `valid = 1`, `dirty = 0`, `fds_synced = 1`, `fds_has_record = 1`, `restored_from_fds = 1`, and populate `cached_fds_tuple`.
     - Call `open_main_2cb78` (index `1`) or `open_secondary_2cc34` (index `2..5`).
     - Tail-call `boot_cont_2d6ac`.

### 2.7 Invalidation Policy Matrix & Stale-Record Expiration

| Event / Trigger | Hook / Stock Site | RAM Tier 1 (`0x20009700`) | FDS Tier 2 (`0x4C35/0x0801`) | Notes & Policy Rationale |
|---|---|---|---|---|
| **Page `0x20` addressed to self** (`target == own_index`, `own_index != 0`) | `disconnect_hook` (`0x2C8E8`) | Invalidate immediately (`magic=0, marker=0, WORK.valid=0, dirty=0`) | Enqueue `FDS_OP_DEL_FILE(0x4C35)` immediately | Explicit controller unjoin; durable across power loss. |
| **Page `0x20` broadcast** (`target == 0`, `own_index != 0`) | `disconnect_hook` (`0x2C8E8`) | Invalidate immediately (**before** 0.5 s timer `0x301B4`) | Enqueue `FDS_OP_DEL_FILE(0x4C35)` immediately (**before** `0x301B4`) | Prevents sleep/reset during the 8,192-tick deferred cleanup window from preserving stale state. |
| **Page `0x20` for *other* index** (`target != own_index && target != 0`, or `own_index == 0`) | `disconnect_hook` (`0x2C8E8`) | **Preserve** (do NOT invalidate!) | **Preserve** (zero flash op!) | **Fixes an existing v2 over-invalidation bug:** when main (index 1) forwards `0x20` to disconnect secondary index 2 (`0x2C908`), main stays joined. Also blocks stray neighbor `0x20` frames when unassigned. |
| **BLE `W 0x13` user reset** | `reset_hook` (`0x2C816`) | Clear + write `"CLRD"` sentinel (`marker=0xEE`) | Enqueue `FDS_OP_DEL_FILE(0x4C35)` + **bounded Thread-mode drain (≤500 ms)** before `AIRCR` | Guaranteed user-initiated network wipe (even for stale controller recovery or pre-resale privacy wipe). |
| **Auto-sleep (`2 -> 4`) & wake (`4 -> reset`)** | `save_then_shutdown` (`0x2D8D2`), `wake_hook` (`0x2D874`) | Save `marker=1` -> wake promotes `marker=2` | **Preserve** (flush *only* if clean & `fds_synced == 0`; otherwise **0 flash writes**) | Warm wake uses RAM Tier 1 with exact `last_seq`; zero flash wear in steady state. |
| **Button-off (`2 -> 3`) & long-press on (`3 -> reset`)** | `buttonoff_then_shutdown` (`0x2D8B8`), `wake_hook` (`0x2D874`) | Save `marker=1` -> wake promotes `marker=2` *(matches deployed v2)* | **Preserve** (flush *only* if clean & `fds_synced == 0`; otherwise **0 flash writes**) | Aligns with deployed v2 (`logs/live_v2_restage_powercycle.log`). **Policy toggle option:** if a strict "button-off = forget network" policy (original `RETAINED_MEMBERSHIP_SPEC.md` v1 draft) is preferred, `buttonoff_then_shutdown` can instead invalidate RAM + delete FDS — controlled by a 1-branch build option in page `0x36`. |
| **Changed assignment / role change** (new `0x21` with different index, devnum, or tx_type while `live_index != 0`) | `connect_seq_hook` (`0x2CAEE`) | Clear `REC`, set `WORK.dirty = 1` | Enqueue `FDS_OP_DEL_FILE(0x4C35)` immediately; refuse new FDS writes while `dirty == 1` | Stock `0x2CAEC` does not close/unassign the old shared channel before opening a replacement; matches v2's safety invariant until explicit `0x20` clears `dirty`. |
| **Identical `0x21` re-assertion** (same index, devnum, tx_type) | `connect_seq_hook` (`0x2CAEE`) | Preserve `WORK.dirty`, update `accepted_seq` | **Preserve** (**0 flash writes**) | Common Garmin retransmit behavior; must not trigger flash wear or dirty lockout. |
| **Secondary search timeout** (`0x30678` -> `0x301B4` -> `0x2C89C`) | Page `0x30` (`0x30678`, unhooked in v2) | Cleared by stock `0x2C89C` (`live_index = 0`) -> sleep refuses to save | **Page-0x36-only mode:** detected on next sleep/button-off if `WORK.was_secondary && live_index == 0` -> enqueue `FDS_OP_DEL_FILE` (gap if power lost *before* sleep). **With optional page-`0x30` hook:** immediate `FDS_OP_DEL_FILE`. | Recommended to keep app pages byte-identical (page-0x36-only) unless secondary-light power-pull-before-sleep is a real requirement (see §3.2). |
| **Radar-off mode bit** (`W 0x02`/`0x03`, `0x2E66C` closes ch 1) | Stock quirk (non-default mask) | Live index drops to `0`; sleep refuses to save | **Do not auto-delete** unless `was_secondary` timeout; FDS survives if user mistakenly toggled radar-off bit | Default radar mask (`0x7F`) never triggers this. |
| **True power loss / battery disconnect** | Cold boot (`restore_hook` at `0x2C514`) | Lost (RAM unpowered / garbage) | **Restore from FDS Tier 2** if active & valid | Primary goal of this design. |
| **Firmware generation change / Stock `0.116` DFU restore** | `restore_hook` (`0x2C514`) / stock boot | Cleared by boot/install | `fw_gen != 3` rejected & purged; stock `0.116` ignores `0x4C35` cleanly (`36` B benign orphan) | Fail-safe forward/backward compatibility. |

**Stale-record expiration without a wall clock:**
Because nRF52832 has no battery-backed RTC across power loss, time-based TTL
expiration (e.g., "expire after 7 days") is **impossible** in hardware.
Instead, stale-record mitigation relies on three deterministic mechanisms:
1. **Explicit invalidation paths** (`0x20` self/broadcast, `W 0x13` BLE reset, changed `0x21` assignment).
2. **Secondary timeout purge** on next sleep/button-off (when `was_secondary == 1 && live_index == 0`).
3. **Optional future UX escape hatch (not required for MVP):** Because moving an FDS-restored main light (index 1) to a *different* Garmin without `W 0x13` causes the new Garmin's `0x21` to trip `reassignment_dirty = 1` (clearing FDS, leaving the light unassigned on the *next* reset, at which point the new Garmin can join cleanly), the system already self-heals in one power cycle or one `W 0x13` reset.

---

## 3. Feasibility, Placement & Wear Analysis

### 3.1 Page `0x36` Space Budget (Verified)

Measured directly from `builds/nrf_membership_v2_page36.bin` (SHA-256
`a234ee1359a2acd34c469f26b885c79c47e247cbf5d53714330f600f0357a42f`):

| Region in Page `0x36` | Address Range | Bytes | Notes |
|---|---|---:|---|
| Deployed v2 code + `patch_table` + v2 appends | `0x36000..0x36543` | `1,348` | All 8 hook entry points + `installer_entry` (`0x36220`) + `patch_table` (`0x362CC`) |
| **Free erased flash (`0xFF`)** | **`0x36544..0x36FFF`** | **`2,748`** | **`67.1%` of page `0x36` unused** |
| Estimated v3 FDS additions | `0x36544..~0x36990` | `~750–1,100` | Generalized `crc32(ptr, len)`, FDS multi-record boot reader/validator, FDS persist/diff/rate-limit helper, `FDS_OP_DEL_FILE` enqueuer, `fds_cb_v3`, `W 0x13` bounded drain, fixed `disconnect_hook_v3`, `connect_seq_hook_v3`, `accepted_seq_hook_v3`, `save_then_shutdown_v3`, `restore_hook_v3` |
| **Projected remaining headroom** | `~0x36990..0x36FFF` | **`~1,650–2,000`** | Comfortable fit with >40% of the page still free |

### 3.2 Can App Pages Remain Byte-Identical? (Page-0x36-Only Restaging)

**YES.** Every single hook required for Tier 2 FDS persistence is **already
installed** in pages `0x2C` and `0x2D` of the deployed v2 app image
(`builds/nrf_membership_v2_l508.bin`, CRC32 `0x1c4c60e0`):

| Existing App Hook | Page | Stock Context Verified | Sufficient for FDS Tier 2? |
|---|---|---|---|
| `0x2C514` (`restore_hook`) | `0x2C` | Runs AFTER `fds_init()` (`0x2C4D4`) and BEFORE `fds_gc()` (`0x2C51C`) and channel opens | **Yes** — registers `fds_cb_v3`, handles `"CLRD"`, RAM Tier 1, and FDS Tier 2 fallback. |
| `0x2C816` (`reset_hook`) | `0x2C` | Runs in Thread mode (`app_scheduler`) immediately before `AIRCR` | **Yes** — writes `"CLRD"`, enqueues `FDS_OP_DEL_FILE`, runs bounded drain, then `dsb sy`. |
| `0x2C8E8` (`disconnect_hook`) | `0x2C` | `r0 = r1 = LIGHT`, `[r0,#0x40] = target`, `[r1,#0x0c] = own_index` | **Yes** — checks target (`own_index != 0 && (target == own_index || target == 0)`), invalidates RAM + enqueues `FDS_OP_DEL_FILE`. |
| `0x2CA5A` (`accepted_seq_hook`) | `0x2C` | Runs on every accepted supported `0x22` command | **Yes** — updates `WORK.accepted_seq` and triggers coalesced/rate-limited FDS persist if `!fds_synced && !dirty`. |
| `0x2CAEE` (`connect_seq_hook`) | `0x2C` | Runs on every `0x21` connect with old live index intact | **Yes** — clears `fds_synced` on fresh join; deletes FDS + sets `dirty=1` on real reassignment. |
| `0x2D874` (`wake_hook`) | `0x2D` | State 3/4 wake before `AIRCR` | **Yes** — unchanged (RAM wake marker `1 -> 2`). |
| `0x2D8B8` (`buttonoff_then_shutdown`) | `0x2D` | Button-off before `shutdown_33828` | **Yes** — flushes unsynced clean membership (or invalidates if strict button-off toggle chosen). |
| `0x2D8D2` (`save_then_shutdown`) | `0x2D` | Auto-sleep before `shutdown_33828` | **Yes** — saves RAM + flushes unsynced clean membership (or deletes FDS if secondary timed out). |

**Only gap without a new app hook:** Direct immediate invalidation on secondary
search timeout (`0x30678`, located in **page `0x30`**). Adding a hook at
`0x30678` would require erasing/writing **two app pages** (`0x30` + recomputed
CRC correction bytes in `0x2F`), re-incurring one-way app-flash brick risk on a
sealed unit. Keeping app pages `0x2C`, `0x2D`, `0x2F` **100% byte-identical**
and purging secondary timeout on next sleep/button-off is strongly recommended.

**Safe page-0x36-only restaging sequence (critical for an already-v2 unit):**
Because the deployed v2 app pages `0x2C`/`0x2D` already branch to fixed entry
addresses in page `0x36` (`0x36000..0x3621F`), restaging page `0x36` via
one-word-per-session Q26 writes must preserve every existing entry address and
apply changes in **two strictly ordered phases**:
1. **Phase A (append new code):** Stage all new `_v3` functions and literal
   pools at `0x36544..` first. Throughout every session in Phase A, existing
   trampolines at `0x36000..0x3621F` continue executing the intact `_v2` code!
2. **Phase B (flip trampolines):** Only after all Phase A words are written,
   stage the ~6 modified 4-byte `b.w` trampoline words at the existing hook
   entry points (`restore_hook`, `reset_hook`, `disconnect_hook`,
   `accepted_seq_hook`, `connect_seq_hook`, `save_then_shutdown` /
   `buttonoff_then_shutdown`) — flipping `restore_hook` last or atomically per
   hook so no half-staged `_v3` function is ever called.
- **Estimated staging cost:** ~220–280 word-sessions for Phase A + ~6–10
  sessions for Phase B (still zero writes to app pages `0x26..0x35`, leaving
  app CRC `0x1c4c60e0` untouched).
- **Impact on `crc32_page36` and `installer_entry`:** `page36` CRC32 changes;
  on an already-v2 unit `installer_entry` is **not executed at all** (no app
  pages change!). For a fresh install from stock `0.116`, `build_nrf_membership_v2.py`
  automatically computes the new `page36` CRC32 in the manifest for
  `installer_entry_v2`.

### 3.3 Proposed RAM Layout (`0x20009700..0x2000977F`)

Located above initial MSP (`0x20009688`, stack grows downward) and well below
`SCRATCH` (`0x2000A000`), completely isolated from stock FDS buffer `0x20006650`:

| Address | Size | Name | Contents |
|---|---:|---|---|
| `0x20009700..0x20009713` | 20 B | `REC` | Unchanged v2 retained RAM record (`L508` active OR `CLRD` sentinel) |
| `0x20009720..0x2000973F` | 32 B | `WORK` | `+0` `accepted_seq`, `+1` `valid`, `+2` `dirty`, `+3` `fds_synced`, `+4` `fds_in_flight`, `+5` `fds_gc_retry`, `+6` `fds_writes_this_boot`, `+7` `fds_flags` (bit0=`cb_reg`, bit1=`has_record`, bit2=`was_secondary`), `+8..11` `last_fds_write_tick` (u32), `+12..17` `cached_fds_tuple` (6 B), `+18..19` pad, `+20..23` `pending_op_flags` |
| `0x20009740..0x20009757` | 24 B | `FDS_BUF` | Dedicated **4-byte-aligned** static payload buffer for async `fds_record_write`/`update` |

### 3.4 Flash Wear Estimate (Join/Change vs. Sleep vs. Attack)

Verified hardware/FDS parameters:
- nRF52832 NVMC endurance: **10,000 erase cycles per physical flash page** (`30,000` total page erases across the 3-page FDS ring).
- Stock baseline wear: `shutdown_33828` calls `0x2DFE0` (record 2 mode save, 4 words) on **every sleep and button-off**, and `main()` calls `fds_gc()` (`0x2C51C`) on **every boot**, which erases any data page with `can_gc == 1`. Thus stock *already* consumes ~1 page erase per sleep/wake cycle (~30,000 cycles = ~20.5 years at 4 sleep/wake cycles/day).

| Trigger Strategy | Extra FDS Writes / Normal Ride (4 sleeps, 20 mode changes, same Garmin) | Extra Page Erases / Year (300 rides/yr) | Worst-Case RF Spam (24 h continuous) | Assessment |
|---|---:|---:|---:|---|
| **Naive: write on every `0x22` / sleep** | 24 writes (~216 words) | ~600–1,200 extra erases (can dirty *both* data pages per boot!) | ~200+ page erases/day -> **exhausts flash in ~5 months** | **Unsafe / Rejected** |
| **Write on every bare `0x21` (no diff/limit)** | 1–4 writes (Garmin retransmits `0x21`) | ~300–600 extra erases | ~200+ page erases/day (forged `0x21`/`0x20` loop) -> **exhausts flash in months** | **Unsafe / Rejected** |
| **Proposed: confirmed join/change + diff-coalesce + 60 s cooldown + cap 4/boot** | **0 writes** (same Garmin) / **1 write** (new Garmin or role change) | **~1–10 extra erases/year** (< 0.1% of rated endurance over 10 years!) | Max 4 writes/boot; without reboots capped at 4 writes total (~0 extra erases); even with `W 0x13` reboot-spam every 5 s, ~17k words/day (~8 erases/day) — limited by BLE link turnaround & battery life (~12–15 h max runtime = ~4 erases/charge) | **Safe / Recommended** |

---

## 4. Offline Verification Plan, Limitations & Go/No-Go Recommendation

### 4.1 Offline Verification Plan (Unicorn 2.1.4 + Real Stock FDS Code)

Currently, `tools/test_nrf_membership_v2.py` stubs out `0x2F5F0` and `0x2F63C`
(`STUBS` set). **Do not use FDS stubs for verifying this design.** Instead,
extend the Unicorn harness to execute the **real stock FDS, `nrf_fstorage_sd`,
and `nrf_atfifo` code** over a 3-page (`0x75000..0x77FFF`) NVMC shadow-flash
model:

1. **Unicorn NVMC + SoftDevice flash model:**
   - Map `0x75000..0x77FFF` (3 × 4 KiB) initialized to `0xFF`, and write
     `BOOTLOADERADDR = 0x78000` at `0x00000FF8` (and `0x10001014`).
   - Intercept `svc 0x28` (`sd_flash_page_erase`) and `svc 0x29`
     (`sd_flash_write`) inside `FUN_00032f50` / `FUN_00030d08`: enforce real
     NVMC bit-AND semantics (`dst &= src`, fail on `0 -> 1` bit flip or
     unaligned/out-of-range writes), queue `NRF_EVT_FLASH_OPERATION_SUCCESS`
     (or injected `ERROR` / power-cut abort), and deliver via `SWI2_IRQHandler`
     (`0x26DD0`) -> `0x314E8` (`svc 0x4B` `SD_EVT_GET`) -> `0x30D08`.
   - Support **step-accurate power-cut fault injection** after *every* single
     `svc 0x29`/`0x28` call (0, 1, 2, 3, 4, 5) so torn writes and torn GC swaps
     are tested against real stock `FUN_000329e8` (`pages_init`) and
     `FUN_000349dc`!
2. **Mandatory offline test suite (all passing before any live consideration):**
   - **T-FDS-01 (Cold boot persistence):** Join (`0x21`) + accept (`0x22`),
     verify exactly 1 FDS record written (`0x4C35/0x0801`), wipe all RAM
     (`0x20000000..0x2000FFFF` zeroed/0xAA), cold-boot -> verify restored
     index `1..5`, count `0..4` (main only), channel ID, open order
     `[shared, 0, 1]`, **zero page `0x12` responses**, and `0x22` control works.
   - **T-FDS-02 (Warm wake precedence & zero flash wear):** After persist, run
     5 sleep/wake + button-off/on cycles + 20 `0x22` mode changes + identical
     `0x21` re-assertions -> verify RAM Tier 1 restores exact `last_seq`, and
     **zero additional `svc 0x29` writes** occur for `0x4C35`.
   - **T-FDS-03 (Invalidation matrix):** Verify durable FDS deletion on:
     addressed `0x20`, broadcast `0x20` (before `0x301B4` timer), `W 0x13`
     (both normal drain completion AND forced flash-busy timeout with `"CLRD"`
     sentinel recovery on next boot), and live reassignment (`1 -> 2`, `2 -> 1`,
     changed `shared_devnum`). Verify `0x20` aimed at *other* index (`target=2`
     on main `index=1`) does **NOT** invalidate RAM or FDS!
   - **T-FDS-04 (Torn writes & duplicate `record_id` resolution):** Inject
     power loss after `FUN_000349dc` step 0, 2, 3, and **between step 1 and
     step 5** during both active-update and tombstone-update; cold-boot and
     verify highest-`record_id` wins and stale records never resurrect.
   - **T-FDS-05 (GC & `0x8606` stress):** Fill both FDS data pages with dummy
     dirty records until `0x8606` triggers -> verify single-shot `fds_gc()`
     recovery without calling `FUN_00029390`, and verify all 17 stock settings
     (`0x1112..0x1122`) read back byte-identical before and after.
   - **T-FDS-06 (Malformed / versioned records):** Inject corrupt CRC, bad
     magic, `schema_ver=1/3`, `fw_gen=2/4`, `length_words=5`, `index=0/6`,
     `sub_count=5`, `shared_devnum=0`, `flags=0/2` -> verify fail-safe index 0,
     zero calls to `0x2CB78`/`0x2CC34`/`0x29390`, and cleanup delete enqueued.
   - **T-FDS-07 (Rate-limit & wear DoS):** Spam 50 alternating `0x21`/`0x22`
     changes within 10 s -> verify cooldown + per-boot cap (`<= 4`) hold.
   - **T-FDS-08 (Stock `0.116` compatibility):** Boot unmodified stock
     `L508_NRF52832_S313_APP.bin` over the flash image containing an orphaned
     `(0x4C35, 0x0801)` record -> verify `fds_init`, all 17 settings loads,
     `0x2DFE0` mode save, and `fds_gc()` complete cleanly with zero errors.
   - **T-FDS-09 (Page-0x36-only restage simulation):** Simulate two-phase
     word-by-word restaging from deployed `v2` `page_36.bin` to `v3`
     `page_36.bin`, asserting app pages `0x2C`/`0x2D`/`0x2F` are byte-identical
     to v2, CRC32 stays `0x1c4c60e0`, and the unit remains bootable and
     functional after *every single intermediate word session*.

### 4.2 Limitations (What Offline Emulation Cannot Prove)

- Real S313 SoftDevice flash arbitration latency during simultaneous BLE + ANT+
  radio activity (specifically whether `W 0x13`'s 500 ms drain window always
  completes before timeout on live radio load).
- Actual `BOOTLOADERADDR` and `NRF_DFU_APP_DATA_AREA_SIZE` in Magene's closed
  bootloader (whether stock DFU preserves all 3 FDS pages).
- Real Li-Po low-voltage cutoff brownout behavior across NVMC programming.
- Physical Garmin Edge/Forerunner head-unit behavior when a tail light cold-boots
  days later with a persisted index (e.g., whether Garmin accepts it immediately
  or expects a fresh `0x21` after a multi-day gap or network edit).
- S313 non-interference with RAM `0x20009740..0x2000977F` (inferred free,
  unverified without S313 binary or live telemetry).

### 4.3 Go / No-Go Recommendation & Phased Implementation Plan

**Recommendation:**
- **Offline prototype & verification:** **GO.** The design is clean, fits in
  `2,748` free bytes of page `0x36` with >1.6 KiB headroom, keeps all app pages
  (`0x2C`/`0x2D`/`0x2F`) **100% byte-identical** (zero one-way app-page flash
  risk!), fixes the existing v2 `disconnect_hook` over-invalidation bug, and
  adds virtually zero flash wear (`~1–10` extra page erases/year).
- **Live deployment on the sole sealed unit:** **CONDITIONAL / DEFER (NO-GO until
  offline gates pass AND owner confirms the practical need).** Because deployed
  v2 *already* survives automatic sleep, charging, and long-press button-off/on,
  the incremental benefit of FDS is strictly **deep-discharge / battery-loss
  survival** — traded against ~230–290 additional Q26 page-`0x36` restaging
  sessions on a sealed unit with no spare/SWD. Even though page `0x36` lies
  outside the app CRC and Phase A/B staging preserves bootability, every live
  flash session carries non-zero operational risk.

**Phased plan (if owner approves proceeding offline):**
1. **Phase 1 (Offline FDS harness):** Build the 3-page NVMC shadow-flash +
   real-stock-FDS Unicorn test fixture and verify unmodified stock `0.116` +
   deployed `v2` pass `fds_init` / `load_light_settings` / `0x2DFE0` / `fds_gc`.
2. **Phase 2 (Offline v3 assembly & builder):** Append `_v3` routines above
   `0x36544` in `tools/nrf_membership_v2_far.S` (or a new `v3` source preserving
   all `0x36000..0x36543` addresses), keep app pages `0x2C`/`0x2D`/`0x2F`
   byte-identical, and enforce two-phase restage ordering (append first, flip
   trampolines last).
3. **Phase 3 (Full offline verification):** Pass `T-FDS-01` through `T-FDS-09`
   plus all existing 96/96 v2 regression/policy tests.
4. **Phase 4 (Separate owner go/no-go gate):** Review final page-`0x36` diff
   word count, manifest digests, and whether deep-discharge survival justifies
   live page-`0x36` restaging on the sealed unit (or defer directly to the
   clean-room `firmware/open_nrf52` target once its ANT stack is built).

---

## 5. Owner Decisions (Recorded) — Parked

1. **Button-off / long-press policy (`0x2D8B8`): KEEP PRESERVE.**
   Long-press off/on continues to preserve membership in both retained RAM and
   (for the future FDS tier) flash. It is not a network-forget gesture; explicit
   page `0x20` disconnect / user reset remain the invalidation paths.
2. **Deletion mechanism: USE INTERNAL `FDS_OP_DEL_FILE`.**
   Prefer the already-linked zero-allocation file-delete primitive
   (`0x32DCC`/`0x32DE8`/`0x32F74`, op=5, `0x2AFE0`) for invalidating
   `file_id=0x4C35`, subject to the offline torn-write/GC tests in §4. The
   public-API tombstone remains a fallback only if offline implementation
   review finds the internal path unacceptable.
3. **Secondary search timeout (`0x30678`, page `0x30`): PAGE-`0x36`-ONLY DEFER.**
   Keep app pages `0x2C`/`0x2D`/`0x2F` untouched; defer stale secondary
   cleanup to the next sleep/button-off. Owner is unsure whether the L508 even
   supports secondary lights; multi-light/secondary behavior is recorded as
   unverified and is not a blocker for this parked design.
4. **Moved-to-new-Garmin UX: ACCEPT ONE RESET/FORGET CYCLE.**
   Switching a cold-booted main light to a different Garmin may require one
   reset / `W 0x13` / explicit disconnect before the new membership is
   persisted. Do not add old-shared-channel close logic for this rare case.
5. **Target deployment scope: DESIGN BASELINE ONLY; PARKED.**
   Do not restage or flash a v3 FDS image onto the sealed `0.116` unit for now.
   Keep this document as the design baseline for `firmware/open_nrf52` or a
   future explicit project; revisit only if deep-discharge persistence becomes
   a priority.

**Parking note:** Any future implementation should re-check the current page-`0x36`
snapshot, update the manifest/pins, and pass the §4 offline tests before live
consideration.
