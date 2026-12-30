# L508 nRF52832 — Q 0x26 chunk-copy stack overflow (technical note for Nordic)

**Classification:** Offline, static + emulation validation of a suspected
memory-safety bug. No live device, BLE radio, or hardware was accessed. This
note contains *no* weaponized exploit or live-device attack procedure.

**Status:** Validated at the disassembly and emulation level. The exact
runtime consequence (whether the corrupted saved link register can be steered
to a useful address) is *not* demonstrated here and depends on factors outside
the available artifacts.

---

## 1. Summary

The stock Magene L508 application (nRF52832, SoftDevice S313, app firmware
0.116, link base `0x26000`) has an unchecked 16-bit length in its BLE `Q 0x26`
"firmware chunk" command. The handler `FUN_00030390` copies `chunk_len` bytes
into a 256-byte RAM data area, and the `MG 0x04` frame builder `FUN_0002ff48`
later copies the same `chunk_len` bytes out of that area into a 256-byte stack
frame. Because the stack frame reserves 8 bytes for its header, the same
`chunk_len` that *just fits* the RAM data area (256) overflows the stack frame
by 8 bytes — overwriting the saved `r4` (4 bytes) and the saved link register
(4 bytes) of `FUN_0002ff48`.

In short: **`chunk_len` is never range-checked, and the stack copy uses a
smaller usable region than the BSS copy, so a length that is harmless in BSS is
a 4-byte link-register overwrite on the stack.**

---

## 2. Affected component / version

| Field | Value |
|---|---|
| Device | Magene L508 radar tail light (secondary nRF52832 MCU) |
| SoC | nRF52832 (Cortex-M4) |
| SoftDevice | S313 (ANT), FWID `0xD0` (from DFU init packet `sd_req`) |
| Application | `L508_NRF52832_S313_APP.bin`, firmware 0.116 (DFU version 1) |
| App link base / size | `0x26000`, 63196 bytes (`0xF6DC`) |
| BLE surface | GATT service `8ce5cc01`, characteristic `CC03` (Q command set) |
| Artifacts | `stock_firmware/nrf52/L508_NRF52832_S313_APP.bin`, `decompilation/nrf52/{thumb.txt,L508.c,functions.tsv}` |

`stock_firmware/nrf52/SHA256SUMS` pins the binary under analysis
(`e3b1161b…3d356d`).

---

## 3. Root cause (exact, with disassembly)

### 3.1 Command parser `FUN_00030280` (`0x30280`)

```
00030286  ldr  r4,[0x0003035c]      ; r4 = 0x20007320  (request buffer)
0003028e  mov  r1,r0                ; r1 = BLE write payload
00030290  movs r2,#0xfe
00030294  bl   0x00026464           ; block_copy(0x20007320, payload, 0xfe)
```

The parser copies `0xfe` bytes into the request buffer at `0x20007320`.
The Q dispatch is a table branch at `0x302a6`/`0x302aa` over `req[1] - 0x20`:

| `req[1]` | target | meaning |
|---|---|---|
| `0x22` | `0x302ba` | node info query |
| `0x25` | `0x302dc` → `0x303bc` | DFU info (flag/total_packets/file_size) |
| **`0x26`** | **`0x302ec` → `0x30390`** | **DFU chunk copy (vulnerable)** |
| `0x2a` | `0x3032c` | FDS record 6 write |
| `0x2b` | `0x3034a` | FDS record 6 read |

`Q 0x26` passes a node-selector check `FUN_00030430` (`req[4]==0x01 &&
req[5]==0x33`) and then tail-calls `FUN_00030390` with `r0 = req + 7`.

### 3.2 Chunk copy `FUN_00030390` (`0x30390`) — no bounds check

