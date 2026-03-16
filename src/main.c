// vim: ts=4 sw=4 sts=4
/* ----------------------------------------------------------------------------
 * main()
 * ----------------------------------------------------------------------------
 * ------------------------------------------------------------------------- */


#include <stdbool.h>
#include <stdint.h>
#ifndef UNIT_TESTING
#include <util/delay.h>
#endif
#include "./lib/pjrc/usb_keyboard/usb_keyboard.h"
#include "./keyboard/controller.h"
#include "./keyboard/layout.h"
#include "./keyboard/matrix.h"
#include "./main.h"

#include "keyboard/ergodox/controller/itsybitsy_32u4--led.h"
#include "keyboard/ergodox/layout/default--led-control.h"
#include "keyboard/ergodox/layout/default--matrix-control.h"
#include "lib/eeprom_util.h"

// ----------------------------------------------------------------------------

#define  MAX_ACTIVE_LAYERS  20

// LED bit positions in keyboard_leds
#define  LED_NUM_LOCK_BIT     0
#define  LED_CAPS_LOCK_BIT    1
#define  LED_SCROLL_LOCK_BIT  2
#define  LED_COMPOSE_BIT      3
#define  LED_KANA_BIT         4

// ----------------------------------------------------------------------------

#define sym_eager_pk 1
#define asym_eager_defer_pk 2
#define sym_defer_g 3

static bool _main_kb_is_pressed[KB_ROWS][KB_COLUMNS];
bool (*main_kb_is_pressed)[KB_ROWS][KB_COLUMNS] = &_main_kb_is_pressed;

static bool _main_kb_was_pressed[KB_ROWS][KB_COLUMNS];
bool (*main_kb_was_pressed)[KB_ROWS][KB_COLUMNS] = &_main_kb_was_pressed;

static bool main_kb_was_transparent[KB_ROWS][KB_COLUMNS];

#if !defined(MAKEFILE_DEBOUNCE_STRATEGY) || MAKEFILE_DEBOUNCE_STRATEGY != sym_defer_g
uint16_t main_key_debounce_timers[KB_ROWS][KB_COLUMNS];
#else
uint16_t main_key_debounce_timer;
#endif

uint8_t main_layers_pressed[KB_ROWS][KB_COLUMNS];

uint8_t main_loop_row;
uint8_t main_loop_col;

uint8_t main_arg_layer;
uint8_t main_arg_layer_offset;
uint8_t main_arg_row;
uint8_t main_arg_col;
bool    main_arg_is_pressed;
bool    main_arg_was_pressed;
bool    main_arg_any_non_trans_key_pressed;
bool    main_arg_trans_key_pressed;
uint16_t main_ticks = 0;

bool    leader_key_active = false;

static uint8_t main_matrix_error_count = 0;

// ----------------------------------------------------------------------------

/*
 * main()
 */

/*
 * main_task()
 * - One iteration of the main loop, extracted for testing.
 */
