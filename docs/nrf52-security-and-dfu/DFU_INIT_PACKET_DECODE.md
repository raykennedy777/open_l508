# L508 DFU init packet — complete decode

Source file: `stock_firmware/nrf52/L508_NRF52832_S313_APP.dat` (141 bytes, user-supplied).
Schema: Nordic `dfu-cc.proto` (saved at [`tools/dfu-cc.proto`](../../tools/dfu-cc.proto)).
Reproduce with:

```sh
python3 tools/decode_init_packet.py \
  --firmware stock_firmware/nrf52/L508_NRF52832_S313_APP.bin
```

## Wire structure

The `.dat` file describes **only the nRF52832 application**; the Artery AT32F403A radar DSP is a separate MCU and is not touched by this DFU package (see [AT32_RADAR_AND_MMCU.md](../at32-radar/AT32_RADAR_AND_MMCU.md)).

The `.dat` file is a `dfu.Packet` with field 2 (`signed_command`) present and no
unsigned `command` field. Nested layout:

```
Packet
└─ signed_command (field 2, 138 bytes)
   ├─ command (field 1, 68 bytes)
   │  ├─ op_code = 1 (INIT)
   │  └─ init (field 2, 64 bytes)
   │     ├─ fw_version  = 1
   │     ├─ hw_version  = 52
   │     ├─ sd_req      = [208]           (packed uint32; 208 = 0x00D0)
   │     ├─ type        = 0               (APPLICATION)
   │     ├─ sd_size     = 0
   │     ├─ bl_size     = 0
   │     ├─ app_size    = 63196           (0xF6DC)
   │     ├─ hash        = { hash_type: 3 (SHA256),
   │     │                  hash: 6d353d82a4c424eef31a400dabb72cb7
   │     │                        83482663445f72e26537eb31b16b1e3 }
   │     ├─ is_debug    = false
   │     └─ boot_validation[0] = { type: 1 (VALIDATE_GENERATED_CRC),
   │                               bytes: <empty, length 0> }
   ├─ signature_type = 0                  (ECDSA_P256_SHA256)
   └─ signature = 64 bytes
      1f445020340f13bc97950bf196b0e7f17767972727dab134313e85da51b620c33
      361043095fde9181d545c6c2c89ab6cb78af5e154d269f9674157358b2be680
```

## Field-by-field interpretation (from nRF5 SDK 17.1)

| Field | Value | Meaning / evidence |
|---|---|---|
| `Packet` field | 2 (`signed_command`) | Signed update; bootloader parses `signed_command.command.init`. |
| `op_code` | `1` (`INIT`) | Init command (not RESET). |
| `fw_version` | `1` | **Not** the marketing version `0.116`. Magene appears to package every app with the default DFU version 1. The BLE DIS Firmware Revision string is separately built as `"%d.%03d", 0, 0x74` → `"0.116"` at `0x2f020` in `L508.c`. |
| `hw_version` | `52` (`0x34`) | Matches the nRF5 SDK secure-bootloader default `NRF_DFU_HW_VERSION 52` (`sdk/secure_bootloader_sdk_config.h`). It is **not** the BLE-reported hardware revision `1`; the bootloader compares this field to its own compile-time `NRF_DFU_HW_VERSION`. |
| `sd_req` | `[208]` = `[0x00D0]` | SoftDevice FWID requirement. `nrf_dfu_ver_validation.c` compares each entry to `_SD_FWID_GET(MBR_SIZE)` read at MBR+0x0C; `0x00D0` is the SoftDevice **S313** firmware ID. It pins only the FWID, not a SoftDevice version (`SD_REQ_ANY_VERSION` is `0xFFFE` and is not used here). |
| `type` | `0` (`APPLICATION`) | App-only update; no SoftDevice or bootloader in the package. |
| `sd_size`, `bl_size` | `0`, `0` | No SoftDevice/bootloader payload. |
| `app_size` | `63196` | Exactly matches `L508_NRF52832_S313_APP.bin` length. |
| `hash.hash_type` | `3` (`SHA256`) | Only hash type accepted by `fw_hash_type_ok()`. |
| `hash.hash` | `6d353d…b1e3` | **Byte-reversed** standard SHA-256 of the `.bin`. Standard SHA-256 is `e3b1161b…3d356d`; reversing the 32 bytes reproduces the stored value exactly. SDK 17.1 `fw_hash_ok()` calls `nrf_dfu_validation_hash_ok(..., little_endian=true)`, which swaps the bytes before `memcmp`; therefore the little-endian stored digest is the expected SDK format, not a packaging error. |
| `is_debug` | `false` | Debug flag unset. |
| `boot_validation[0]` | `type=1` (`VALIDATE_GENERATED_CRC`), `bytes` empty | Present but zero-length after the type. It is not an ECDSA/SHA256 boot validation blob; the application post-validation path uses the `hash` field for SHA-256 integrity. |
| `signature_type` | `0` (`ECDSA_P256_SHA256`) | ECDSA over SHA-256 of the init-command bytes, using the public key compiled into the bootloader. |
| `signature` | 64 bytes | Detached ECDSA P-256 signature. **Not verified here** — the bootloader's public key is not in the app package, and the stock bootloader image is not in Magene's download. |

