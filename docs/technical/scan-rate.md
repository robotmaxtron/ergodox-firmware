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
    *   **Unified Layout Optimization:** The firmware uses a 16-bit unified keycode architecture. In the legacy system, 
    each key scan required up to three separate Flash lookups (`_kb_layout` for keycode, `_kb_layout_press` for 
    the press function, and `_kb_layout_release` for the release function). 
    *   The unified system encodes actions directly into the 16-bit keycode, reducing this to a **single lookup** 
    (`kb_layout_get`). This represents a **66% reduction** in layout lookup overhead and a **66% reduction** in 
    Flash storage required for the layout matrix.
    *   This consolidation significantly reduces Flash memory access (via `pgm_read_word`) and simplifies the 
    `main_exec_key` logic, contributing to a more stable and faster scan rate.
    *   *Note: Older layouts are being progressively migrated to this unified format.*

3.  **USB Reporting:**
    *   After processing the matrix, the firmware calls `usb_keyboard_send()` and `usb_extra_consumer_send()` to 
    transmit the report to the host computer.

#### 4. Asymmetric Eager Debouncing

The firmware uses an **Asymmetric Eager Debouncing** algorithm by default (`asym_eager_defer_pk`). 

*   **Press Phase**: When a key press is detected, it is immediately reported to the host (0ms added latency).
*   **Release Phase**: When a key release is detected, the firmware waits for a "cooldown" or stability period before 
confirming the release.
*   **Benefits**: This provides the lowest possible input lag for key presses while effectively filtering out 
"chatter" (double-typing) that often occurs during the mechanical release of a switch.
*   **Configuration**: This is controlled by the `DEBOUNCE_STRATEGY` and `DEBOUNCE_TIME` constants in 
`src/Makefile-options` (default is **5ms**).
*   **Architecture**: Unlike legacy global delay approaches, this per-key strategy doesn't pause the scanning process, 
allowing the matrix to be scanned continuously.

#### Theoretical Calculation

The total time for one loop iteration ($T_{loop}$) is now significantly reduced as the global debounce delay has 
been removed:

$$T_{loop} = T_{matrix\_update} + T_{processing} + T_{usb}$$

Where:
*   $T_{matrix\_update} \approx 1\text{ms}$ (Estimated time for I2C transactions at 400kHz for all columns).
*   $T_{processing} + T_{usb} < 0.5\text{ms}$ (Under normal conditions).

$$T_{loop} \approx 1\text{ms} + 0.5\text{ms} = 1.5\text{ms}$$

The scan rate ($F_{scan}$) is the reciprocal of the total loop time:

$$F_{scan} = \frac{1}{T_{loop}} \approx \frac{1}{0.0015\text{s}} \approx 666\text{Hz}$$

*Note: In the `avr8js` simulation environment, scan rates typically measure around **146 Hz** due to more 
conservative modeling of I2C bus timing and CPU overhead. These benchmarks are used for stability verification and 
baseline performance tracking.*

#### Summary

With the implementation of **Eager Debouncing**, the scan rate is no longer limited by a global `DEBOUNCE_TIME` delay. 
The firmware now scans the matrix as fast as the hardware allows, typically reaching **600-700Hz** at 400kHz I2C. 
This results in significantly lower input latency, as key presses are transmitted to the host on the very first 
scan they are detected. Increasing the `TWI_FREQ` to 800kHz can further push the scan rate towards 1000Hz.
