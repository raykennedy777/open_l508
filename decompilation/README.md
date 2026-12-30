# Decompilation

Ghidra decompilations, Thumb disassemblies, function tables, reconstructed RAM
init snapshots, and reproducible analysis scripts for both stock MCUs in the
Magene L508.

[← Back to Main README](../README.md) · [Documentation Index](../docs/README.md)

## Targets

| Directory | Stock Image | Base Address | Summary |
|---|---|---|---|
| [`nrf52/`](nrf52/README.md) | `L508_NRF52832_S313_APP.bin` (v0.116, 63,196 B) | `0x00026000` | Full Ghidra C (`L508.c`), Thumb listing (`thumb.txt`), `functions.tsv`, `ram-20003310.bin`, CSV tables (`events.csv`, `battery.csv`, `replay.csv`), and Unicorn replay test suite |
| [`at32/`](at32/README.md) | AT32F403A radar DSP (v0.112, `ea64fb9`, 133,128 B) | `0x08005000` | Full Ghidra C (`AT32.c`), Thumb listing (`thumb.txt`), `functions.tsv`, `ram-20000000.bin`, and Ghidra seed/export scripts |

## Related Documentation

- **nRF52832 hardware & protocols:** [docs/hardware-and-protocols/](../docs/hardware-and-protocols/README.md)
- **Garmin ANT+ sleep/wake bug & `v2` patch:** [docs/garmin-ant-fix/](../docs/garmin-ant-fix/README.md)
- **AT32 radar DSP & tuning:** [docs/at32-radar/](../docs/at32-radar/README.md)
- **Clean-sheet open firmware:** [`firmware/README.md`](../firmware/README.md)
