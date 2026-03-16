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

// fixed-point acceleration
static uint16_t mouse_accel_accum_x = 0;
static uint16_t mouse_accel_accum_y = 0;
static uint16_t mouse_accel_count = 0;

#define MOUSE_ACCEL_BASE_SPEED 2
#define MOUSE_ACCEL_MAX_SPEED 12
#define MOUSE_ACCEL_THRESHOLD 20  // ticks before acceleration kicks in
#define MOUSE_ACCEL_STEP 4        // how fast speed increases (fixed-point Q8.8)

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
        
        // Calculate accelerated speed
        uint16_t speed_q8 = (MOUSE_ACCEL_BASE_SPEED << 8);
        if (mouse_accel_count > MOUSE_ACCEL_THRESHOLD) {
            uint16_t extra = (mouse_accel_count - MOUSE_ACCEL_THRESHOLD) * MOUSE_ACCEL_STEP;
            speed_q8 += extra;
            if (speed_q8 > (MOUSE_ACCEL_MAX_SPEED << 8)) {
                speed_q8 = (MOUSE_ACCEL_MAX_SPEED << 8);
            }
        }
        mouse_accel_count++;

        switch (direction) {
            case 0: // Up
                mouse_accel_accum_y += speed_q8;
                while (mouse_accel_accum_y >= 0x100) {
                    mouse_report.y -= 1;
                    mouse_accel_accum_y -= 0x100;
                }
                break;
            case 1: // Down
                mouse_accel_accum_y += speed_q8;
                while (mouse_accel_accum_y >= 0x100) {
                    mouse_report.y += 1;
                    mouse_accel_accum_y -= 0x100;
                }
                break;
            case 2: // Left
                mouse_accel_accum_x += speed_q8;
                while (mouse_accel_accum_x >= 0x100) {
                    mouse_report.x -= 1;
                    mouse_accel_accum_x -= 0x100;
                }
                break;
            case 3: // Right
                mouse_accel_accum_x += speed_q8;
                while (mouse_accel_accum_x >= 0x100) {
                    mouse_report.x += 1;
                    mouse_accel_accum_x -= 0x100;
                }
                break;
            case 4: mouse_report.wheel += 1; break; // Wheel Up
            case 5: mouse_report.wheel -= 1; break; // Wheel Down
        }
    } else {
        mouse_accel_count = 0;
        mouse_accel_accum_x = 0;
        mouse_accel_accum_y = 0;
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
