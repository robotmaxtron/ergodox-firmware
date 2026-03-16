/* ----------------------------------------------------------------------------
 * key functions : mouse : code
 * ----------------------------------------------------------------------------
 * ------------------------------------------------------------------------- */

#include <stdbool.h>
#include <stdint.h>
#include "../../../lib/pjrc/usb_keyboard/usb_keyboard.h"
#include "../../../keyboard/layout.h"
#include "../../../main.h"
#include "../public.h"
#include "../private.h"

// ----------------------------------------------------------------------------

// convenience macros
#define  LAYER         main_arg_layer
#define  ROW           main_arg_row
#define  COL           main_arg_col
#define  IS_PRESSED    main_arg_is_pressed

// ----------------------------------------------------------------------------

/**
 * [name]
 *   Mouse Move
 * 
 * [description]
 *   Updates the global mouse report with movement delta.
 *   Keycode in layout determines direction and speed.
 *   The layout value is expected to be mapped as:
 *   - 0: Up
 *   - 1: Down
 *   - 2: Left
 *   - 3: Right
 *   - 4: Wheel Up
 *   - 5: Wheel Down
 */
void kbfun_mouse_move(void) {
    if (IS_PRESSED) {
        uint8_t direction = kb_layout_get(LAYER, ROW, COL);
        int8_t speed = 5; // Default speed, could be configurable

        switch (direction) {
            case 0: mouse_report.y -= speed; break; // Up
            case 1: mouse_report.y += speed; break; // Down
            case 2: mouse_report.x -= speed; break; // Left
            case 3: mouse_report.x += speed; break; // Right
            case 4: mouse_report.wheel += 1; break; // Wheel Up
            case 5: mouse_report.wheel -= 1; break; // Wheel Down
        }
    }
}

/**
 * [name]
 *   Mouse Button
 * 
 * [description]
 *   Updates the global mouse report with button state.
 *   Keycode in layout determines which button (1-5).
 */
void kbfun_mouse_button(void) {
    uint8_t button_idx = kb_layout_get(LAYER, ROW, COL);
    uint8_t bitmask = 0;

    if (button_idx >= 1 && button_idx <= 5) {
        bitmask = (1 << (button_idx - 1));
    }

    if (IS_PRESSED) {
        mouse_report.buttons |= bitmask;
    } else {
        mouse_report.buttons &= ~bitmask;
    }
}
