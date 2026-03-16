# src/lib/key-functions

These functions may do... pretty much anything rational that they like.  If they
want keycodes to be sent to the host in an aggregate report, they're responsible
for modifying the appropriate report variables.

-------------------------------------------------------------------------------



### Key Functions Technical Reference

This document provides a detailed technical explanation of the key functions and their aliases used in the ErgoDox firmware.

#### Core Concepts

The firmware uses a **Layer Stack** to manage keyboard behavior. Each key press is evaluated against the topmost layer. 

The layout is defined using a **Unified 16-bit Keycode Map**. Each 16-bit entry encodes both the action type and its parameters (keycode, layer index, etc.). This replaces the legacy three-matrix system, reducing memory overhead and simplifying configuration.

#### Unified 16-bit Keycodes

The 16-bit keycode format uses the upper 4 bits for the `TYPE` and the lower 12 bits for parameters.

| Macro | Type Code | Description |
| :--- | :--- | :--- |
| `K(kc)` | `0x0000` | Standard key press/release (`kprrel`). |
| `TRANS` | `0x1000` | Transparent pass-through (`ktrans`). |
| `LP(layer)` | `0x2000` | Momentary layer push (`lpush`). |
| `LP_TOP` | `0x3000` | Pop the top layer from the stack (`lpop`). |
| `TG(kc)` | `0x4000` | Toggle key state (`ktog`). |
| `AS(kc)` | `0x5000` | AutoShift key (`kautosh`). |
| `S(kc)` | `0x6000` | Shift + Key combo (`sshprre`). |
| `BOOT` | `0x7000` | Jump to bootloader (`dbtldr`). |

#### Common Aliases (Legacy)

These aliases are frequently used in layout files (e.g., `qwerty-kinesis-mod.c`) to simplify the matrix definition.

| Alias | Internal Function | Description |
| :--- | :--- | :--- |
| `kprrel` | `kbfun_press_release` | Standard key press and release. |
| `ktrans` | `kbfun_transparent` | Pass-through to the layer below. |
| `ktog` | `kbfun_toggle` | Toggles the key state (useful for CapsLock). |
| `lpush1-10`| `kbfun_layer_push_1-10` | Momentarily pushes a layer onto the stack. |
| `lpop1-10` | `kbfun_layer_pop_1-10` | Removes a specific layer from the stack. |
| `ltog1-10` | `kbfun_layer_toggle_1-10` | Toggles a layer on or off. |
| `lsticky1-10`| `kbfun_layer_sticky_1-10` | Advanced 3-state sticky layer logic. |
| `lto1-10`    | `kbfun_layer_to_1-10`     | Deactivates other layers and switches to Layer N. |
| `lmo1-10`    | `kbfun_layer_momentary_1-10`| Activates Layer N while held. |
| `sshprre` | `kbfun_shift_press_release` | Sends `Shift` + `[Key]` on press. |
| `s2kcap` | `kbfun_2_keys_capslock_...`| Holding two specific keys toggles CapsLock. |
| `slpunum` | `kbfun_layer_push_numpad` | Pushes numpad layer and toggles NumLock. |
| `slponum` | `kbfun_layer_pop_numpad` | Pops numpad layer and toggles NumLock. |
| `mprrel` | `kbfun_mediakey_press_...` | Sends media keys (Play, Vol Up, etc.). |
| `ktaphold`| `kbfun_tap_hold` | Act as modifier/layer when held, key when tapped (`LT`, `MT`). |
| `kmouse`   | `kbfun_mouse_move/button` | Integrated mouse cursor and button control. |
| `kautosh`  | `kbfun_autoshift`         | Tapping sends key; holding sends shifted key. |
| `klact`    | `kbfun_layer_action`      | Handles 16-bit layer actions (`TO`, `MO`, `OSL`). |
| `kleader`  | `kbfun_leader`            | Triggers a timed sequence of keys to execute a macro. |
| `dbtldr`  | `kbfun_jump_to_bootloader` | Jumps to the ATmega32U4 bootloader. |

---

#### Advanced Function Logic

##### 1. Sticky Layers (`lsticky`)
The `lsticky` functions implement a sophisticated state machine that allows for "One-Shot" or "Locked" layer behavior.

*   **State: Off**
    *   **On Press:** Layer is pushed in `eStickyOnceDown` state.
*   **State: One Time Down** (Key is held)
    *   **On Release:** If another non-transparent key was pressed while this key was held, the layer is **popped** (standard momentary behavior).
    *   **On Release:** If *no* other key was pressed, the layer transitions to `eStickyOnceUp` (One-Shot mode).
