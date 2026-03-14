/* ----------------------------------------------------------------------------
 * Macros to help with conditional includes
 * ----------------------------------------------------------------------------
 * ------------------------------------------------------------------------- */
#pragma once


#undef  INCLUDE
#define  STR(s)  #s          // stringify
#define  EXP_STR(s)  STR(s)  // expand -> stringify

