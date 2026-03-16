### I2C Bus Speed Configuration

The ErgoDox firmware uses the I2C (Inter-Integrated Circuit) bus to communicate between the main controller (Adafruit ItsyBitsy 32u4) and the MCP23018 I/O expander on the left-hand side of the keyboard.

By default, the bus is configured to run at **400kHz** (Fast Mode), which provides a good balance between performance and signal integrity. However, it can be configured to other speeds depending on your hardware's stability.

#### How to Change Bus Speed

The bus speed is controlled by the `TWI_FREQ` variable in `src/makefile-options`.

1. Open `src/makefile-options`.
2. Locate the `TWI_FREQ` line:
   ```make
   TWI_FREQ := 400000
   ```
3. Change the value to your desired frequency in Hz.
4. Recompile the firmware.

#### Supported Speeds

| Speed (Hz) | Mode          | Notes                                                  |
|:-----------|:--------------|:-------------------------------------------------------|
| `100000`   | Standard Mode | Maximum compatibility, slowest scan rate.              |
| `400000`   | Fast Mode     | **Default.** Optimal for most setups.                  |
| `800000`   | Overclocked   | High performance. Requires short, high-quality cables. |

#### Using 800kHz for Maximum Performance

Setting the bus speed to `800000` (800kHz) can further reduce the time spent scanning the matrix, potentially increasing the overall keyboard scan rate.

**Requirements for 800kHz:**
- **Cable Quality:** Use a high-quality, shielded TRRS cable between the keyboard halves. Longer or unshielded cables may experience signal degradation at this speed, leading to missed keystrokes or "ghost" keys.
- **Pull-up Resistors:** Ensure the I2C pull-up resistors on your ErgoDox are appropriately valued (typically 2.2kΩ to 4.7kΩ). 

**Verification:**
If you experience any instability (random keys being pressed, or keys not responding), revert to `400000`.

#### Technical Calculation

The bus speed is set using the AVR's `TWBR` (TWI Bit Rate Register). The formula used in `src/lib/twi/i2c_controller.c` is:

`TWBR = ((F_CPU / TWI_FREQ) - 16) / 2`

For a **16MHz** CPU:
- **100kHz:** `TWBR = 72`
- **400kHz:** `TWBR = 12`
- **800kHz:** `TWBR = 2`

Values of `TWBR` below 2 are generally not recommended for stability on AVR microcontrollers. 800kHz is the practical upper limit for this implementation with a 16MHz clock.
