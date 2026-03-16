/* ----------------------------------------------------------------------------
 * key functions : special : code
 * ----------------------------------------------------------------------------
 * ------------------------------------------------------------------------- */


#include <stdbool.h>
#include <util/delay.h>
#include <stdint.h>
#include "../../../lib/pjrc/usb_keyboard/usb_keyboard.h"
#include "../../../lib/usb/usage-page/keyboard.h"
#include "../../../keyboard/layout.h"
#include "../../../main.h"
#include "../public.h"
#include "../private.h"
#include "../../eeprom_util.h"

// ----------------------------------------------------------------------------

// convenience macros
#define  LAYER         main_arg_layer
#define  LAYER_OFFSET  main_arg_layer_offset
#define  ROW           main_arg_row
#define  COL           main_arg_col
#define  IS_PRESSED    main_arg_is_pressed
#define  WAS_PRESSED   main_arg_was_pressed


// ----------------------------------------------------------------------------


/*
 * [name]
 *   Shift + press|release
 *
 * [description]
 *   Generate a 'shift' press or release before the normal keypress or
 *   keyrelease
 */
void kbfun_shift_press_release(void) {
	_kbfun_press_release(IS_PRESSED, KEY_LeftShift);
	kbfun_press_release();
}

/*
 * [name]
 *   Two keys => capslock
 *
 * [description]
 *   When assigned to two keys (e.g. the physical left and right shift keys)
 *   (in both the press and release matrices), pressing and holding down one of
 *   the keys will make the second key toggle capslock
 *
 * [note]
 *   If either of the shifts are pressed when the second key is pressed, they
 *   wil be released so that capslock will register properly when pressed.
 *   Capslock will then be pressed and released, and the original state of the
 *   shifts will be restored
 */
void kbfun_2_keys_capslock_press_release(void) {
	static uint8_t keys_pressed = 0;
	static bool lshift_pressed;
	static bool rshift_pressed;

	uint8_t keycode = kb_layout_get(LAYER, ROW, COL);

	// Underflow protection: only decrement if > 0
	if (!IS_PRESSED && keys_pressed > 0) keys_pressed--;

	// take care of the key that was actually pressed
	_kbfun_press_release(IS_PRESSED, keycode);

	// take care of capslock (only on the press of the 2nd key)
	if (keys_pressed == 1 && IS_PRESSED) {
		// save the state of left and right shift
		lshift_pressed = _kbfun_is_pressed(KEY_LeftShift);
		rshift_pressed = _kbfun_is_pressed(KEY_RightShift);
		// disable both
		_kbfun_press_release(false, KEY_LeftShift);
		_kbfun_press_release(false, KEY_RightShift);

		// press capslock, then release it
		_kbfun_press_release(true, KEY_CapsLock);
		usb_keyboard_send();
		_kbfun_press_release(false, KEY_CapsLock);
		usb_keyboard_send();

		// restore the state of left and right shift
		if (lshift_pressed)
			_kbfun_press_release(true, KEY_LeftShift);
		if (rshift_pressed)
			_kbfun_press_release(true, KEY_RightShift);
	}

	if (IS_PRESSED) keys_pressed++;
}

/* ----------------------------------------------------------------------------
 * numpad functions
 * ------------------------------------------------------------------------- */

static uint8_t numpad_layer_id;

static inline void numpad_toggle_numlock(void) {
	_kbfun_press_release(true, KEY_LockingNumLock);
	usb_keyboard_send();
	_kbfun_press_release(false, KEY_LockingNumLock);
	usb_keyboard_send();
}

/*
 * [name]
 *   Numpad on
 *
 * [description]
 *   Set the numpad to on (put the numpad layer, specified in the keymap, in an
 *   element at the top of the layer stack, and record that element's id) and
 *   toggle numlock (regardless of whether or not numlock is currently on)
 *
 * [note]
 *   Meant to be assigned (along with "numpad off") instead of a normal numlock
 *   key
 */
void kbfun_layer_push_numpad(void) {
	uint8_t keycode = kb_layout_get(LAYER, ROW, COL);
	main_layers_pop_id(numpad_layer_id);
	numpad_layer_id = main_layers_push(keycode, eStickyNone);
	numpad_toggle_numlock();
}

