# Performance Benchmarks

This document records the performance characteristics of the ErgoDox firmware, as measured in the simulation environment.

## Benchmarking Methodology

Benchmarks are executed using a simulated ATmega32u4 CPU running at 16 MHz. The simulation bypasses blocking hardware initialization (such as USB and EEPROM waits) to measure the raw processing performance of the main keyboard task.

The benchmark tracks:
- **Main Ticks**: The number of full iterations of the `main_task()` loop.
- **CPU Cycles per Tick**: The average number of clock cycles required for one iteration of the main loop.

## Results (2026-03-15)

The following results were obtained after 50,000,000 CPU cycles:

| Metric | Value |
|--------|-------|
| Total Main Ticks | 186 (per 20M cycles) |
| Average CPU Cycles per Main Tick | ~107,527 |
| Estimated Main Loop Frequency | ~148 Hz |

### Observations
- The main loop frequency is currently limited by the I2C (TWI) communication required for the MCP23018 I/O expander in the simulation.
- Matrix errors are zero, indicating stable scanning logic.
- The 16-bit unified layout system provides a consistent processing latency per key.

## How to Run Benchmarks

To run the benchmarks locally, ensure you have the AVR toolchain and Node.js installed, then run:

```bash
make benchmark
```

This will compile the simulation firmware and execute the `tests/functional/benchmark_performance.js` script.