```
00030390  push {r4,lr}
00030392  ldr  r1,[0x000303b8]      ; r1 = 0x200067fc  (chunk header)
00030394  ldrh r2,[r0,#0x0]         ; r2 = req[7..8]   = pkt_idx  (u16 LE)
00030396  strh r2,[r1,#0x2]         ; hdr+2 = pkt_idx
00030398  ldrh r2,[r0,#0x2]         ; r2 = req[9..10]  = chunk_len (u16 LE)
0003039a  strh r2,[r1,#0x0]         ; hdr+0 = chunk_len
0003039c  ldr  r3,[r1,#0x4]         ; r3 = hdr+4 (byte counter)
0003039e  add  r3,r2
000303a0  str  r3,[r1,#0x4]         ; counter += chunk_len
000303a2  adds r1,r0,#0x4           ; src = req + 11
000303a4  ldr  r0,[0x000303b8]
000303a6  adds r0,#0x8              ; dst = 0x20006804
000303a8  bl   0x00026464           ; block_copy(0x20006804, req+11, chunk_len)
```

`chunk_len` is an attacker-controlled 16-bit value from `req[9..10]`. It is
used as the copy length with no comparison against the 256-byte data area
`0x20006804 .. 0x20006903`, nor against the request-buffer end. The source
`req+11 = 0x2000732b` runs past the request buffer for `chunk_len > 243`
(see §5). The data area is bounded by the next buffer at `0x20006904`
(`DAT_00030048`), so `chunk_len ≤ 256` does **not** corrupt BSS.

### 3.3 Frame builder `FUN_0002ff48` (`0x2ff48`) — 256-byte stack frame

```
0002ff48  push {r4,lr}
0002ff4a  sub  sp,#0x100            ; 0x100-byte frame
0002ff4c  mov.w r1,#0x100
0002ff50  mov  r0,sp
0002ff52  bl   0x00026496           ; clear_bytes(sp, 0x100)
...                                  ; sp[0..2] = "MG\x04"
0002ff68  ldr  r4,[0x0002ffc4]      ; r4 = 0x200067fc
0002ff70  ldrh r0,[r4,#0x2]         ; pkt_idx  -> sp[4..5] (big-endian)
0002ff7c  ldrh r2,[r4,#0x0]         ; chunk_len -> sp[6..7] (big-endian); r2 = len
0002ff8c  add  r0,sp,#0x8           ; dst = sp+8
0002ff8e  bl   0x00026464           ; block_copy(sp+8, 0x20006804, chunk_len)
```

With `SP0` the value on entry, `push {r4,lr}` then `sub sp,#0x100` gives:

- frame base = `SP0 - 0x108`, usable data bytes `[base+8, base+0xFF]` = **248 bytes**
- saved `r4` at `base+0x100 .. base+0x103`
- saved `LR` at `base+0x104 .. base+0x107`

| `chunk_len` | bytes written past frame end | effect |
|---|---|---|
| 248 (`0xF8`) | 0 | exactly fills `sp+8 .. sp+0xFF` |
| 249 (`0xF9`) | 1 | saved `r4` byte 0 |
| 252 (`0xFC`) | 4 | saved `r4` fully overwritten |
| **253 (`0xFD`)** | **5** | **saved `r4` + saved `LR` byte 0** |
| **256 (`0x100`)** | **8** | **saved `r4` + all 4 saved `LR` bytes** |

The epilogue `pop {r4,pc}` at `0x2ffc0` then restores the corrupted `LR` into
`PC`. Whether that can be steered to a useful target is out of scope here (see
§6) — the harness only proves the byte-exact overwrite.

---

## 4. Offline harness methodology

`tools/poc_nrf_q26.py` (run with `.venv-emu/bin/python tools/poc_nrf_q26.py`)
uses Unicorn 2.1.4 to emulate the **real code bytes** loaded from
`L508_NRF52832_S313_APP.bin` at their `0x26000`-based addresses.

**Directly emulated** (real code from the binary):

- `block_copy` `0x26464` — the memcpy-style primitive (Part 0 proves it copies
  exactly `len` bytes, no under/over-copy).
- `FUN_00030390` `0x30390` — Q 0x26 chunk copy (Part 1).
- `FUN_0002ff48` `0x2ff48` — MG 0x04 frame builder (Part 2), run from its
  entry to just after the `block_copy` call.