/*
 * [name]
 *   Numpad off
 *
 * [description]
 *   Set the numpad to off (pop the layer element created by "numpad on" out of
 *   the stack) and toggle numlock (regardless of whether or not numlock is
 *   currently on)
 *
 * [note]
 *   Meant to be assigned (along with "numpad on") instead of a normal numlock
 *   key
 */
void kbfun_layer_pop_numpad(void) {
	main_layers_pop_id(numpad_layer_id);
	numpad_layer_id = 0;
	numpad_toggle_numlock();
}

/*
 * [name]
 *   Media Key Press Release
 *
 * [description]
 *   Generate a keypress for a media key, such as play/pause, next track, or
 *   previous track
 *
 */
void kbfun_mediakey_press_release(void) {
	uint8_t keycode = kb_layout_get(LAYER, ROW, COL);
	_kbfun_mediakey_press_release(IS_PRESSED, keycode);
}

/*
 * [name]
 *   Tap-Hold / Dual-Role Key
 *
 * [description]
 *   Act as a modifier or layer when held, and as a regular key when tapped.
 *   The behavior is determined by the `TAP_HOLD_TIMEOUT` constant.
 *   
 *   Layout bits:
 *   - 0x1YXX: Layer-Tap (LT) - Layer Y when held, Keycode XX when tapped
 *   - 0x2YXX: Mod-Tap (MT) - Modifier Y when held, Keycode XX when tapped
 */
#define TAP_HOLD_TIMEOUT 200

// Modifier table for Mod-Tap (MT)
static const uint8_t PROGMEM _kb_mt_mod_table[] = {
	KEY_LeftControl,  // 0
	KEY_LeftShift,    // 1
	KEY_LeftAlt,      // 2
	KEY_LeftGUI,      // 3
	KEY_RightControl, // 4
	KEY_RightShift,   // 5
	KEY_RightAlt,     // 6
	KEY_RightGUI,     // 7
};

void kbfun_tap_hold(void) {
	static uint32_t press_times[KB_ROWS][KB_COLUMNS];
	static uint8_t active_hold_ids[KB_ROWS][KB_COLUMNS];
	
	uint16_t keycode = kb_layout_get(LAYER, ROW, COL);
	uint8_t type = (keycode >> 12) & 0xF;
	uint8_t param = (keycode >> 8) & 0xF;
	uint8_t tap_kc = keycode & 0xFF;

	if (IS_PRESSED) {
		press_times[ROW][COL] = main_ticks;
		
		if (type == 1) { // Layer-Tap (LT)
			active_hold_ids[ROW][COL] = main_layers_push(param, eStickyNone);
		} else if (type == 2) { // Mod-Tap (MT)
			if (param < (sizeof(_kb_mt_mod_table)/sizeof(uint8_t))) {
				uint8_t mod = pgm_read_byte(&_kb_mt_mod_table[param]);
				_kbfun_press_release(true, mod);
			}
		}
	} else {
		uint32_t elapsed = main_ticks - press_times[ROW][COL];
		
		if (type == 1) { // Layer-Tap
			main_layers_pop_id(active_hold_ids[ROW][COL]);
			active_hold_ids[ROW][COL] = 0;
		} else if (type == 2) { // Mod-Tap
			if (param < (sizeof(_kb_mt_mod_table)/sizeof(uint8_t))) {
				uint8_t mod = pgm_read_byte(&_kb_mt_mod_table[param]);
				_kbfun_press_release(false, mod);
			}
		}

		if (elapsed < TAP_HOLD_TIMEOUT) {
			// It was a tap - send the tap keycode
			_kbfun_press_release(true, tap_kc);
			usb_keyboard_send();
			_delay_ms(2);
			_kbfun_press_release(false, tap_kc);
			usb_keyboard_send();
		}
	}
}

/*
 * [name]
 *   Macro
 *
 * [description]
 *   Execute a sequence of keycodes when the key is pressed.
 *   The keycode from the layout is an index into the macro table.
 */
#define MAX_MACROS 32
#define MAX_MACRO_LENGTH 16

