# L508 0.116 Retained-Membership Patch (v2)

Design, layout, artifact digests, and offline verification for the v2 ANT+
light-membership retention patch (replacing an earlier v1 vector-slot design
with a separate page-`0x36` code page that leaves the vector table untouched).

> **Status & warning:** The v2 patch has been live-verified on a sealed
> `0.116` unit (retaining Garmin light-network membership across automatic
> sleep/wake and long-press off/on, including charging). However, modifying
> nRF52832 flash on a sealed unit remains a **one-way risk** without SWD access
> or a spare unit. Read [NRF_FLASH_SAFETY_REVIEW.md](../nrf52-security-and-dfu/NRF_FLASH_SAFETY_REVIEW.md)
> before touching any live device.

## 1. What changed from v1

1. **No vector-table modification.** All code is in a separate appended
   page `0x36` at `0x36000` (outside the 63,196-byte app image/CRC). The
   stock app image changes only pages `0x2C`, `0x2D`, `0x2F`; bytes
   `0x26000..0x260FF` and every vector word are identical to stock.
2. **Full membership lifecycle in the far cave:**
   - Accepted-sequence tracking separate from stock `L+0x0F` (wrong-target
     page `0x22` commands no longer corrupt the restored sequence; supported
     accepted/broadcast commands and page `0x21` connects update it).
   - Strict save preconditions: live index `1..5`, last page-`0x21` index
     match, count `0..4`, ID/type mirror match, expected shared channel
     (main ch3 / secondary ch2) open state `3`, accepted-sequence valid.
   - Custom restore rebuilds `L` fields, four status slots and the shared
     channel via stock `0x2CB78`/`0x2CC34` **without** stock `0x2CAEC`'s
     unsolicited page-`0x12` connect response.
   - Invalidation on page `0x20` disconnect, both reset paths, button-off,
     failed restore and sleep without valid membership.
   - Live reassignment guard: a new page `0x21` while live index is nonzero
     marks a reassignment-dirty flag (`WORK+2`) and clears the pending record;
     save refuses until explicit page-`0x20` disconnect/reconfiguration clears
     dirty. Save also requires expected shared channel open (state 3) and the
     other shared channel closed (state 0).
3. **Installer architecture (offline model):**
   - Stage page `0x36` incrementally: page `0x36` is outside the app CRC, so
     one 32-bit-store page-`0x36` write per session keeps the stock app
     bootable between sessions. The model needs 283 sessions, request wire
     lengths ≤235 B.
   - Final session: a minimal 6-word Q26 chain passes expected page-0x36
     CRC32 (`0xe3b893bc`) in r0 and jumps to `installer_entry` in page
     `0x36`. The loader first verifies zlib CRC-32 over all 4096 bytes of
     page `0x36`; mismatch/corruption halts without disabling SD, flash
     ops or reset. On match it disables SD, copies stock pages
     `0x2C/0x2D/0x2F` to scratch, applies the embedded 10-entry patch table,
     erases/writes each page, verifies readback (retry up to 2), clears
     record state and writes AIRCR reset. It uses only pages not being overwritten for helper
     code (`0x26` block_copy, `0x31` SDH wrapper, page `0x36` loader).
   - Offline model verifies success, transient write-error retry, readback
     mismatch retry, and persistent-failure halt without reset/page-`0x2F`
     write.

## 2. Files and hashes

| Artifact | Notes |
|---|---|
| `builds/nrf_membership_v2_l508.bin` | 63,196-byte app image, CRC32 `0x1c4c60e0`; SHA-256 `d07f660b72b673d72e8a05da0d7690228c6bb502ff8b8f2ee28531f77ff502ca`; changed pages `0x2C,0x2D,0x2F` |
| `builds/nrf_membership_v2_page36.bin` | 4096-byte appended code page; SHA-256 `fc3d519a6ae667ceda855de134a8449e1ddb4990e19880778a801655012e0e8f`; `installer_entry=0x036220`, `patch_table=0x0362cc` |
| `builds/v2_pages/page_2c.bin` | full page image, SHA-256 `9fc4cbdfff99828265b818b3c0fe4e1fbd544386149d0794ebca62d4fa567b57` |
| `builds/v2_pages/page_2d.bin` | full page image, SHA-256 `81edc6cb62ebb6389d58ea666fe4cf51fe779e70e4bee050804348b087477812` |
| `builds/v2_pages/page_2f.bin` | full page image, SHA-256 `b69100e98e390d6f80195ac0d975ed3528965af66162627ca92d719f4c1f0214` |
| `builds/v2_pages/page_36.bin` | full page image, same as page36 image |
| `builds/nrf_membership_v2_manifest.json` | addresses, sizes, SHA-256 `54881bca6f52f266adb1b4b32c5e381b89f501ac60fb2b90546eb0ac2bc8c1da`, write order `[0x36,0x2C,0x2D,0x2F]` |

