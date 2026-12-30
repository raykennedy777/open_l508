# L508 nRF52832 — offline preparation for the first app-page flash write

**Classification:** Strictly offline. No BLE, hardware, live device, SWD or
SoftDevice binary was accessed. Stock firmware and existing tools/docs were
not modified. New artifacts are limited to:

- `tools/poc_nrf_flash_chain.py` — full-path Unicorn flash-write chain harness
- `tools/build_nrf_testapp.py` — reproducible test-app builder + CRC verifier
- `builds/nrf_testapp_l508.bin` — minimal 2-byte observation test app
- `builds/nrf_testapp_crc_l508.bin` — CRC32-preserving candidate
- `docs/nrf52-security-and-dfu/NRF_FLASH_WRITE_PREP.md` — this note

Stock image (unmodified):
`stock_firmware/nrf52/L508_NRF52832_S313_APP.bin`, base `0x26000`, length
`63196` (`0xF6DC`), SHA-256
`e3b1161bb37e53262ef745346682d483b72cb7ab0d401af3ee24c4a4823d356d`,
standard CRC32 `0x1c4c60e0`, page-0x2F cumulative CRC32 `0x7361f17e`.

---

## 1. Result summary

1. **One app-page erase + rewrite via ROP is feasible offline.** A real-code
   chain copies flash page `0x2F` (`0x2F000..0x2FFFF`) into safe RAM scratch
   `0x2000A000..0x2000AFFF` using `block_copy`, disables the SoftDevice
   through the app's own SDH-disable wrapper, issues `svc 0x28` (page erase,
   page `0x2F`) and `svc 0x29` (1024-word write from scratch), then executes
   the real AIRCR reset sequence. The identical-page rewrite preserves the
   image CRC32 exactly (`0x1c4c60e0`) and needs no bootloader CRC skip.
2. **Minimal observation patch is built and verified offline.** One byte at
   `0x2F08C` changes the DIS firmware-revision immediate `0x74` → `0x75`, so
   `"0.116"` → `"0.117"`. Size/base/vector table and all other pages are
   unchanged. Its app CRC32 becomes `0x2a29bf19` (not stock).
3. **CRC32-preserving candidate is feasible in the same page** and built:
   stock CRC32 `0x1c4c60e0` is restored by four correction bytes in
   unreachable alignment padding (`0x2F7C6/7`, `0x2FE76/7`). **Caveat:** the
   current single-request chain can patch one 16-bit scratch location, not
   three, so this candidate is not yet flashable by the prepared single-Q26
   chain (see §6.4). The minimal test app is flashable by the chain, but its
   CRC change requires either the unverified GPREGRET2 CRC-skip path or a
   future chain extension before a live test.
4. **Next live flash stage should still be the identical-page rewrite first.**
   It leaves the CRC/image logically identical and tests the actual S313
   SVC/disable/flash/reset path on the sealed unit with the smallest success
   criterion. Stop rules are in §9.

---

## 2. Target page map and RAM scratch

### 2.1 Flash map assumptions

| Region | Range | Status |
|---|---|---|
| MBR / SoftDevice S313 | `0x00000..0x25FFF` | inferred from app base `0x26000`; binary absent |
| App image | `0x26000..0x356DB` (`63196` B) | **confirmed** stock BIN |
| App page `0x2F` | `0x2F000..0x2FFFF` (BIN `0x9000..0x9FFF`) | **confirmed** target page |
| App pages `0x26..0x34` | full 4 KiB pages | **confirmed** stock BIN |
| App page `0x35` | `0x35000..0x356DB` image; `0x356DC..0x35FFF` outside BIN | **confirmed / unknown tail** |
| Bootloader / MBR params / settings | inferred standard `0x78000..0x7FFFF` | **not read**; binary/settings absent |
| UICR | `0x10001000..` | **not read** |

The chain targets only page `0x2F` (page number `47 = 0x2F`, address
`0x2F000`). The shadow-flash model asserts all erase/write ranges are inside
`[0x2F000, 0x30000)`. No bootloader/SoftDevice/settings/UICR address is
touched.

### 2.2 Safe scratch RAM choice

