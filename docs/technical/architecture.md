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

### Keypresses are Functions

Each time a key is pressed, the "press" function assigned to that key on the current layer is called. When the key is released, the "release" function (from the same layer the key was on when it was pressed) is called.

These functions can:
*   Send multiple different keypresses to the host.
*   Change firmware state.
*   Activate/deactivate layers.
*   Be "transparent": execute the function assigned to the key on the layer one down from the top layer.

-------------------------------------------------------------------------------

