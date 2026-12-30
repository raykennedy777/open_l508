# AT32 custom node-info image for nRF Q 0x22 priming

**Status: built and verified offline only. This image has never been flashed on hardware, and no BLE connection was opened.**
It is the custom AT32 image requested for the nRF `Q 0x22` node-info priming chain.

## 1. Artifact

| Item | Value |
|---|---|
| Image | `builds/at32_nodeinfo_l508.bin` |
| Size | 133,128 bytes (same as stock 0.112) |
| SHA-256 | `c9f9cc0550b5ddf7bc48ae198cbd387ef0e6684a36d1aa934d584ec9a694aef5` |
| CRC-16/IBM | `0xee51` |
| Base / stock reference | `0x08005000`, stock AT32 0.112 SHA-256 `60a02bd705312ff5bb5cbabd26582254384320d7a5d1799fb83a6cb6068c16a9` |
| Build script | `tools/build_nodeinfo_at32.py` |

Reproducible commands:

```bash
.venv-emu/bin/python tools/build_nodeinfo_at32.py build
.venv-emu/bin/python tools/build_nodeinfo_at32.py verify
```

`build` is standard-library only; `verify` needs `.venv-emu` for Unicorn.

## 2. What changed and why

The stock `AT 0x00` handler at `0x0800e188` loads a 10-byte descriptor from the pointer literal at
`0x0800e2fc` (`0x08011de0`), copies it into frame bytes `5..14`, and sends the 18-byte frame:

```text
41 54 00 12 00 <10 descriptor bytes> <8-bit sum> 0d 0a      ("AT 00 12 00 ...")
```

The descriptor is file offset `0x0cde0` (`0x08011de0 - 0x08005000`). The custom image changes **only this
10-byte constant**, leaving all code, vectors, protocol handlers, literals, and the build tag `ea64fb9`
untouched:

| | Descriptor bytes `frame[5..14]` |
|---|---|
| Stock | `01 00 40 01 07 01 01 00 70 00` |
| Custom | `20 00 df 94 02 00 00 00 00 00` |

Seven bytes differ (the three `00` bytes at descriptor offsets 1, 7, 9 are already `00` in stock):

| File offset | Flash address | Stock -> custom |
|---|---|---|
| `0x0cde0` | `0x08011de0` | `01 -> 20` |
| `0x0cde2` | `0x08011de2` | `40 -> df` |
| `0x0cde3` | `0x08011de3` | `01 -> 94` |
| `0x0cde4` | `0x08011de4` | `07 -> 02` |
| `0x0cde5` | `0x08011de5` | `01 -> 00` |
| `0x0cde6` | `0x08011de6` | `01 -> 00` |
| `0x0cde8` | `0x08011de8` | `70 -> 00` |

No code-cave or instruction patch is needed. This is the lowest-risk path: it uses the proven stock-base
image and changes one data constant. Stock node bytes and the descriptor pointer each occur exactly once in
the image, and the pointer literal remains `0x08011de0`.

## 3. Node descriptor layout and Q 0x22 mapping

The stock AT 0x00 payload bytes are interpreted by the nRF `Q 0x22` node-1 response builder
(`FUN_000339e4`, see `NRF_Q26_ROP_CHAIN.md`) as:

```text
response[8..16] = [node[0], node[2], node[3], node[4], node[5], node[6], node[7], node[8], 0]
```

For the stock-style `Q 0x22` request `51 22 03 00 01 03 00`, the fields decode as:

| Descriptor bytes | Stock | Custom | Stock-style decoded field |
|---|---|---|---|
| `node[0]` | `01` | `20` | node type / response[8] |
| `node[1]` | `00` | `00` | ignored by Q 0x22 mapping |
| `node[2..3]` | `40 01` | `df 94` | product_id (`0x0140` stock, `0x94df` custom) |
| `node[4..5]` | `07 01` | `02 00` | node_id (`263` stock, `2` custom) |
| `node[6..7]` | `01 00` | `00 00` | hw_ver (`1` stock, `0` custom) |
| `node[8]` + `node[9]` | `70 00` | `00 00` | fw_u16 (`112`/0.112 stock, `0`/0.0 custom) |

For the priming request `51 22 05 00 01 13 68`, `response[5..8]` and `response[9..12]` are:

```text
response = 51 22 05 00 01 13 68 00 20 df 94 02 00 00 00 00 00
response[5..8]  = 13 68 00 20  -> saved r4 = 0x20006813
response[9..12] = df 94 02 00  -> saved LR = 0x000294df
```