`SCRATCH = 0x2000A000..0x2000AFFF` (4 KiB, word-aligned).

Rationale (all **inferred**, not hardware-verified):
- nRF52832 has 64 KiB RAM `0x20000000..0x2000FFFF`.
- SoftDevice RAM is documented in `docs/hardware-and-protocols/HARDWARE_AND_PROTOCOL.md` as
  `0x20000000..0x2000330F`.
- App initial data/BSS/heaps/buffers occupy `0x20003310..0x20009687`; the
  vector-table initial MSP is `0x20009688`, so the stack grows downward below
  that address.
- True PC-relative RAM literal references in the stock app stop at
  `0x2000767c`; no app literal points into the chosen scratch page.
- `0x20009688..0x2000FFFF` (~27 KiB) is above the initial MSP and not used by
  the documented app/SD layout. `0x2000A000` is >2 KiB above MSP and does not
  overlap the chain's stack overwrite (`S-0x10D..S+0xBF` for modeled stacks
  near `0x20009600` / `0x20007900`).

**Unverified:** confirm S313 does not reserve/use RAM above the app MSP or
permit app access to it (no S313 datasheet/API note covers this directly).

---

## 3. SoftDevice flash API semantics and wait strategy

Sources: bundled SDK `components/softdevice/s132/headers/nrf_soc.h`,
`nrf_sdm.h`, and `nrf_svc.h`.

- `SOC_SVC_BASE = 0x20`; `SD_FLASH_PAGE_ERASE = SOC_SVC_BASE + 8 = 0x28`;
  `SD_FLASH_WRITE = SOC_SVC_BASE + 9 = 0x29`.
- App has exactly one `svc 0x28` site (`0x32E6E`) and one `svc 0x29`
  site (`0x32E64`), both inside `FUN_00032e0c` (FDS flash helper).
- App also has `svc 0x11` (`SD_SOFTDEVICE_DISABLE`, `SDM_SVC_BASE=0x10 + 1`)
  at `0x313D2` inside the app's SDH disable wrapper `0x313AC`.
- App has `svc 0x4b` at `0x314EC` (consistent with
  `SD_EVT_GET = 0x2C + 31 = 0x4B`), `svc 0x4c` at `0x2E5CE`
  (`SD_TEMP_GET = 0x2C + 32 = 0x4C`), and `svc 0x11`; this is strong
  evidence S313 shares the S132 SDK SVC numbering, though the S313 binary is
  absent and runtime acceptance remains **unverified**.

### 3.1 With SoftDevice enabled (asynchronous)

Per `nrf_soc.h`:

- `sd_flash_write(p_dst, p_src, size)` / `sd_flash_page_erase(page_number)`
  initiate a flash command; completion is delivered as **exactly one**
  SoftDevice event:
  - `NRF_EVT_FLASH_OPERATION_SUCCESS = 2`
  - `NRF_EVT_FLASH_OPERATION_ERROR = 3`
  read via `sd_evt_get(uint32_t *p_evt_id)` (SVC `0x4B`).
- `p_src` must not be modified until `FLASH_OPERATION_SUCCESS/ERROR`.
- A second command before completion returns `NRF_ERROR_BUSY = 0x11`
  (consistent with app check `cmp r0,#0x11` at `0x32E72`).
- Reset immediately after acceptance would race an in-flight erase/write;
  this is unsafe.

### 3.2 With SoftDevice disabled (synchronous — chosen mechanism)

`nrf_soc.h` (same API docs) states:

> If the SoftDevice is not enabled no event will be generated, and this call
> will return `NRF_SUCCESS` when the write/erase has been completed.

`SOC_SVC_BASE = 0x20` is documented as the base for SVCs available when the
SoftDevice is disabled (and `SD_FLASH_*` are in that range). The chain
therefore calls the app's real SDH-disable wrapper **before** any flash SVC:

1. `0x313AC` checks SDH state byte at `0x20003734` (nonzero at normal
   runtime) and FDS busy byte at `0x2000613C` (zero when idle), notifies SDH
   observers, enters the app critical section, executes `svc 0x11` at
   `0x313D2`, runs real cleanup `0x33850` / `0x334dc(3)`, restores state and
   returns.
