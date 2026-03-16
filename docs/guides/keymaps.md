# Create a New Keymap

*   **Files to reference:**
    *   **Keycode macros:** See the file [src/lib/usb/usage-page/keyboard--short-names.h](../../src/lib/usb/usage-page/keyboard--short-names.h).
        *   See [keyboard.h](../../src/lib/usb/usage-page/keyboard.h) for the actual values, with references to the specification.
    *   **Keyboard functions:** See all files in the folder [src/lib/key-functions/public](../../src/lib/key-functions/public).
    *   **Template layout files:** See the layout source files in the folder [src/keyboard/ergodox/layout](../../src/keyboard/ergodox/layout)
        *   Templates: [qwerty-kinesis-mod.c](../../src/keyboard/ergodox/layout/qwerty-kinesis-mod.c) and [qwerty-kinesis-mod.h](../../src/keyboard/ergodox/layout/qwerty-kinesis-mod.h).
        *   Minimal example: [example-layout.c](../../src/keyboard/ergodox/layout/example-layout.c) and [example-layout.h](../../src/keyboard/ergodox/layout/example-layout.h).
        *   Multilingual example (EN/FR/DE): [multilingual.c](../../src/keyboard/ergodox/layout/multilingual.c) and [multilingual.h](../../src/keyboard/ergodox/layout/multilingual.h).
        *   You'll probably want to make a copy of each to use as a template.

*   **Build Configuration:**
    *   You will need to set the `LAYOUT` variable in [src/makefile-options](../../src/makefile-options) to the base name of your new layout files before you recompile. ('.h' files may be called what you wish, but '.c' files must all have the same prefix (i.e. "base name") or they won't be compiled).

*   **Keymap Structure:**
    *   Among other things, the '.h' layout file defines the macros that control the meaning of each of the LEDs on the keyboard (capslock, etc.). They may be changed freely (or removed to disable that LED).
    *   The '.c' layout file defines the values (keycode|value, press function, release function) assigned to each key, for each layer.
    *   If a "press" function is set to NULL for a given layer, nothing will be called when the key is pressed on that layer. Likewise for "release" functions. If both are set to `NULL`, nothing will happen when the key is pressed in either event, so it doesn't matter what the keycode|value is for that layer – but you should probably pick something like `0` and stick to it, just for clarity.
    *   The default number of layers is 10 (defined in [default--matrix-control.h](../../src/keyboard/ergodox/layout/default--matrix-control.h) - you can override it in the layout's '.h' file, if you like). You don't have to define all of them in the '.c' layout file, just the ones you want (C sets the uninitialized portions of the matrices to 0).
    *   Make sure that in layer-0 **nothing is transparent** (see [Architecture](../technical/architecture.md)). Behavior is undefined if this occurs (it'll probably cause an infinite loop - and you'll have to reset your keyboard (unplug it and plug it in again)).
    *   Be careful how you assign things. Pay **close attention** to the possible combinations of keypresses that could occur. It's perfectly possible, for example, to make a layout that can shift to layer 2 (or some layer that doesn't even exist) and can't shift back, or that fails to tell the host when keys are released.

### Macro Feature

The firmware supports macros that can execute a sequence of keycodes. 
1. Define your macro sequence in `_kb_macro_table` within `src/lib/key-functions/public/special.c`.
2. Use `KB_MACRO(n)` in your layout's `_kb_layout` matrix, where `n` is the index into the macro table.
3. Assign `&kbfun_macro` to the corresponding position in the `_kb_layout_press` matrix.

Note: Macros currently only trigger on key press.

-------------------------------------------------------------------------------

