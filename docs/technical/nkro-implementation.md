### N-Key Rollover (NKRO) Implementation

N-Key Rollover (NKRO) allows the keyboard to track and report an unlimited number of simultaneous keypresses to the host computer. This is a significant improvement over the standard 6-Key Rollover (6KRO) limitation found in most basic USB keyboards.

#### 1. Dual Report Strategy

To ensure maximum compatibility across different operating systems and BIOS environments, the ErgoDox firmware uses a dual-report strategy. Every time the keyboard state is updated, it sends two separate HID reports:

1.  **Standard 6KRO Report (Report ID 1):** A traditional 8-byte boot-compatible report that tracks up to 6 keys plus modifiers. This ensures the keyboard works in the BIOS and on systems that do not support NKRO.
2.  **NKRO Bitmap Report (Report ID 2):** A 33-byte report (1-byte ID + 32-byte bitmap) that represents the state of all 256 possible HID keycodes.

The main loop in `src/main.c` triggers both sends:
```c
usb_keyboard_send();       // Sends 6KRO Report
usb_keyboard_send_nkro();  // Sends NKRO Report
```

#### 2. HID Report Descriptor

The NKRO report is defined in `src/lib/pjrc/usb_keyboard/usb_keyboard.c` using a bitmap approach. Instead of an array of keycodes, each bit in a 256-bit (32-byte) field represents a specific key.

```c
0x05, 0x01,          // Usage Page (Generic Desktop),
0x09, 0x06,          // Usage (Keyboard),
0xA1, 0x01,          // Collection (Application),
0x85, REPORT_ID_NKRO,      //   Report ID (2)
0x05, 0x07,          //   Usage Page (Key Codes),
0x19, 0x00,          //   Usage Minimum (0),
0x29, 0xff,          //   Usage Maximum (255),
0x15, 0x00,          //   Logical Minimum (0),
0x25, 0x01,          //   Logical Maximum (1),
0x75, 0x01,          //   Report Size (1),
0x95, 0x00, 0x01,    //   Report Count (256),
0x81, 0x02,          //   Input (Data, Variable, Absolute),
0xc0                 // End Collection
```

#### 3. Data Structures & Logic

The firmware maintains a global bitmap array in `usb_keyboard.c`:
```c
uint8_t keyboard_nkro_keys[32];
```

When a key is pressed or released, the `_kbfun_press_release` function in `src/lib/key-functions/private.c` updates both the NKRO bitmap and the 6KRO array.

**Bitmap Update Logic:**
```c
uint8_t bitmap_idx = keycode >> 3; // Find the byte (keycode / 8)
uint8_t bitmap_bit = keycode & 0x07; // Find the bit (keycode % 8)

if (press) {
    keyboard_nkro_keys[bitmap_idx] |= (1 << bitmap_bit);
} else {
    keyboard_nkro_keys[bitmap_idx] &= ~(1 << bitmap_bit);
}
```

This logic ensures that every key transition is immediately reflected in the NKRO state, which is then transmitted to the host on the next USB SOF (Start of Frame).

#### 4. Memory and Performance Impact

*   **RAM Usage:** The bitmap approach is extremely efficient, requiring only 32 bytes for 256 keys, which is negligible on the 2.5KB RAM of the ATmega32U4.
*   **Throughput:** The 33-byte NKRO report is larger than the standard 8-byte report, but well within the capabilities of a 1ms USB polling interval.
*   **Processing:** Bitwise operations are faster than searching through a 6-byte array for an empty slot or a specific keycode.

#### 5. Benefits & Compatibility

*   **No Ghosting/Blocking:** All physical keypresses are reported, regardless of how many keys are held down.
*   **BIOS Compatibility:** By maintaining the 6KRO report alongside the NKRO report, the keyboard remains fully functional in pre-boot environments (BIOS/UEFI) which typically only understand the standard Boot Protocol.
*   **Reliability:** The dual-report strategy provides a robust fallback for older systems while enabling advanced features on modern OSs.
