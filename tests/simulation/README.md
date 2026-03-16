# ErgoDox Firmware Simulation (Wokwi & Velxio)

This directory contains tools and configurations for simulating the ErgoDox firmware using `avr8js` (the engine behind Wokwi and Velxio).

## Components

- `diagram.json`: Wokwi-compatible hardware description (ItsyBitsy 32u4 + MCP23018).
- `test_runner.js`: Node.js script to run the firmware in `avr8js`.
- `usb_keyboard_mock.c`: A simulation-friendly replacement for the PJRC USB stack.

## Prerequisites

- [Node.js](https://nodejs.org/) (v14+)
- `avr-gcc` (to build the simulation firmware)

## How to Run

1. **Build the Simulation Firmware**:
   In the `src/` directory, run:
   ```bash
   make LAYOUT=example-layout simulation
   ```
   This generates `src/firmware-sim.hex`.

2. **Run the Simulation Tests**:
   After building the firmware, you can run the following test suites from the `tests/simulation/` directory:
   - `npm test`: Runs the main test runner.
   - `npm run test:eeprom`: Verifies EEPROM persistence logic.
   - `npm run test:gpio`: Verifies matrix scanning and GPIO toggling.
   - `npm run test:layers`: Verifies layer switching behavior.

## What is Tested

The simulation environment verifies:
- **Matrix Scanning**: Both direct (left hand) and I2C (right hand) scanning logic.
- **I2C Protocol**: Interactions with the MCP23018 simulated device.
- **Macros**: Execution of keycode sequences.
- **Debouncing**: Per-key non-blocking debouncing algorithms.

*Note: USB HID reporting is mocked and does not simulate actual USB protocol handshakes.*