void main_task(void) __attribute__((noinline));
void main_task(void) {
	// update matrix and check for errors
	bool raw_matrix[KB_ROWS][KB_COLUMNS];
	if (kb_update_matrix(raw_matrix)) {
		// matrix update failed - continue to the next iteration
		// this prevents processing invalid key states
		main_matrix_error_count++;
		return;
	}
	// reset error count on successful update
	main_matrix_error_count = 0;

	// this loop is responsible to
	// - "execute" keys when they change state
	// - keep track of which layers the keys were on when they were pressed
	//   (so they can be released using the function from that layer)
	//
	// note
	// - everything else is the key function's responsibility
	//   - see the keyboard layout file ("keyboard/ergodox/layout/*.c") for
	//     which key is assigned which function (per layer)
	//   - see "lib/key-functions/public/*.c" for the function definitions
	#define row          main_loop_row
	#define col          main_loop_col
	#define layer        main_arg_layer
	#define is_pressed   main_arg_is_pressed
	#define was_pressed  main_arg_was_pressed
	for (row=0; row<KB_ROWS; row++) {
		for (col=0; col<KB_COLUMNS; col++) {
			bool raw_pressed = raw_matrix[row][col];
			was_pressed = (*main_kb_is_pressed)[row][col];

			if (raw_pressed != was_pressed) {
				bool should_update = false;
#if defined(MAKEFILE_DEBOUNCE_STRATEGY) && MAKEFILE_DEBOUNCE_STRATEGY == asym_eager_defer_pk
				// Asymmetric Eager Press, Deferred Release
				if (raw_pressed) {
					// Press: Eager
					should_update = true;
				} else {
					// Release: Deferred
					if ((uint16_t)(main_ticks - main_key_debounce_timers[row][col]) >= MAKEFILE_DEBOUNCE_TIME) {
						should_update = true;
					}
				}
#elif defined(MAKEFILE_DEBOUNCE_STRATEGY) && MAKEFILE_DEBOUNCE_STRATEGY == sym_defer_g
				// Symmetric Global Deferred Debouncing
				if ((uint16_t)(main_ticks - main_key_debounce_timer) >= MAKEFILE_DEBOUNCE_TIME) {
					should_update = true;
				}
#else
				// Symmetric Eager Debouncing (default)
				if ((uint16_t)(main_ticks - main_key_debounce_timers[row][col]) >= MAKEFILE_DEBOUNCE_TIME) {
					should_update = true;
				}
#endif

				if (should_update) {
#if defined(MAKEFILE_DEBOUNCE_STRATEGY) && MAKEFILE_DEBOUNCE_STRATEGY == sym_defer_g
					main_key_debounce_timer = main_ticks;
#else
					main_key_debounce_timers[row][col] = main_ticks;
#endif
					(*main_kb_is_pressed)[row][col] = raw_pressed;
					is_pressed = raw_pressed;

					if (is_pressed) {
						layer = main_layers_peek(0);
						main_layers_pressed[row][col] = layer;
						main_arg_trans_key_pressed = false;
					} else {
						layer = main_layers_pressed[row][col];
						main_arg_trans_key_pressed = main_kb_was_transparent[row][col];
					}

					// set remaining vars, and "execute" key
					main_arg_row          = row;
					main_arg_col          = col;
					main_arg_layer_offset = 0;
					main_exec_key();
					main_kb_was_transparent[row][col] = main_arg_trans_key_pressed;
				} else {
#if defined(MAKEFILE_DEBOUNCE_STRATEGY) && MAKEFILE_DEBOUNCE_STRATEGY == asym_eager_defer_pk
					// If we are waiting for a deferred release but the key is 
					// pressed again before the timer expires, we should 
					// NOT reset the timer. This ensures the key is 
					// treated as stable in its PRESSED state.
					// Actually, the timer is only checked for release.
					// If raw_pressed is true (pressing) but was_pressed is true 
					// (already reported as pressed), we don't enter this block.
					// If raw_pressed is false (releasing) but we haven't reached 
					// the debounce time, we enter here.
#endif
				}
			} else {
#if defined(MAKEFILE_DEBOUNCE_STRATEGY) && MAKEFILE_DEBOUNCE_STRATEGY == asym_eager_defer_pk
				// If state hasn't changed (raw == reported), we update the timer 
				// to the current time. This way, the debounce timer always 
				// represents the LAST time the raw state was equal to the 
				// reported state. When they differ, the timer STOPS updating, 
				// and we wait for DEBOUNCE_TIME to pass.
				main_key_debounce_timers[row][col] = main_ticks;
#elif defined(MAKEFILE_DEBOUNCE_STRATEGY) && MAKEFILE_DEBOUNCE_STRATEGY == sym_defer_g
				// Symmetric Global Deferred Debouncing: Update timer on match
				main_key_debounce_timer = main_ticks;
#endif
			}
		}
	}
	#undef row
	#undef col
	#undef layer
	#undef is_pressed
	#undef was_pressed

	// send the USB report (even if nothing's changed)
	usb_keyboard_send();
	usb_keyboard_send_nkro();
	usb_extra_consumer_send();
	usb_mouse_send();

	if (leader_key_active) {
		void _leader_key_process(void);
		_leader_key_process();
	}

	main_ticks++;

	// update LEDs
	if (keyboard_leds & (1<<LED_NUM_LOCK_BIT)) { kb_led_num_on(); }
	else { kb_led_num_off(); }
	if (keyboard_leds & (1<<LED_CAPS_LOCK_BIT)) { kb_led_caps_on(); }
	else { kb_led_caps_off(); }
	if (keyboard_leds & (1<<LED_SCROLL_LOCK_BIT)) { kb_led_scroll_on(); }
	else { kb_led_scroll_off(); }
	if (keyboard_leds & (1<<LED_COMPOSE_BIT)) { kb_led_compose_on(); }
	else { kb_led_compose_off(); }
	if (keyboard_leds & (1<<LED_KANA_BIT)) { kb_led_kana_on(); }
	else { kb_led_kana_off(); }
}

