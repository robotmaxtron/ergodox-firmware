/* ----------------------------------------------------------------------------
 * USB Keyboard Key Codes : Tap-Hold / Dual-Role
 * ----------------------------------------------------------------------------
 * ------------------------------------------------------------------------- */


#ifndef USB_USAGE_PAGE_KEYBOARD_TAP_HOLD_h
	#define USB_USAGE_PAGE_KEYBOARD_TAP_HOLD_h

	#ifndef KB_USE_16BIT_KEYCODES
		#define KB_USE_16BIT_KEYCODES 1
	#endif

	// Layer-Tap (LT): 0x1YXX
	//   Activates Layer Y when held, sends Keycode XX when tapped
	#define LT(layer, kc)  (0x1000 | (((layer) & 0xF) << 8) | ((kc) & 0xFF))

	// Mod-Tap (MT): 0x2YXX
	//   Activates Modifier Y when held, sends Keycode XX when tapped
	//   Y is an index into a modifier table (see special.c)
	#define MT(mod_idx, kc) (0x2000 | (((mod_idx) & 0xF) << 8) | ((kc) & 0xFF))

	// Layer-To (TO): 0x30XX
	//   Deactivates all other layers and activates Layer XX
	#define TO(layer) (0x3000 | ((layer) & 0xFF))

	// Layer-Momentary (MO): 0x31XX
	//   Activates Layer XX when held, deactivates on release
	#define MO(layer) (0x3100 | ((layer) & 0xFF))

	// One-Shot Layer (OSL): 0x32XX
	//   Activates Layer XX until the next keypress or timeout
	#define OSL(layer) (0x3200 | ((layer) & 0xFF))

	// Tap-Toggle (TT): 0x33XX
	//   Momentary when held, toggle when tapped twice
	#define TT(layer) (0x3300 | ((layer) & 0xFF))

	// Leader Key (LEADER): 0x4100
	#define LEADER (0x4100)

#endif
