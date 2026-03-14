# Adding Support for a New Keyboard

*   **Function Prototypes and Macros:** All the required functions and macros should be modeled after existing keyboards (e.g., `ergodox`):
    *   `controller.h` (e.g. [src/keyboard/ergodox/controller.h](../../src/keyboard/ergodox/controller.h))
    *   `layout.h` (e.g. [src/keyboard/ergodox/layout.h](../../src/keyboard/ergodox/layout.h))
    *   `matrix.h` (e.g. [src/keyboard/ergodox/matrix.h](../../src/keyboard/ergodox/matrix.h))

*   **Required Definitions:** You'll need to define:
    *   Functions that initialize and update the matrix.
    *   LED control macros.
    *   Macros defining matrix dimensions.
    *   Keycode | key-lookup macros (or functions).

*   **Build Configuration:**
    *   Set the `KEYBOARD` variable in [src/makefile-options](../../src/makefile-options) to the name of your new keyboard folder.

*   **Directory Structure:**
    *   The `.h` files listed above *must* exist in the toplevel of your keyboard's directory (e.g., `src/keyboard/new-keyboard-name`).
    *   Ensure all your `.c` files are added to the `SRC` variable in the makefile or follow the wildcard patterns.

-------------------------------------------------------------------------------

