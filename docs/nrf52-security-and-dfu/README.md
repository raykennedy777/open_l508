# nRF52 Security, DFU & Flash Safety

Nordic Secure DFU init-packet analysis, ECDSA signature-enforcement probes,
memory-corruption / `Q 0x26` ROP research, flash-write safety gates, and stock
`0.116` restore verification.

[← Back to Documentation Index](../README.md)

## Documents

| Document | Summary |
|---|---|
| [DFU_INIT_PACKET_DECODE.md](DFU_INIT_PACKET_DECODE.md) | Nordic `.dat` protobuf decode and Magene firmware catalog API lookup |
| [PROBE_NOTES.md](PROBE_NOTES.md) | Live non-destructive BLE and Nordic Secure DFU ECDSA signature-enforcement probe results |
| [NRF_DFU_RESTORE_TEST.md](NRF_DFU_RESTORE_TEST.md) | Verified stock `0.116` Secure DFU reinstall and recovery behaviour |
| [SECURITY_AUDIT_MEMORY_AND_FAULT_INJECTION.md](SECURITY_AUDIT_MEMORY_AND_FAULT_INJECTION.md) | Memory-corruption and fault-injection audit of stock `0.116` |
| [NRF_Q26_OVERFLOW_POC.md](NRF_Q26_OVERFLOW_POC.md) | `Q 0x26` stack-buffer overflow proof of concept and crash analysis |
| [NRF_Q26_ROP_CHAIN.md](NRF_Q26_ROP_CHAIN.md) | Thumb-2 ROP chain construction and `Q 0x22` priming mechanics |
| [NRF_FLASH_WRITE_PREP.md](NRF_FLASH_WRITE_PREP.md) | Flash page erase/write preparation via SoftDevice / NVMC constraints |
| [NRF_FLASH_SAFETY_REVIEW.md](NRF_FLASH_SAFETY_REVIEW.md) | Pre-flash safety gates, failure modes, and Phase A–D live validation summary |

## Related Docs, Code & Decompilation

- **Payload installed via this path:** [OFFLINE_NRF_PATCH_V2.md](../garmin-ant-fix/OFFLINE_NRF_PATCH_V2.md)
- **AT32 priming image:** [AT32_NODEINFO_IMAGE.md](../at32-radar/AT32_NODEINFO_IMAGE.md)
- **nRF52832 decompilation:** [`decompilation/nrf52/README.md`](../../decompilation/nrf52/README.md)
- **DFU, ROP & restore tools:** [`tools/README.md`](../../tools/README.md) (`decode_init_packet.py`, `probe_l508_dfu.py`, `restore_l508_0116.py`, `poc_nrf_*.py`, `live_*.py`)
