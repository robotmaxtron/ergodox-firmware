### AVR-Specific Optimizations and C-Equivalents

This document describes the AVR-specific instructions and optimizations used in the ErgoDox firmware, along with their C-equivalent implementations for cross-platform compatibility and maintainability.

#### 1. Low-Level I/O and Register Access

The AVR architecture uses Memory-Mapped I/O (MMIO) but also provides specific instructions for bit manipulation in I/O registers.

| AVR Instruction | Description               | C Implementation / Macro  | Hardware Register / Usage |
|:---------------:|:--------------------------|:--------------------------|:--------------------------|
|      `SBI`      | Set Bit in I/O Register   | `REG \|= (1 << BIT)`      | `DDRB`, `PORTC`, etc.     |
|      `CBI`      | Clear Bit in I/O Register | `REG &= ~(1 << BIT)`      | `DDRB`, `PORTC`, etc.     |
|  `IN` / `OUT`   | Read/Write I/O Register   | `val = REG` / `REG = val` | `PINF`, `PORTD`, etc.     |

**Optimization:** `avr-gcc` automatically translates bitwise operations on I/O registers into `SBI` and `CBI` instructions if the register address is within the reachable range (0x00 to 0x1F).

#### 2. Flash Memory Access (Harvard Architecture)

The AVR is a Harvard architecture, meaning code (Flash) and data (RAM) reside in separate address spaces. Standard C pointers point to RAM. Accessing Flash requires special instructions.

| AVR Instruction | Description         | C-Equivalent (AVR Libc) | Implementation Detail   |
|:---------------:|:--------------------|:------------------------|:------------------------|
|      `LPM`      | Load Program Memory | `pgm_read_byte(addr)`   | Loads 8-bit from Flash  |
|   `LPM` (x2)    | Load Program Memory | `pgm_read_word(addr)`   | Loads 16-bit from Flash |

**Cross-Platform Note:** For non-AVR targets (like unit tests), these are usually mocked as standard memory dereferences since most modern architectures use a unified memory space.

```c
// Example of cross-platform abstraction in tests
#ifndef PROGMEM
    #define PROGMEM
    #define pgm_read_byte(addr) (*(const uint8_t *)(addr))
    #define pgm_read_word(addr) (*(const uint16_t *)(addr))
#endif
```

#### 3. Interrupt Handling

AVR uses an Interrupt Vector Table. In C, these are handled using the `ISR` macro.

| AVR Instruction | Description              | C Implementation       |
|:---------------:|:-------------------------|:-----------------------|
|      `SEI`      | Global Interrupt Enable  | `sei()`                |
|      `CLI`      | Global Interrupt Disable | `cli()`                |
|     `RETI`      | Return from Interrupt    | Handled by `ISR` macro |

**Usage in Firmware:**
- `ISR(USB_GEN_vect)`: Handles USB General interrupts (e.g., Start of Frame).
- `ISR(USB_COM_vect)`: Handles USB Communication interrupts (Endpoint 0).

#### 4. Arithmetic and Data Handling

While AVR is 8-bit, `avr-gcc` handles 16-bit and 32-bit types using register pairs.

- **16-bit Operations:** Uses `ADIW` (Add Immediate to Word) or sequences of 8-bit instructions like `ADC` (Add with 
Carry).
- **Multiplication:** Some AVRs (like ATmega32u4) have a hardware multiplier (`MUL` instruction). `avr-gcc` uses this 
automatically for the `*` operator.

#### 5. Bootloader Jump

Jumping to the bootloader requires a direct jump to a specific address in Flash.

| AVR Instruction | Description   | Pure C Implementation         |
|:---------------:|:--------------|:------------------------------|
|      `JMP`      | Absolute Jump | `((void (*)(void))0x3F00)()`  |

**Location:** `src/lib/key-functions/public/device.c`

**Optimization:** The firmware uses a function pointer cast to the bootloader's word address (`0x3F00` for ATmega32u4) 
to trigger a jump without using inline assembly.

#### 6. Performance Tips

- **Use `uint8_t` for loop counters:** 8-bit processors handle `uint8_t` much faster than `int` (which is 16-bit on 
AVR).
- **Avoid Floating Point:** AVR has no FPU. Operations like `* 0.1` are extremely slow and pull in large library 
functions. Use fixed-point arithmetic instead.
- **`static inline`:** Used extensively in `usb_keyboard.c` to reduce function call overhead in performance-critical 
USB code.
