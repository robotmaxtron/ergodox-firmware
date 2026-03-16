### Testing Strategy for ErgoDox Firmware

This document outlines the strategy for unit and functional testing of the firmware using a native host-based execution model.

#### 1. Framework Selection
- **Unit Testing:** [Unity](https://github.com/ThrowTheSwitch/Unity) (Lightweight, C-native, embedded-focused).
- **Mocking:** [FFF (Fake Function Framework)](https://github.com/meekrosoft/fff) (Header-only, no dependencies, easy to mock C functions).

#### 2. Strategy: Native Host Execution
To avoid the overhead of hardware simulators and to enable fast CI feedback, tests are compiled for the host architecture (e.g., x86_64 or arm64) using `gcc` or `clang`.

**Key Components:**
- **Hardware Abstraction Layer (HAL) Mocks:** A set of mock headers (located in `tests/mocks/`) that replace AVR-specific headers like `<avr/io.h>` and `<util/delay.h>`.
- **Logic Decoupling:** Core logic is extracted from hardware-dependent loops. For example, the `main()` loop in `src/main.c` has been refactored to call `main_task()`, which contains the testable logic.
- **Symbol Renaming:** To avoid conflicts between the test runner's `main()` and the firmware's `main()`, the firmware symbols are optionally renamed or wrapped during test compilation.

#### 3. Project Structure
```text
ergodox-firmware/
├── src/                # Firmware source
├── tests/
│   ├── framework/      # Unity and FFF source files
│   ├── mocks/          # Mock AVR/Hardware headers
│   │   ├── avr/io.h
│   │   └── util/delay.h
│   ├── unit/           # Unit tests (per-module)
│   └── Makefile        # Test-specific build system
```

#### 4. Execution Workflow
1. **Mocking:** FFF is used to create "fakes" for functions like `kb_update_matrix()` or `usb_keyboard_send()`.
2. **Setup:** `setUp()` resets all fakes and initializes the virtual state (e.g., clear the key matrix).
3. **Execution:** The function under test (e.g., `main_task()`) is called.
4. **Verification:** Unity assertions verify that the correct mocks were called with the expected arguments (e.g., "Was the USB report sent when a key was pressed?").

#### 5. Simulation-Based Testing (Functional)
While unit tests verify individual functions, simulation tests the entire firmware's lifecycle (initialization, 
scanning, and execution) using the `avr8js` engine.

- **Objective**: Verify hardware-level interactions like I2C (MCP23018) and real-time timing (debouncing).
- **Target**: The `simulation` target in the `src/Makefile`.
- **Environment**: Node.js and `avr8js` in the `tests/simulation/` directory.

See [Simulation vs. Hardware](simulation-vs-hardware.md) for more details.

#### 6. CI and Local Execution
Tests can be run locally using the provided Makefile. This allows for fast feedback during development without relying 
on external CI services.

To run all tests:
```bash
make -C tests run_tests
```

This will:
1. Compile each test file in `tests/unit/`.
2. Link them with the Unity framework and mocks.
3. Execute the resulting binaries and report the results.

#### 6. Benefits
- **Fast Feedback:** Tests run in milliseconds.
- **Hardware Independence:** Debug logic (like debouncing or layer switching) without physical hardware.
- **Regression Safety:** Ensure new optimizations (like Eager Debouncing) don't break existing key-processing logic.
