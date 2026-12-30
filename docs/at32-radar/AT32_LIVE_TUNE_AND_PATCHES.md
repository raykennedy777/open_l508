# L508 AT32F403A: live tuning, sticky-suppression fix and build tag

**State: built and tested offline. No image from this work was flashed, and no BLE connection was opened.**

This report covers 3 opt-in additions to `tools/tune_at32.py` for the stock AT32 image `0.112`:
`--live-tune`, `--fix-sticky-suppress` and `--tag`. The image size stays 133,128 bytes.

Evidence levels:

- **Binary**: read from the stock AT32 image, or from the nRF52832 application `0.116`.
- **Emulated**: the full image ran in `tools/emu_at32.py` (Unicorn, with synthetic ADC data).
- **Unit test**: Python code with a mock BLE transport.
- **Unknown**: not proven. The text says what is necessary to prove it.

## 1. Results

| Subject | Result | Evidence |
|---|---|---|
| Safe code space | 1,708 bytes at `0x080060a8`, in an FFT function that this firmware does not use | Binary, Emulated |
| Live tuning | 9 values over `W 0x23`, readback over `W 0x21`, RAM only | Emulated, Unit test |
| Sticky suppression | Stock hides the synthetic motorbike for its full approach. The fix reports it at about 28 m to 34 m | Emulated |
| Build tag | 1 to 7 characters in place of `ea64fb9`. `Q 0x22` and `Q 0x29` do not use it | Binary, Emulated |
| Recovery | `MG 01` writes `TAGM` and requests a reset in the patched images | Emulated |

This report corrects 2 statements in `AT32_ADAPTIVE_POWER_AND_LIVE_TUNE.md`:

- **§7.3, payload offset.** The AT32 receives `TUN1` at payload offset 2, not 0 (§4.1 below).
- **§7.4, code space.** That section says that no function was proven unused. §2 below gives one.

## 2. Code space

### 2.1 Method

1. Disassemble the image from the vectors with a recursive call graph.
2. Add each code pointer in flash and in the decompressed `.data`, and the scatter-load handlers.
3. Scan each halfword for a branch, and each byte offset for a pointer, into the candidate area.
4. Run the image and record each address that executes.

**No function is free of references** (Binary). Thus the proof uses the FFT length.

### 2.2 The cave: `0x080060a8..0x08006753`

The cave is the CMSIS function `arm_cfft_radix8by4_f32`.

- It has 1 entry: the `bl` at `0x080067da`, in the dispatcher `0x08006754`. There is no pointer into it (Binary).
- The dispatcher takes that branch only for a length of 32, 256 or 2048 (Binary).
- The range FFT is a real FFT of 128 points, which uses a complex FFT of 64. The Doppler FFT has 128 points (Binary).
- `0x08009fa4` writes both lengths as the constant `0x80`, at `0x0800a0a0` and `0x0800a0aa` (Binary).
- In the emulator, stock used only lengths 64 and 128, and no cave address ran. The run had tracks, noise,
  `MG` commands and Mode 1 (Emulated).

As a second protection, each code patch replaces the `bl` at `0x080067da` with 2 `nop` instructions.
Stock code then has no path into the cave, also if a length was wrong.

The patch uses 876 bytes of the cave. 832 bytes stay free.

Smaller areas have no reference: 86 bytes at `0x0800529a`, 44 bytes at `0x0800dfcc` and 98 bytes at
`0x080116f4`. The patches do not use them. Do not extend the second area: the bytes at `0x0800dff8` are a live literal.

### 2.3 RAM

- The live state uses 972 bytes at `0x20027000`.
- The stock initial SP is `0x20026fd8`. Stock did not write above it (Emulated).
- `Reset_Handler` continues only if the option byte selects 224 KB. SRAM thus ends at `0x20038000` (Binary).
- The deepest stack was 1,296 bytes, for stock and for the image with all patches (Emulated).

### 2.4 Size limits

| Stage | Limit | Evidence |
|---|---|---|
| nRF `Q 0x25` | No size check. It copies `flag`, a u16 packet count and a u32 file size to `MG 03` | Binary |
| nRF `Q 0x26` | 240 bytes in each packet | Binary |
| Wire format | 65,535 packets × 240 bytes | Binary |
| AT32 application | Writes flash only at the `TAGM` page `0x08004800`. It also writes the option byte | Binary |
| AT32 bootloader | Maximum file size, erase range, staging area, and response to a larger file | **Unknown** |

A dump of `0x08000000..0x080047ff` is necessary to prove the last row. Until then, **keep the image at
133,128 bytes**. `tune_at32.py` and `mmcu_offline.py` hold this limit.

## 3. Patch structure

