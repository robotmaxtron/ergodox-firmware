/* ----------------------------------------------------------------------------
 * ergoDOX layout : Example Layout (Minimal QWERTY)
 * ------------------------------------------------------------------------- */


#include <stdint.h>
#include <stddef.h>
#include <avr/pgmspace.h>
#include "../../../lib/data-types/misc.h"
#include "../../../lib/usb/usage-page/keyboard--short-names.h"
#include "unified.h"
#include "../../../lib/key-functions/public.h"
#include "../matrix.h"
#include "../layout.h"

// ----------------------------------------------------------------------------
// ----------------------------------------------------------------------------

const uint16_t PROGMEM _kb_layout[KB_LAYERS][KB_ROWS][KB_COLUMNS] = {

	KB_MATRIX_LAYER(  // layout: layer 0: default
// unused
0,
// left hand
    K(_equal),     K(_1),         K(_2),      K(_3),      K(_4),    K(_5), K(_esc),
    AS(_Q),        AS(_W),        AS(_E),     AS(_R),     AS(_T),   LP(1), 0,
    AS(_tab),      AS(_A),        AS(_S),     AS(_D),     AS(_F),   AS(_G),
    K(_shiftL),    AS(_Z),        AS(_X),     AS(_C),     AS(_V),   AS(_B), LP(1),
    K(_guiL),      K(_grave),     K(_backslash), K(_arrowL), K(_arrowR),
                                                 K(_ctrlL), K(_altL),
                                              0,      0, K(_home),
                                            K(_bs),   K(_del),  K(_end),
// right hand
        0, K(_6),      K(_7),      K(_8),      K(_9),         K(_0),     K(_dash),
    K(_bracketL), AS(_Y),      AS(_U),      AS(_I),      AS(_O),         AS(_P), K(_bracketR),
           AS(_H),      AS(_J),      AS(_K),      AS(_L), AS(_semicolon),    AS(_quote),
        LP(1), AS(_N),      AS(_M),  K(_comma), K(_period),     K(_slash),   K(_shiftR),
               K(_arrowL), K(_arrowD), K(_arrowU),    K(_arrowR),     K(_guiR),
 K(_altR), K(_ctrlR),
 K(_pageU),      0,      0,
 K(_pageD), K(_enter), K(_space) ),


	KB_MATRIX_LAYER(  // layout: layer 1: function and symbol keys
// unused
0,
// left hand
  BOOT,        K(_F1),        K(_F2),       K(_F3),       K(_F4),       K(_F5), K(_F11),
  TRANS,       S(_bracketL),  S(_bracketR), K(_bracketL), K(_bracketR),         0, LP_TOP,
  TRANS,       K(_semicolon), K(_slash),     K(_dash),     K(_0_kp), S(_semicolon),
  TRANS,       K(_6_kp),      K(_7_kp),     K(_8_kp),     K(_9_kp),    K(_equal),    0,
  TRANS,       TRANS,         TRANS,        TRANS,        TRANS,
                                                             TRANS,  TRANS,
                                                         TRANS,  TRANS,  TRANS,
                                                         TRANS,  TRANS,  TRANS,
// right hand
K(_F12),       K(_F6),    K(_F7),       K(_F8),       K(_F9),         K(_F10),   K(_power),
   TRANS,         0,      K(_dash),    S(_comma),   S(_period),          0, K(_volumeU),
     K(_backslash),  K(_1_kp),  S(_9),        S(_0),       S(_equal), K(_volumeD),
   0,        S(_8),  K(_2_kp),     K(_3_kp),     K(_4_kp),        K(_5_kp),    K(_mute),
                      TRANS,        TRANS,        TRANS,            TRANS,        TRANS,
  TRANS,  TRANS,
  TRANS,  TRANS,  TRANS,
  TRANS,  TRANS,  TRANS ),

};