#ifndef UNIT_TESTING
int main(void) {
	kb_init();  // does controller initialization too

	kb_led_state_power_on();

#ifndef SIMULATION
	eeprom_util_init();
	uint8_t default_layer = eeprom_util_load_default_layer();
	main_layers_push(default_layer, eStickyNone);
#else
	main_layers_push(0, eStickyNone);
#endif

	usb_init();
#ifndef SIMULATION
	while (!usb_configured());
	kb_led_delay_usb_init();  // give the OS time to load drivers, etc.
#endif

	kb_led_state_ready();

	for (;;) {
		main_task();
	}

	return 0;
}
#endif

// ----------------------------------------------------------------------------

// convenience macros (for the helper functions below)
#define  layer        main_arg_layer
#define  row          main_arg_row
#define  col          main_arg_col
#define  is_pressed   main_arg_is_pressed
#define  was_pressed  main_arg_was_pressed

// ----------------------------------------------------------------------------

/* ----------------------------------------------------------------------------
 * Layer Functions
 * ----------------------------------------------------------------------------
 * We keep track of which layer is foremost by placing it on a stack.  Layers
 * may appear in the stack more than once.  The base layer will always be
 * layer-0.  
 *
 * Implemented as a fixed size stack.
 * ------------------------------------------------------------------------- */

// ----------------------------------------------------------------------------

struct layers {
	uint8_t layer;
	uint8_t id;
	uint8_t sticky;
};

// ----------------------------------------------------------------------------

struct layers layers[MAX_ACTIVE_LAYERS];
uint8_t       layers_head = 0;
uint8_t       layers_ids_in_use[MAX_ACTIVE_LAYERS] = {true};

#include <stddef.h>
#include "keyboard/ergodox/layout/unified.h"
#include "lib/usb/usage-page/keyboard--short-names.h"
#include "lib/key-functions/private.h"

#define  LAYER         main_arg_layer
#define  LAYER_OFFSET  main_arg_layer_offset
#define  ROW           main_arg_row
#define  COL           main_arg_col
#define  IS_PRESSED    main_arg_is_pressed

/*
 * Exec key
 * - Execute the keypress or keyrelease function (if it exists) of the key at
 *   the current position.
 */
#ifndef UNIT_TESTING
void main_exec_key(void) {
	if (leader_key_active) {
		void _leader_key_process(void);
		_leader_key_process();
		return;
	}

	uint16_t key = kb_layout_get(LAYER, ROW, COL);
	uint16_t type = key & 0xF000;
	uint8_t  param = key & 0x00FF;

	switch (type) {
		case TYPE_NORMAL:
			_kbfun_press_release(main_arg_is_pressed, param);
			if (main_arg_is_pressed) main_arg_any_non_trans_key_pressed = true;
			break;

		case TYPE_SYSTEM:
			if (param == 0x00) { // TRANS
				main_arg_trans_key_pressed = true;
				main_arg_layer_offset++;
				main_arg_layer = main_layers_peek(main_arg_layer_offset);
				main_layers_pressed[main_arg_row][main_arg_col] = main_arg_layer;
				main_exec_key();
			} else if (param == 0x01) { // BOOT
				if (main_arg_is_pressed) kbfun_jump_to_bootloader();
			}
			break;

		case TYPE_LAYER:
			if (main_arg_is_pressed) {
				main_arg_any_non_trans_key_pressed = true;
				uint8_t action = (key >> 8) & 0xF;
				uint8_t target_layer = param;
				switch (action) {
					case 0: // TO
						main_layers_pop_all();
						main_layers_push(target_layer, eStickyNone);
						break;
					case 1: // MO
						main_layers_push(target_layer, eStickyNone);
						break;
					case 2: // OSL
						main_layers_push(target_layer, eStickyOnceUp);
						break;
					case 3: // TT
						// Simplified TT for now
						main_layers_push(target_layer, eStickyNone);
						break;
				}
			}
			break;

		case TYPE_LT:
			// Handle LT
			break;

		case TYPE_MT:
			// Handle MT
			break;

		case TYPE_SPECIAL:
			if (((key >> 8) & 0xF) == 0) { // AutoShift
				kbfun_autoshift();
			} else if (((key >> 8) & 0xF) == 1) { // Leader
				// Already handled at start of function
			}
			break;

		case TYPE_MOD_KEY:
			if (main_arg_is_pressed) {
				if ((key >> 8) & 0x1) _kbfun_press_release(true, _shiftL);
				_kbfun_press_release(true, param);
			} else {
				_kbfun_press_release(false, param);
				if ((key >> 8) & 0x1) _kbfun_press_release(false, _shiftL);
			}
			break;

		default:
			// Fallback to legacy function pointers if any
			{
				void (*key_function)(void) =
					( (main_arg_is_pressed)
					  ? kb_layout_press_get(main_arg_layer, main_arg_row, main_arg_col)
					  : kb_layout_release_get(main_arg_layer, main_arg_row, main_arg_col) );

				if (key_function)
					(*key_function)();
			}
			break;
	}

	// If the current layer is in the sticky once up state and a key defined
	//  for this layer (a non-transparent key) was pressed, pop the layer
	if (layers[layers_head].sticky == eStickyOnceUp && main_arg_any_non_trans_key_pressed)
		main_layers_pop_id(layers_head);
}
#endif

