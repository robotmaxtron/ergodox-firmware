/* ----------------------------------------------------------------------------
 * controller specific exports
 *
 * Files for different keyboards are used by modifying a variable in the
 * Makefile
 * ----------------------------------------------------------------------------
 * Copyright (c) 2012 Max Whittingham <max.whittingham@gmail.com>
 * Released under The MIT License (MIT) (see "license.md")
 * Project located at <https://github.com/robotmaxtron/ergodox-firmware>
 * ------------------------------------------------------------------------- */
#pragma once


#include "../lib/variable-include.h"
#define INCLUDE EXP_STR( ./MAKEFILE_KEYBOARD/controller.h )
#include INCLUDE

