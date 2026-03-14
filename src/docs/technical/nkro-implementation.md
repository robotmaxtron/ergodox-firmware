### N-Key Rollover (NKRO) Implementation

The ErgoDox firmware has been upgraded from 6-Key Rollover (6KRO) to N-Key Rollover (NKRO), allowing for an unlimited number of simultaneous keypresses (up to the full keyboard matrix).

#### Technical Changes

1.  **USB HID Report Descriptor**:
    *   The descriptor now defines two distinct keyboard reports:
        *   **Report ID 1 (6KRO)**: A standard boot-protocol compatible report with a 1-byte modifier and a 6-byte key array. This ensures compatibility with BIOS and systems that do not support NKRO.
        *   **Report ID 2 (NKRO)**: A bitmap-based report containing a 32-byte (256-bit) bitmap, where each bit represents a single HID keycode.
2.  **Dual-Report Transmission**:
    *   The firmware now maintains both a 6-byte key array and a 32-byte bitmap in RAM.
    *   In each scanning loop, the firmware sends both reports to the host.
3.  **Key Tracking Refactor**:
    *   The core key-tracking logic in `src/lib/key-functions/private.c` has been updated to simultaneously update the 6KRO array and the NKRO bitmap.
    *   `_kbfun_is_pressed()` now checks the NKRO bitmap for improved accuracy and performance.
4.  **USB Stack Optimizations**:
    *   The keyboard endpoint buffer size has been increased to 64 bytes to accommodate the larger NKRO report and ensure high-speed transmission.
    *   A new helper function, `usb_keyboard_send_nkro()`, handles the transmission of the bitmap report.

#### Performance Impact

*   **RAM Usage**: Increased by 32 bytes for the NKRO bitmap, which is negligible on the ATmega32U4 (2.5KB RAM).
*   **USB Bandwidth**: While the data payload is larger, the 1ms polling interval is maintained, ensuring no perceptible increase in latency.
*   **Compatibility**: By retaining the 6KRO report as Report ID 1, the keyboard remains fully functional in BIOS and recovery environments.