- `FUN_000339e4` `0x339e4` — response builder, Q 0x22 and Q 0x2B branches
  (Part 3), run up to the BLE-send call `FUN_0002f17c` (never reached).

**Stubbed / modeled** (documented in the script):

- `FUN_0002d940` `0x2d940` (FDS record 6 read) is stubbed to return a chosen
  24-bit value — the real function is a full FDS/SoftDevice chain that cannot
  run offline without the SoftDevice.
- The Q 0x22 node-info *source* (`0x200067f0`) is modeled: the real producer is
  `AT 0x00` → `FUN_00030360` (`0x30360`), which copies 10 bytes from the AT32
  node frame into `0x200067f0`; the harness writes those 10 bytes directly.
- `FUN_0002f17c` (BLE response send) is not emulated; runs stop before it.

### Observed output (abridged)

```
PART 1 — Q 0x26 chunk copy, chunk_len=256
  data[0..242]  == request[11..253] : True
  data[243..255]== response[0..12]   : True
  next buffer 0x20006904 = 00 00 00 00 (untouched)

PART 2 — FUN_0002ff48 stack overflow
  chunk_len=253: saved r4 = f8 f9 fa fb   saved LR = fc cc bb aa
                 (r4 fully + LR byte 0 overwritten)
  chunk_len=256: saved r4 = f8 f9 fa fb   saved LR = fc fd fe ff
                 (r4 + all 4 LR bytes overwritten)

PART 3a — Q 0x22 node 1: response[9..12] = 12 13 14 15  → saved LR bytes 0..3
PART 3b — Q 0x2B:         response[9..10] = 56 01        → saved LR bytes 0..1
```

The full deterministic run ends with `All assertions passed.`.

---

## 5. Saved-LR byte provenance (response-buffer priming)

The stack overflow bytes are **not** arbitrary: for `chunk_len ≥ 253`, the four
saved-`LR` bytes originate from specific source offsets that the attacker only
partially controls.

The Q 0x26 copy reads from `0x2000732b` (request+11). The request buffer is
`0x20007320 .. 0x2000741d` (254 bytes), so source offsets 0–242 are inside the
request, but offsets 243–255 read `0x2000741e .. 0x2000742a` — the **response
buffer**, which holds the most recent response built by `FUN_000339e4`.

Combined with §3.3 (`saved LR byte i ← data[252+i] ← source offset 252+i`):

```
saved LR byte 0  <-  data[252]  <-  0x20007427  =  response[9]
saved LR byte 1  <-  data[253]  <-  0x20007428  =  response[10]
saved LR byte 2  <-  data[254]  <-  0x20007429  =  response[11]
saved LR byte 3  <-  data[255]  <-  0x2000742a  =  response[12]
```

What can prime those four response bytes:

- **`Q 0x22` node 1** (`FUN_000339e4` case at `0x33a5c`) writes
  `response[8..16] = [node[0], node[2], node[3], node[4], node[5], node[6],
  node[7], node[8], 0x00]`, where `node[*]` are the 10 bytes at `0x200067f0`
  populated by `AT 0x00` (`FUN_00030360`, from the AT32 node frame).
  → `response[9..12] = node[2..5]` prime **saved LR bytes 0..3**.

- **`Q 0x2B`** (case `0x33b0a`) writes `response[8..10] = [value>>16,
  value&0xFF, (value & 0xFF00) > 8 ? 1 : 0]` from FDS record 6.
  → `response[9..10]` prime **saved LR bytes 0..1 only** (`response[11..12]`
  are not written by Q 0x2B). The FDS value itself is written by `Q 0x2A`
  (`0x3032c` → `FUN_0002d964`) as `(req[7]<<16) | (req[9]<<8) | req[8]`.

Caveat: the response buffer is cleared at init (`FUN_00030240`, `0x30240`) and
by `FUN_0003020c` for timer-based responses, but `FUN_000339e4` clears only the
request buffer after sending, so a preceding Q 0x22/Q 0x2B response normally
remains resident for the following Q 0x26 over-read. This is an observed
behaviour of the decompiled code, not live-verified.

---

## 6. Could code execution rewrite application flash at `0x26000`?

