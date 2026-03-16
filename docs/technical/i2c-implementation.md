# Technical Guide : I²C Implementation

This guide describes the custom baremetal I²C (TWI) implementation used in the ErgoDox firmware for communication with the MCP23018 I/O expander.

## Overview

The I²C implementation is located in `src/lib/twi/` and consists of two main files:
- `i2c_controller.h`: API definitions and documentation.
- `i2c_controller.c`: Low-level TWI register operations for AVR (ATmega32U4).

This implementation replaces direct register manipulation within board-specific files (e.g., `itsybitsy_32u4.c`), providing a clean abstraction layer for all TWI-based communication.

## API Documentation

### Initialization
`void i2c_init(uint32_t scl_freq)`
- Configures the TWI bit rate generator based on the provided frequency.
- Automatically calculates the correct `TWBR` (TWI Bit Rate Register) value based on `F_CPU`.
- Sets the TWI prescaler to 1 for maximum flexibility.
- Enables the TWI hardware module.

### Bus Operations
`uint8_t i2c_start(uint8_t address)`
- Generates a START condition.
- Transmits the 7-bit device address along with the read/write bit.
- Returns `0` on success (ACK received), `1` on failure (NACK or timeout).

`uint8_t i2c_rep_start(uint8_t address)`
- Generates a Repeated START condition, often used in mixed read/write transactions.
- Behavior is identical to `i2c_start`.

`void i2c_stop(void)`
- Generates a STOP condition to release the bus.
- Waits for the hardware to complete the operation.

### Data Transfer
`uint8_t i2c_write(uint8_t data)`
- Transmits a single byte on the bus.
- Returns `0` if an ACK was received from the target, `1` if a NACK was received.

`uint8_t i2c_read_ack(void)`
- Reads a byte from the target and sends an ACK (Acknowledge) to request more data.

`uint8_t i2c_read_nack(void)`
- Reads a byte from the target and sends a NACK (Not Acknowledge) to signal the end of the read operation.

### Error Recovery
The following functions are part of the robust error recovery system:

`void twi_reset(void)`
- Disables and re-initializes the TWI hardware module.

`void twi_bus_reset(void)`
- Performs a manual bus reset by bit-banging SCL to clear any hung target devices (e.g., if a device is stuck pulling SDA low).
- Re-initializes TWI hardware after the reset sequence.

## Improvements and Benefits

1. **Decoupling**: The keyboard logic no longer needs to know about TWI registers (`TWCR`, `TWDR`, `TWSR`). It interacts with a high-level API.
2. **Predictable Frequency**: By using `i2c_init(400000)`, the bus speed is explicitly set to 400kHz (Fast-mode), ensuring consistent performance across different build environments.
3. **Error Handling & Recovery**: The `i2c_start` and `i2c_write` functions provide immediate feedback on communication success. In case of persistent failures, the firmware can automatically trigger `twi_bus_reset()` to restore bus functionality without a power cycle.
4. **Code Reuse**: The same `i2c_controller.c` library can be used for other I²C devices that might be added to the keyboard in the future (e.g., OLED displays, ambient light sensors).
5. **Scan Rate Impact**: Using a 400kHz bus speed (Fast-mode) reduces the time spent in I²C transactions, allowing for a higher keyboard scan rate. See [Scan Rate Calculation](scan-rate.md) for more details.

## Communication with MCP23018

The firmware uses this library to interact with the MCP23018 I/O expander. A typical transaction (e.g., reading the key matrix) involves:
1. `i2c_start(SLA_W)`: Start communication with MCP23018.
2. `i2c_write(REG_ADDR)`: Set the register pointer.
3. `i2c_rep_start(SLA_R)`: Repeated start to switch to read mode.
4. `i2c_read_nack()`: Read the port value and end the transaction.
5. `i2c_stop()`: Release the bus.

-------------------------------------------------------------------------------

Updated - 2026