2. With SD disabled, `svc 0x28` and `svc 0x29` complete synchronously; the
   chain does not need `sd_evt_get` polling or event-queue consumption.
3. After `svc 0x29` returns success, the chain takes reset directly from the
   SVC success epilogue's popped PC.

**Unverified hardware items:** actual `sd_softdevice_disable` behavior while
BLE is connected, wrapper observer callbacks on real app state, S313 flash
range enforcement for page `0x2F`, BPROT/ACL protection, and whether
flash SVCs remain callable/blocking after disable exactly as SDK docs state
for S313.

### 3.3 Modeled vs real boundary in the harness

The harness intercepts the three `svc` instructions only:

| SVC site | Instruction | Harness model |
|---|---|---|
| `0x313D2` | `svc 0x11` | returns `r0=0`, sets `sd_disabled=True` |
| `0x32E6E` | `svc 0x28` | asserts `sd_disabled`, `r0=0x2F`; applies erase to shadow flash; returns `r0=0` |
| `0x32E64` | `svc 0x29` | asserts `sd_disabled`, args `(0x2F000,0x2000A000,0x400)`; applies 1024-word NVMC AND write to shadow flash; returns `r0=0` |

No real SoftDevice code is executed. All app code/gadgets before and after
those sites are real stock BIN bytes.

---

## 4. ROP chain design (identical-page rewrite)

### 4.1 Stage 1 — unchanged Q 0x22 + Q 0x26 entry

Same proven entry as `docs/nrf52-security-and-dfu/NRF_Q26_ROP_CHAIN.md`:

- Q 0x22 request `51 22 05 00 01 13 68` with node bytes
  `20 00 df 94 02 00 00 00 00 00` → response[5..12] gives
  saved `r4 = 0x20006813`, saved `LR = 0x000294df`.
- Q 0x26 `chunk_len=256` overwrite → `FUN_0002ff48` epilogue jumps to
  `0x294DE`, whose descriptor calls real `FUN_0002e30c` with
  `r0 = STAGE2_SRC`, `r1 = stage2_len`; `FUN_0002e30c` copies bytes onto
  the caller stack via real `block_copy`.

### 4.2 Chain layout chosen to fit a ≤248-byte BLE write

Live baseline had `ATT MTU=251` (`write budget 248 B`). Because request data
copied by Q 0x26 starts at `request[11]`, a 248-byte BLE write can control
`DATA_AREA[0..236]` (`DATA_AREA = 0x20006804`).

Layout used (`K_LR = 0x20`, chain start `DATA_AREA[0x24]`):

| DATA_AREA offset | Bytes | Meaning |
|---|---|---|
| `0x04..0x07` | `0d e3 02 00` | descriptor target `FUN_0002e30c | 1` (`0x0002e30d`) |
| `0x08..0x09` | stage2 length | `0x01B1` (identical) / `0x01C9` (testapp) |
| `0x0F` | `00` | descriptor `a=0` |
| `0x10` | `01` | byte used by SVC success path (`[r4+0x10] != 0`, `r4=DATA_AREA`) |
| `0x11..0x12` | `00 00` | descriptor `b` (unused since `a=0`) |
| `0x17..0x1A` | `08 68 00 20` | descriptor `d = 0x20006808` (table in DATA_AREA[0x04]) |
| `0x1B..0x1E` | `1b 67 00 20` | descriptor `c = STAGE2_SRC = 0x2000671b` |
| `0x1C..0x1F` | (overlaps c) | stage-2 saved r4 (unused) |
| `0x20..0x23` | `cf ef 02 00` | stage-2 saved LR = `0x2efcf` → pop gadget `0x2EFCE` |
| `0x24..` | chain words | caller stack `S` onwards |

`STAGE2_SRC = DATA_AREA + 0x20 - 0x109 = 0x2000671b`; source offset
`0x105` maps to `S-8`, `0x109` maps to `S-4`, `0x10D` maps to `S`. No
absolute stack address appears in the payload.

### 4.3 Real gadgets/functions used

