# Documentation : I²C : Adafruit ItsyBitsy 32u4

The ItsyBitsy 32u4 uses the ATmega32U4 microcontroller, which has a built-in
Two-Wire Interface (TWI/I²C) hardware module. This is used to communicate with
the MCP23018 I/O expander on the other half of the ErgoDox keyboard.

## I²C Implementation

The firmware uses a custom baremetal I²C library (`src/lib/twi/i2c_controller.c`) for communication. This replaces direct register manipulation in the board-specific files, providing several improvements:

* **Abstraction**: A clean API (`i2c_init`, `i2c_start`, `i2c_write`, `i2c_read`) that hides the complexity of TWI registers.
* **Robustness**: Improved error handling and clearer status checks for I²C transactions.
* **Portability**: Easier to port to other AVR microcontrollers by isolating the TWI hardware interactions.
* **Size**: Highly optimized for size, using minimal code to perform standard I²C operations.

For a deep dive into the library's design and API, see the [I²C Implementation Technical Guide](../technical/i2c-implementation.md).

## I²C Configuration

* **Pins**: SDA (PD1), SCL (PD0)
* **Speed**: 400 kHz (Fast-mode I²C)
* **Pull-up resistors**: External 2.2kΩ recommended for both SDA and SCL
* **Address**: 7-bit addressing mode

## I²C Status Codes (for Controller modes)

### Controller Transmitter (ATmega32U4 datasheet section 20.8.1, table 20-3)

* `0x08`  A START condition has been transmitted 
* `0x10`  A repeated START condition has been transmitted
* `0x18`  SLA+W has been transmitted; ACK has been received
* `0x20`  SLA+W has been transmitted; NOT ACK has been received
* `0x28`  Data byte has been transmitted; ACK has been received
* `0x30`  Data byte has been transmitted; NOT ACK has been received
* `0x38`  Arbitration lost in SLA+W or data bytes

### Controller Receiver (ATmega32U4 datasheet section 20.8.2, table 20-4)

* `0x08`  A START condition has been transmitted
* `0x10`  A repeated START condition has been transmitted
* `0x38`  Arbitration lost in SLA+R or NOT ACK bit
* `0x40`  SLA+R has been transmitted; ACK has been received
* `0x48`  SLA+R has been transmitted; NOT ACK has been received
* `0x50`  Data byte has been received; ACK has been returned
* `0x58`  Data byte has been received; NOT ACK has been returned

## Notes

* The ItsyBitsy 32u4 has the same TWI hardware as the Teensy 2.0 (both use ATmega32U4)
* Pull-up resistors are required on both SDA and SCL lines
* The TWI module can be used in both Controller and Target modes
* For ErgoDox, we use Controller mode to communicate with the MCP23018 I/O expander

## Useful References

* ATmega32U4 Datasheet: Section 20 (Two-Wire Serial Interface)
* [Adafruit ItsyBitsy 32u4 Guide](https://learn.adafruit.com/introducting-itsy-bitsy-32u4)
* [I²C Bus Specification](https://www.nxp.com/docs/en/user-guide/UM10204.pdf)

-------------------------------------------------------------------------------


Updated for Adafruit ItsyBitsy 32u4 - 2026