Analyzed from the app binary plus public nRF5 SDK 17.1 headers/sources.
The SoftDevice (S313) and bootloader binaries are **absent**,
so S313-specific runtime details remain inferred and are labeled as such.

### 6.1 What the app can write to flash (confirmed)

The application image contains **no direct NVMC register programming path**
reachable at runtime. The only direct NVMC access is the standard
`SystemInit` sequence that runs once at boot, before the SoftDevice:

```
000270c2  mov.w r1,#0x10001000      ; UICR base
000270f6  ldr.w r3,[r1,#0x200]      ; UICR.PSELRESET[0] (0x10001200)
0002710e  movs r3,#0x15
00027110  str.w r3,[r1,#0x200]      ; PSELRESET[0] = 0x15 (P0.21 -> GPIO)
0002711a  str.w r3,[r1,#0x204]      ; PSELRESET[1] = 0x15
```

NVMC `CONFIG`/`READY` are addressed via literals `0x4001e504` (`DAT_00027170`)
and `0x4001e400` (`DAT_00027174`). This writes only the two UICR reset-pin
words, never code, and is not reachable from any BLE command.

All other flash writes go through the **SoftDevice SVC**. The FDS (Flash Data
Storage) library is the only app-controlled write path:

| Function | Address | Role |
|---|---|---|
| `FUN_0002f5f0` | `0x2f5f0` | FDS record read (find `0x2bce4`, read `0x2bcf4`, close `0x2bc9c`) |
| `FUN_0002f63c` | `0x2f63c` | FDS record write/update (`0x2bd40`/`0x2bd50`, GC `0x2bb78`) |
| `FUN_0002d940` | `0x2d940` | FDS record 6 read (Q 0x2B) |
| `FUN_0002d964` | `0x2d964` | FDS record 6 write (Q 0x2A) |
| `FUN_0002bdb8` | `0x2bdb8` | flash helper, `svc 0x72` @ `0x2bddc` |
| `FUN_0002bde6` | `0x2bde6` | flash helper, `svc 0x7c` @ `0x2be18`, `svc 0x7a` @ `0x2be3e` |
| FDS page write | `0x32e0c` | `svc 0x29` @ `0x32e64` (write), `svc 0x28` @ `0x32e6e` (page erase) |

The SVC numbers match the bundled nRF5 SDK S132 headers
(`components/softdevice/s132/headers/nrf_soc.h`): `SOC_SVC_BASE=0x20`,
`SD_FLASH_PAGE_ERASE = SOC_SVC_BASE + 8 = 0x28`, and
`SD_FLASH_WRITE = SOC_SVC_BASE + 9 = 0x29`. That is a direct match to the app's
`svc 0x28`/`svc 0x29` wrappers at `0x32e6e`/`0x32e64`; confirmation that S313
uses the same SVC numbering is still a good question for Nordic because the
S313 binary is not in the repository.

The SDK API documentation is important for exploitability:

- `sd_flash_write(uint32_t *p_dst, uint32_t const *p_src, uint32_t size)`
  returns `NRF_ERROR_FORBIDDEN` only if the destination is **outside the
  application flash area**. Writes inside the application flash area are
  permitted.
- `sd_flash_page_erase(uint32_t page_number)` likewise returns
  `NRF_ERROR_FORBIDDEN` only if the page is outside the application flash area.
- The application link base is `0x26000`; application code, application RAM
  settings, and FDS pages all live inside the application flash area below the
  bootloader (`0x78000` in the standard layout). The SoftDevice has no way to
  distinguish an FDS call from an arbitrary application call to the same SVC.

Consequently, **FDS-only usage by the stock app is not a security boundary
against code execution**: once `PC` is controlled, the attacker can execute
`svc 0x28`/`svc 0x29` (or jump to the existing wrappers at `0x32e64`/`0x32e6e`)
to erase and rewrite application code pages at `0x26000`, subject to S313's
actual range check and any BPROT/ACL configuration that must be confirmed with
Nordic. The report does not assume a working arbitrary-write primitive to flash
outside the application area (SoftDevice/bootloader/settings pages).

