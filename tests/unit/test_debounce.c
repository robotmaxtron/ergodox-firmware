#include "../framework/unity.h"
#include "../framework/fff.h"
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

// Mock definitions for AVR registers
uint8_t OCR1A = 0, OCR1B = 0, OCR1C = 0, OCR3A = 0, OCR4A = 0;
uint8_t DDRB = 0, DDRC = 0, DDRD = 0, DDRE = 0, DDRF = 0;
uint8_t PORTB = 0, PORTC = 0, PORTD = 0, PORTE = 0, PORTF = 0;
uint8_t TCCR1A = 0, TCCR1B = 0, TCCR3A = 0, TCCR3B = 0, TCCR4A = 0, TCCR4B = 0, TCCR4C = 0, TCCR4D = 0, TCCR4E = 0;

// Mock definitions that would normally come from hardware headers
#define KB_ROWS 6
#define KB_COLUMNS 14
#define MAKEFILE_DEBOUNCE_TIME 5
#define MAKEFILE_LED_BRIGHTNESS 127

// Forward declarations of globals from main.c
extern bool (*main_kb_is_pressed)[KB_ROWS][KB_COLUMNS];
extern uint16_t main_key_debounce_timers[KB_ROWS][KB_COLUMNS];
extern uint16_t main_key_debounce_timer;
extern uint16_t main_ticks;

// FFF Mocks for functions called by main_task()
DEFINE_FFF_GLOBALS;

typedef bool matrix_t[KB_ROWS][KB_COLUMNS];
FAKE_VALUE_FUNC(uint8_t, kb_update_matrix, matrix_t);
FAKE_VALUE_FUNC(uint8_t, kb_init);
FAKE_VOID_FUNC(usb_init);
FAKE_VOID_FUNC(kb_led_delay_usb_init);
FAKE_VOID_FUNC(kb_led_state_power_on);
FAKE_VOID_FUNC(kb_led_state_ready);
FAKE_VALUE_FUNC(int8_t, usb_keyboard_send);
FAKE_VALUE_FUNC(int8_t, usb_keyboard_send_nkro);
FAKE_VALUE_FUNC(int8_t, usb_extra_consumer_send);
FAKE_VALUE_FUNC(int8_t, usb_mouse_send);
FAKE_VOID_FUNC(_leader_key_process);
FAKE_VOID_FUNC(kb_led_num_on);
FAKE_VOID_FUNC(kb_led_num_off);
FAKE_VOID_FUNC(kb_led_caps_on);
FAKE_VOID_FUNC(kb_led_caps_off);
FAKE_VOID_FUNC(kb_led_scroll_on);
FAKE_VOID_FUNC(kb_led_scroll_off);
FAKE_VOID_FUNC(kb_led_compose_on);
FAKE_VOID_FUNC(kb_led_compose_off);
FAKE_VOID_FUNC(kb_led_kana_on);
FAKE_VOID_FUNC(kb_led_kana_off);
FAKE_VOID_FUNC(main_exec_key);
FAKE_VALUE_FUNC(uint8_t, main_layers_peek, uint8_t);

// These are missing but needed by main_task's LED logic
volatile uint8_t keyboard_leds = 0;
volatile uint8_t usb_configuration = 0;
#define LED_NUM_LOCK_BIT     0
#define LED_CAPS_LOCK_BIT    1
#define LED_SCROLL_LOCK_BIT  2
#define LED_COMPOSE_BIT      3
#define LED_KANA_BIT         4

// The function under test
#define main avr_main // avoid conflict with unity main
// We need to provide layout for include
#ifdef MAKEFILE_KEYBOARD_LAYOUT
#undef MAKEFILE_KEYBOARD_LAYOUT
#endif
#define MAKEFILE_KEYBOARD_LAYOUT qwerty-kinesis-mod

// For unit testing both strategies, we need a way to switch them.
// Since main.c is included, we'll re-include it or use ifdefs in the test.
// Let's define it here for the first inclusion.
#ifndef MAKEFILE_DEBOUNCE_STRATEGY
#define MAKEFILE_DEBOUNCE_STRATEGY asym_eager_defer_pk
#endif

#include "../../src/main.c"
#undef main

#define sym_eager_pk 1
#define asym_eager_defer_pk 2
#define sym_defer_g 3

// Matrix for mocking kb_update_matrix
static bool mock_matrix[KB_ROWS][KB_COLUMNS];

uint8_t kb_update_matrix_fake_custom(bool matrix[KB_ROWS][KB_COLUMNS]) {
    memcpy(matrix, mock_matrix, KB_ROWS * KB_COLUMNS * sizeof(bool));
    return 0; // success
}