Both required values were asserted offline by `tools/build_nodeinfo_at32.py verify`.

### Field conflict / compatibility note

The exact required 10 bytes necessarily overwrite the stock `node_id`, `hw_ver`, and firmware-version
fields if the descriptor is interpreted the stock way: custom `node_id=2`, `hw_ver=0`, `fw_u16=0`
instead of stock `263`, `1`, `112`. There is no way to satisfy both the exact required byte string and
the stock Q 0x22 identity fields simultaneously.

However, the AT32 **`MG 0x07` confirm/version check is hardcoded** at `0x0800e286..0x0800e28c` to
compare payload bytes against `major=0` and `minor=0x70`; it does not read the node descriptor. Thus
`Q 0x29` `(0, 0x70)` still succeeds on the custom image (emulated status 0; a wrong version gives
status 1).

Operational consequence: `tools/mmcu_flash.py` pre-flight expects `Q 0x22` Node 1 `node_id == 263`.
With this custom image active, standard pre-flight would reject it; `--resume-bootloader` skips that
check. This was **not** changed here because existing tools must not be modified. Plan the restore
procedure accordingly before a live custom flash. `Q 0x22` live requests with `[5]=0x13` and response
retention are also still inferred/offline-only items from the ROP analysis.

## 4. Offline verification results

### 4.1 Build output

```text
Wrote builds/at32_nodeinfo_l508.bin
  size       : 133128 bytes
  sha256     : c9f9cc0550b5ddf7bc48ae198cbd387ef0e6684a36d1aa934d584ec9a694aef5
  crc16-ibm  : 0xee51
  changed    : 7 differing bytes inside the 10-byte node descriptor at file offset 0x0cde0 (flash 0x08011de0)
  stock node : 01 00 40 01 07 01 01 00 70 00
  custom node: 20 00 df 94 02 00 00 00 00 00
  static MMCU/recovery safety checks passed
```

### 4.2 Focused offline checks (`build_nodeinfo_at32.py verify`)

```text
Size/SHA-256   : 133128 bytes / c9f9cc0550b5ddf7bc48ae198cbd387ef0e6684a36d1aa934d584ec9a694aef5
CRC-16/IBM     : 0xee51
Diff vs stock  : 7 differing bytes inside the 10-byte node descriptor at 0x0cde0 (flash 0x08011de0)
Static checks  : mmcu.check_at32_image PASS; tune_at32.recovery_problems PASS
Emu stock AT00 : 41 54 00 12 00 01 00 40 01 07 01 01 00 70 00 62 0d 0a
Emu AT 0xAA    : 5 valid reports (first at 195.3 ms)
Emu custom AT00: 41 54 00 12 00 20 00 df 94 02 00 00 00 00 00 3c 0d 0a
Emu custom node: 20 00 df 94 02 00 00 00 00 00
Emu MG 02/06/07: ok (MG 07 version 0,0x70 status 0; wrong version status 1)
Emu MG 01      : reset in 22.0 ms, TAGM=b'TAGM', app flash unchanged
nRF Q 0x22 map : saved r4=0x20006813, saved LR=0x000294df
Q 0x22 response: 51 22 05 00 01 13 68 00 20 df 94 02 00 00 00 00 00
Q 0x22 stock-style fields decoded from custom node bytes:
  node_type=0x20 product_id=0x94df node_id=2 hw_ver=0 fw_u16=0 (= 0.0; stock was 263/1/112)
ALL OFFLINE CHECKS PASSED
```

The check also asserts the custom AT 0x00 reply checksum/CRLF, five normal `AT 0xAA` reports on an empty
road, `MG 0x02`/`0x06` status replies, `MG 0x07` version success/failure, `MG 0x01` TAGM + reset request
and unchanged application flash.

### 4.3 Emulator command output

```bash
.venv-emu/bin/python tools/emu_at32.py builds/at32_nodeinfo_l508.bin --frames 8
```

```text
  frames        : 8
  period_ms     : 125.0
  hz            : 8.0
  pb5_ms        : 36.75
  pb4_ms        : 11.75
  cpu_awake_ms  : 95.84
  cpu_wfi_ms    : 29.16
  frames_ok     : True
```

### 4.4 Static safety check and dry-run flash plan

`tools/mmcu_offline.py inspect-at32 builds/at32_nodeinfo_l508.bin`:

