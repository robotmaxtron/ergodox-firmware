/* ----------------------------------------------------------------------------
 * ergoDOX : simulation: USB keyboard mock
 * ----------------------------------------------------------------------------
 * This file replaces the actual USB HID stack with simulation-friendly
 * stubs that output to Serial or a virtual register for avr8js.
 * ------------------------------------------------------------------------- */

#include <stdint.h>
#include <avr/io.h>
#include "lib/pjrc/usb_keyboard/usb_keyboard.h"

// For simulation, we'll use Serial1 (Hardware Serial on 32u4 pins 0,1)
// to output keycode events if needed, or just update these variables.

volatile uint8_t usb_configuration = 0;
uint8_t keyboard_modifier_keys = 0;
uint8_t keyboard_keys[6] = {0,0,0,0,0,0};
uint8_t keyboard_nkro_keys[32] = {0};
volatile uint8_t keyboard_leds = 0;
uint16_t consumer_key = 0;
uint16_t system_key = 0;
usb_mouse_report_t mouse_report;

void usb_init(void) {
    // In simulation, we just mark it as configured immediately
    usb_configuration = 1;
}

uint8_t usb_configured(void) {
    return usb_configuration;
}

int8_t usb_keyboard_press(uint8_t key, uint8_t modifier) {
    // Mock implementation
    return 0;
}

int8_t usb_keyboard_send(void) {
    // In simulation, we can "peek" at keyboard_keys in avr8js memory
    // or output something to a register.
    // Let's toggle a pin to signal a report was "sent"
    PORTD ^= (1<<6); // Toggle LED pin
    return 0;
}

int8_t usb_keyboard_send_nkro(void) {
    return 0;
}

int8_t usb_extra_consumer_send(void) {
    return 0;
}

int8_t usb_extra_system_send(void) {
    return 0;
}

int8_t usb_mouse_send(void) {
    // Mock implementation for mouse keys
    // Clear movement after "sending" to simulate real firmware behavior
    mouse_report.x = 0;
    mouse_report.y = 0;
    mouse_report.wheel = 0;
    return 0;
}
