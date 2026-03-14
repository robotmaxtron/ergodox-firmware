#ifndef MULTILINGUAL_LAYOUT_h
#define MULTILINGUAL_LAYOUT_h

#include "../matrix.h"
#include "../layout.h"

// Number of layers in this layout
#define KB_LAYERS 3

// Layout matrix for each layer
extern const uint8_t _kb_layout[KB_LAYERS][KB_ROWS][KB_COLUMNS];

// Function pointers for key press and release
extern const void_funptr_t _kb_layout_press[KB_LAYERS][KB_ROWS][KB_COLUMNS];
extern const void_funptr_t _kb_layout_release[KB_LAYERS][KB_ROWS][KB_COLUMNS];

#endif