static const uint8_t PROGMEM _kb_macro_table[MAX_MACROS][MAX_MACRO_LENGTH] = {
	{ KEY_h_H, KEY_e_E, KEY_l_L, KEY_l_L, KEY_o_O, 0 }, // Macro 0: "hello"
};

void kbfun_macro(void) {
	if (IS_PRESSED) {
		uint16_t macro_val = kb_layout_get(LAYER, ROW, COL);
		uint8_t macro_id = macro_val & 0x7FFF;

		if (macro_id < MAX_MACROS) {
			for (uint8_t i = 0; i < MAX_MACRO_LENGTH; i++) {
				uint8_t keycode = pgm_read_byte(&_kb_macro_table[macro_id][i]);
				if (keycode == 0) break;
				_kbfun_press_release(true, keycode);
				usb_keyboard_send();
				_kbfun_press_release(false, keycode);
				usb_keyboard_send();
			}
		}
	}
}

void kbfun_save_default_layer(void) {
	if (IS_PRESSED) {
		uint8_t current_layer = main_layers_peek(0);
		eeprom_util_save_default_layer(current_layer);
	}
}

void kbfun_layer_action(void) {
	static uint8_t active_ids[KB_ROWS][KB_COLUMNS];
	static uint8_t tap_counts[KB_ROWS][KB_COLUMNS];
	static uint32_t last_press_times[KB_ROWS][KB_COLUMNS];

	uint16_t keycode = kb_layout_get(LAYER, ROW, COL);
	uint8_t action = (keycode >> 8) & 0xF;
	uint8_t layer_to_act = keycode & 0xFF;

	if (IS_PRESSED) {
		switch (action) {
			case 0: // TO
				// Clear all active layers except the base
				while (main_layers_peek(0) != 0) {
					main_layers_pop_top();
				}
				active_ids[ROW][COL] = main_layers_push(layer_to_act, eStickyNone);
				break;
			case 1: // MO
				active_ids[ROW][COL] = main_layers_push(layer_to_act, eStickyNone);
				break;
			case 2: // OSL
				active_ids[ROW][COL] = main_layers_push(layer_to_act, eStickyOnceUp);
				break;
			case 3: // TT
				if (main_ticks - last_press_times[ROW][COL] < 500) {
					tap_counts[ROW][COL]++;
				} else {
					tap_counts[ROW][COL] = 1;
				}
				last_press_times[ROW][COL] = main_ticks;

				if (tap_counts[ROW][COL] >= 2) {
					// Toggle - only if we haven't already pushed this layer
					if (!active_ids[ROW][COL]) {
						active_ids[ROW][COL] = main_layers_push(layer_to_act, eStickyNone);
					}
					tap_counts[ROW][COL] = 0; // Reset to 0 means it's now toggled
				} else {
					// Momentary
					if (!active_ids[ROW][COL]) {
						active_ids[ROW][COL] = main_layers_push(layer_to_act, eStickyNone);
					}
				}
				break;
		}
	} else {
		switch (action) {
			case 1: // MO
				main_layers_pop_id(active_ids[ROW][COL]);
				active_ids[ROW][COL] = 0;
				break;
			case 3: // TT
				if (tap_counts[ROW][COL] == 1) {
					// It was a momentary hold, pop it
					// but only if we didn't just transition to toggle
					main_layers_pop_id(active_ids[ROW][COL]);
					active_ids[ROW][COL] = 0;
				}
				// If tap_counts was 0 (toggled) or reset (wait for next press), 
				// we leave it active or let it reset naturally.
				break;
			case 0: // TO
			case 2: // OSL
				// Release does nothing for TO/OSL
				break;
		}
	}
}

#define LEADER_TIMEOUT 1000
#define MAX_LEADER_SEQUENCE 5
#define MAX_LEADER_SEQUENCES 8

typedef struct {
	uint8_t sequence[MAX_LEADER_SEQUENCE];
	uint8_t length;
	uint8_t target_macro_id; // For now, trigger a macro
} leader_sequence_t;

static const leader_sequence_t _leader_sequences[MAX_LEADER_SEQUENCES] = {
	{{KEY_f_F, KEY_w_W}, 2, 0}, // Leader + F + W -> Macro 0 ("hello")
};