## Integrity cross-checks

```
bin SHA-256               e3b1161bb37e53262ef745346682d483b72cb7ab0d401af3ee24c4a4823d356d
bin SHA-256 reversed      6d353d82a4c424eef31a400dabb72cb783d482663445f72e26537eb31b16b1e3
== init.hash              True (little-endian comparison)
app_size == bin length    True (63196)
```

The ZIP MD5 (`2c3081e51043d9d91cfdd622b47b3d14`, 63,893 bytes, matching the
file server's `Content-MD5`) differs from the update catalog MD5
(`38b34862ea41db117535839f844ad60e`) for unknown reasons; this is unrelated to
the `.dat` integrity checks above.

### Querying Magene's firmware catalog API

The Magene Utility app queries `https://rfs-utility.rfsvr.net/service/v1/mmcu/fireware/version`
(no auth or cookies required) with headers `Content-Type: application/json`,
`App-Name: utility`, `App-Language: en`, `Platform: android`,
`App-Version: 1.9.1`, `Version: 1.9.1`. Requesting `model_id: 320` with
`node_id: 320` returns the signed nRF `0.116` ZIP
(`dfu_L508_Radar_Nordic_M320_V0.116.zip`); requesting `node_id: 263` returns
the unsigned AT32 `0.112` `MMCU` binary
(`dfu_L508_Radar_AT32_M263_V0.112_overseas_online.bin`).

## What this means for custom firmware (see also FLASHING_AND_RECOVERY.md)

1. The update is an **application-only signed Secure DFU** image with
   `hw_version=52` and `sd_req=[0xD0]` (S313). Any replacement image sent over
   the official DFU path must satisfy the bootloader's checks:
   - `type=APPLICATION` (or another supported type), `hash_type=SHA256`;
   - `hw_version == 52` (assuming the default `NRF_DFU_HW_VERSION` is compiled in);
   - `sd_req` containing `0xD0` (S313 FWID);
   - `fw_version` at least the current stored DFU version (both official nodes
     use 1; `NRF_DFU_APP_DOWNGRADE_PREVENTION` default is 1);
   - a valid ECDSA P-256 SHA-256 signature over the init command **if**
     `NRF_DFU_REQUIRE_SIGNED_APP_UPDATE` is 1 (SDK default; Magene unknown).
2. Reproducing the signature requires Magene's private key, which is not
   public. A live probe (`tools/probe_l508_dfu.py`, see
   [PROBE_NOTES.md](PROBE_NOTES.md)) returned `0x05` (`INVALID_OBJECT`),
   confirming that the stock bootloader enforces ECDSA signatures on
   application updates.
