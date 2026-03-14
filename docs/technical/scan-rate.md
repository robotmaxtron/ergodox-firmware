### Scan Rate Calculation

The scan rate of the ErgoDox firmware is the frequency at which the keyboard matrix is scanned and key state changes 
are processed. This rate is determined by the total time taken to complete one iteration of the main loop in `src/main.c`.

#### Factors Affecting Scan Rate

Several components contribute to the total scan time:

1.  **Matrix Update (`kb_update_matrix`):**
    *   **Direct Scan (ItsyBitsy 32u4):** Half of the keyboard matrix (one hand) is connected directly to the ItsyBitsy 
    32u4 pins. Scanning these pins is extremely fast, taking only a few microseconds as it involves simple port reads 
    with minimal stabilization delays.
    *   **I2C Scan (MCP23018):** The other half of the matrix is connected via an MCP23018 I/O expander over I2C. This 
    is the most time-consuming part of the scan. Each column (or row, depending on configuration) scan requires 
    multiple I2C transactions:
        *   Start condition
        *   Send MCP23018 address (Write)
        *   Send GPIO register address
        *   Send data to set the active column/row low
        *   Stop condition
        *   Start condition
        *   Send MCP23018 address (Write)
        *   Send GPIO register address for reading
        *   Repeated Start condition
        *   Send MCP23018 address (Read)
        *   Read the actual column/row data
        *   Stop condition
    *   **I2C Clock Speed:** The I2C bus operates at **400kHz** (`TWI_FREQ`) by default, which significantly speeds up 
    the scanning process compared to the standard 100kHz. This can be further increased to 800kHz for even faster 
    scanning.

2.  **Key Processing Loop:**
    *   The firmware iterates through all 84 keys (6 rows x 14 columns) to check for state changes.
    *   For each key that changed state, it executes the corresponding key function (press or release).
    *   This processing time varies depending on whether any keys were pressed or released during the scan.

3.  **USB Reporting:**
    *   After processing the matrix, the firmware calls `usb_keyboard_send()` and `usb_extra_consumer_send()` to 
    transmit the report to the host computer.

4.  **Debounce Delay:**
    *   A mandatory delay is added at the end of each loop iteration to prevent switch bounce from causing multiple 
    keypress detections.
    *   This is controlled by the `DEBOUNCE_TIME` constant in `src/makefile-options` (default is **5ms**).

#### Theoretical Calculation

The total time for one loop iteration ($T_{loop}$) can be approximated as:

$$T_{loop} = T_{matrix\_update} + T_{processing} + T_{usb} + T_{debounce}$$

Where:
*   $T_{matrix\_update} \approx 1\text{ms}$ (Estimated time for I2C transactions at 400kHz for all columns).
*   $T_{processing} + T_{usb} < 0.5\text{ms}$ (Under normal conditions).
*   $T_{debounce} = 5\text{ms}$ (Default).

$$T_{loop} \approx 1\text{ms} + 0.5\text{ms} + 5\text{ms} = 6.5\text{ms}$$

The scan rate ($F_{scan}$) is the reciprocal of the total loop time:

$$F_{scan} = \frac{1}{T_{loop}} \approx \frac{1}{0.0065\text{s}} \approx 154\text{Hz}$$

#### Summary

The scan rate is primarily dominated by the `DEBOUNCE_TIME`. By default, the firmware scans the matrix approximately 
**150-160 times per second**. Reducing the `DEBOUNCE_TIME` or increasing the `TWI_FREQ` will increase the scan rate. 
The configurable I2C implementation ensures that the overhead from the I/O expander is kept to a minimum, maintaining a 
high and consistent scan rate even with the split-hand architecture.
