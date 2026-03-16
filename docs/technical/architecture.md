# Firmware Architecture

This document provides a technical overview of how the ergodox-firmware is structured and its core concepts.

## Project Structure

If you're looking to hack on the source or just feel like reading it:

*   **[makefile](../../makefile) and [build-scripts](../../build-scripts):** The toplevel directory contains scripts for building a collection of files for distribution. They are primarily for Unix-like systems.
*   **[src/lib](../../src/lib):** Generally useful firmware utilities and third-party code.
    *   **[src/lib/pjrc](../../src/lib/pjrc):** USB stack from PJRC.
    *   **TWI and USB libraries** are also located here.
    *   **Key press and release functions** are defined in this directory.
*   **[src/keyboard](../../src/keyboard):** Keyboard-specific implementation.
    *   Chip initialization code.
    *   Layout files.
    *   Software matrix-to-hardware matrix mapping.
*   **[src/main.c](../../src/main.c):** The main entry point that ties all components together and provides high-level functions used by key press/release functions.

## Core Concepts

### The Layer Stack

When activated, layers are pushed onto the top of a stack. When deactivated, layers are popped out from wherever they are in the stack. Layers may be active in the stack more than once. When a keypress occurs, the top layer is used to determine what actions to take.

### Unified Keycode Architecture

Keypresses are no longer defined across multiple matrices. Instead, the firmware uses a **16-bit unified keycode 
architecture**. Each key on each layer is assigned a single 16-bit value that encodes both the keycode and its associated 
action (e.g., standard key, layer tap, modifier tap, macro).

The `main_exec_key` function in `src/main.c` is the central dispatcher that decodes these values and executes the 
appropriate logic. This system:
*   Reduces Flash storage by **66%** for layouts.
*   Simplifies layout definitions.
*   Improves scan performance by reducing Flash lookups (single `pgm_read_word`).

### Keypresses are Functions

Each time a key is pressed, the "press" behavior encoded in its 16-bit keycode is executed. For standard keys, this 
typically involves sending a HID report. For advanced keys like `LT(layer, kc)`, it involves tracking timing to 
determine if it should be a momentary layer switch (hold) or a keypress (tap).

When a key is released, the "release" behavior (associated with the same key and layer active during the initial press) 
is executed to clean up state (e.g., release the HID key, pop the layer).

-------------------------------------------------------------------------------

