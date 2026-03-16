/* ----------------------------------------------------------------------------
 * ergoDOX : layout : unified 16-bit keycode definitions
 * ----------------------------------------------------------------------------
 * ------------------------------------------------------------------------- */

#ifndef KEYBOARD__ERGODOX__LAYOUT__UNIFIED_h
#define KEYBOARD__ERGODOX__LAYOUT__UNIFIED_h

#include <stdint.h>

/*
 * 16-bit Keycode Encoding (v2 - Unified)
 *
 * [15:12] Type
 * [11:8]  Modifier / Layer / Special
 * [7:0]   Keycode / Parameter
 *
 * Types:
 * 0x0 - Normal: [7:0] is USB keycode
 * 0x1 - Layer-Tap (LT): [11:8] is Layer, [7:0] is USB keycode
 * 0x2 - Mod-Tap (MT): [11:8] is Mod index, [7:0] is USB keycode
 * 0x3 - Layer Action: [11:8] is Action (TO=0, MO=1, OSL=2, TT=3), [7:0] is Layer
 * 0x4 - Special Action: [11:8] is Action (AutoShift=0, Leader=1, Macro=2), [7:0] is Param
 * 0x5 - Modifier + Key: [11:8] is Mod bits (S, A, C, G), [7:0] is USB keycode
 * 0xE - System/Reserved: 0xE000 is Transparent (TRANS), 0xE001 is Bootloader (BOOT)
 */

#define TYPE_NORMAL     0x0000
#define TYPE_LT         0x1000
#define TYPE_MT         0x2000
#define TYPE_LAYER      0x3000
#define TYPE_SPECIAL    0x4000
#define TYPE_MOD_KEY    0x5000
#define TYPE_SYSTEM     0xE000

// Normal key (e.g. A, B, 1, 2)
#define K(kc) (TYPE_NORMAL | (kc))

// Transparent
#define TRANS (TYPE_SYSTEM | 0x00)

// Layer push (Momentary MO)
#define LP(layer) (TYPE_LAYER | (0x1 << 8) | (layer))

// Layer pop (Not really used in 16-bit as we use MO/TO/OSL/TT)
#define LP_TOP (TYPE_LAYER | (0x0 << 8) | 0x0) // Acts as TO(0) for now

// Layer actions
#define TO(layer)  (TYPE_LAYER | (0x0 << 8) | (layer))
#define MO(layer)  (TYPE_LAYER | (0x1 << 8) | (layer))
#define OSL(layer) (TYPE_LAYER | (0x2 << 8) | (layer))
#define TT(layer)  (TYPE_LAYER | (0x3 << 8) | (layer))

// LT and MT (aliases to match keyboard--tap-hold.h)
#define LT(layer, kc)  (TYPE_LT | (((layer) & 0xF) << 8) | ((kc) & 0xFF))
#define MT(mod_idx, kc) (TYPE_MT | (((mod_idx) & 0xF) << 8) | ((kc) & 0xFF))

// AutoShift key
#define AS(kc) (TYPE_SPECIAL | (0x0 << 8) | (kc))

// Leader key
#define LEADER (TYPE_SPECIAL | (0x1 << 8) | 0x00)

// Shift + Key
#define S(kc) (TYPE_MOD_KEY | (0x1 << 8) | (kc))

// Bootloader
#define BOOT (TYPE_SYSTEM | 0x01)

#endif
