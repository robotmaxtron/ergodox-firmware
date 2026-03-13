# [Firmware][ergodox-firmware] for the ErgoDox keyboard

The official website is [ergodox.io] (http://www.ergodox.io).  
Also see the [geekhack]
(http://geekhack.org/showthread.php?22780-Interest-Check-Custom-split-ergo-keyboard)


### Notes
* Oleg Kostyuk (cub-uanic) [ported the TMK firmware]
  (https://github.com/cub-uanic/tmk_keyboard)
  (written by "hasu") to the ErgoDox!


### Table of Contents
*generated with [DocToc](http://doctoc.herokuapp.com/)*

- [About This File](#about-this-file)
- [About This Project](#about-this-project)
	- [Downloading Binaries](#downloading-binaries)
	- [Compiling](#compiling)
	- [Issues and Feature Requests](#issues-and-feature-requests)
	- [Features (on the ErgoDox)](#features-on-the-ergodox)
- [About This Project (more technical)](#about-this-project-more-technical)
- [Dependencies (for building from source)](#dependencies-for-building-from-source)
- [HowTo](#howto)
	- [Load Firmware onto the Teensy](#load-firmware-onto-the-teensy)
	- [Change the Direction of the Diodes](#change-the-direction-of-the-diodes)
	- [Compile the Source Code](#compile-the-source-code)
	- [Create a New Keymap](#create-a-new-keymap)
	- [Add Code for a Different Type of Keyboard](#add-code-for-a-different-type-of-keyboard)


## About This Project

This project is meant to be usable firmware for the [ErgoDox keyboard](https://www.ergodox.io).

I've been keeping the project going and online, partly as continuing documentation and partly as an educational 
reference. Now that the Teensy 2.0 has been discontinued, I've taken a swing at modernizing the firmware to continue to 
provide an option for folks who still want to build something themselves. The firmware is now available for the 
[Adafruit ItsyBitsy 32u4 (5V 16 MHz)](https://www.adafruit.com/product/4062)

### Compiling
If you're just trying to compile, jump to the How-To: [Compile the Source Code]
(#compile-the-source-code) section.

### Issues and Feature Requests
Open issues, feature requests, and such are tracked [on GitHub]
(https://github.com/robotmaxtron/ergodox-firmware/issues).

### Features (on the ErgoDox)
* 6KRO (conforms to the USB boot specification)
* **Adafruit ItsyBitsy 32u4 (5V 16 MHz)** with MCP23018 I/O expander
* ~167 Hz scan rate (last time I measured it) (most of which is spent
  communicating via I&sup2;C)
* firmware level layers
* Modern AVR toolchain support (C17, LTO optimization, atomic operations)


## About This Project (more technical)

If you're looking to hack on the source or just feel like reading it:

* The [makefile] (./makefile) and [build-scripts] (./build-scripts) folder in
  the toplevel directory are for building a collection of files for easy
  distribution.  They are not guaranteed to work on non-Unix systems, and may
  be (read: are) more hackish than the stuff in [src] (./src).  They help me
  out though.
* [src/lib] (src/lib) is for generally useful stuff relating to the firmware,
  including third-party code (in [src/lib/pjrc] (src/lib/pjrc)). The TWI and
  USB libraries are in there, along with the files containing key press and
  release functions.
* [src/keyboard] (src/keyboard) is for keyboard-specific stuff.  All the chip
  initialization code is there, along with the layout files, the software
  matrix-to-hardware matrix mapping, and hardware-specific documentation.
* [src/main.c] (src/main.c) ties it all together and provides a few higher
  level functions that are useful in the key press and release functions.


A few concepts that might be different:

* The layer stack

  When activated, layers are pushed onto the top of a stack.  When deactivated,
  layers are popped out from wherever they are in the stack.  Layers may be
  active in the stack more than once.  When a keypress occurs, the top layer
  is used to determine what actions to take.

* Keypresses are functions

  Each time a key is pressed, the "press" function assigned to that key on the
  current layer is called.  When the key is released, the "release" function
  (from the same layer the key was on when it was pressed) is called.  These
  functions may do pretty much anything – from sending multiple different
  keypresses to the host, to changing the firmware state in some way, to
  activating a new layer.  They may also be "transparent," i.e., execute the
  function assigned to the key on the layer one down from the top layer
  (allowing for layers that are effectively "masks" over whatever layer was
  active before them).


## Dependencies (for building from source)

* **AVR Toolchain Requirements:**
  * AVR-GCC 9.5.0 or newer (tested with Homebrew AVR GCC 9.5.0)
  * AVR-libc 2.0.0 or newer (required for C11 support)
  * GNU Make

* I also assume that you are using [git] (http://git-scm.com/) (for `make
  clean`).



### Load Firmware onto the Controller
This firmware now supports the **Adafruit ItsyBitsy 32u4 (5V 16MHz)** board. 
The original Teensy 2.0 support is retained but not actively maintained.

#### For ItsyBitsy 32u4:

Before beginning, make sure:

* Your ItsyBitsy 32u4 is plugged into your computer via USB

* You have either:
  * The Arduino IDE with Adafruit board support installed, OR
  * `avrdude` command-line tool

To flash the firmware:

* Using Arduino IDE:
  * Select Tools → Board → "Adafruit ItsyBitsy 32u4 (5V 16MHz)"
  * Select Tools → Programmer → "AVRISP mkII"
  * Use Sketch → Upload Using Programmer (or hold Shift and click Upload)

* Using avrdude:
  ```bash
  avrdude -p atmega32u4 -c avr109 -P /dev/tty.usbmodem* -U flash:w:firmware.hex:i
  ```

* The bootloader can be activated by:
  * Double-pressing the reset button on the ItsyBitsy, OR
  * Using the keyboard shortcut (if already flashed with this firmware)


### Change the Direction of the Diodes
(intermediate)

That is, how to change whether the rows or the columns are being driven.  This can be done for each side of the keyboard independently.

* See [src/keyboard/ergodox/options.h] (src/keyboard/ergodox/options.h)

* After this, you'll need to recompile.  See the [About This Project]
  (#about-this-project) section above.


### Compile the Source Code
(brief notes)

Note: This relates to compiling in the [src] (src) directory.  The toplevel
build process (for generating the ui-info file and such) isn't really intended
to be portable; but you could probably get it working without *too* much
trouble if you're familiar with programming in a Unix environment.  I'd
suggest looking through the toplevel Makefile as a staring point if that's
your goal.

* Read the [Dependencies] (#dependencies-for-building-from-source) section.

* Take a quickish glance at the [About This Project (more technical)]
  (#about-this-project-more-technical) section.

* Navigate to the [src] (src) directory (*not* the toplevel directory) in a
  terminal, and type `make`.

* If everything worked, the '.hex' and '.eep' files will be in the [src] (src)
  directory (where you currently are).

**Modern Toolchain Improvements:**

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


### Create a New Keymap

* Files to reference:
    * Keycode macros: see the file
      [src/lib/usb/usage-page/keyboard--short-names.h]
      (src/lib/usb/usage-page/keyboard--short-names.h).
        * See [keyboard.h] (src/lib/usb/usage-page/keyboard.h) for the actual
          values, with references to the specification.
    * Keyboard functions: see all files in the folder
      [src/lib/key-functions/public] (src/lib/key-functions/public).
    * Template layout files: see the QWERTY keymap source files in the folder
      [src/keyboard/ergodox/layout] (src/keyboard/ergodox/layout)
        * Currently, [qwerty-kinesis-mod.c]
          (src/keyboard/ergodox/layout/qwerty-kinesis-mod.c) and
          [qwerty-kinesis-mod.h]
          (src/keyboard/ergodox/layout/qwerty-kinesis-mod.h)).
        * You'll probably want to make a copy of each to use as a template.

* You will need to set the `LAYOUT` variable in [src/makefile-options]
  (src/makefile-options) to the base name of your new layout files before you
  recompile.  ('.h' files may be called what you wish, but '.c' files must all
  have the same prefix (i.e. "base name") or they won't be compiled).

* Among other things, the '.h' layout file defines the macros that control the
  meaning of each of the LEDs on the keyboard (capslock, etc.).  They may be
  changed freely (or removed to disable that LED).

* The '.c' layout file defines the values (keycode|value, press function,
  release function) assigned to each key, for each layer.
    * If a "press" function is set to NULL for a given layer, nothing will be
      called when the key is pressed on that layer.  Likewise for "release"
      functions.  If both are set to `NULL`, nothing will happen when the key
      is pressed in either event, so it doesn't matter what the keycode|value
      is for that layer – but you should probably pick something like `0` and
      stick to it, just for clarity.
    * The default number of layers is 10 (defined in
      [default--matrix-control.h]
      (src/keyboard/ergodox/layout/default--matrix-control.h) - you can
      override it in the layout's '.h' file, if you like).  You don't have to
      define all of them in the '.c' layout file, just the ones you want (C
      sets the uninitialized portions of the matrices to 0).
    * Make sure that in layer-0 **nothing is transparent** (see [About this
      Project (more technical)] (#about-this-project-more-technical).  Behavior
      is undefined if this occurs (off the top of my head, it'll probably cause
      an infinite loop - and you'll have to reset your keyboard (unplug it and
      plug it in again)).
    * Be careful how you assign things.  Pay **close attention** to the
      possible combinations of keypresses that could occur.  It's perfectly
      possible, for example, to make a layout that can shift to layer 2 (or
      some layer that doesn't even exist) and can't shift back, or that fails
      to tell the host when keys are released.  It's fairly unlikely that
      anything bad will happen if you mess up (though you could theoretically
      generate a sequence of keypresses that accidentally do very bad things on
      your machine), but it's important to have the possibility in mind.
      Please consider yourself warned :) .


### Add Code for a Different Type of Keyboard

* All the function prototypes and macro definitions required by the rest of the
  code should be in the following files (using the ergodox code as an example):
    * [controller.h] (src/keyboard/ergodox/controller.h)
    * [layout.h] (src/keyboard/ergodox/layout.h) (which in the ergodox code
      only exists to include 
      [layout/default--led-control.h]
      (src/keyboard/ergodox/layout/default--led-control.h) and
      [layout/default--matrix-control.h]
      (src/keyboard/ergodox/layout/default--matrix-control.h))
    * [matrix.h] (src/keyboard/ergodox/matrix.h)

* (In broad terms, you'll need to define functions that initialize and update
  the matrix, LED control macros, macros defining matrix dimensions, and
  keycode | key-lookup macros (or functions).)

* You will need to set the `KEYBOARD` variable in [src/makefile-options]
  (src/makefile-options) to the name of your new keyboard folder before you
  recompile.  You may also wish to change some of the other options in that
  file.

* The '.h' files listed above *must* exist, with those names, in the toplevel
  of your keyboard's directory (e.g. in `src/keyboard/new-keyboard-name`).
  They may include other '.h' files if you wish to put various definitions or
  prototypes in other places.  They will be included (with the help of some
  handy macros) in the corresponding files in [src/keyboard] (src/keyboard),
  which are in turn the files included by "main" and the keyboard functions.

* If you change the way things are included, be careful for circular includes.
  "main", the keyboard functions, and the keyboard code all need various
  parts of each other.

* Make sure to keep your eye on the `SRC` variable in [src/makefile]
  (src/makefile), to make sure all your '.c' files are getting compiled.


[ergodox-firmware]: https://github.com/robotmaxtron/ergodox-firmware
[ergodox keyboard]: https://www.ergodox.io

-------------------------------------------------------------------------------

Copyright &copy; 2012 Max Whittingham <max.whittingham@gmail.com>  
Released under The MIT License (MIT) (see "license.md")  
Project located at <https://github.com/robotmaxtron/ergodox-firmware>

