#ifndef LIB_USB_MOUSE_H
#define LIB_USB_MOUSE_H

#include <stdint.h>

/**
 * @brief USB Mouse Report structure
 * 
 * Standard HID mouse report:
 * Byte 0: Buttons (bitmask)
 * Byte 1: X movement (-127 to 127)
 * Byte 2: Y movement (-127 to 127)
 * Byte 3: Wheel movement (-127 to 127)
 */
typedef struct {
    uint8_t buttons;
    int8_t x;
    int8_t y;
    int8_t wheel;
} usb_mouse_report_t;

// Mouse button bitmasks
#define MOUSE_BTN1 (1 << 0) // Left
#define MOUSE_BTN2 (1 << 1) // Right
#define MOUSE_BTN3 (1 << 2) // Middle
#define MOUSE_BTN4 (1 << 3)
#define MOUSE_BTN5 (1 << 4)

#endif // LIB_USB_MOUSE_H
