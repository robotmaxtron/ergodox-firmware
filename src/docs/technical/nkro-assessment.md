### N-Key Rollover (NKRO) Assessment for ErgoDox Firmware

This document evaluates the technical feasibility and implementation complexity of adding N-Key Rollover (NKRO) to the current "pure C" ErgoDox firmware.

#### 1. Current State: 6-Key Rollover (6KRO)
The current firmware implements the standard USB HID Boot Protocol keyboard:
*   **Report Format:** 8 bytes total (1 modifier byte, 1 reserved byte, and 6 keycode bytes).
*   **Key Tracking:** An array `uint8_t keyboard_keys[6]` in `usb_keyboard.c` stores up to 6 simultaneous keycodes.
*   **Logic:** The `key-functions/private.c` module iterates through this 6-byte array to check if a key is already pressed or to find an empty slot.

#### 2. Implementation Requirements for NKRO
To support more than 6 keys, the following architectural changes are necessary:

##### A. USB HID Report Descriptor
The current `keyboard_hid_report_desc` in `usb_keyboard.c` must be updated to define a bitmap-based report instead of an array-based one.
*   **Traditional NKRO (Bitmap):** A 16-byte to 32-byte bitmap representing all possible keycodes (0-255).
*   **Report ID:** To maintain BIOS compatibility, the firmware should use a multi-report approach:
    1.  Report ID 1: Standard 6KRO (Boot Protocol).
    2.  Report ID 2: NKRO Bitmap.
    
##### B. Key Tracking Logic
The `keyboard_keys[6]` array must be replaced or supplemented by a bitmap:
*   **Bitmap Size:** 32 bytes (`uint8_t keyboard_bitmap[32]`) covers all 256 possible HID keycodes.
*   **Refactoring `private.c`:**
    *   `kbfun_is_pressed()`: Must check a bit in the bitmap instead of iterating an array.
    *   Press/Release logic: Must set/clear bits instead of searching for array slots.
    
##### C. Endpoint and Buffer Management
*   The `KEYBOARD_SIZE` macro in `usb_keyboard.c` must increase from 8 to 33 (1 byte Report ID + 32 bytes bitmap).
*   USB transmission logic in `usb_keyboard_send()` must be updated to handle the larger payload.

#### 3. Impact Analysis

| Component | Impact | Complexity |
| :--- | :--- | :--- |
| **USB Stack** | Moderate: Requires descriptor changes and buffer adjustments. | Medium |
| **Key Logic** | High: `private.c` requires a full refactor of key tracking. | Medium |
| **Memory (RAM)** | Low: 32 bytes for a bitmap is negligible on the 2.5KB ATmega32U4. | Low |
| **Compatibility** | Moderate: Requires a fallback for BIOS/Boot mode. | Medium |

#### 4. Difficulty Assessment: **Medium**

The implementation is not technically "difficult" in terms of algorithmic complexity, but it is "wide" in terms of how many core modules it touches. 

**Estimated Effort:**
*   **Phase 1 (USB):** Updating descriptors and send functions (~4-6 hours).
*   **Phase 2 (Logic):** Refactoring `private.c` and key-functions (~4-6 hours).
*   **Phase 3 (Testing):** Verification across OSs and BIOS (~4 hours).

#### 5. Recommended Roadmap
1.  **Bit-manipulation Helpers:** Create a small library for setting/clearing bits in the keyboard bitmap.
2.  **Dual-Report Support:** Modify `usb_keyboard.c` to support multiple Report IDs.
3.  **Refactor Logic:** Migrate `private.c` to use the bitmap helpers.
4.  **Optimization:** Ensure the bitmap transmission doesn't bottleneck the 1ms polling interval.
