### Future TODO: Firmware Features

This document tracks common ErgoDox/QMK features that are currently missing from this "pure C" firmware implementation 
and identifies potential areas for future enhancement.

#### Priority Features (Common GitHub Patterns)

*   **Tap-Hold / Dual-Role Keys:**
    *   *Description:* Act as a modifier when held and as a regular key when tapped.
    *   *Status:* **Partially Implemented**. A basic tick-based system (`main_ticks`) and a proof-of-concept `kbfun_tap_hold` function have been added. Needs a more robust way to define dual-role keycodes in the layout files.
*   **Macros:**
    *   *Description:* Send a sequence of keys with a single press.
    *   *Status:* Not implemented. Needs a system to define and execute arbitrary keycode sequences.
*   **Leader Key:**
    *   *Description:* Press a "Leader" key followed by a sequence of other keys to trigger a specific action or macro.
    *   *Status:* Not implemented.
*   **Auto-Shift:**
    *   *Description:* Tapping a key sends the normal character; holding it for slightly longer sends the shifted version.
    *   *Status:* Not implemented.
*   **Combos (Chording):**
    *   *Description:* Pressing multiple keys simultaneously to trigger a unique action.
    *   *Status:* Not implemented.

#### Technical Improvements

*   **Dynamic Layer Allocation:** Currently, layers are fixed at compile-time. A system to dynamically push/pop arbitrary layers from EEPROM would increase flexibility.
*   **Advanced Debouncing Algorithms:** Explore more sophisticated debouncing (e.g., eager debouncing) to further reduce latency while maintaining signal integrity.
*   **USB NKRO (N-Key Rollover):**
    *   *Status:* **Implemented**. The firmware now supports full N-key rollover using a dual-report approach (6KRO for 
    BIOS compatibility, NKRO bitmap for OS usage). See [NKRO Implementation](technical/nkro-implementation.md) for technical details.

#### User Experience

*   **Web-Based Layout Configurator:** Create or adapt a tool to generate the `layout.c` and `layout.h` files without requiring manual C editing.
*   **On-the-fly Mapping:** Allow users to remap keys without re-flashing the firmware (requires significant architectural changes for EEPROM-based lookups).