FDS is bounded: `FUN_0002f63c` writes a 4-byte value for a record id in
`{1..17, 6}` (`param_1 + 0x1111` / `param_1 + 0x2222` file/record keys), and the
FDS library computes its target pages from its own virtual-page map — the
caller cannot supply an arbitrary flash address. There is **no** `W`/`Q`/`AT`
command that writes application code (see
`docs/hardware-and-protocols/SEALED_CUSTOM_FIRMWARE_FEASIBILITY.md` §1.2/§1.3 for the full opcode map).

### 6.1.1 Boot validation and GPREGRET2

Two further facts from the stock package and SDK are relevant to persistence:

- The official `.dat` init packet reports `boot_validation[0]` as
  `type=VALIDATE_GENERATED_CRC` (`1`, empty bytes), and the SDK stores the
  resulting CRC validation record in `s_dfu_settings.boot_validation_app`. The
  SDK's standard bootloader performs this CRC check on application boot.
- The bundled secure-bootloader default configuration sets
  `NRF_BL_APP_CRC_CHECK_SKIPPED_ON_GPREGRET2=1`. The config comment states that
  CRC integrity checking is skipped when bit 1 (0-indexed) is set in the
  `GPREGRET2` register, and that only CRC checks can be skipped this way.
- The app contains the SoftDevice-disable SVC (`svc 0x11` at `0x313d2`, matching
  `SD_SOFTDEVICE_DISABLE = SDM_SVC_BASE + 1` with `SDM_SVC_BASE=0x10` in
  `nrf_sdm.h`). The bundled SDK buttonless-DFU example explicitly notes that the
  SoftDevice API blocks writes to `GPREGRET2` and disables the SoftDevice first
  before setting `GPREGRET2` to skip the next-boot CRC check.

So a plausible persistence chain is: code execution → erase/write app pages
(`0x26000`) via `svc 0x28`/`0x29` → disable SoftDevice (`svc 0x11`) → set
GPREGRET2 bit 1 at `NRF_POWER->GPREGRET2` (`0x40000520`) → trigger reset (the
app already exposes `W 0x13` writing `AIRCR.SYSRESETREQ`). On the next boot, if
Magene's bootloader uses the SDK default skip configuration, it skips the app
CRC check and boots the rewritten app at `0x26000`. This is **plausible but
not demonstrated end-to-end**; it depends on the actual bootloader build,
whether GPREGRET2 is retained/cleared as expected, and S313's flash-range
enforcement. Those are exactly the questions to put to Nordic and Magene.

### 6.2 What cannot be determined (SoftDevice/bootloader absent)

- The exact S313 `sd_flash_write`/`sd_flash_page_erase` range enforcement (the
  S132 SDK headers say writes inside the application flash area are allowed;
  verification that app code pages at `0x26000` are inside that permitted area
  and that S313 shares the S132 SVC numbering is needed from Nordic).
- The FDS page allocation (which physical pages records 1–17 use) and whether
  it sits adjacent to or overlaps the application code region.
- The SoftDevice/BPROT flash-protect configuration: whether the application
  area is further subdivided by `sd_flash_protect` or bootloader protection.
- Whether Magene's bootloader was built with
  `NRF_BL_APP_CRC_CHECK_SKIPPED_ON_GPREGRET2=1`, whether it clears GPREGRET2 on
  boot, and whether GPREGRET2 survives power cycles vs. only resets.
- The bootloader's runtime memory protections (ACL / MPU) for app/SoftDevice
  interactions.
- Whether an arbitrary-code-execution primitive can call `svc 0x11` and then
  program flash directly through NVMC with the SoftDevice disabled, or whether
  BPROT additionally blocks it (the app itself contains no runtime NVMC
  programming code to reuse).

### 6.3 Confirmed vs inferred

