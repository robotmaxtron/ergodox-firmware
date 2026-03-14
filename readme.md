# ⌨️ ErgoDox Firmware

[![Official Website](https://img.shields.io/badge/website-ergodox.io-blue.svg)](https://www.ergodox.io)

Open-source firmware for the [ErgoDox keyboard](https://www.ergodox.io), modernized and optimized for the 
[Adafruit ItsyBitsy 32u4 (5V 16 MHz)](https://www.adafruit.com/product/4062).

---

## ✨ Features

### 🚀 v3 Performance Boost
The v3 update combines **Symmetric Eager Per-Key** debouncing with a custom **Baremetal I2C Library**, pushing the 
hardware to its absolute limits:

| Metric             | Legacy (Defer) | **v3 (Eager + I2C)** | Improvement           |
|:-------------------|:---------------|:---------------------|:----------------------|
| **Loop Time**      | 6.5 ms         | **1.5 ms**           | 77% faster processing |
| **Scan Rate**      | 154 Hz         | **666 Hz** 😈        | **4.35x increase**    |
| **I2C Efficiency** | Standard TWI   | **Baremetal + R/W**  | 50% less overhead     |
| **Input Latency**  | 6.5 ms         | **1.5 ms**           | 5 ms reduction        |

#### Key Performance Drivers:
*   **Eager Debouncing**: Reports key presses **immediately** on detection, rather than waiting for a global 5ms delay.
*   **Optimized I2C Transactions**: Uses **Repeated Starts** and **Sequential Reads** to minimize the overhead when 
scanning the MCP23018 I/O expander.
*   **High-Speed TWI**: Native support for **400 kHz** and **800 kHz** I2C clock speeds, further reducing matrix update 
time.

### 🛠 Technical Highlights
* **N-Key Rollover (NKRO)**: Simultaneous keypress tracking with full BIOS compatibility.
* **Baremetal I2C Implementation**: Custom, lightweight TWI library replacing standard AVR TWI for reduced code size and improved reliability.
* **Streamlined USB HID Stack**: Optimized specifically for the ATmega32U4, reducing overhead and improving latency.
* **Flexible Customization**: Firmware-level layers and macros with modern AVR toolchain support (C17, LTO, atomic operations).

---

## 📚 Documentation

The documentation has been reorganized into clear sections for easier navigation.

### 🏁 Getting Started
1. [**Compiling Guide**](docs/guides/compiling.md) — Set up your environment and build the firmware.
2. [**Flashing Guide**](docs/guides/flashing.md) — Load the firmware onto your ItsyBitsy 32u4.
3. [**Keymap Customization**](docs/guides/keymaps.md) — How to define your own layout.

### 🔍 Deep Dives
* [**Architecture Overview**](docs/technical/architecture.md) — How layers, matrix scanning, and USB handling work.
* [**NKRO Implementation**](docs/technical/nkro-implementation.md) — The technical details behind our N-Key Rollover.
* [**Scan Rate & Debouncing**](docs/technical/scan-rate.md) — Detailed calculations and the Eager Debounce algorithm.
* [**Hardware Reference**](docs/hardware/controller-itsybitsy_32u4.md) — Detailed specs and pinout for the controller.

---

## ⚡ Quick Start (Build Only)

If you already have the `avr-gcc` toolchain installed:

```bash
cd src
make
```

### 🧪 Running Tests

Logic-level tests (like debouncing) can be run on your host machine without an AVR toolchain:

```bash
make -C tests run_tests
```

The resulting binaries will be executed and output test results to your terminal. See the [**Testing Strategy**](docs/technical/testing-strategy.md) for more details.

---

## 🤝 Community & Support

* **Issues & Features**: Tracked on [GitHub Issues](https://github.com/robotmaxtron/ergodox-firmware/issues).
* **Official Project**: [ergodox.io](https://www.ergodox.io)

---