```text
size          : 133128 bytes (stock 133128)
sha256        : c9f9cc0550b5ddf7bc48ae198cbd387ef0e6684a36d1aa934d584ec9a694aef5  [MODIFIED]
crc16-ibm     : 0xee51
vectors       : SP=0x20026fd8 Reset=0x0800531c
MG01 page ptr : 0x08004800 present at 0x0800e2f0
MG01 TAGM     : TAGM/AIRCR/SYSRESETREQ literals intact
MG01 handler  : entry at 0x0800e1f6 starts with Thumb BL (f7fa fd0d)
AT 0x02 literal: present
AT 0x06 literal: present
AT 0x07 literal: present
build tag     : ea64fb9  [STOCK]

RESULT: image passes offline safety invariants for a sealed MMCU flash
```

`tools/mmcu_flash.py builds/at32_nodeinfo_l508.bin` dry-run (no BLE) planned 574 packets at ATT MTU 247
(chunk 232 bytes), CRC-16/IBM `0xee51`, confirm version `(0, 112)`, safety check `PASSED`.

### 4.5 Existing tests

- `tools/test_at32_tuning.py`: `PASSED: 0 failed, 0 skipped` (all core, LLVM and emulator cases).
- `firmware/open_at32/build/test_core`: `1380 checks, 0 failures` (open_at32 source unchanged).
- `firmware/open_at32/tests/test_emu_open_at32.py`: `526 checks, 0 failures` (open_at32 source unchanged).
- Direct MG 0x01 register-sequence check in the open_at32 emulator model: stock and custom emit identical
  flash unlock/erase/program/reset writes (`40022004=45670123 ... 40022014=08004800 ... e000ed0c=05fa0004`),
  both set `TAGM` and request reset.

## 5. Safety and recovery notes

- **Stock recovery path preserved bit-for-bit.** `tune_at32.recovery_problems()` returns no problems:
  vector table/startup, `Reset_Handler`, flash driver, UART5 receive/driver, UART5 setup/transmit/parser,
  and all MG `0x00`..`0x07` handlers and literals (`0x0800e2bc..0x0800e330`) are identical to stock.
- `MG 0x01` entry `0x0800e1f6`, page pointer `0x08004800`, and `TAGM` / AIRCR / SYSRESETREQ literals are
  intact. Emulator test shows `MG 0x01` writes `TAGM` at `0x08004800` and requests reset in 22 ms with
  application flash unchanged.
- Normal `MG 0x02`/`0x06`/`0x07` behavior, `AT 0xAA` reporting, and `MG 0x07` `(0, 0x70)` confirm check
  still work.
- The stock 0.112 image was not modified and remains the restore target.
- Flashing this image is still a custom AT32 write: use the proven Track A flow (`--chunk-size 128`,
  stable power/BLE) and confirm a way to restore stock while the custom node bytes are active
  (`mmcu_flash.py` pre-flight `node_id == 263` check will not pass until the device is in the bootloader
  or the tool's pre-flight is adjusted/paused).

## 6. Confirmed offline vs untested hardware

**Confirmed offline (emulator/static):**

- Exact image build from stock 0.112, 133,128 bytes, SHA-256 above, only 7 differing bytes in the node
  descriptor.
- Static MMCU safety checks and all recovery ranges pass.
- AT 0x00 reply is exactly `20 00 df 94 02 00 00 00 00 00` in `frame[5..14]`.
- Normal boot and `AT 0xAA` reports work; `MG 0x02`/`0x06`/`0x07` and `MG 0x01` TAGM + reset work.
- nRF Q 0x22 priming response maps to saved r4 `0x20006813` and saved LR `0x000294df`.

**Untested hardware / remaining uncertainty:**

- No live flash, BLE, or hardware validation was performed here.
- Real AT32 bootloader acceptance of the image and its CRC/size handling; stock restore over MMCU
  while this image is running.
- Live nRF `Q 0x22` response bytes with request `[5]=0x13`, response-buffer persistence into `Q 0x26`,
  and actual node-info storage at `0x200067f0` timing.
- The custom Q 0x22 identity fields report `node_id=2`, `fw=0.0`; verify that no host/utility step
  depends on the stock `263`/`1`/`112` identity during the priming test. The AT32 `Q 0x29` check itself
  remains hardcoded to `(0, 0x70)` and is unaffected.
- Suggested next hardware order: flash custom image with proven MMCU parameters, confirm `AT 0x00` and
  normal reports, prove `MG 0x01` recovery and stock 0.112 restore, then run the `Q 0x22` + `Q 0x26`
  priming chain with stock restore ready.
