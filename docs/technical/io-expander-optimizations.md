### MCP23018 I/O Expander Optimizations

The ErgoDox firmware uses an MCP23018 I/O expander to handle one half of the keyboard matrix. To maximize the scan rate and minimize latency, several optimizations have been implemented in the communication protocol.

#### 1. Sequential Operation (SEQOP)

By default, the MCP23018 increments its internal register address pointer after each byte transferred. We explicitly ensure this behavior is enabled by configuring the `IOCON` (I/O Control) register during initialization.

- **Benefit**: Allows writing or reading multiple contiguous registers in a single I2C transaction without resending the register address.

#### 2. Repeated Starts

Instead of ending every I2C operation with a STOP condition and starting a new one, we use **Repeated Starts**.

- **Implementation**: In `mcp23018_update_matrix()`, the row/column selection and the subsequent data read are performed in a single transaction using repeated starts.
- **Benefit**: Reduces the overhead of STOP and START conditions on the I2C bus, saving several clock cycles per row/column scan.

#### 3. Open-Drain Configuration

The MCP23018 is configured to use open-drain outputs (`ODR` bit in `IOCON`). This is critical for the ErgoDox hardware design, which relies on pull-up resistors to define the logical 'high' state.

#### 4. Slew Rate Control

Slew rate control is disabled (`DISSLW` bit in `IOCON`) to allow for cleaner signals at higher I2C bus speeds (400kHz and 800kHz).

#### Performance Impact

These optimizations, combined with high-speed I2C (up to 800kHz), significantly reduce the time spent communicating with the I/O expander. This directly contributes to a more responsive keyboard with a higher effective scan rate.
