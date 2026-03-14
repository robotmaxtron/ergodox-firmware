# src/lib/key-functions

These functions may do... pretty much anything rational that they like.  If they
want keycodes to be sent to the host in an aggregate report, they're responsible
for modifying the appropriate report variables.

-------------------------------------------------------------------------------



### Key Functions Technical Reference

This document provides a detailed technical explanation of the key functions and their aliases used in the ErgoDox firmware.

#### Core Concepts

The firmware uses a **Layer Stack** to manage keyboard behavior. Each key press is evaluated against the topmost layer. 
If a key is marked as **transparent** (`ktrans`), the stack is traversed downwards until a non-transparent key is found.

#### Common Aliases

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
| `sshprre` | `kbfun_shift_press_release` | Sends `Shift` + `[Key]` on press. |
| `s2kcap` | `kbfun_2_keys_capslock_...`| Holding two specific keys toggles CapsLock. |
| `slpunum` | `kbfun_layer_push_numpad` | Pushes numpad layer and toggles NumLock. |
| `slponum` | `kbfun_layer_pop_numpad` | Pops numpad layer and toggles NumLock. |
| `mprrel` | `kbfun_mediakey_press_...` | Sends media keys (Play, Vol Up, etc.). |
| `ktaphold`| `kbfun_tap_hold` | Act as modifier when held, key when tapped. |
| `dbtldr` | `kbfun_jump_to_bootloader` | Jumps to the ATmega32U4 bootloader. |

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
Allows a single key to perform two different actions based on whether it is tapped or held.
*   **On Press:** Records the current `main_ticks` and sends the "Hold" keycode (typically a modifier like `LeftControl`).
*   **On Release:** Calculates the elapsed time since the press.
    *   If `elapsed < TAP_HOLD_TIMEOUT` (default 200ms), it releases the "Hold" key and sends a quick tap of the "Tap" keycode (e.g., `Escape`).
    *   If `elapsed >= TAP_HOLD_TIMEOUT`, it simply releases the "Hold" key.

---

#### Implementation Details

Key functions are defined as `void_funptr_t` and are stored in PROGMEM (Flash memory) alongside the keycode matrices. The main execution loop in `main.c` calls `main_exec_key()`, which retrieves the function pointer for the current row/column and executes it.

The firmware maintains a global `main_ticks` counter (incremented by `MAKEFILE_DEBOUNCE_TIME` each loop) to support time-sensitive features like `ktaphold`.

*   **Source Files:** `src/lib/key-functions/public/*.c`
*   **Header Files:** `src/lib/key-functions/public.h`, `src/lib/key-functions/private.h`