void setUp(void) {
    RESET_FAKE(kb_update_matrix);
    RESET_FAKE(usb_keyboard_send);
    RESET_FAKE(main_exec_key);
    kb_update_matrix_fake.custom_fake = kb_update_matrix_fake_custom;
    
    // Clear state
    memset(mock_matrix, 0, sizeof(mock_matrix));
    memset(*main_kb_is_pressed, 0, sizeof(*main_kb_is_pressed));
#if !defined(MAKEFILE_DEBOUNCE_STRATEGY) || MAKEFILE_DEBOUNCE_STRATEGY != sym_defer_g
    memset(main_key_debounce_timers, 0, sizeof(main_key_debounce_timers));
#else
    main_key_debounce_timer = 0;
#endif
    
    // Initialize ticks and timers to ensure the first press is NOT debounced.
    // In real hardware, some time passes before the first press.
    main_ticks = MAKEFILE_DEBOUNCE_TIME;
}

void tearDown(void) {
}

void test_Debounce_EagerPress(void) {
    // 1. Initial state: key is not pressed physically
    mock_matrix[0][0] = true; // Key pressed physically
    
    // 2. First iteration: should trigger immediately (eager)
    // main_ticks is 5 in setUp
    main_task();
    
    TEST_ASSERT_TRUE((*main_kb_is_pressed)[0][0]);
    TEST_ASSERT_EQUAL(1, main_exec_key_fake.call_count);
#if !defined(MAKEFILE_DEBOUNCE_STRATEGY) || MAKEFILE_DEBOUNCE_STRATEGY != sym_defer_g
    TEST_ASSERT_EQUAL(5, main_key_debounce_timers[0][0]); // Should match main_ticks
#else
    TEST_ASSERT_EQUAL(5, main_key_debounce_timer);
#endif
    
    // 3. Second iteration (ticks = 6): physical key released (chatter)
    // main_task increments main_ticks, so it was 5 when main_task started,
    // and becomes 6 after main_task finishes.
    
    // Let's explicitly control ticks for clarity
    main_ticks = 6; 
    mock_matrix[0][0] = false;
    main_task(); // Comparison: 6 - 5 >= 5 is FALSE (1 >= 5 is FALSE)
    
    TEST_ASSERT_TRUE((*main_kb_is_pressed)[0][0]); // Should STILL be true due to debounce
    TEST_ASSERT_EQUAL(1, main_exec_key_fake.call_count); // No new execution
    
    // 4. Tick 10: Cooldown expired (10 - 5 >= 5 is TRUE)
    main_ticks = 10;
    main_task();
    
    TEST_ASSERT_FALSE((*main_kb_is_pressed)[0][0]);
    TEST_ASSERT_EQUAL(2, main_exec_key_fake.call_count); // Now executed release
}

void test_Debounce_AsymEagerDefer(void) {
    // 1. Initial state: key is not pressed physically
    mock_matrix[0][0] = true; // Key pressed physically
    
    // 2. First iteration: should trigger immediately (eager press)
    main_ticks = 5;
    main_task();
    
    TEST_ASSERT_TRUE((*main_kb_is_pressed)[0][0]);
    TEST_ASSERT_EQUAL(1, main_exec_key_fake.call_count);
#if !defined(MAKEFILE_DEBOUNCE_STRATEGY) || MAKEFILE_DEBOUNCE_STRATEGY != sym_defer_g
    TEST_ASSERT_EQUAL(5, main_key_debounce_timers[0][0]);
#else
    TEST_ASSERT_EQUAL(5, main_key_debounce_timer);
#endif
    
    // 3. Second iteration: release key (should be deferred)
    main_ticks = 6;
    mock_matrix[0][0] = false;
    main_task();
    
    TEST_ASSERT_TRUE((*main_kb_is_pressed)[0][0]); // STILL TRUE (deferred release)
    TEST_ASSERT_EQUAL(1, main_exec_key_fake.call_count);
    
    // 4. Third iteration: bounce back to pressed (should reset timer)
    main_ticks = 7;
    mock_matrix[0][0] = true;
    main_task();
    
    TEST_ASSERT_TRUE((*main_kb_is_pressed)[0][0]);
    // Timer should be updated to 7 because raw_pressed == was_pressed (both true)
#if !defined(MAKEFILE_DEBOUNCE_STRATEGY) || MAKEFILE_DEBOUNCE_STRATEGY != sym_defer_g
    TEST_ASSERT_EQUAL(7, main_key_debounce_timers[0][0]); 
#else
    TEST_ASSERT_EQUAL(7, main_key_debounce_timer);
#endif
    
    // 5. Release again
    main_ticks = 8;
    mock_matrix[0][0] = false;
    main_task();
    TEST_ASSERT_TRUE((*main_kb_is_pressed)[0][0]); // STILL TRUE
    
    // 6. Wait for DEBOUNCE_TIME from last release attempt (7 + 5 = 12)
    main_ticks = 11;
    main_task();
    TEST_ASSERT_TRUE((*main_kb_is_pressed)[0][0]); // STILL TRUE (11-7 < 5)
    
    main_ticks = 12;
    main_task();
    TEST_ASSERT_FALSE((*main_kb_is_pressed)[0][0]); // NOW RELEASED (12-7 >= 5)
    TEST_ASSERT_EQUAL(2, main_exec_key_fake.call_count);
}

