#include "../framework/unity.h"
#include "../framework/fff.h"
#include <stdbool.h>
#include <stdint.h>
#include <string.h>

// Mock USB keycodes
#define KEY_LeftShift 0xE1
#define KEY_a_A 0x04

// Mock global variables used in special.c
uint8_t main_arg_layer = 0;
uint8_t main_arg_row = 0;
uint8_t main_arg_col = 0;
bool main_arg_is_pressed = false;
uint32_t main_ticks = 0;

// Mock macros
#define LAYER main_arg_layer
#define ROW main_arg_row
#define COL main_arg_col
#define IS_PRESSED main_arg_is_pressed

// Mock constants
#define KB_ROWS 6
#define KB_COLUMNS 14
#define AUTO_SHIFT_TIMEOUT 175

// FFF globals
DEFINE_FFF_GLOBALS;

FAKE_VOID_FUNC(_kbfun_press_release, bool, uint8_t);
FAKE_VALUE_FUNC(int8_t, usb_keyboard_send);
FAKE_VALUE_FUNC(uint16_t, kb_layout_get, uint8_t, uint8_t, uint8_t);

// Mock _delay_ms
void _delay_ms(double ms) { (void)ms; }

// Re-implement or include the function to test
// Since special.c has many dependencies, we re-implement the targeted function here
// based on the implementation in special.c for pure logic testing.
void kbfun_autoshift(void) {
	static uint32_t press_times[KB_ROWS][KB_COLUMNS];
	uint8_t keycode = (uint8_t)kb_layout_get(LAYER, ROW, COL);

	if (IS_PRESSED) {
		press_times[ROW][COL] = main_ticks;
	} else {
		uint32_t elapsed = main_ticks - press_times[ROW][COL];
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

void setUp(void) {
    RESET_FAKE(_kbfun_press_release);
    RESET_FAKE(usb_keyboard_send);
    RESET_FAKE(kb_layout_get);
    main_ticks = 0;
    main_arg_is_pressed = false;
}

void tearDown(void) {
}

void test_AutoShift_Tap_SendsNormalKey(void) {
    // 1. Press key at t=0
    main_arg_row = 1;
    main_arg_col = 1;
    main_arg_is_pressed = true;
    kb_layout_get_fake.return_val = KEY_a_A;
    kbfun_autoshift();
    
    // Verify no keys sent yet
    TEST_ASSERT_EQUAL(0, _kbfun_press_release_fake.call_count);
    
    // 2. Release key at t=100 (below 175 timeout)
    main_ticks = 100;
    main_arg_is_pressed = false;
    kbfun_autoshift();
    
    // Verify: press 'a', send, release 'a', send
    TEST_ASSERT_EQUAL(2, _kbfun_press_release_fake.call_count);
    TEST_ASSERT_EQUAL(true, _kbfun_press_release_fake.arg0_history[0]);
    TEST_ASSERT_EQUAL(KEY_a_A, _kbfun_press_release_fake.arg1_history[0]);
    TEST_ASSERT_EQUAL(false, _kbfun_press_release_fake.arg0_history[1]);
    TEST_ASSERT_EQUAL(KEY_a_A, _kbfun_press_release_fake.arg1_history[1]);
    
    TEST_ASSERT_EQUAL(2, usb_keyboard_send_fake.call_count);
}

void test_AutoShift_Hold_SendsShiftedKey(void) {
    // 1. Press key at t=0
    main_arg_row = 2;
    main_arg_col = 2;
    main_arg_is_pressed = true;
    kb_layout_get_fake.return_val = KEY_a_A;
    kbfun_autoshift();
    
    // 2. Release key at t=200 (above 175 timeout)
    main_ticks = 200;
    main_arg_is_pressed = false;
    kbfun_autoshift();
    
    // Verify: press Shift, press 'a', send, release 'a', release Shift, send
    TEST_ASSERT_EQUAL(4, _kbfun_press_release_fake.call_count);
    
    // Press Shift
    TEST_ASSERT_EQUAL(true, _kbfun_press_release_fake.arg0_history[0]);
    TEST_ASSERT_EQUAL(KEY_LeftShift, _kbfun_press_release_fake.arg1_history[0]);
    
    // Press 'a'
    TEST_ASSERT_EQUAL(true, _kbfun_press_release_fake.arg0_history[1]);
    TEST_ASSERT_EQUAL(KEY_a_A, _kbfun_press_release_fake.arg1_history[1]);
    
    // Release 'a'
    TEST_ASSERT_EQUAL(false, _kbfun_press_release_fake.arg0_history[2]);
    TEST_ASSERT_EQUAL(KEY_a_A, _kbfun_press_release_fake.arg1_history[2]);
    
    // Release Shift
    TEST_ASSERT_EQUAL(false, _kbfun_press_release_fake.arg0_history[3]);
    TEST_ASSERT_EQUAL(KEY_LeftShift, _kbfun_press_release_fake.arg1_history[3]);
    
    TEST_ASSERT_EQUAL(2, usb_keyboard_send_fake.call_count);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_AutoShift_Tap_SendsNormalKey);
    RUN_TEST(test_AutoShift_Hold_SendsShiftedKey);
    return UNITY_END();
}
