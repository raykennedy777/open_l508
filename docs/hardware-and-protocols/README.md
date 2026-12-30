# Hardware & Protocols

Board-level reverse engineering, BLE and inter-MCU UART protocol specifications,
and the flashing/recovery boundaries of a sealed Magene L508.

[← Back to Documentation Index](../README.md)

## Documents

| Document | Summary |
|---|---|
| [HARDWARE_AND_PROTOCOL.md](HARDWARE_AND_PROTOCOL.md) | nRF52832 & AT32F403A pinout, memory maps, UART `AT`/`MG` frames, ANT+ and BLE internals |
| [BLE_PROTOCOL.md](BLE_PROTOCOL.md) | Full `8ce5cc01` (`CC02` `'W'` and `CC03` `'Q'`) BLE command, settings, and telemetry specification |
| [FLASHING_AND_RECOVERY.md](FLASHING_AND_RECOVERY.md) | Nordic Secure DFU, unsigned `MMCU` updates, SWD test pads, APPROTECT, and recovery options |
| [SEALED_CUSTOM_FIRMWARE_FEASIBILITY.md](SEALED_CUSTOM_FIRMWARE_FEASIBILITY.md) | Audit of what can and cannot be modified on a sealed L508 without opening the case |

## Related Code & Decompilation

- **BLE CLI & probes:** [`tools/README.md`](../../tools/README.md) (`l508_ctl.py`, `probe_l508_dfu.py`, `restore_l508_0116.py`)
- **Decompilations:** [`decompilation/README.md`](../../decompilation/README.md) ([`nrf52/`](../../decompilation/nrf52/README.md), [`at32/`](../../decompilation/at32/README.md))
- **Open firmware trees:** [`firmware/README.md`](../../firmware/README.md)
