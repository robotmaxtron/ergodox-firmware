/* ----------------------------------------------------------------------------
 * ergoDOX : controller : Adafruit ItsyBitsy 32u4 specific exports : functions
 * ----------------------------------------------------------------------------
 * Copyright (c) 2012 Max Whittingham <max.whittingham@gmail.com>
 * Released under The MIT License (MIT) (see "license.md")
 * Project located at <https://github.com/robotmaxtron/ergodox-firmware>
 *
 * Board: Adafruit ItsyBitsy 32u4 - 5V 16MHz
 * Reference: https://github.com/adafruit/Adafruit-ItsyBitsy-32u4-PCB
 * ------------------------------------------------------------------------- */


#ifndef KEYBOARD__ERGODOX__CONTROLLER__ITSYBITSY_32U4__FUNCTIONS_h
	#define KEYBOARD__ERGODOX__CONTROLLER__ITSYBITSY_32U4__FUNCTIONS_h

	#include <stdbool.h>
	#include <stdint.h>
	#include "../matrix.h"

	// --------------------------------------------------------------------

	uint8_t itsybitsy_init(void);
	uint8_t itsybitsy_update_matrix( bool matrix[KB_ROWS][KB_COLUMNS] );

#endif