| Address | Real code | Role |
|---|---|---|
| `0x000294DE` | `dispatch_scheduled_events+0x16` | descriptor load + `blx r2` into `FUN_0002e30c` |
| `0x0002E30C` | `FUN_0002e30c` | `block_copy(sp+3, r0, r1)` stack staging |
| `0x00026464` | `block_copy` | byte/word copy; called with `r0=0x2000A000, r1=0x0002F000, r2=0x1000` |
| `0x0002EFCE` | `pop {r0,r1,r2,r3,r4,pc}` | chain dispatcher |
| `0x000328A0` | `pop {r4,r5,lr}; bx r3` | 3-word call stub (`r3=target`) |
| `0x0002B184` | `pop {r4,lr}; bx r2` | 2-word call stub (`r2=target`) |
| `0x000346CE` | `strb r0,[r1]; lsrs r0,#8; strb r0,[r1,#1]; bx lr` | 16-bit scratch patch (testapp only) |
| `0x000313AC` | app SDH disable request wrapper | calls real `svc 0x11` site `0x313D2` + observer cleanup |
| `0x00032E6E` | `svc 0x28` inside `FUN_00032e0c` | page erase (`r0=0x2F`) |
| `0x00032E64` | `svc 0x29` inside `FUN_00032e0c` | flash write (`r0=0x2F000, r1=0x2000A000, r2=0x400`) |
| `0x00032E3C` | success epilogue `pop {r4,r5,r6,r7,r8,pc}` | returns to next chain word / reset |
| `0x0002C816` | W 0x13 reset sequence `AIRCR=0x05FA0004` | reset after write completion |

Post-SVC continuation: after `svc 0x28`/`0x29`, `r0=0`; code flows
`0x32E70` → `0x32E8A` (`ldrb r0,[r4,#0x10]` = `DATA_AREA[0x10]=1`) →
`0x32E3C` pop frame. The erase frame's last word is `0x2EFCF`; the write
frame's last word is `0x2C817` (reset code).

### 4.4 Exact chain word counts and wire lengths

- **Identical rewrite:** 41 words (`164` bytes), chain offsets
  `DATA_AREA[0x24..0xC7]`, `stage2_len=0x1B1`, required BLE wire length
  `211` bytes (≤248), wire SHA-256
  `22731829201f4005821c21f901e036bae5ccd6a23dcc46953ef4029a99957f08`.
- **Minimal test app (one 16-bit patch):** 47 words (`188` bytes), chain
  offsets `DATA_AREA[0x24..0xDF]`, `stage2_len=0x1C9`, required BLE wire
  length `235` bytes (≤248), wire SHA-256
  `17648d0ffefef7ab13ff41db8a4d4aa55e060eb8a153607563c0244e6634769a`.

Breakdown (words):
- copy call: 9 (`pop6` + `0x328A0` stub 3)
- optional patch store: 6 (uses preserved `LR=0x2EFCF` and `bx lr`)
- SDH disable wrapper call: 8 (`pop6` + `0x2B184` stub 2)
- erase SVC: 12 (`pop6` setup + 6-word success frame)
- write SVC: 12 (`pop6` setup + 6-word success frame, last PC = reset)

### 4.5 Identical-page rewrite feasibility

**Feasible, no blocker found offline.** The 4 KiB page is fully copied from
flash into RAM scratch before any erase. The erase and write use the same
page address/length; the write source is the scratch copy. Post-write shadow
image equals stock byte-for-byte and CRC32 equals `0x1c4c60e0`.

---

## 5. Minimal single-page observation test app

### 5.1 Patch location and observable effect

Page `0x2F` contains `FUN_0002f020` (`0x2F020`), which builds BLE DIS fields.
At `0x2F086..0x2F096`:

```
0x2F08C: 74 23        movs r3,#0x74   ; minor = 116
0x2F08E: 00 22        movs r2,#0x0    ; major = 0
0x2F090: 0f a1        adr r1,[0x2F0D0]; format "%d.%03d"
```