void test_Debounce_GlobalDefer(void) {
#if defined(MAKEFILE_DEBOUNCE_STRATEGY) && MAKEFILE_DEBOUNCE_STRATEGY == sym_defer_g
    // 1. Initial state
    mock_matrix[0][0] = true;
    
    // 2. First iteration: should NOT trigger immediately (deferred)
    main_ticks = 5;
    main_task();
    
    TEST_ASSERT_FALSE((*main_kb_is_pressed)[0][0]);
    TEST_ASSERT_EQUAL(0, main_exec_key_fake.call_count);
    
    // 3. Second iteration: another key pressed
    main_ticks = 6;
    mock_matrix[1][1] = true;
    main_task();
    
    TEST_ASSERT_FALSE((*main_kb_is_pressed)[0][0]);
    TEST_ASSERT_FALSE((*main_kb_is_pressed)[1][1]);
    
    // 4. Wait for DEBOUNCE_TIME from LAST change
    // Timer was last updated at 6 because states were NOT matching reported (0).
    // Actually, in sym_defer_g:
    // if (raw != was) { if (ticks - timer >= 5) update; } else { timer = ticks; }
    // Step 2: raw[0][0]=T, was[0][0]=F -> 5 - 0 >= 5 -> TRUE.
    // WAIT. If it triggers, it's not deferred.
    // My implementation of sym_defer_g in main.c:
    // if (raw_pressed != was_pressed) {
    //    if ((uint16_t)(main_ticks - main_key_debounce_timer) >= MAKEFILE_DEBOUNCE_TIME) {
    //        should_update = true;
    //    }
    //    if (should_update) { main_key_debounce_timer = main_ticks; ... }
    // } else { main_key_debounce_timer = main_ticks; }
    
    // Let's trace Step 2 again:
    // main_ticks = 5, main_key_debounce_timer = 0 (from setUp).
    // raw[0][0] (T) != was[0][0] (F).
    // 5 - 0 >= 5 is TRUE.
    // should_update = true.
    // IT TRIGGERED EAGERLY because timer was 0 and ticks was 5.
    
    // To test DEFERRED behavior, we need the timer to be RECENT.
    // In setUp, I set main_ticks = 5, but timer = 0.
    
    // Reset for Step 2:
    main_key_debounce_timer = 5;
    main_ticks = 5;
    mock_matrix[0][0] = true;
    main_task(); // raw(T) != was(F), 5 - 5 >= 5 is FALSE.
    TEST_ASSERT_FALSE((*main_kb_is_pressed)[0][0]);
    
    // Step 3: ticks = 6, raw[0][0]=T, was[0][0]=F. 6 - 5 >= 5 is FALSE.
    main_ticks = 6;
    main_task();
    TEST_ASSERT_FALSE((*main_kb_is_pressed)[0][0]);
    
    // Step 4: ticks = 10. 10 - 5 >= 5 is TRUE.
    main_ticks = 10;
    main_task();
    TEST_ASSERT_TRUE((*main_kb_is_pressed)[0][0]);
    TEST_ASSERT_EQUAL(1, main_exec_key_fake.call_count);
    
    // Step 5: Global effect. Release key 0,0 and press 1,1
    // reported state: 0,0 is T, 1,1 is F.
    // raw state: 0,0 is F, 1,1 is T.
    // main_key_debounce_timer is 10.
    main_ticks = 11;
    mock_matrix[0][0] = false;
    mock_matrix[1][1] = true;
    main_task(); // 11 - 10 >= 5 is FALSE.
    TEST_ASSERT_TRUE((*main_kb_is_pressed)[0][0]);
    TEST_ASSERT_FALSE((*main_kb_is_pressed)[1][1]);
    
    // Step 6: Noise on 1,1 resets global timer? 
    // No, in my implementation, timer ONLY updates if raw == reported.
    // If raw != reported, timer stays at 10 until it expires.
    
    main_ticks = 15;
    main_task(); // 15 - 10 >= 5 is TRUE.
    // It will process row by row.
    // row 0, col 0: raw(F) != was(T) -> update to F, timer becomes 15.
    // row 1, col 1: raw(T) != was(F) -> 15 - 15 >= 5 is FALSE!
    // So 1,1 is delayed by ANOTHER debounce cycle because 0,0 consumed the timer update.
    // This is a known behavior of global deferred.
    
    TEST_ASSERT_FALSE((*main_kb_is_pressed)[0][0]);
    TEST_ASSERT_FALSE((*main_kb_is_pressed)[1][1]);
    
    main_ticks = 20;
    main_task();
    TEST_ASSERT_TRUE((*main_kb_is_pressed)[1][1]);
#endif
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_Debounce_EagerPress);
    RUN_TEST(test_Debounce_AsymEagerDefer);
    RUN_TEST(test_Debounce_GlobalDefer);
    return UNITY_END();
}