Source: `firmware/at32_patches/live_tune.s`. `tune_at32.py` holds the assembled bytes, and a test compares the two.

| Hook | Stock function | `--live-tune` | `--fix-sticky-suppress` |
|---|---|---|---|
| `0x080067da` | Call into the cave | yes | yes |
| `0x080107f2` | Short-TTC loop | yes | yes |
| `0x0800dc4a` | Radar start | yes | no |
| `0x0800dea0` | Sleep after a report | yes | no |
| `0x0800e17c` | `MG 0xAE` | yes | no |
| `0x0800e2b8` | `MG 0xAC` | yes | no |
| `0x0800f0e4` | CFAR value for each frame | yes | no |

`patch` refuses an output that changes the vectors, `Reset_Handler`, the flash driver, the UART5 driver,
the `MG` parser, the `MG 00` to `MG 07` handlers or their literals.

With `--live-tune` and `--adaptive-idle` together, the adaptive rule runs from the cave. With
`--live-tune` only, a received UART byte also ends the sleep early. Stock does not do this.

## 4. Live tuning

### 4.1 Transport

- `W 0x23` copies 240 bytes from the **start** of the BLE frame, not from its payload (`0x0002e522`, Binary).
  The AT32 thus receives `57 23` and then the first 238 payload bytes. The handler accepts `TUN1` at offset 2, and at offset 0.
- The nRF returns status 0 for each acknowledged `W 0x23` (Binary). **It does not show a rejection.**
  `tune-live` reads the values again with `W 0x21` and compares them.
- In Mode 0, stock does not answer `MG 0xAC`. The patch sends a 240-byte `AT 0xAC`. In Mode 1 the stock result stays.

### 4.2 `TUN1` block

| Offset | Type | Value | Range |
|---|---|---|---|
| 0 | 4 bytes | `TUN1` | |
| 4 | u8 | Operation: 0 read, 1 set, 2 reset. In the reply: status | |
| 5 | u8 | `sleep_ms` | 1 to 250 |
| 6 | u8 | `idle_sleep_ms` | `sleep_ms` to 250 |
| 7 | u8 | `hold_frames` | 25 to 255 |
| 8 | f32 | `mag_offset_db`, absolute from the stock table | −10 to 6 |
| 12 | f32 | `cfar_db` | 12 to 20 |
| 16 | f32 | `ttc_range_m` | 0 to 200 |
| 20, 24, 28 | f32 | `snr_tier1_db`, `snr_tier2_db`, `snr_tier3_db` | 0 to 60 |
| 32 | u16 | CRC-16/IBM of bytes 0 to 31 | |

`idle_sleep_ms` and `hold_frames` must be 0 if the image does not have `--adaptive-idle`.

Reply status: 0 = flashed values, 1 = set, 2 = reset, `0x81` = bad CRC, `0x82` = out of range,
`0x83` = unknown operation. The reply also has the patch flags, the flashed values, and the accepted and rejected counts.

### 4.3 Emulator results

- A set of `sleep_ms` to 100 changed the report period to 195 ms. The CFAR multiplier and the 151 table values also changed.
- A changed magnitude offset, SNR tier or TTC range made the radar report a target that it did not report before.
- A reset gave the flashed table again, bit for bit. A warm or cold restart gave the flashed values.
- Rejected with no change to a value: 6 frames with a bit error, 13 sets with 1 value out of range (NaN and
  infinity included), and 1 unknown operation. `MG 01` operated correctly after these frames.
- With no command, the report bytes were equal to stock with all code patches installed.

### 4.4 Use

```bash
.venv/bin/python tools/tune_at32.py patch --preset balanced --live-tune --tag live1 -o live1.bin
.venv/bin/python tools/l508_ctl.py tune-live                                # read
.venv/bin/python tools/l508_ctl.py tune-live --cfar-db 14 --mag-offset-db -2 # set, then verify
.venv/bin/python tools/l508_ctl.py tune-live --reset                        # flashed values
```

`tune-live` uses BLE. Do not run it while `battery-log` runs. `--dry-run` prints the payload and uses no BLE.

The nRF removes AT32 power in some modes and in auto-sleep (Binary). **Each AT32 restart clears the live
values.** Read them again before you use a result. Put good values into an image with the `patch` flags.

## 5. Sticky short-TTC suppression

### 5.1 The defect

The loop at `0x080107f2`, in `0x08010770`, examines each confirmed track (Binary):

1. If flag bit 5 (suppressed) is set, it skips the track.
2. If the range **at confirmation** is less than 52 m, it calculates TTC from that range and the velocity.
3. It sets bit 5 if the SNR is below 22.5 dB (TTC < 6.5 s), 25 dB (TTC < 5 s) or 26.5 dB (TTC < 4 s).