| Statement | Confidence | Basis |
|---|---|---|
| `Q 0x26` copies `chunk_len` bytes with no range check | **Confirmed** | `0x30390` disassembly; emulated |
| `FUN_0002ff48` stack copy overflows saved r4/LR at `chunk_len ≥ 249/253` | **Confirmed** | `0x2ff48` disassembly; emulated byte-exact |
| Saved-LR bytes map to response-buffer offsets 9–12 | **Confirmed** | address arithmetic + emulation of `0x339e4` |
| App has no runtime direct-NVMC path | **Confirmed** | only `0x4001e4xx` literals are the boot `SystemInit` |
| App flash writes are FDS-only (records 1–17, 6) via SoftDevice SVC | **Confirmed** | call graph from `0x2f5f0`/`0x2f63c` |
| FDS pages do not overlap the app region `0x26000` | **Inferred** | standard nRF5 layout; not verifiable without bootloader/SoftDevice |
| SVC `0x28`/`0x29` correspond to SDK `SD_FLASH_PAGE_ERASE`/`SD_FLASH_WRITE` | **Confirmed for SDK S132 headers; inferred for S313** | `nrf_soc.h` SVC enum + matching app instructions/argument patterns |
| SDK `sd_flash_write`/`page_erase` permit writes inside the application flash area and forbid only writes outside it | **Confirmed library API contract; S313 runtime compliance inferred** | `nrf_soc.h` API docs; app region includes `0x26000` code pages |
| App's FDS-only stock usage prevents code execution from rewriting `0x26000` | **Disproved in principle** | arbitrary code can execute the same SVC/wrappers; FDS-only is not enforced at SVC boundary |
| Official app boot validation is CRC (`VALIDATE_GENERATED_CRC`) | **Confirmed** | `.dat` decode + SDK `postvalidate_app`/settings path |
| Bootloader skips app CRC when GPREGRET2 bit 1 is set | **Confirmed SDK default config; Magene bootloader build inferred** | `secure_bootloader_sdk_config.h` `NRF_BL_APP_CRC_CHECK_SKIPPED_ON_GPREGRET2=1` |
| App can disable SoftDevice via `svc 0x11` and write GPREGRET2 after disable | **Confirmed from app/SDK example pattern; end-to-end runtime untested** | `svc 0x11` @ `0x313d2`; SDK buttonless-DFU example comment |
| The overwrite yields *usable* control-flow hijack / arbitrary code execution | **Not determined** | needs the whole binary set + a return-target/ROP construction; out of scope here |
| Code execution → persistent rewrite of `0x26000` app flash | **Plausible, not demonstrated** | requires S313 flash-API confirmation + bootloader CRC-skip behavior; see §6.1.1/§6.2 |

---

## 7. Suggested fixes / questions for Nordic

Fixes (for the application developer, and as a note on the SDK/SoftDevice
posture):

1. **Range-check `chunk_len`** in `FUN_00030390` against the remaining data
   area (`≤ 0x100`) and the request payload length, and reject lengths that
   would read past the request buffer (source offsets ≥ 243).
2. **Bound the frame-builder copy** in `FUN_0002ff48` to the 248 bytes that
   actually fit after the 8-byte header (or enlarge the frame), and derive the
   copy length from a validated field rather than re-reading attacker state.
3. **Zero/clear both request and response buffers per transaction** so a stale
   response cannot be harvested by the Q 0x26 over-read.
4. Prefer `memcpy_s`/bounded copy primitives and compile with stack canaries
   and `-fstack-protector` (observable if not already present).

Questions for Nordic:

- Does the S313 SoftDevice (FWID `0xD0`) use the same SVC numbers as the S132
  SDK headers (`SD_FLASH_PAGE_ERASE=0x28`, `SD_FLASH_WRITE=0x29`,
  `SD_SOFTDEVICE_DISABLE=0x11`)?
- For S313, do `sd_flash_write`/`sd_flash_page_erase` permit writes to all
  pages inside the application flash area, including the application's own
  code/vector-table page at `0x26000` and its executable pages? What is the
  exact boundary/return code if not?
- Is `sd_softdevice_disable` callable by the application, and after disabling
  the SoftDevice can the application program NVMC directly, or do BPROT/ACL
  protections still block application/bootloader/settings pages?