**Stock baseline & provenance note:** Rebuilds require your own stock `0.116`
application (`stock_firmware/nrf52/L508_NRF52832_S313_APP.bin`, 63,196 bytes,
CRC32 `0x1c4c60e0`, SHA-256
`e3b1161bb37e53262ef745346682d483b72cb7ab0d401af3ee24c4a4823d356d`). Note that
Magene's update catalog (`response.json`) advertises MD5
`38b34862ea41db117535839f844ad60e`, whereas the downloaded ZIP
(`dfu_L508_Radar_Nordic_M320_V0.116.zip`, SHA-256
`2bfab33601c2037175acea5934521b305f206e92caaab9645393b0df6231fef2`) has MD5
`2c3081e51043d9d91cfdd622b47b3d14` (root cause unknown; the extracted `.bin`
matches its signed `.dat` SHA-256 and restored cleanly via Secure DFU in
[NRF_DFU_RESTORE_TEST.md](../nrf52-security-and-dfu/NRF_DFU_RESTORE_TEST.md)).

Hook sites in app image (`0x2C`: `0x2C514`, `0x2C816`, `0x2C8E8`, `0x2CA5A`,
`0x2CAEE`; `0x2D`: `0x2D874`, `0x2D8B8`, `0x2D8D2`) branch to page `0x36`.
Page `0x2F` absorbs only four CRC correction bytes in unreferenced padding
(`0x2F7C6/7=0x14,0x92`, `0x2FE76/7=0xD1,0x65`). Retained record is
`0x20009700..0x20009713`; accepted-sequence work bytes at `0x20009720..`
(accepted seq, valid, reassignment-dirty).

## 3. Offline verification

Commands (all offline; `.venv-emu` with Unicorn 2.1.4):

```sh
.venv-emu/bin/python tools/build_nrf_membership_v2.py
.venv-emu/bin/python -B tools/test_nrf_membership_v2.py
.venv-emu/bin/python -B tools/test_v2_core_regression.py
.venv-emu/bin/python -B tools/test_v2_install_plan.py
.venv-emu/bin/python -B tools/poc_nrf_v2_install.py
.venv-emu/bin/python -B tools/test_full_membership_policy.py
.venv-emu/bin/python -B tools/test_bt_ant_stack.py
.venv-emu/bin/python -B tools/test_retained_membership_spec.py
.venv-emu/bin/python -B tools/test_retained_edge_cases.py
.venv-emu/bin/python -B tools/test_battery_efficiency_candidates.py
```

Behavioral v2 suite covers: layout/manifest consistency, cold boot, restore
for indices 1–5 and counts 0–4 (motion + short press), no page-0x12 response,
accepted-sequence tracking with wrong-target echo, strict save rejections,
live reassignment dirty until disconnect, repeated sleep cycles, invalidation
hooks, invalid/corrupt records and disconnect preventing restore (11/11).
Core regression suite runs battery/advertising/sleep/cadence/radar/mode and
exact-diff checks against the v2 candidate (7/7). Installer model covers
283-session page-0x36 staging convergence, final loader page
writes/readback/CRC/reset, retry and persistent-failure stop; final jump
request SHA-256 `822265a636662d697d82e6e1b7140f97d6df28527641aa3e888ed8f767205398`.
The full offline suite passes **96/96 tests across nine suites** (v2 membership
11/11, v2 core regression 7/7, host policy 29/29, stock BT/ANT 12/12, spec 7/7,
edges 9/9, battery candidates 10/10, v1 regression 7/7, install plan 4/4).
In the page-`0x36` CRC-32 failure model, both an incorrect expected CRC and
corrupted page bytes halt before SoftDevice shutdown with zero flash operations
and no reset. The final jump request has SHA-256
`822265a636662d697d82e6e1b7140f97d6df28527641aa3e888ed8f767205398`.

## 4. Operational limits & safety rules

- **Zero operator retries:** The loader internally retries a transient SVC
  error or readback mismatch at most once per page (2 attempts total). If any
  staging session, completion check, or boot identity check fails or times out,
  stop immediately — do not retry, force-reset, or power-cycle blindly.
- **No SWD / spare recovery:** Signed stock DFU restore requires a working app
  for buttonless entry (`FE59`/`8EC90003`). AT32 `MMCU` recovery cannot restore
  the nRF52832. Power loss mid-write on the final 3-page app update can leave a
  sealed unit unrecoverable without opening the case for SWD.
- **Live frontend:** `tools/live_v2_stage.py` encodes the same offline-verified
  requests with dry-run defaults, SHA-256 verification, and explicit
  `--i-understand` gates.
- **Reset provenance & cold boot:** The reset hook relies on stock `0x2C828`
  `dsb sy` and retains membership in RAM (`0x20009700..0x20009713`). True power
  loss clears retained RAM (expected cold-boot fallback to unassigned index 0);
  see [FDS_MEMBERSHIP_PERSISTENCE_DESIGN.md](FDS_MEMBERSHIP_PERSISTENCE_DESIGN.md)
  for a parked flash-backed design.
- **Stock DFU boundary:** Stock bootloader CRC covers only the first 63,196
  bytes (`[0x26000, 0x356DC)`). Page `0x36` lies outside that range; a signed
  stock DFU restore overwrites the app pages and reverts the unit to stock
  behavior.
- **Secondary / multi-light counts:** Record offset 8 retains the original
  sub-light count for every role; on restore, main index 1 applies it at
  `LIGHT + 1` while secondary indices 2–5 set `LIGHT + 1` to zero (verified in
  emulation; multi-light peer hardware remains untested).
