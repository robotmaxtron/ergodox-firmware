### ErgoDox Firmware Development Roadmap

This document outlines the features and technical improvements for this "pure C" ErgoDox firmware. It combines planned enhancements with their technical implementation details.

---

#### 1. Recent Feature Additions (Changelog)

*   **Global Deferred Debouncing**: Implemented `sym_defer_g` to provide a high-reliability, low-memory (2-byte) debouncing option for RAM-constrained builds.
*   **Asymmetric Debouncing**: Implemented `asym_eager_defer_pk` (Eager Press, Deferred Release) to prevent key chatter while maintaining low latency.
*   **Tap-Hold / Dual-Role Keys**: Added 16-bit keycode support (`LT`, `MT` macros) for multifunctional keys.
*   **Mouse Keys**: Integrated Mouse HID support for cursor and button control from keyboard layers.
*   **I2C/TWI Error Recovery**: Implemented robust timeouts, manual SCL bit-banging, and automatic MCP23018 reset logic to handle bus failures gracefully.
*   **Advanced Layer Switching**: Added `TO(layer)`, `MO(layer)`, and `OSL(layer)` functionality via 16-bit keycode support and new `kbfun_layer_*` functions.
*   **Leader Key**: Implemented timed sequence-based action triggering with support for multi-key sequences and macro execution.
*   **C-Based Build Scripts**: Transitioned the build scripts (`gen-ui-info`, `gen-layout`) from Go to C to reduce dependencies and improve build performance.
*   **Unit & Functional Testing Infrastructure**: Fixed and expanded the testing suite, including unit tests for debounce and MCP23018, and a functional simulation environment for matrix scanning.
*   **Auto-Shift**: Added functionality to send the shifted version of a key when it is held longer than `AUTO_SHIFT_TIMEOUT` (default 175ms), while sending the normal key on a quick tap.
*   **Unified Data-Driven Layout & Performance**: Consolidated the previously separate `_kb_layout`, `_kb_layout_press`, and `_kb_layout_release` matrices into a single 16-bit encoded layout map. This reduces Flash consumption, simplifies layout definitions, and provides a **66% reduction** in matrix lookup complexity, resulting in faster and more stable scan rates.
*   **TT (Tap-Toggle) Support**: Implemented `TT(layer)` through the unified 16-bit keycode encoding. Supports momentary layer switches on hold and permanent toggle on double-tap (configurable timing).
*   **RAM Optimization**: Optimized `Auto-Shift` and `Layer-Action` RAM usage. Reduced `Auto-Shift` overhead from 168 bytes to 6 bytes by implementing a single-key tracker.
*   **Unified 16-bit Keycode Schema (v2)**: Redesigned the 16-bit encoding to eliminate collisions between legacy `TRANS`/`LAYER_PUSH` and new `LT`/`MT` features. Dispatched all 16-bit types (`LT`, `MT`, `TO`, `MO`, `OSL`, `TT`, `AS`, `LEADER`, `S(kc)`, `TRANS`, `BOOT`) through a central `main_exec_key` switch.
*   **Fixed-Point Math & RAM Optimization**: Replaced floating-point math with efficient integer and fixed-point (Q8.8) arithmetic for LED brightness scaling and mouse movement acceleration. Optimized the per-key debouncing timers to use 16-bit values, achieving a **50% reduction** in debouncing RAM footprint. This ensures stable loop timing and frees up memory on the ATmega32U4.

---

#### 2. Planned Firmware Features

*   **Dynamic Layer Allocation:** Move from fixed compile-time layers to a system that can push/pop arbitrary layers from EEPROM.
*   **Noise-Adaptive Filtering:** Advanced digital filtering for extremely noisy environments or low-quality switches.

---

#### 3. Technical & UI Improvements

*   **On-the-fly Mapping:** Allow users to remap keys via USB without re-flashing the firmware.