static uint32_t leader_start_ticks = 0;
static uint8_t leader_buffer[MAX_LEADER_SEQUENCE];
static uint8_t leader_buffer_len = 0;

void kbfun_leader(void) {
	if (IS_PRESSED) {
		leader_key_active = true;
		leader_start_ticks = main_ticks;
		leader_buffer_len = 0;
	}
}

static void _leader_execute_macro(uint8_t macro_id) {
	extern const uint8_t _kb_macro_table[MAX_MACROS][MAX_MACRO_LENGTH];
	if (macro_id < MAX_MACROS) {
		for (uint8_t i = 0; i < MAX_MACRO_LENGTH; i++) {
			uint8_t keycode = pgm_read_byte(&_kb_macro_table[macro_id][i]);
			if (keycode == 0) break;
			_kbfun_press_release(true, keycode);
			usb_keyboard_send();
			_kbfun_press_release(false, keycode);
			usb_keyboard_send();
		}
	}
}

void _leader_key_process(void) {
	if (!leader_key_active) return;

	// Check timeout
	if (main_ticks - leader_start_ticks > LEADER_TIMEOUT) {
		leader_key_active = false;
		return;
	}

	if (IS_PRESSED) {
		uint16_t keycode = kb_layout_get(LAYER, ROW, COL);
		// We only capture simple keycodes for sequences
		if (keycode > 0 && keycode < 0xFF) {
			if (leader_buffer_len < MAX_LEADER_SEQUENCE) {
				leader_buffer[leader_buffer_len++] = (uint8_t)keycode;
				
				// Reset timeout on each keypress
				leader_start_ticks = main_ticks;

				// Check for matches
				for (uint8_t i = 0; i < MAX_LEADER_SEQUENCES; i++) {
					if (_leader_sequences[i].length == leader_buffer_len) {
						bool match = true;
						for (uint8_t j = 0; j < leader_buffer_len; j++) {
							if (_leader_sequences[i].sequence[j] != leader_buffer[j]) {
								match = false;
								break;
							}
						}
						if (match) {
							_leader_execute_macro(_leader_sequences[i].target_macro_id);
							leader_key_active = false;
							return;
						}
					}
				}
			} else {
				// Buffer full, no match found
				leader_key_active = false;
			}
		} else if (keycode == LEADER) {
            // Ignore leader key itself if pressed again? 
            // Or maybe cancel? For now just ignore.
		} else {
            // Complex key pressed during leader sequence, cancel leader
            leader_key_active = false;
        }
	}
}

/*
 * [name]
 *   Auto Shift
 *
 * [description]
 *   When tapped, acts as a normal key. When held longer than
 *   AUTO_SHIFT_TIMEOUT, acts as the shifted version of that key.
 */
#ifndef AUTO_SHIFT_TIMEOUT
#define AUTO_SHIFT_TIMEOUT 175
#endif

void kbfun_autoshift(void) {
	static uint32_t last_press_time;
	static uint8_t last_row = 0xFF, last_col = 0xFF;

	uint16_t key = kb_layout_get(LAYER, ROW, COL);
	uint8_t keycode = key & 0xFF;

	if (IS_PRESSED) {
		last_press_time = main_ticks;
		last_row = ROW;
		last_col = COL;
	} else {
		if (last_row != ROW || last_col != COL) return; // Safeguard

		uint32_t elapsed = main_ticks - last_press_time;
		if (elapsed >= AUTO_SHIFT_TIMEOUT) {
			_kbfun_press_release(true, KEY_LeftShift);
			_kbfun_press_release(true, keycode);
			usb_keyboard_send();
			_delay_ms(2);
			_kbfun_press_release(false, keycode);
			_kbfun_press_release(false, KEY_LeftShift);
			usb_keyboard_send();
		} else {
			_kbfun_press_release(true, keycode);
			usb_keyboard_send();
			_delay_ms(2);
			_kbfun_press_release(false, keycode);
			usb_keyboard_send();
		}
	}
}

/* ----------------------------------------------------------------------------
 * ------------------------------------------------------------------------- */

