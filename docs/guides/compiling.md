# Compiling the Source Code

This guide covers how to compile the ergodox-firmware from source.

## Dependencies

* **AVR Toolchain Requirements:**
  * AVR-GCC 9.5.0 or newer (tested with Homebrew AVR GCC 9.5.0)
  * AVR-libc 2.0.0 or newer (required for C11 support)
  * GNU Make

* I also assume that you are using [git] (http://git-scm.com/) (for `make clean`).

## How to Compile

Note: This relates to compiling in the [src](../../src) directory. The toplevel build process (for generating the ui-info file and such) isn't really intended to be portable.

1.  Navigate to the [src](../../src) directory (*not* the toplevel directory) in a terminal.
2.  Type `make`.
3.  If everything worked, the `.hex` and `.eep` files will be in the [src](../../src) directory.

### Modern Toolchain Improvements

This firmware has been modernized for the latest AVR toolchain and includes:

* **C17 standard** (`-std=gnu17`) - ISO C17/C18 with GNU extensions
* **Link-Time Optimization (LTO)** (`-flto`) for improved code size and performance
* **Enhanced warnings** including:
  * `-Wduplicated-cond` - duplicated conditions
  * `-Wlogical-op` - suspicious logical operations
  * `-Wnull-dereference` - null pointer dereferences
* **Atomic operations** using `<util/atomic.h>` for safer interrupt handling
* **Memory usage reporting** at link time
* **Version checking** - firmware requires AVR-libc 2.0.0 or newer

Build output now includes memory usage statistics showing flash and RAM consumption.

-------------------------------------------------------------------------------

