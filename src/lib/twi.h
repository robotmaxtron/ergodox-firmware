/* ----------------------------------------------------------------------------
 * TWI (I2C) : exports
 *
 * Code specific to different development boards is used by modifying a
 * variable in the makefile.
 * ----------------------------------------------------------------------------
 * ------------------------------------------------------------------------- */
#pragma once


#include "../lib/variable-include.h"

#ifdef UNIT_TESTING
    #include "./twi/itsybitsy_32u4.h"
#else
    #define INCLUDE EXP_STR( ./twi/MAKEFILE_BOARD.h )
    #include INCLUDE
#endif

