/* ----------------------------------------------------------------------------
 * ergoDOX : controller specific code
 * ----------------------------------------------------------------------------
 * Copyright (c) 2012 Max Whittingham <max.whittingham@gmail.com>
 * Released under The MIT License (MIT) (see "license.md")
 * Project located at <https://github.com/robotmaxtron/ergodox-firmware>
 * ------------------------------------------------------------------------- */


#include <stdbool.h>
#include <stdint.h>
#include "./matrix.h"
#include "./controller/mcp23018--functions.h"
#include "./controller/itsybitsy_32u4--functions.h"

// ----------------------------------------------------------------------------

/* returns
 * - success: 0
 * - error: number of the function that failed
 */
uint8_t kb_init(void) {
	if (itsybitsy_init())    // must be first
		return 1;
	if (mcp23018_init())     // must be second
		return 2;

	return 0;  // success
}

/* returns
 * - success: 0
 * - error: number of the function that failed
 */
uint8_t kb_update_matrix(bool matrix[KB_ROWS][KB_COLUMNS]) {
	if (itsybitsy_update_matrix(matrix))
		return 1;
	if (mcp23018_update_matrix(matrix))
		return 2;

	return 0;  // success
}