Only the start of a new track clears bit 5. A weak echo at confirmation thus hides the vehicle until its
track ends, also when the echo becomes strong. A track that the radar reported before is not hidden.

### 5.2 The fix

The set rule stays as in stock. A suppressed track is released after 2 hits that obey both conditions:

- The track has an echo in this frame. A frame with no echo does not change the count.
- The SNR is equal to or more than all 3 tiers.

A hit with a lower SNR sets the count to 0. The count uses the padding byte `+0x19`, which stock does not use.
The release limit follows the tiers, so a preset or a live value also changes it.

### 5.3 Emulator results

The synthetic motorbike starts at 45 m. The echo increases with 1/R² and the noise has σ = 40.
Each row has 2 noise seeds for each amplitude.

| Speed | Echo amplitude at 45 m | Stock, first report | With the fix, first report |
|---|---|---|---|
| 12 m/s | 12, 14, 16 | none | 28.3 m to 34.3 m |
| 15 m/s | 12, 14 | none | 27.8 m to 31.6 m |
| 15 m/s | 16 | 35.3 m | 35.3 m |
| 8 m/s | 12, 14, 16 | 39.8 m | 39.8 m |

- Trace for 12 m/s and amplitude 14: confirmation at 38.0 m with 24.7 dB. Release after hits of 27.0 dB and
  26.7 dB. First report at 31.3 m.
- A weak target with constant amplitude stayed hidden.
- Noise only, 3 seeds × 120 reports: 0 false reports, also with the motorbike preset.
- 1,500 random track lists: the new loop without the fix was equal to stock, bit for bit, with stock tiers and
  with motorbike tiers. With the fix, it never suppressed a track that stock did not suppress.

**Limit:** the noise is white. The model has no guard rails, parked cars or multipath. The fix can release a
real clutter track with a strong echo, and only a road test can measure that rate.

## 6. Build tag

- `ea64fb9` and its NUL are 8 bytes at `0x08011e72` (file offset `0x0CE72`), at the end of
  `HW--V1.0APP-V0.9BOOT-0.9ea64fb9` (Binary).
- Path: `0x08009540` → report `+0x48` → `AT 0xAA` → nRF `0x2e904` → last 8 bytes of `W 0x08` (Binary).
- `Q 0x22` (`MG 00`) returns node 263, hardware 1 and firmware `0x70`. It has no hash (Binary, Emulated).
- `Q 0x29` (`MG 07`, `0x0800e266`) compares only the 2 version bytes, `0` and `0x70` (Binary). In the emulator a
  tagged image gave status 0 for `0.112` and status 1 for `0.113`.
- No code in the AT32 application or the nRF application compares the hash (Binary).

`--tag moto-1` writes a tag of 1 to 7 ASCII characters. `--tag auto` writes `t` and 6 hex digits from the
SHA-256 of the image. With no `--tag`, the stock tag stays. **Use a tag for each custom image**, because
`W 0x08` can then identify it.

Unknown: the use of the hash in the Magene phone app, and in the AT32 bootloader.

## 7. Tests

| Command | Result |
|---|---|
| `.venv/bin/python tools/test_at32_tuning.py` | 49 passed, 0 failed, 0 skipped (69 s) |
| `.venv/bin/python tools/test_mmcu_flash.py` | 8 passed |

The tests include:

- All 16 combinations of the 4 code patches, with each of the 4 presets: safety check, `inspect` and the
  `mmcu_flash.py` dry-run.
- Assembly of both source files with LLVM, a byte comparison, and disassembly of the patched image.
- `MG 01` during the sleep, after a set and after bad frames.
- `tune-live` against a mock BLE transport: read, set, reset, a value out of range, a frame that the radar
  rejects for a bad CRC, and an image with no live tuning.
- A full mock flash of a tagged image with all patches, and refusal of a damaged version string.

## 8. Limits before a first flash

- **Nothing here ran on an AT32.** The emulator has no analogue model, no wait states and no bootloader.
- Live tuning adds code to the radar start. A fault there would stop the application before it can receive
  `MG 01`. Recovery would then depend on the bootloader, which has no dump.
- A new TTC range applies to new decisions. It does not release a track that is already suppressed.
- The Mode 1 test had 0 hits, on stock also. It proves the protocol, not the RF test.
- No current was measured. The live sleep values thus have no proven battery effect.

Recommended order, after the stock battery log is complete:

1. Flash stock over stock, to prove the transport.
2. Flash a preset with a `--tag` and no code patch. Read the tag with `W 0x08`.
3. Flash `--fix-sticky-suppress`. Compare it with stock on the same road.
4. Flash `--live-tune`. Read, set, reset, then restart and read again.
5. Combine the patches only after each one operates correctly.