Changing `0x2F08C` from `0x74` to `0x75` (bytes `75 23`) yields
`movs r3,#0x75`; DIS Firmware Revision string changes `"0.116"` →
`"0.117"`. No vector table, entry point (`0x263C1`), size (`0xF6DC`),
or other page changes.

### 5.2 Built candidates and verification

| Artifact | Size | SHA-256 | CRC32 | Diff |
|---|---|---|---|---|
| `builds/nrf_testapp_l508.bin` | 63196 (`0xF6DC`) | `78926252fa29778597b135926429bf3c214ccb9815bb5c6f3500136c6a0ebd49` | `0x2a29bf19` | `0x2F08C: 74→75` (1 byte) |
| `builds/nrf_testapp_crc_l508.bin` | 63196 (`0xF6DC`) | `db349e3cdebfbd882a8bd7943be441c6e9048890dc3c204a38a6d0662be1bfab` | `0x1c4c60e0` (== stock) | `0x2F08C:74→75`, `0x2F7C6:00→4f`, `0x2F7C7:00→3e`, `0x2FE76:00→09`, `0x2FE77:00→ec` |

Verification performed by `tools/build_nrf_testapp.py`:
- size and base unchanged (`0x26000`, `63196` bytes);
- vector table first `0x100` bytes unchanged (MSP `0x20009688`, reset
  `0x263C1`);
- only page `0x2F` differs; pages `0x26..0x2E` and `0x30..0x35` identical;
- revision instruction decodes as Thumb `movs r3,#0x75`
  (`0x2375` little-endian `75 23`);
- CRC-preserving candidate CRC32 equals `0x1c4c60e0` exactly.

Observable BLE change: DIS Firmware Revision `0.116` → `0.117`.
Unverified live: phone/app/peer acceptance of `0.117`, and whether any
other component compares the DIS string.

---

## 6. CRC32 boot validation and CRC-preserving patch investigation

### 6.1 SDK boot validation path and stock CRC

The official `.dat` init packet has
`boot_validation[0].type = 1 (VALIDATE_GENERATED_CRC)` (empty bytes), and
`app_size=63196`. SDK mapping (`nrf_dfu_types.h`,
`nrf_dfu_validation.c`):

- `boot_validation_type_t` numeric `1` is `VALIDATE_CRC`.
- `postvalidate_app()` calls `boot_validation_extract(..., default=VALIDATE_CRC)`.
  For `VALIDATE_CRC`, the bootloader computes
  `crc32_compute(start_addr, data_len, NULL)` over the received application
  image and writes that 32-bit value to
  `s_dfu_settings.boot_validation_app.bytes[0..3]`.
- `nrf_dfu_validation_boot_validate()` compares a recomputed
  `crc32_compute(data_addr, data_len, NULL)` against the stored value.
- `nrf_dfu_validation_activation_prepare()` runs the `is_trusted=true`
  postvalidate path that stores this validation record and marks bank 1 valid.

The bundled SDK subset does not include `components/libraries/crc32/crc32.c`
only its `tree.json` entry, and does not include the bootloader startup
caller. However the standard nRF5 SDK `crc32_compute()` is CRC-32/ISO-HDLC
(reflected poly `0xEDB88320`, init `0xFFFFFFFF`, xorout `0xFFFFFFFF`), and
the live/offline restoration evidence confirms it for this firmware:
`logs/nrf_restore_20261230/layout.log` cumulative page CRCs and the live DFU
final data CRC32 `0x1c4c60e0` match Python `zlib.crc32()` over the stock
BIN exactly (and page `0x2F` cumulative CRC `0x7361f17e`).

**Stock app CRC32 (SDK/zlib algorithm): `0x1c4c60e0` over 63,196 bytes.**

Magene's specific bootloader build/time and whether it actually enforces the
stored CRC remains **inferred**, not independently read from device settings.

### 6.2 Correction-byte safety analysis

CRC32 is linear over GF(2); changing 1 bit in the revision immediate changes
the CRC predictably. Restoring a 32-bit CRC needs 32 bits of independent
writable freedom: four correction bytes at known offsets in the app image
(5 changed bytes total including the revision byte).

Page `0x2F` contains two unreachable alignment-padding pairs, both `0x00` in
stock:

