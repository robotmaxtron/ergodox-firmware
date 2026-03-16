### Fixed-Point Arithmetic Optimizations

This document outlines the implementation of fixed-point arithmetic in the ErgoDox firmware to improve performance and reduce Flash consumption on the ATmega32U4 by avoiding floating-point libraries.

#### 1. LED Brightness Scaling (Implemented)
- **Location**: `src/keyboard/ergodox/controller/itsybitsy_32u4--led.h`, `src/Makefile-options`
- **Implementation**:
  - `LED_BRIGHTNESS` in `Makefile-options` is now an integer from 0 to 255 (Q0.8 fixed-point).
  - The `_kb_led_X_set_percent(n)` macro directly assigns this value to the 8-bit `OCR1x` registers.
  - Initial low-power brightness is calculated using integer division (`MAKEFILE_LED_BRIGHTNESS / 16`).
- **Benefit**: Zero floating-point overhead during initialization or potential runtime changes.

#### 2. Mouse Movement Acceleration (Implemented)
- **Location**: `src/lib/key-functions/public/mouse.c`
- **Implementation**:
  - Uses **Q8.8 fixed-point** arithmetic for speed calculation and position accumulation.
  - **Acceleration Curve**: Speed starts at `MOUSE_ACCEL_BASE_SPEED` (2 px/tick) and increases by `MOUSE_ACCEL_STEP` every tick after `MOUSE_ACCEL_THRESHOLD` (20 ticks), up to `MOUSE_ACCEL_MAX_SPEED` (12 px/tick).
  - **Sub-pixel accumulation**: A fractional accumulator allows for very smooth movement at low speeds and precise control, as deltas smaller than 1 pixel can be accumulated over multiple 1ms loop iterations.
- **Benefit**: Smooth, human-friendly mouse acceleration without the need for `pow()` or `float` multiplication in the performance-critical main loop.

#### 3. RAM-Optimized Debouncing (Implemented)
- **Location**: `src/main.c`, `src/main.h`, `tests/unit/test_debounce.c`
- **Status**: Completed; Per-key timers and global `main_ticks` converted from `uint32_t` to `uint16_t`.
- **Implementation**:
  - Halves the RAM footprint of the debouncing system (from 336 bytes to 168 bytes for the 84-key matrix).
  - Uses unsigned subtraction `(uint16_t)(main_ticks - timer)` for wrap-around safe interval calculation.
  - Supports continuous operation for up to ~65 seconds between overflows (assuming 1ms tick rate), providing more than enough overhead for any reasonable debounce timeout.
- **Future Improvements**:
  - **Asymmetric Eager/Defer**: Implement as an optional feature to provide immediate press response while deferred release prevents chatter.
  - **Confidence-based Filtering**: Use `Q0.8` fixed-point "confidence" values for noise-heavy environments.

#### 4. Performance Impact
- **Keyboard Loop Time**: The main loop runs at ~1ms (1000Hz).
- **Optimization Results**: By using fixed-point math, we maintain this high scan rate while adding features that would otherwise require hundreds of extra CPU cycles per iteration if implemented with floating-point.