/*
 * peek()
 *
 * Arguments
 * - 'offset': the offset (down the stack) from the head element
 *
 * Returns
 * - success: the layer-number of the requested element (which may be 0)
 * - failure: 0 (default) (out of bounds)
 */
#ifndef UNIT_TESTING
uint8_t main_layers_peek(const uint8_t offset) {
	if (offset <= layers_head)
		return layers[layers_head - offset].layer;

	return 0;  // default, or error
}
#endif

uint8_t main_layers_peek_sticky(const uint8_t offset) {
	if (offset <= layers_head)
		return layers[layers_head - offset].sticky;

	return 0;  // default, or error
}

/*
 * push()
 *
 * Arguments
 * - 'layer': the layer-number to push to the top of the stack
 *
 * Returns
 * - success: the id assigned to the newly added element
 * - failure: 0 (the stack was already full)
 */
uint8_t main_layers_push(uint8_t main_arg_layer_push, const uint8_t sticky) {
	// check if the stack is full
	if (layers_head > MAX_ACTIVE_LAYERS - 2) {
		return 0;  // stack full, cannot push
	}

	// look for an available id
	for (uint8_t id=1; id<MAX_ACTIVE_LAYERS; id++) {
		// if one is found
		if (layers_ids_in_use[id] == false) {
			layers_ids_in_use[id] = true;
			layers_head++;
			layers[layers_head].layer = main_arg_layer_push;
			layers[layers_head].id = id;
			layers[layers_head].sticky = sticky;
			return id;
		}
	}

	return 0;  // default, or error
}

/*
 * pop_id()
 *
 * Arguments
 * - 'id': the id of the element to pop from the stack
 */
void main_layers_pop_id(const uint8_t id) {
	// look for the element with the id we want to pop
	for (uint8_t element=1; element<=layers_head; element++) {
		// if we find it
		if (layers[element].id == id) {
			for(; element<layers_head; ++element) {
				layers[element].layer = layers[element+1].layer;
				layers[element].id = layers[element+1].id;
				layers[element].sticky = layers[element+1].sticky;
			}
			// reinitialize the topmost (now unused) slot
			layers[layers_head].layer = 0;
			layers[layers_head].id = 0;
			layers[layers_head].sticky = 0;
			// record keeping
			layers_ids_in_use[id] = false;
			layers_head--;
			return;
		}
	}
}

void main_layers_pop_top(void) {
	if (layers_head > 0) {
		layers_ids_in_use[layers[layers_head].id] = false;
		layers[layers_head].layer = 0;
		layers[layers_head].id = 0;
		layers[layers_head].sticky = 0;
		layers_head--;
	}
}

void main_layers_pop_all(void) {
	while (layers_head > 0) {
		main_layers_pop_top();
	}
}

/* ----------------------------------------------------------------------------
 * ------------------------------------------------------------------------- */