*   **State: One Time Up** (One-Shot mode)
    *   **On Next Key:** Any non-transparent keypress will execute and then automatically **pop** the sticky layer.
    *   **On Press (of the same sticky key):** The layer transitions to `eStickyLock` (Locked mode).
*   **State: Locked**
    *   **On Press:** The layer is popped, returning to the **Off** state.

##### 2. Shift-Combo (`sshprre`)
This function is a convenience wrapper for symbols that usually require a shift key.
*   **On Press:** Sends a `LeftShift` press, then the mapped `[Key]` press.
*   **On Release:** Sends the `[Key]` release, then the `LeftShift` release.

##### 3. Two-Key CapsLock (`s2kcap`)
Designed for ergonomic shift-key usage. If you assign this to both your physical shift keys:
*   Holding one shift key acts as a normal shift.
*   While holding one shift, tapping the *other* shift key will toggle `CapsLock` without sending redundant shift signals to the OS.

##### 4. Numpad Sync (`slpunum` / `slponum`)
Synchronizes the physical numpad layer with the OS `NumLock` state.
*   `slpunum`: Pushes the specified layer and sends a `NumLock` tap to ensure the OS interprets numeric codes correctly.
*   `slponum`: Pops the layer and sends another `NumLock` tap to return the OS to standard behavior.

##### 5. Tap-Hold / Dual-Role Key (`ktaphold`)
Allows a single key to perform two different actions based on whether it is tapped or held. Supports Layer-Tap (`LT`) and Mod-Tap (`MT`) using 16-bit keycode bit-packing.

*   **On Press:** Records the current `main_ticks`. For `MT`, it immediately sends the "Hold" modifier. For `LT`, it pushes the target layer.
*   **On Release:** Calculates the elapsed time since the press.
    *   If `elapsed < TAP_HOLD_TIMEOUT` (default 200ms), it "taps" the base keycode (e.g., `Escape` or `Space`).
    *   If `elapsed >= TAP_HOLD_TIMEOUT`, it simply cleans up the "Hold" state (releases modifier or remains on layer if it was a momentary layer push).

##### 6. Mouse Keys (`kmouse`)
Provides native HID mouse support.
*   **Movement:** `kbfun_mouse_move` updates the mouse report with X/Y deltas.
*   **Buttons:** `kbfun_mouse_button` toggles mouse button states (Left, Right, Middle, etc.).
*   **Transmission:** Reports are sent periodically from the main loop via `usb_mouse_send()`.

##### 7. Advanced Layer Actions (`klact`)
Extends the layer system with 16-bit keycode support for common switching methods.
*   **Layer-To (`TO`)**: Clears the current layer stack and activates a specific layer.
*   **Layer-Momentary (`MO`)**: Temporarily activates a layer while the key is held.
*   **One-Shot Layer (`OSL`)**: Activates a layer for the next single keypress only.

##### 8. Leader Key (`kleader`)
Implements a sequence-based action system.
*   **Activation:** When the `LEADER` key is pressed, the firmware enters a "leader state" for a short duration (`LEADER_TIMEOUT`).
*   **Capture:** Subsequent key presses are intercepted and added to a sequence buffer.
*   **Execution:** If the captured sequence matches a pre-defined sequence (e.g., `Leader + F + W`), the corresponding action (e.g., executing a macro) is triggered.
*   **Timeout:** If no match is found before the timeout, the leader state is cleared.

##### 9. Auto-Shift (`kautosh`)
Sends the shifted version of a key if it is held for longer than a specified duration.
*   **On Press:** Records the current `main_ticks`.
*   **On Release:** Calculates the elapsed time since the press.
    *   If `elapsed < AUTO_SHIFT_TIMEOUT` (default 175ms), it sends a normal key press and release.
    *   If `elapsed >= AUTO_SHIFT_TIMEOUT`, it sends a `LeftShift` press, then the key press, followed by the key release and `LeftShift` release.
*   **Customization:** The timeout can be adjusted by redefining `AUTO_SHIFT_TIMEOUT` in the keyboard's `matrix.h` or layout configuration.

---

#### Implementation Details

Key functions are defined as `void_funptr_t` and are stored in PROGMEM (Flash memory) alongside the keycode matrices. The main execution loop in `main.c` calls `main_exec_key()`, which retrieves the function pointer for the current row/column and executes it.

The firmware maintains a global `main_ticks` counter (incremented by `MAKEFILE_DEBOUNCE_TIME` each loop) to support time-sensitive features like `ktaphold`.

*   **Source Files:** `src/lib/key-functions/public/*.c`
*   **Header Files:** `src/lib/key-functions/public.h`, `src/lib/key-functions/private.h`
