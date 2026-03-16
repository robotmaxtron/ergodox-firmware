# Performance Benchmarks

This document records the performance characteristics of the ErgoDox firmware, as measured in the simulation environment.

## Benchmarking Methodology

Benchmarks are executed using a simulated ATmega32u4 CPU running at 16 MHz. The simulation bypasses blocking hardware initialization (such as USB and EEPROM waits) to measure the raw processing performance of the main keyboard task.

The benchmark tracks:
- **Main Ticks**: The number of full iterations of the `main_task()` loop.
- **CPU Cycles per Tick**: The average number of clock cycles required for one iteration of the main loop.

## Results (2026-03-16)

The following results were obtained after 20,000,000 CPU cycles using the default `asym_eager_defer_pk` strategy:

| Metric                           | Value                |
|----------------------------------|----------------------|
| Total Main Ticks (Full Scans)    | 183                  |
| Average CPU Cycles per Scan      | 109,289.62           |
| Estimated Scan Rate              | 146.40 Hz            |

### Observations
- **Asymmetric Eager Defer Performance**: The new default strategy (`asym_eager_defer_pk`) maintains a scan rate of ~146 Hz, which is consistent with previous per-key strategies.
- **Processing Overhead**: The transition to a 16-bit unified layout system and the `main_exec_key` refactor did not introduce significant performance regressions.
- **Stability**: Zero matrix errors were observed during the 20M cycle run.
- **I2C Impact**: The scan rate remains primarily bound by the simulated I2C communication with the MCP23018 I/O expander.

## How to Run Benchmarks

To run the benchmarks locally, ensure you have the AVR toolchain and Node.js installed, then run:

```bash
make benchmark
```

This will compile the simulation firmware and execute the `tests/functional/benchmark_performance.js` script.