- `0x2F7C6..0x2F7C7`: padding between the unconditional
  `b.w 0x31086` at `0x2F7C2` and the literal-pool word at `0x2F7C8`
  (used by `ldr r0,[0x2F7C8]` at `0x2F7A6`).
- `0x2FE76..0x2FE77`: padding between `FUN_0002fdde` ending in
  `bx r0` at `0x2FE74` and `FUN_0002fe78`.

Neither address is decoded as an instruction, a branch target, a literal-pool
target, or a referenced data byte. Modifying them does not affect behavior.
No second page is needed.

### 6.3 CRC-preserving candidate result

Solving the 32x32 GF(2) CRC linear system for positions
`0x2F7C6, 0x2F7C7, 0x2FE76, 0x2FE77` after the `0x74→75` revision change
gives correction bytes `4f 3e 09 ec`. The built candidate
`builds/nrf_testapp_crc_l508.bin` has CRC32 exactly `0x1c4c60e0`, identical
to stock, with all five changed bytes inside page `0x2F`.

### 6.4 Chain capacity blocker for flashing the CRC-preserving candidate

The candidate is a valid CRC-preserving image, but the prepared single-Q26
chain cannot yet flash it:

- Chain word budget within a 248-byte BLE write is limited to 50 words
  (`DATA_AREA[0x24..0xEC]`); the layout supports at most 51 words before the
  end of DATA_AREA (`0xF2`).
- Base chain (copy + disable + erase + write) = 41 words.
- One 16-bit scratch store costs 6 words → minimal test app total 47 words
  (fits).
- CRC-preserving candidate needs three 16-bit stores (revision at `0x08C`,
  correction pair at `0x7C6`, correction pair at `0xE76`) = 18 words →
  total 59 words, exceeding both the 248-byte wire budget and DATA_AREA.
- Using the revision word's two free immediate bytes (`0x08C`, `0x08E`) still
  needs at least 4 correction bytes (two separate 2-byte pairs), i.e. three
  store locations; no contiguous 4-byte unreferenced padding region exists in
  page `0x2F` (all >=2-byte gaps are at most 2 bytes except referenced literal
  pools).
- No second page is needed for the image diff; the limitation is ROP chain
  payload space/count, not page count.

**Fallback recommendation:** either (a) extend the chain/staging (e.g., a
verified >248-byte BLE long write if the GATT server supports it, or a
separate verified multi-write strategy) to flash the CRC-preserving candidate,
or (b) for the minimal 2-byte app use the SDK's
`NRF_BL_APP_CRC_CHECK_SKIPPED_ON_GPREGRET2` path (bit 1 of GPREGRET2 at
`0x40000520` after disabling SoftDevice, then reset). Option (b) is
**unverified** on Magene's bootloader (whether that config was built, whether
GPREGRET2 is retained/cleared, whether recovery from CRC failure works). Do
not assume it. The identical-page rewrite needs neither mechanism.

---

## 7. Offline harness results

Command:

```sh
.venv-emu/bin/python tools/poc_nrf_flash_chain.py
```

Observed deterministic output summary (both variants, three configurations
each: stack `0x20009600` with 0xAA dirty tail, stack `0x20007900` with 0xAA
dirty tail, stack `0x20009600` with zero tail):

- **Identical rewrite:**
  - `wire_len=211`, `wire_sha256=22731829201f4005821c21f901e036bae5ccd6a23dcc46953ef4029a99957f08`,
    `stage2_len=0x1b1`, last DATA_AREA offset `0xc7`
  - SVC calls: `svc 0x11 @0x313d2`, `svc 0x28 @0x32e6e args=(0x2f,0,0)`,
    `svc 0x29 @0x32e64 args=(0x2f000,0x2000a000,0x400)`,
    `src_first_word=0xbd107408`
  - modeled flash ops: erase page `0x2F`, write `1024` words at `0x2F000`
  - touched ranges: only `0x02F000..0x030000`
  - reset AIRCR `0x05fa0004` reached via real reset code `0x2C816`
  - target page SHA-256
    `4c4cb2463f20a292f793746d394a47f037317f942d30e220bdb93f1735e39359`
  - candidate app CRC32 `0x1c4c60e0` == stock
