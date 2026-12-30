# AT32F403A Radar DSP Decompilation (v0.112 / `ea64fb9`)

Static decompilation and disassembly artifacts for the Artery `AT32F403ACGT7`
radar DSP application shipped with Magene L508 firmware `0.116` (radar image
version `0.112`, build tag `ea64fb9`, loaded at `0x08005000`).

[← Back to Decompilation Index](../README.md) · [AT32 Radar Docs](../../docs/at32-radar/README.md)

## Files

| File | Description |
|---|---|
| [`AT32.c`](AT32.c) | Ghidra C-like pseudocode for all recovered functions in the AT32 radar application |
| [`thumb.txt`](thumb.txt) | Thumb-2 disassembly grouped by recovered function |
| [`functions.tsv`](functions.tsv) | Index of function entry addresses, sizes, decompilation status, and direct call edges |
| `ram-20000000.bin` | Reconstructed initial SRAM data image at `0x20000000` (1,260 bytes) |
| [`scripts/SeedAT32.java`](scripts/SeedAT32.java) | Ghidra script configuring SRAM/PERIPH memory blocks, Thumb mode, and vector-table entry points (`Reset_Handler`, `DMA1_Ch1_IRQHandler`, `DMA2_Ch3_IRQHandler`, `UART4_IRQHandler`, `UART5_IRQHandler`, fault handlers) |
| [`scripts/ExportAT32.java`](scripts/ExportAT32.java) | Ghidra export script generating `AT32.c`, `functions.tsv`, and `thumb.txt` |

## Related Documentation & Tooling

- **Radar DSP pipeline & `MMCU` OTA protocol:** [AT32_RADAR_AND_MMCU.md](../../docs/at32-radar/AT32_RADAR_AND_MMCU.md)
- **Sensitivity, BGT24 power & tuning patches:** [AT32_TUNING_AND_POWER.md](../../docs/at32-radar/AT32_TUNING_AND_POWER.md) · [AT32_LIVE_TUNE_AND_PATCHES.md](../../docs/at32-radar/AT32_LIVE_TUNE_AND_PATCHES.md)
- **Whole-image Unicorn emulator & patcher:** [`tools/emu_at32.py`](../../tools/emu_at32.py) · [`tools/tune_at32.py`](../../tools/tune_at32.py)
- **Clean-sheet replacement firmware:** [`firmware/open_at32/README.md`](../../firmware/open_at32/README.md)