- Does the default nRF5 SDK secure bootloader accept the `GPREGRET2` bit-1 CRC
  skip path for a `VALIDATE_GENERATED_CRC` app, and does it clear GPREGRET2
  afterward? Is that behavior considered a security boundary if arbitrary code
  execution occurs in the application?
- What is the recommended SoftDevice/bootloader configuration to guarantee the
  application cannot rewrite its own code region even under arbitrary code
  execution (e.g. disabling flash writes, BPROT/ACL configuration, mandatory
  signature boot validation, or read-only app flash)?
- Is the L508's nRF52832 Rev 2 APPROTECT state relevant if an attacker can
  already achieve app-level code execution via BLE?

---

## 8. Artifacts produced

- `tools/poc_nrf_q26.py` — offline Unicorn harness (deterministic; prints the
  evidence in §4).
- `docs/nrf52-security-and-dfu/NRF_Q26_OVERFLOW_POC.md` — this note.

No existing documentation or stock firmware was modified.

---

## 9. What would constitute an end-to-end demonstration?

An end-to-end demonstration needs to show one unbroken chain, not just the
byte-exact overwrite. Four links must be demonstrated in sequence:

1. **BLE to controlled saved LR** — already proven offline in
   `tools/poc_nrf_q26.py`: send a primed `Q 0x26` with `chunk_len >= 253` and
   observe saved LR bytes overwritten from the response buffer. For a real
   BLE-only chain, the full four-byte control route uses `Q 0x22` node info
   (which requires either a custom/unsigned AT32 image to emit chosen
   `AT 0x00` node bytes, or the limited `Q 0x2B` two-byte route).
2. **Controlled saved LR to actual execution** — build a minimal ROP chain or
   jump target using real app/firmware gadgets and show the CPU reaches a
   chosen benign marker (for example a RAM marker word, a GPIO/LED change, or
   a breakpoint hit) instead of crashing. This should be done first in a
   full-path emulator/harness with real code bytes and documented stubs, then
   on a sacrificial nRF52832 running the stock image with an SWD debugger
   attached so the PC and marker can be observed. A crash/reboot alone is not
   proof of code execution.
3. **Code execution to application-flash modification** — demonstrate that
   the hijacked execution invokes flash erase/write (`svc 0x28`/`svc 0x29` at
   `0x32e6e`/`0x32e64`, or equivalent) to change a known page in the
   application region at `0x26000`. Evidence can be a readback of the changed
   bytes over SWD and/or a deliberately modified test application that
   changes an observable property (BLE name, advertisement, DIS version, or
   LED pattern). This is the step that confirms S313's range enforcement in
   practice rather than relying on the S132 headers.
4. **Persistence across reset and cold boot** — show that after the rewrite,
   the device boots the attacker-modified application rather than entering
   DFU or failing integrity validation. Test both:
   - **Warm reset**: execute the proposed GPREGRET2 bit-1 skip path (`svc
     0x11` disable SoftDevice, set `0x40000520` bit 1, trigger `SYSRESETREQ`)
     and observe whether the bootloader boots the modified app.
   - **Cold power-cycle** (battery/USB removed): repeat and observe whether the
     custom app still boots, whether GPREGRET2 survived, and whether the
     bootloader clears it or rejects the CRC. Inspect the bootloader/settings
     flash over SWD if a full backup was made.

A convincing end-to-end PoC should also preserve recovery: back up the full
nRF52832 flash/UICR over SWD first if APPROTECT permits, use a sacrificial unit
rather than the primary device, and avoid writing bootloader/settings pages
unless recovery is guaranteed. If APPROTECT is enabled and the device cannot be
backed up, those live steps should not be attempted on the only unit.

An acceptable *vendor-level* confirmation could substitute for some hardware
steps if Nordic confirms the S313 API contract (SVC numbers, permitted flash
range, whether application code pages can be erased/written by the application,
and `sd_softdevice_disable`/GPREGRET2 behavior). Hardware demonstration is still
required to prove that a real return-address overwrite reaches usable execution
and that Magene's particular bootloader honours the GPREGRET2 CRC-skip path.
