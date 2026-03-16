/* ----------------------------------------------------------------------------
 * ergoDOX : layout : unified 16-bit keycode definitions
 * ----------------------------------------------------------------------------
 * ------------------------------------------------------------------------- */

#ifndef KEYBOARD__ERGODOX__LAYOUT__UNIFIED_h
#define KEYBOARD__ERGODOX__LAYOUT__UNIFIED_h

#include <stdint.h>

/*
 * 16-bit Keycode Encoding
 *
 * [15:12] Type
 * [11:8]  Modifier / Layer / Special
 * [7:0]   Keycode / Parameter
 */

#define TYPE_NORMAL     0x0000
#define TYPE_TRANS      0x1000
#define TYPE_LAYER_PUSH 0x2000
#define TYPE_LAYER_POP  0x3000
#define TYPE_TOGGLE     0x4000
#define TYPE_AUTOSHIFT  0x5000
#define TYPE_SHIFT      0x6000
#define TYPE_BOOTLOADER 0x7000

// Normal key (e.g. A, B, 1, 2)
#define K(kc) (TYPE_NORMAL | (kc))

// Transparent
#define TRANS (TYPE_TRANS)

// Layer push
#define LP(layer) (TYPE_LAYER_PUSH | (layer))

// Layer pop
#define LP_TOP (TYPE_LAYER_POP)

// Toggle key
#define TG(kc) (TYPE_TOGGLE | (kc))

// AutoShift key
#define AS(kc) (TYPE_AUTOSHIFT | (kc))

// Shift + Key
#define S(kc) (TYPE_SHIFT | (kc))

// Bootloader
#define BOOT (TYPE_BOOTLOADER)

#endif
