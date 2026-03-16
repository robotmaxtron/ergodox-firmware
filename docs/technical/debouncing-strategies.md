### Debouncing Strategies

This document evaluates different debouncing strategies for the ErgoDox firmware, focusing on the tradeoffs between 
latency, memory usage, and noise resistance on the ATmega32U4 microcontroller.

#### 1. Eager Debouncing (Per-Key)

The firmware currently uses **Eager Debouncing** (specifically `sym_eager_pk` in QMK terminology).

*   **Mechanism:** When a key state change is detected, it is reported immediately. Subsequent changes for that key are 
ignored for a "cooldown" period (`MAKEFILE_DEBOUNCE_TIME`).
*   **Latency:** **0ms** added latency. The key press is sent in the same scan it is detected.
*   **Memory (ATmega32U4):** Reduced. Uses 168 bytes of RAM (84 keys * 2 bytes for `uint16_t` timer). Previous 
`uint32_t` implementation used 336 bytes.
*   **Pros:** Lowest possible input lag.
*   **Cons:** Not noise-resistant. Electrical noise or interference can cause "phantom" key presses to be registered 
immediately.

#### 2. Deferred Debouncing

In **Deferred Debouncing**, the firmware waits for the signal to be stable before reporting a change.

*   **Mechanism:** A change is only reported if the key state remains consistent for the entire `DEBOUNCE_TIME`.
*   **Latency:** **+5ms** (or whatever the `DEBOUNCE_TIME` is set to).
*   **Memory:** 
    *   **Per-Key (`sym_defer_pk`):** Same as Eager (168 bytes).
    *   **Global (`sym_defer_g`):** Very low (4-8 bytes). Only one timer for the entire keyboard.
*   **Pros:** Highly resistant to noise. Prevents "chatter" (double-typing) very effectively.
*   **Cons:** Higher latency. Global deferred can also delay other keys if one key is noisy.

#### 3. Noise-Adaptive / Asymmetric Debouncing

This category includes more complex strategies that adapt to the nature of the bounce or use different rules for press 
and release.

*   **Asymmetric Eager/Deferred (`asym_eager_defer_pk`):**
    *   **Mechanism:** Eager on press (immediate), Deferred on release (waits for stability).
    *   **Pros:** Low latency for the initial press, while effectively preventing release bounce (chatter).
    *   **Cons:** Still susceptible to noise-induced presses.
*   **Noise-Adaptive (Filter-based):**
    *   **Mechanism:** Uses a "sliding window" or a counter to filter out high-frequency noise while still responding 
    quickly to intentional changes.
    *   **Pros:** Best balance of speed and reliability.
    *   **Cons:** Higher CPU overhead. Tracking stability over multiple scans requires more complex logic and 
    potentially more memory if high precision is needed.

#### Tradeoffs for ATmega32U4

| Strategy              | Value for `DEBOUNCE_STRATEGY` | Latency (Press) | Latency (Release) | RAM Usage | Noise Resistance |
|:----------------------|:------------------------------|:----------------|:------------------|:----------|:-----------------|
| **Symmetric Eager**   | `sym_eager_pk`                | 0ms             | 0ms               | 168B      | Low              |
| **Asym. Eager/Defer** | `asym_eager_defer_pk`         | 0ms             | 5ms               | 168B      | Moderate         |
| **Global Deferred**   | `sym_defer_g`                 | 5ms             | 5ms               | ~2B       | High             |

#### 4. Choosing the Right Strategy

The best strategy for you depends on your switches, your typing/gaming style, and your memory requirements.

| User Profile            | Recommended Strategy  | Reasoning                                                                                                          |
|:------------------------|:----------------------|:-------------------------------------------------------------------------------------------------------------------|
| **Gamer / Performance** | `sym_eager_pk`        | Lowest possible latency. Immediate response is critical for competitive gaming.                                    |
| **Standard Typist**     | `asym_eager_defer_pk` | Best "all-rounder." Responsive feel with protection against common "chatter" (double-typing) on key release.       |
| **Noisy/Old Switches**  | `sym_defer_g`         | Most reliable for switches that are aging or prone to electrical noise. Prevents phantom presses more effectively. |
| **Memory Constrained**  | `sym_defer_g`         | Frees up ~166 bytes of RAM compared to per-key strategies. Useful if adding complex features to the firmware.      |

#### 5. Configuration

To change your debouncing strategy:

1.  Open `src/Makefile-options`.
2.  Locate the `DEBOUNCE_STRATEGY` variable.
3.  Set it to one of the following:
    *   `asym_eager_defer_pk` (**Default**)
    *   `sym_eager_pk`
    *   `sym_defer_g`
4.  (Optional) Adjust `DEBOUNCE_TIME` (default is 5ms). Higher values increase noise resistance but also increase 
latency for deferred strategies.
5.  Recompile and flash the firmware.
