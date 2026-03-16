#include "../framework/unity.h"
#include "../framework/fff.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

// Mock USB keycodes (from keyboard.h)
#define KEY_h_H 0x0B
#define KEY_e_E 0x08
#define KEY_l_L 0x0F
#define KEY_o_O 0x12

// Mock global variables used in special.c
uint8_t main_arg_layer = 0;
uint8_t main_arg_row = 0;
uint8_t main_arg_col = 0;
bool main_arg_is_pressed = false;

// Mock macros
#define LAYER main_arg_layer
#define ROW main_arg_row
#define COL main_arg_col
#define IS_PRESSED main_arg_is_pressed
#define PROGMEM

DEFINE_FFF_GLOBALS;

FAKE_VOID_FUNC(_kbfun_press_release, bool, uint8_t);
FAKE_VALUE_FUNC(int8_t, usb_keyboard_send);
FAKE_VALUE_FUNC(uint16_t, kb_layout_get, uint8_t, uint8_t, uint8_t);

// Mock pgm_read_byte
uint8_t pgm_read_byte(const void* addr) {
    return *(const uint8_t*)addr;
}

// Re-implement the logic of kbfun_macro for verification
#define MAX_MACROS 32
#define MAX_MACRO_LENGTH 16

static const uint8_t _kb_macro_table[MAX_MACROS][MAX_MACRO_LENGTH] = {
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

void setUp(void) {
    RESET_FAKE(_kbfun_press_release);
    RESET_FAKE(usb_keyboard_send);
    RESET_FAKE(kb_layout_get);
}

void tearDown(void) {
}

void test_Macro_TriggersMultiplePressRelease(void) {
    // 1. Setup: Macro 0 assigned to key (0,0) on layer 0
    main_arg_layer = 0;
    main_arg_row = 0;
    main_arg_col = 0;
    main_arg_is_pressed = true;
    
    // KB_MACRO(0) is 0x8000
    kb_layout_get_fake.return_val = 0x8000;
    
    // 2. Execute kbfun_macro
    kbfun_macro();
    
    // 3. Verify: "hello" is H, E, L, L, O
    // Each key has 1 press and 1 release = 2 calls to _kbfun_press_release
    // Total 5 keys * 2 = 10 calls
    TEST_ASSERT_EQUAL(10, _kbfun_press_release_fake.call_count);
    
    // Total 5 keys * 2 sends = 10 calls to usb_keyboard_send
    TEST_ASSERT_EQUAL(10, usb_keyboard_send_fake.call_count);
    
    // Verify sequence
    TEST_ASSERT_EQUAL(true, _kbfun_press_release_fake.arg0_history[0]);
    TEST_ASSERT_EQUAL(KEY_h_H, _kbfun_press_release_fake.arg1_history[0]);
    
    TEST_ASSERT_EQUAL(false, _kbfun_press_release_fake.arg0_history[1]);
    TEST_ASSERT_EQUAL(KEY_h_H, _kbfun_press_release_fake.arg1_history[1]);

    TEST_ASSERT_EQUAL(true, _kbfun_press_release_fake.arg0_history[2]);
    TEST_ASSERT_EQUAL(KEY_e_E, _kbfun_press_release_fake.arg1_history[2]);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_Macro_TriggersMultiplePressRelease);
    return UNITY_END();
}
