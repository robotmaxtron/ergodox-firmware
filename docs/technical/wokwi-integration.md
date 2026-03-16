### Wokwi & Velxio Integration Guide

This document explains how to use the provided `diagram.json` to simulate the ErgoDox firmware in the Wokwi web-based simulator or Velxio-compatible environments. This is useful for visual debugging and manual verification of keyboard logic.

#### 1. Components
The `diagram.json` file (found in `tests/simulation/`) defines a minimal hardware setup for the ErgoDox:
- **ItsyBitsy 32u4**: The main controller.
- **MCP23018**: The I2C I/O expander used for the right-hand matrix.
- **Interconnections**: SDA/SCL lines between the controller and the expander.

#### 2. Using with Wokwi / Velxio Web Editor

1.  **Build the Simulation Firmware**:
    ```bash
    cd src
    make simulation
    ```
    This produces `firmware-sim.hex`.

2.  **Create a Simulation Project**:
    - Go to [Wokwi](https://wokwi.com) or your Velxio instance.
    - Start a new project for "Arduino Pro Micro" (which is similar to ItsyBitsy 32u4).

3.  **Upload `diagram.json`**:
    - In the editor, look for the `diagram.json` tab.
    - Replace its content with the content of `tests/simulation/diagram.json`.

4.  **Upload `firmware-sim.hex`**:
    - Press `F1` in the editor.
    - Type "Upload Hex File and Start Simulation".
    - Select your compiled `firmware-sim.hex`.

#### 3. Local Simulation with `avr8js` (Recommended)

For faster, automated testing, use the local Node.js environment which uses the same engine as Wokwi/Velxio (`avr8js`):

```bash
cd tests/simulation
npm install
npm test
```

This runs several scripts that verify:
- **Matrix Scanning**: Ensuring rows and columns are correctly addressed.
- **I2C Communication**: Verifying communication with the MCP23018.
- **Layer Switching**: Testing complex key combinations.

#### 4. Advanced Debugging
You can extend the `diagram.json` to include:
- **Pushbuttons**: Connect to GPIOs of the ItsyBitsy or MCP23018 to simulate physical key presses.
- **LEDs**: Connect to PIN 13 (Built-in LED) or other GPIOs to verify status indicators.
- **Logic Analyzer**: Use the virtual logic analyzer in Wokwi to inspect I2C traffic.

#### 5. Technical Limitations
- The simulation uses `usb_keyboard_mock.c`, so USB HID reports are not physically sent to your host computer.
- Instead, the simulation monitors memory locations or toggles virtual GPIOs to signal HID activity.
