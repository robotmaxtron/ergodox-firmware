# [Firmware][ergodox-firmware] for the ErgoDox keyboard

The official website is [ergodox.io](https://www.ergodox.io).
Also see the [geekhack](http://geekhack.org/showthread.php?22780-Interest-Check-Custom-split-ergo-keyboard) interest check.

## About This Project

This project provides open-source firmware for the [ErgoDox keyboard](https://www.ergodox.io).

The project serves as both usable firmware and an educational reference. It has been modernized and optimized 
specifically for the [Adafruit ItsyBitsy 32u4 (5V 16 MHz)](https://www.adafruit.com/product/4062), providing a modern 
alternative to the now-discontinued Teensy 2.0.

### Key Features
* **N-Key Rollover (NKRO)**: Simultaneous keypress tracking with full BIOS compatibility.
* Optimized for **Adafruit ItsyBitsy 32u4 (5V 16 MHz)** and **MCP23018** I/O expander
* **Baremetal I2C Implementation**: A custom, lightweight TWI library that replaces standard AVR TWI libraries for reduced code size and improved reliability.
* **Streamlined USB HID Stack**: Optimized specifically for the ATmega32U4, reducing overhead and improving latency for high-performance keyboard input.
* **~666 Hz scan rate** 😈 (default 5ms debounce)
* Firmware-level layers and macros
* Modern AVR toolchain support (C17, LTO optimization, atomic operations)

## Documentation

Comprehensive documentation has been reorganized to improve readability and is available in the [docs/](docs/README.md) directory:

### 🚀 Getting Started
* [**Compiling the Source Code**](docs/guides/compiling.md) - How to set up and build the firmware.
* [**Flashing the Controller**](docs/guides/flashing.md) - How to load the firmware onto your board.
* [**Creating a New Keymap**](docs/guides/keymaps.md) - Customizing your layout.

### 🛠 Technical Deep Dives
* [**N-Key Rollover (NKRO) Implementation**](docs/technical/nkro-implementation.md) - How we achieved unlimited 
simultaneous keypresses while maintaining BIOS compatibility.
* [**Baremetal I2C Implementation**](docs/technical/i2c-implementation.md) - Details on our custom I2C library and why 
it was built.
* [**Firmware Architecture**](docs/technical/architecture.md) - Technical overview of layers, matrix scanning, and USB 
handling.
* [**Hardware Reference**](docs/hardware/controller-itsybitsy_32u4.md) - Detailed specs and pinout for the ItsyBitsy 32u4.

## Quick Start (Compiling)
1.  Navigate to the `src` directory in a terminal.
2.  Type `make`.
3.  The `.hex` and `.eep` files will be generated in the `src` directory.

For more details, see the [Compiling Guide](docs/guides/compiling.md).

## Issues and Feature Requests
Open issues, feature requests, and such are tracked [on GitHub](https://github.com/robotmaxtron/ergodox-firmware/issues).

[ergodox-firmware]: https://github.com/robotmaxtron/ergodox-firmware
[ergodox keyboard]: https://www.ergodox.io

-------------------------------------------------------------------------------


