### Simulation vs. Hardware: ATmega32u4 & ErgoDox Firmware

This document outlines the technical differences between the physical ATmega32u4 microcontroller (used in the ItsyBitsy 32u4) and the `avr8js` simulation engine (used by Velxio and Wokwi). Understanding these differences is crucial for effective firmware testing.

#### 1. USB Stack Simulation
The most significant difference is the handling of the native USB controller.

- **Physical ATmega32u4:** Features a dedicated hardware USB controller (UPEE, UEINTX, etc.). The firmware interacts with these registers to handle enumeration, HID reports, and device-to-host communication.
- **`avr8js` Simulation:** Does NOT currently simulate the hardware USB registers of the ATmega32u4. 
    - **Testing Impact:** The USB stack in `src/lib/pjrc/usb_keyboard/` will fail to initialize or get stuck in loops waiting for hardware flags (like `UDCON` or `UEINTX`).
    - **Workaround:** For simulation, the USB-related code must be mocked or bypassed. The firmware's logic (matrix scanning, macro execution) can be tested by replacing the USB reporting calls with Serial output or custom simulation hooks.

#### 2. I2C (TWI) Controller
- **Physical Hardware:** Uses the TWI (Two-Wire Interface) peripheral with precise hardware-controlled timing and interrupt flags (`TWINT`).
- **`avr8js` Simulation:** Supports TWI controller mode and can simulate I2C peripherals like the MCP23018 using custom components.
    - **Accuracy:** While functional, the simulation may not perfectly replicate bus contention, noise, or exact clock stretching behaviors.
    - **Testing Impact:** Excellent for verifying the logic of the MCP23018 driver and matrix scanning of the right hand.

#### 3. Interrupts and Timers
- **Physical Hardware:** Interrupt latency is consistent (a few clock cycles). Hardware timers (`Timer0`, `Timer1`, `Timer3`) run independently and with high precision.
- **`avr8js` Simulation:** Emulates the instruction set, so timers and interrupts generally work as expected.
    - **Performance:** Since it's browser-based, the "real-time" aspect depends on the host machine's performance. High-frequency interrupts or extremely tight timing loops might drift if the simulation cannot maintain 16MHz execution speed.

#### 4. Memory Architecture (Flash/RAM)
- **Both:** Both support `PROGMEM` and `pgm_read_word` instructions. The 16-bit layout architecture is fully compatible with both environments as they both respect the AVR Harvard architecture.

#### 5. Current Simulation Implementation
The firmware includes a dedicated `simulation` build target that enables testing without physical hardware.

- **`make simulation`**: Compiles the firmware with `usb_keyboard_mock.c`, replacing the hardware-dependent PJRC USB stack with a simulation-safe stub.
- **`tests/simulation/test_runner.js`**: A Node.js environment that uses `avr8js` to load the compiled `.hex` and simulate the CPU cycles.
- **`tests/simulation/diagram.json`**: A Wokwi-compatible configuration defining the ItsyBitsy 32u4 and MCP23018 (I2C expander) connection.

#### 6. Test Coverage: Implemented vs. Possible

| Category     | Component                | Status           | Implementation Details                                                          |
|:-------------|:-------------------------|:-----------------|:--------------------------------------------------------------------------------|
| **Logic**    | **Matrix Scanning**      | **Implemented**  | Verifies row/column scanning on both hands (Direct & I2C).                      |
| **Logic**    | **Key Debouncing**       | **Implemented**  | Confirms per-key non-blocking debouncing timers.                                |
| **Logic**    | **Macro Execution**      | **Implemented**  | Validates the triggering and sequence of `KB_MACRO` codes.                      |
| **Logic**    | **Layer Switching**      | **Implemented**  | Verified via `test_layer_switching.js` simulating matrix signals.               |
| **Hardware** | **I2C Controller (TWI)** | **Implemented**  | Verifies the low-level `src/lib/twi/` and `mcp23018.c` logic.                   |
| **Hardware** | **GPIO / Interrupts**    | **Implemented**  | Verifies row/column scanning on both hands (Direct & I2C).                      |
| **Hardware** | **EEPROM Access**        | **Implemented**  | `avr8js` supports EEPROM; verified persistence in `test_eeprom.js`.             |
| **System**   | **USB HID**              | **Mocked Only**  | `usb_keyboard_send` reports are redirected to virtual registers for validation. |
| **System**   | **Bootloader**           | **Not Possible** | Hardware-specific jumps and flashing cannot be simulated.                       |

#### 7. Future Simulation Enhancements (Still Possible)
- **Automated Interaction Tests**: Scripting `test_runner.js` to simulate complex key sequences (e.g., "Hold Layer 1 + Press Macro A") and asserting the resulting USB HID reports.
- **I2C Fault Injection**: Modifying the simulated MCP23018 to return errors or timeout to test the firmware's error handling and recovery.
- **Wokwi/Velxio Integration**: Full visual simulation with a virtual keyboard matrix for manual testing.

#### 8. How to Use the Simulation Tests
The project includes several Node.js scripts in `tests/simulation/` to automate the verification of firmware logic:

- **`test_runner.js`**: A generic wrapper that loads `firmware-sim.hex` and executes 100,000 CPU cycles. It outputs basic status information and serves as a template for more specific tests.
- **`test_layer_switching.js`**: Simulates matrix scanning by manipulating `PIND` and `PINB` registers. It verifies that pressing a specific physical key (Layer Push) correctly updates the internal layer state and that subsequent key presses reflect the new layer's mapping.
- **`test_gpio_interrupts.js`**: Verifies that the GPIO pins used for the direct matrix (Left hand) and the I2C bus pins are correctly configured as inputs/outputs with appropriate pull-ups.
- **`test_eeprom.js`**: Validates that the firmware can correctly read and write to the ATmega32u4's 1024-byte internal EEPROM, which is used for persistent settings.

To run these tests, ensure you have built the simulation firmware first:
```bash
cd src && make simulation
cd ../tests/simulation && npm test
```

#### 9. Summary
`avr8js` is an excellent tool for testing the **logic** and **peripherals** (I2C) of the ErgoDox firmware but cannot replace hardware testing for the **USB communication layer**.
