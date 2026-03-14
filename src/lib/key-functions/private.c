/* ----------------------------------------------------------------------------
 * key functions : private : code
 * ----------------------------------------------------------------------------
 * ------------------------------------------------------------------------- */


#include <stdbool.h>
#include <stdint.h>
#include "../../lib/pjrc/usb_keyboard/usb_keyboard.h"
#include "../../lib/usb/usage-page/keyboard.h"
#include "../../keyboard/layout.h"
#include "../../keyboard/matrix.h"
#include "../../main.h"
#include "./public.h"

/*
 * MediaCodeLookupTable is used to translate from enumeration in keyboard.h to
 *  consumer key scan code in usb_keyboard.h
 */
static const uint16_t _media_code_lookup_table[] = {
	TRANSPORT_PLAY_PAUSE, /* MEDIAKEY_PLAY_PAUSE */
	TRANSPORT_STOP, /* MEDIAKEY_STOP */
	TRANSPORT_PREV_TRACK, /* MEDIAKEY_PREV_TRACK */
	TRANSPORT_NEXT_TRACK, /* MEDIAKEY_NEXT_TRACK */
	AUDIO_MUTE, /* MEDIAKEY_AUDIO_MUTE */
	AUDIO_VOL_UP, /* MEDIAKEY_AUDIO_VOL_UP */
	AUDIO_VOL_DOWN, /* MEDIAKEY_AUDIO_VOL_DOWN */
};

// ----------------------------------------------------------------------------

/*
 * Generate a normal keypress or keyrelease
 *
 * Arguments
 * - press: whether to generate a keypress (true) or keyrelease (false)
 * - keycode: the keycode to use
 *
 * Note
 * - Because of the way USB does things, what this actually does is either add
 *   or remove 'keycode' from the list of currently pressed keys, to be sent at
 *   the end of the current cycle (see main.c)
 */
void _kbfun_press_release(bool press, uint8_t keycode) {
	// no-op
	if (keycode == 0)
		return;

	// modifier keys
	switch (keycode) {
		case KEY_LeftControl:  (press)
				       ? (keyboard_modifier_keys |=  (1<<0))
				       : (keyboard_modifier_keys &= ~(1<<0));
				       return;
		case KEY_LeftShift:    (press)
				       ? (keyboard_modifier_keys |=  (1<<1))
				       : (keyboard_modifier_keys &= ~(1<<1));
				       return;
		case KEY_LeftAlt:      (press)
				       ? (keyboard_modifier_keys |=  (1<<2))
				       : (keyboard_modifier_keys &= ~(1<<2));
				       return;
		case KEY_LeftGUI:      (press)
				       ? (keyboard_modifier_keys |=  (1<<3))
				       : (keyboard_modifier_keys &= ~(1<<3));
				       return;
		case KEY_RightControl: (press)
				       ? (keyboard_modifier_keys |=  (1<<4))
				       : (keyboard_modifier_keys &= ~(1<<4));
				       return;
		case KEY_RightShift:   (press)
				       ? (keyboard_modifier_keys |=  (1<<5))
				       : (keyboard_modifier_keys &= ~(1<<5));
				       return;
		case KEY_RightAlt:     (press)
				       ? (keyboard_modifier_keys |=  (1<<6))
				       : (keyboard_modifier_keys &= ~(1<<6));
				       return;
		case KEY_RightGUI:     (press)
				       ? (keyboard_modifier_keys |=  (1<<7))
				       : (keyboard_modifier_keys &= ~(1<<7));
				       return;
	}

	// all others
	// NKRO bitmap update
	uint8_t bitmap_idx = keycode >> 3;
	uint8_t bitmap_bit = keycode & 0x07;
	if (press) {
		keyboard_nkro_keys[bitmap_idx] |= (1 << bitmap_bit);
	} else {
		keyboard_nkro_keys[bitmap_idx] &= ~(1 << bitmap_bit);
	}

	// 6KRO array update (fallback for BIOS)
	for (uint8_t i=0; i<6; i++) {
		if (press) {
			if (keyboard_keys[i] == 0) {
				keyboard_keys[i] = keycode;
				return;
			}
		} else {
			if (keyboard_keys[i] == keycode) {
				keyboard_keys[i] = 0;
				return;
			}
		}
	}
	// Note: If we reach here on press, the keyboard_keys array is full
	// USB HID has 6-key rollover limit (NKRO requires different report format)
	// Additional keypresses beyond 6 simultaneous keys will be silently dropped
}

/*
 * Is the given keycode pressed?
 */
bool _kbfun_is_pressed(uint8_t keycode) {
	// modifier keys
	switch (keycode) {
		case KEY_LeftControl:  if (keyboard_modifier_keys & (1<<0))
					       return true;
				       break;
		case KEY_LeftShift:    if (keyboard_modifier_keys & (1<<1))
					       return true;
				       break;
		case KEY_LeftAlt:      if (keyboard_modifier_keys & (1<<2))
					       return true;
				       break;
		case KEY_LeftGUI:      if (keyboard_modifier_keys & (1<<3))
					       return true;
				       break;
		case KEY_RightControl: if (keyboard_modifier_keys & (1<<4))
					       return true;
				       break;
		case KEY_RightShift:   if (keyboard_modifier_keys & (1<<5))
					       return true;
				       break;
		case KEY_RightAlt:     if (keyboard_modifier_keys & (1<<6))
					       return true;
				       break;
		case KEY_RightGUI:     if (keyboard_modifier_keys & (1<<7))
					       return true;
				       break;
	}

	// all others
	// Check NKRO bitmap first
	uint8_t bitmap_idx = keycode >> 3;
	uint8_t bitmap_bit = keycode & 0x07;
	if (keyboard_nkro_keys[bitmap_idx] & (1 << bitmap_bit))
		return true;

	return false;
}

void _kbfun_mediakey_press_release(bool press, uint8_t keycode) {
	uint16_t mediakey_code = _media_code_lookup_table[keycode];
	if (press) {
		consumer_key = mediakey_code;
	} else {
		// Only one key can be pressed at a time so only clear the keypress for
		//  active key (most recently pressed)
		if (mediakey_code == consumer_key) {
			consumer_key = 0;
		}
	}
}