- **Minimal test app:**
  - `wire_len=235`, `wire_sha256=17648d0ffefef7ab13ff41db8a4d4aa55e060eb8a153607563c0244e6634769a`,
    `stage2_len=0x1c9`, last DATA_AREA offset `0xdf`
  - same SVC args/order; extra trace hit at `0x346CE` store gadget
  - target page SHA-256
    `9615cab3ef8820965e1e78fc3029d873daee248ab5411390bb1bc1b5a52e85c2`
  - candidate app CRC32 `0x2a29bf19` (stock `0x1c4c60e0`)
- **Both:** stack-address independence verified at `0x20009600` and
  `0x20007900`; payload contains no absolute stack address; no emulator flash
  writes (only RAM + SCS/NVIC/AIRCR); vector table/size unchanged; only
  page `0x2F` touched.

### 7.1 Directly emulated vs modeled

| Item | Status |
|---|---|
| Q 0x22 priming, Q 0x26 overflow, `FUN_0002ff48` saved `r4`/`LR` control | **directly emulated** real app bytes |
| `0x294DE` descriptor, `FUN_0002e30c`, `block_copy`, pop/call/store gadgets | **directly emulated** real app bytes |
| App page copy flash→scratch, scratch patch, SDH wrapper/observer cleanup, post-SVC success flow, reset sequence | **directly emulated** real app bytes |
| `svc 0x11` disable completion | **modeled** (Unicorn exception hook returns success, sets flag) |
| `svc 0x28`/`svc 0x29` flash behavior + battery/completion | **modeled** as synchronous after disable; shadow flash NVMC semantics; no real S313 flash command |
| `sd_flash_*` async event path (`NRF_EVT_FLASH_OPERATION_SUCCESS/ERROR`, `sd_evt_get`) | **not used by chain**; documented from SDK headers, not emulated |
| App SDH runtime state byte `[0x20003734]=1`, FDS idle | **modeled pre-set** normal runtime state |
| Narrow/SW/BPROT/ACL flash permissions and S313 range checks | **not emulated** |
| Full hardware flash timing, actual reset, bootloader CRC rerun | **not emulated** |

---

## 8. Unverified hardware / SDK items (must be checked or explicitly accepted)

- S313 SVC numbers (`0x11`, `0x28`, `0x29`, `0x4B`) match S132 SDK headers
  (inferred from app sites; S313 binary absent).
- S313 allows `sd_flash_page_erase`/`sd_flash_write` on app page `0x2F`;
  BPROT/ACL/SoftDevice protections do not block it; page is not write
  protected by bootloader or FDS configuration.
- After the app SDH-disable wrapper ultimately executes `svc 0x11`,
  `0x20003734`/observer callbacks behave on live state while BLE is connected;
  `sd_flash_*` calls then synchronously complete (per SDK docs) and return
  `NRF_SUCCESS` before reset.
- The wrapper preconditions on live hardware: SDH state byte at `0x20003734`
  nonzero; FDS state byte at `0x2000613C` zero (no FDS operation in flight).
  The chain has no conditional branch on wrapper return; a busy return would
  skip disable and make the flash SVCs asynchronous (stop condition).
- Real caller stack location `S` and overwrite extent `S-0x10D..S+0xBF` do not
  hit live app data/SoftDevice RAM; chosen scratch `0x2000A000..0x2000AFFF`
  is free on real hardware.
- BLE write with length 211 (identical) or 235 (testapp) bytes is accepted at
  active MTU 251 (live prior test sent 175 bytes; per-ATT write budget 248;
  long-write behavior >248 untested).
- Q 0x22 custom node bytes remain accepted live (previously verified on
  custom AT32 image; response mapping verified); Q 0x26 framing/echo side
  effects on live unchanged.
- Bootloader CRC validation uses the stored stock CRC (`0x1c4c60e0`) and
  rejects the changed minimal app unless GPREGRET2 skip works or the
  CRC-preserving candidate is used; GPREGRET2 build/retention behavior
  unknown; recovery after a broken app remains unproven.
