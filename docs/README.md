# ErgoDox Firmware Documentation

Welcome to the ErgoDox Firmware documentation. This directory contains detailed guides and technical information about 
the project.

## 🚀 Guides

*   **[Compiling the Source Code](guides/compiling.md)**: How to set up the toolchain and build the firmware.
*   **[Flashing the Controller](guides/flashing.md)**: How to load the firmware onto your ItsyBitsy 32u4.
*   **[Creating a New Keymap](guides/keymaps.md)**: How to customize your keyboard layout.

## 🛠 Technical Reference

*   **[Firmware Architecture](technical/architecture.md)**: Core concepts like the layer stack and keypress functions.
*   **[Adding New Keyboards](technical/adding-keyboards.md)**: Guide for porting the firmware to other hardware.
*   **[USB HID Notes](technical/usb-hid-notes.md)**: Details on the USB implementation.
*   **[Key Functions](technical/key-functions.md)**: How key actions are implemented.
*   **[ErgoDox Layout](technical/ergodox-layout.md)**: Specifics of the ErgoDox layout implementation.
*   **[I²C Implementation](technical/i2c-implementation.md)**: Details on the baremetal I²C library and communication.
*   **[I²C Bus Speed](technical/i2c-bus-speed.md)**: How to configure the I²C bus for 800kHz operation.
*   **[I/O Expander Optimizations](technical/io-expander-optimizations.md)**: Technical details on the MCP23018 communication efficiency.
*   **[Scan Rate Calculation](technical/scan-rate.md)**: Explanation of the keyboard scan rate and how it is determined.
*   **[Debouncing Strategies](technical/debouncing-strategies.md)**: Evaluation of Eager vs. Noise-adaptive debouncing tradeoffs.
*   **[Fixed-Point Optimization Opportunities](technical/fixed-point-opportunities.md)**: Analysis of where fixed-point math can replace floating-point to improve performance.
*   **[Performance Benchmarks](technical/performance-benchmarks.md)**: Benchmarking methodology and results.
*   **[NKRO Implementation](technical/nkro-implementation.md)**: Details on the N-Key Rollover implementation.
*   **[Testing Strategy](technical/testing-strategy.md)**: Overview of the unit and functional testing framework.
*   **[Simulation vs. Hardware](technical/simulation-vs-hardware.md)**: Technical breakdown of simulation capabilities using `avr8js`.
*   **[Library Overview](technical/lib.md)**: Overview of the `src/lib` directory.
*   **[PJRC USB Stack](technical/pjrc.md)**: Information about the included PJRC code.

## 🗒 Project Status

*   **[Development Roadmap](ROADMAP.md)**: Upcoming features and planned improvements.

## 🔌 Hardware Documentation

*   **[ItsyBitsy 32u4 Controller](hardware/controller-itsybitsy_32u4.md)**
*   **[MCP23018 I/O Expander](hardware/controller-mcp23018.md)**
*   **[TWI on ItsyBitsy 32u4](hardware/twi-itsybitsy_32u4.md)**

-------------------------------------------------------------------------------

