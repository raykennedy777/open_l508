# Battery & Power

Battery measurement quirks, exact LED PWM duty-cycle math, benchmarking
workflows, and stock radio/power observations — investigating annoyance #2
(poor L508 battery life).

[← Back to Documentation Index](../README.md)

## Documents

| Document | Summary |
|---|---|
| [BATTERY_AND_POWER_ANALYSIS.md](BATTERY_AND_POWER_ANALYSIS.md) | Battery ADC/LUT quirks (including the +5% reporting offset), exact 7-mode LED PWM duty-cycle math, and bench-logging workflow |
| [BATTERY_EFFICIENCY_CANDIDATES.md](BATTERY_EFFICIENCY_CANDIDATES.md) | Stock nRF52832 battery sampling and radio efficiency observations |

## Related Docs & Tools

- **AT32 radar power savings:** [AT32_TUNING_AND_POWER.md](../at32-radar/AT32_TUNING_AND_POWER.md), [AT32_ADAPTIVE_POWER_AND_LIVE_TUNE.md](../at32-radar/AT32_ADAPTIVE_POWER_AND_LIVE_TUNE.md), and [AT32_IDLE_CLOCK_SCALING.md](../at32-radar/AT32_IDLE_CLOCK_SCALING.md)
- **Tools:** [`tools/l508_ctl.py`](../../tools/l508_ctl.py) (`battery-log`, quiet-road dimming), [`tools/analyze_battery.py`](../../tools/analyze_battery.py) (`%/hr`, `mV/hr`, PWM math), [`tools/benchmark_l508.py`](../../tools/benchmark_l508.py)
- **Decompiled battery LUT:** [`decompilation/nrf52/battery.csv`](../../decompilation/nrf52/battery.csv)