- Actual physical flash erase/write timing, interrupted-write behavior, and
  cold-boot persistence are untested.

---

## 9. Staged live plan and stop rules

### Stage 0 — preconditions (already offline)
- Confirm stock package SHA-256 and `builds/` hashes; fresh baseline
  (battery ≥30%, nRF 0.116, AT32 0.112, sleep 5 min, serial/HW/CC04/settings).
- Confirm fresh recovery path remains available (signed 0.116 DFU from healthy
  app proven; broken-app recovery unproven, so treat flash write as
  risk-accepted and one-shot).
- Run offline harness command and confirm all assertions pass.
- Confirm no other BLE clients/loggers; powered/stationary unit.

### Stage 1 — live identical-page rewrite (first flash target)
Send the same Q 0x22 priming (`51 22 05 00 01 13 68`), verify response mapping
exactly (`r4=0x20006813`, `lr=0x000294df`), then send the 211-byte Q 0x26
identical-page chain payload (SHA-256
`22731829201f4005821c21f901e036bae5ccd6a23dcc46953ef4029a99957f08`,
built deterministically by `tools/poc_nrf_flash_chain.py`'s
`build_q26_request(41, patch=False)` request image, truncated to its first
211 wire bytes).
Expected observable sequence:
1. BLE disconnect at reset (and during SoftDevice disable);
2. same unit re-advertises and reconnects with FW `0.116`, HW `1`, serial
   `[redacted-serial]`;
3. fresh `dump` and `nodes` match baseline; Q 0x22 Node 1 maps stock node
   bytes; app remains healthy.
This tests the SVC paths without changing any byte or CRC. **Stop rules:**
- Stop before sending if baseline/priming/response/battery/MTU differs.
- Stop on no disconnect within timeout, unexpected FW/identity on reconnect,
  corrupted node/settings reports, or second attempt. Never retry, never send
  a second flash chain in the same session.
- If reconnect fails / device silent: do not retry writes; leave unchanged;
  attempt only previously documented normal stock DFU recovery if independently
  authorized and bootloader visible.

### Stage 2 — minimal observation app (only after Stage 1 passes and CRC path decided)
Before any live minimal-app write, resolve one of:
- **Preferred:** extend/verify a chain that flashes the CRC-preserving
  candidate (`builds/nrf_testapp_crc_l508.bin`) so the bootloader CRC remains
  `0x1c4c60e0`; or
- **Fallback:** verify/accept the GPREGRET2 bit-1 CRC-skip behavior and add
  it to the chain in a separately verified offline harness.
Do **not** flash the 2-byte minimal app with the current chain unless one of
these is in place: its CRC32 changes to `0x2a29bf19`, so a CRC-enforcing
bootloader would reject it.

When enabled, use the 235-byte Q 0x26 testapp chain (or CRC-preserving variant
once available), expect BLE disconnect + re-advertise with FW `0.117` on
success; verify settings/nodes unchanged; if rejected/bootloader DFU appears
or identity fails, stop and do not retry.

### Hard stop rules (all stages)
- One live flash attempt per authorization; no automatic retry, Abort, power
  cycle, or partial resume.
- Stop on any SVC wrapper precondition ambiguity (e.g., FDS/SDH busy), any
  unexpected response, CMAC/hash/identity mismatch, failed reconnect, or
  unexpected settings change.
- Preserve logs and device state; do not attempt AT32 changes or settings
  writes as recovery without separate authorization.

---

## 10. Reproduce offline

```sh
# Build candidates + CRC check
.venv-emu/bin/python tools/build_nrf_testapp.py

# Full real-code flash chain proof (identical + minimal testapp)
.venv-emu/bin/python tools/poc_nrf_flash_chain.py

# Per-variant
.venv-emu/bin/python tools/poc_nrf_flash_chain.py --variant identical
.venv-emu/bin/python tools/poc_nrf_flash_chain.py --variant testapp
```

Expected final lines: `ALL BUILD CHECKS PASSED` and
`ALL OFFLINE FLASH-CHAIN CHECKS PASSED`.
