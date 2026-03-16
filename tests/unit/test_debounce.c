#include "../framework/unity.h"
#include "../framework/fff.h"
#include <stdbool.h>
#include <stdint.h>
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
#define MAKEFILE_LED_BRIGHTNESS 1.0

// Forward declarations of globals from main.c
extern bool (*main_kb_is_pressed)[KB_ROWS][KB_COLUMNS];
extern uint32_t main_key_debounce_timers[KB_ROWS][KB_COLUMNS];
extern uint32_t main_ticks;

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
#include "../../src/main.c"
#undef main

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
    memset(main_key_debounce_timers, 0, sizeof(main_key_debounce_timers));
    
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
    TEST_ASSERT_EQUAL(5, main_key_debounce_timers[0][0]); // Should match main_ticks
    
    // 3. Second iteration (ticks = 6): physical key released (chatter)
    // main_task increments main_ticks, so it was 5 when main_task started,
    // and becomes 6 after main_task finishes.
    
    // Let's explicitly control ticks for clarity
    main_ticks = 6; 
    mock_matrix[0][0] = false;
    main_task(); // Comparison: 6 - 5 >= 5 is FALSE
    
    TEST_ASSERT_TRUE((*main_kb_is_pressed)[0][0]); // Should STILL be true due to debounce
    TEST_ASSERT_EQUAL(1, main_exec_key_fake.call_count); // No new execution
    
    // 4. Tick 10: Cooldown expired (10 - 5 >= 5 is TRUE)
    main_ticks = 10;
    main_task();
    
    TEST_ASSERT_FALSE((*main_kb_is_pressed)[0][0]);
    TEST_ASSERT_EQUAL(2, main_exec_key_fake.call_count); // Now executed release
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_Debounce_EagerPress);
    return UNITY_END();
}
