/* ----------------------------------------------------------------------------
 * controller specific exports
 *
 * Files for different keyboards are used by modifying a variable in the
 * Makefile
 * ----------------------------------------------------------------------------
 * ------------------------------------------------------------------------- */
#pragma once


#include "../lib/variable-include.h"
#define INCLUDE EXP_STR( ./MAKEFILE_KEYBOARD/controller.h )
#include INCLUDE

