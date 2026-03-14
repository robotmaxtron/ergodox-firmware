## Electronics Stuff

* [Resistor Color Codes]
  (https://www.allaboutcircuits.com/textbook/reference/chpt-2/resistor-color-codes/)
  : reference page on All About Circuits

    * see also [Resistor Standards and Codes]
      (https://eepower.com/resistor-guide/resistor-standards-and-codes/resistor-color-code/)
      (on <https://eepower.com/>)

* [Schematic Symbols]
  (https://www.circuitdiagram.co/electrical-schematic-symbols-cheat-sheet/)
  : cheat sheet with common component symbols

* [Vcc, Vdd, Vss, etc.]
  (https://www.fastturnpcbs.com/blog/vcc-vs-vdd-vs-vss)
  A neat discussion of the symbols and their origins (BJT vs. FET).

* [Very Basic Circuits]
  (https://web.archive.org/web/20190427142125/http://www.seattlerobotics.org/encoder/mar97/basics.html)
  : archived column by Kevin Ross for Encoder  
  Includes a short thing about pull-up resistors.

* [Powering Light Emitting Diodes (LEDs)]
  (http://omarshauntedtrail.com/Props/Prop%20Idea%20Files/Lighting/Lighting%20-%20LEDs/Light%20Emitting%20Diodes.pdf)  
  A good guide on the basics of LEDs and why you can't just plug them into a battery.

* [Notes on LEDs]
  (http://www.gizmology.net/LEDs.htm)  
  Talks about different types of LEDs, mentioning typical brightnesses,
  voltages, and other intersting stuff.

* [All About Circuits : Reference]
  (http://www.allaboutcircuits.com/vol_5/index.html)  
  Looks like a great collection of info; didn't get to read much of it.

* [Effects of Varying I2C Pull-Up Resistors]
  (https://forum.arduino.cc/t/pull-up-resistors-for-the-i2c-connection/127333)
  Discussion on the topic, including references to the original DSSCircuits article.
  The practical takeaway is that 4.7kΩ is a good value for 100kHz I&sup2;C, and 2.2kΩ is good
  for 400kHz.

    * see also [I2C Bus Pullup Resistor Calculation]
      (https://www.ti.com/lit/pdf/slva689)
      (on <https://www.ti.com/>)


## C Stuff

* [comp.lang.c Frequently Asked Questions]
  (http://c-faq.com/index.html)  
  Really good information, if they happen to address the question you have.

* [The C Preprocessor]
  (https://gcc.gnu.org/onlinedocs/gcc-2.95.3/cpp_1.html)
  (on <https://gcc.gnu.org/>)  
  One of my main references.

* [The GNU C Preprocessor]
  (http://tigcc.ticalc.org/doc/cpp.html)  
  A detailed guide from the TIGCC project.

* [C Library Reference]
  (http://www.cplusplus.com/reference/)
  (on <http://cplusplus.com>)

* [C Operators/Expressions]
  (http://www.lix.polytechnique.fr/~liberti/public/computing/prog/c/C/CONCEPT/expressions.html)
  (on <http://www.lix.polytechnique.fr/>)

* [Bitwise Operators in C and C++: A Tutorial]
  (https://www.cprogramming.com/tutorial/bitwise_operators.html)
  (on <https://cprogramming.com/>)

* [AVR Tutorials - \[TUT\] \[C\] Bit manipulation (AKA "Programming 101")]
  (https://www.avrfreaks.net/s/topic/a5C3l000000U5QKEA0/t034648)
  (on <https://www.avrfreaks.net/>)

* [In C++ is "const" after type ID acceptable?]
  (http://stackoverflow.com/questions/988069/in-c-is-const-after-type-id-acceptable)
  (on <http://stackoverflow.com/>)

* [Arrays and pointers in C]
  (http://www.ibiblio.org/pub/languages/fortran/append-c.html)
  (on <http://www.ibiblio.org/>)

* [how to use array of function pointers?]
  (http://stackoverflow.com/questions/252748/how-to-use-array-of-function-pointers)
  (on <http://stackoverflow.com/>)

* [The Function Pointer Tutorials]
  (http://www.newty.de/fpt/index.html)

* [C preprocessor and concatenation]
  (http://stackoverflow.com/questions/1489932/c-preprocessor-and-concatenation)
  (on <http://stackoverflow.com/>)

* [The New C: Inline Functions]
  (http://drdobbs.com/184401540)
  by Randy Meyers
  (on <http://drdobbs.com/>)

* [gcc: why the -lm flag is needed to link the math library?]
  (http://stackoverflow.com/questions/4606301/gcc-why-the-lm-flag-is-needed-to-link-the-math-library)
  (on <http://stackoverflow.com/>)

### For the AVR

* [AVR Newbie guide]
  (https://www.avrfreaks.net/s/topic/a5C3l000000U7V0EAK/t070673)
  by stu_san (on <https://www.avrfreaks.net/>)  
  A massive collection of info for beginners.

* [AVR Libc Library Reference]
  (https://www.nongnu.org/avr-libc/user-manual/modules.html)  
  One of my main references.

* [AVR : Data in Program Space]
  (https://www.nongnu.org/avr-libc/user-manual/pgmspace.html)  
  How to use '<avr/pgmspace.h>'.

* [avr-libc/include/avr/io.h]
  (https://www.nongnu.org/avr-libc/user-manual/io_8h_source.html)  
  Source for the main AVR IO header.

* [A Brief Tutorial on Programming the AVR without Arduino]
  (https://www.mainframe.cx/~ckuethe/avr-c-tutorial/)
  by Chris Kuethe  
  Goes over a bunch of stuff pretty generally.  Useful to me because it was
  talking about exactly what I was trying to do (e.g. program the thing
  directly instead of messing around with gratuitous libraries).

* [Optimisations of AVR programs using avr-gcc]
  (https://p5r.uk/blog/2008/avr-gcc-optimisations.html)  
  Detailed guide on compiler optimizations for AVR.

* [Using the EEPROM memory in AVR-GCC]
  (https://www.avrfreaks.net/s/topic/a5C3l000000U66eEAC/t038417)
  : tutorial by [Dean Camera] (https://www.fourwalledcubicle.com/AboutMe.php)
  (on <https://www.avrfreaks.net/>)  
  The EEPROM is non-volatile data memory that can withstand 100,000 writes and
  is byte accessible from within the program.  On the Teensy 2.0 there's only
  1,024 bytes of it though (compared to 32,256 bytes of flash, and 2,560 bytes
  of RAM), so you have to use it sparingly.

    * updated version available as a pdf at
      [Four Walled Cubicle : AVR Articles]
      (https://www.fourwalledcubicle.com/AVRArticles.php), along with a few
      other good articles on AVR programming


## Protocol Stuff

### I&sup2;C

* [Arduino I&sup2;C Expansion IO]
  (http://www.neufeld.newton.ks.us/electronics/?p=241)
  (from [Keith's Electronics Blog]
  (http://www.neufeld.newton.ks.us/electronics/))  
  Didn't use this much, but it's nice (if you're using the Arduino 'Wire'
  library), and it has pictures.

* [Arduino Playground :: Wire Library, Explored]
  (http://arduino.cc/playground/Main/WireLibraryDetailedReference)  
  More about the Wire library.  If you're not using interrupts, I think you'll
  be better off looking throught the datasheet and writing your own trivial
  library in C.  It really is trivial, almost all the code is in the datasheet
  (at least for the ATmega32U4), and it'll make more sense to you that way :) .

### USB

* About Keyboard [Scan Codes]
  (http://geekhack.org/showwiki.php?title=Scan+Codes)
  (on <http://geekhack.org/>)  
  Interesting discussion.  For practical purposes, if you're just dealing with
  USB, you can skip this and go straight to the keyboard usage page in the HID
  Usage Tables (see below).

* [USB - boot mode, NKRO, compatibility, etc...]
  (http://geekhack.org/showthread.php?13162-USB-boot-mode-NKRO-compatibility-etc/page2)
  : old thread by [Soarer]
  (http://geekhack.org/member.php?4274-Soarer)
  (on <http://geekhack.org/>)  
  Discussion about getting NKRO to work over USB and still be compatible with
  various BIOSs.

* [USB 2.0 Specification]
  (https://www.usb.org/document-library/usb-20-specification)
  (from <https://www.usb.org/>)

* [HID Device Class Definition]
  (https://www.usb.org/document-library/device-class-definition-hid-111)
  (from <https://www.usb.org/>)
    * HID = Human Interface Device

* [HID Usage Tables]
  (https://www.usb.org/document-library/hid-usage-tables-15)
  (from <https://www.usb.org/>)


## Other People's Code

### Keyboard Firmware

* zip: [Phantom Firmware from PrinsValium]
  (http://geekhack.org/attachment.php?attachmentid=38982&d=1327895092)  
  Pretty basic (unless I'm missing nuances, which is entirely possible).
  Helped me a lot when I was learning how to initialize stuff on the Teensy.

    * mentioned in the [Building Phantom Hardware and Firmware Mods]
      (https://geekhack.org/index.php?topic=26742.0)
      thread (on <https://geekhack.org/>)

* github: [tmk / tmk_keyboard]
  (https://github.com/tmk/tmk_keyboard)  
  Firmware by [hasu] (http://geekhack.org/member.php?3412-hasu) on geekhack.
  Supports NKRO and mouse movements.

    * forked by [Pyrolistical / tmk_keyboard]
      (https://github.com/Pyrolistical/tmk_keyboard/tree/master/fourway)

        * mentioned in the [KeyPoard]
          (http://geekhack.org/showwiki.php?title=Island:26845)
          article on <http://geekhack.org/>

    * forked by [riffautae / tmk_keyboard]
      (https://github.com/riffautae/tmk_keyboard)

        * mentioned on the [Teensy Keyboard Firmware Discussion]
          (http://geekhack.org/showthread.php?26730-Teensy-Keyboard-Firmware-Discussion/page2)
          thread on <http://geekhack.org/>

* github: [humblehacker / keyboard]
  (https://github.com/humblehacker/keyboard)  
  Looks like it has some cool ideas, but I haven't read through it well enough
  to know what's going on.

    * mentioned on [the humblehacker keyboard website]
      (http://humblehacker.com/keyboard/)

    * mentioned on [the humblehacker geekhack page]
      (http://geekhack.org/showwiki.php?title=Island:6292)

    * mentioned on [the designer's blog]
      (http://humblehacker.com/blog/)

### USB Libraries

* [LUFA (Lightweight USB Framework for AVRs)]
  (https://github.com/abcminiuser/lufa)
  Very well known USB library for AVRs.

* [PJRC: usb_keyboard]
  (https://www.pjrc.com/teensy/usb_keyboard.html)
  "Minimal code samples shows the inner workings of the USB controller, without all the
  abstraction present in most other USB AVR stacks."

* [V-USB]
  (https://www.obdev.at/products/vusb/index.html)
  "Well regarded and complete USB 1.1 software stack for several AVR
  models, implementing Low Speed HID."

### TWI Libraries

* github: [TWI library in C]
  (https://github.com/arduino/Arduino/tree/master/libraries/Wire/utility)
  : (arduino / Arduino / libraries / Wire / utility)  
  Well done (as far as I can tell) and complete (includes code for interrupt
  handling).  Meant to be used through the Arduino 'Wire' library interface,
  but you can use it alone as well.  The version on github pulls in a whole
  bunch of Arduino dependencies though, if you're just going to use the
  library look for an older version that doesn't (like the one included in the
  version of Arduino in the Ubuntu 11.10 repos).

* [i2cmaster]
  (http://www.peterfleury.at/avr-software.html)
  (by Peter Fleury)  
  Good I2C library.  Includes stuff both in assembly and C.

* forum: [Interfacing MCP23018 io expander via Arduino]
  (http://www.arduino.cc/cgi-bin/yabb2/YaBB.pl?num=1282150189)  
  Contains a quick MCP23017 library in C++.  Didn't end up looking at it too
  hard.

* github: [maniacbug / Arduino / libraries / MCP23018]
  (https://github.com/maniacbug/Arduino/tree/master/libraries/MCP23018)  
  Library in C++.  Don't think I ended up looking through this one at all.

### Other

* [Soarer's Converter (XT/AT/PS2/Terminal to USB Converter with NKRO)]
  (http://geekhack.org/showwiki.php?title=Island:17458)  
  No code for the part that talks over USB though.  Code only available for the
  tools that allow you to change the keymap and stuff, I think.

* [PJRC: blinky]
  (https://www.pjrc.com/teensy/gcc.html)
  Little baby example project for the Teensy.  Quite nice.


## Hardware Documentation

* [Microchip: Analog & Interface Product Selector Guide]
  (https://ww1.microchip.com/downloads/en/DeviceDoc/20001060AU.pdf)

* [MCP23017 / MCP23S17 Data Sheet]
  (https://ww1.microchip.com/downloads/en/DeviceDoc/20001952C.pdf)

* [MCP23018 / MCP23S18 Data Sheet]
  (https://ww1.microchip.com/downloads/en/DeviceDoc/20002103B.pdf)

* [Teensy 2.0 (ATMEGA32U4) Data Sheet]
  (https://www.pjrc.com/teensy/atmega32u4.pdf)

* [Teensy++ 2.0 (AT90USB1286) Data Sheet]
  (https://www.pjrc.com/teensy/at90usb1286.pdf)

* [Teensy 2.0 Pin Assignments, Using C]
  (https://www.pjrc.com/teensy/card2a.pdf)

* [Teensy 2.0 Pin Assignments, Using Arduino]
  (https://www.pjrc.com/teensy/card2b.pdf)

* [Cherry MX Series Keyswitches : Specifications]
  (https://www.cherry.de/en-us/products/switches)
  (on <https://www.cherry.de/>)


## Miscellaneous

### Keyboard Testing Tools

* [Understanding Rollover]
  (https://web.archive.org/web/20190321211712/http://gadzikowski.com/nkeyrollover.html)  
  Includes tests to see which keys are actually registering as pressed.

    * mentioned on the [N-key rollover test]
      (https://geekhack.org/index.php?topic=4078.0)
      thread (on <https://geekhack.org/>)

### Typical Keyboard Information

* [Keyboard Scan Rates]
  (https://web.archive.org/web/20160328221650/http://geekhack.org/showwiki.php?title=Keyboard+scan+rates)
  list (on <http://geekhack.org/>)  
  Keyboards seem to typically scan at rates from a little below 100Hz to about
  300Hz.

### Other Awesome Keyboard Projects

* [My DIY keyboard collection ( or how I became a KB-geek...)]
  (https://deskthority.net/viewtopic.php?t=2534)
  : post by [suka] (https://deskthority.net/member/suka/)
  on <https://deskthority.net/>  
  If I ever decide to do a keyboard completely by myself, I'm going back to
  this link and starting with this.  Looks really well done.

    * linked to in [a post]
      (http://geekhack.org/showthread.php?22780-Interest-Check-Custom-split-ergo-keyboard&p=582593&viewfull=1#post582593)
      on the ergoDOX geekhack thread

### Documentation and Design Tools

* [Markdown: Syntax]
  (https://daringfireball.net/projects/markdown/syntax)  
  A necessity if your code is on github :) .

* [KiCAD Tutorial]
  (https://docs.kicad.org/8.0/en/getting_started_in_kicad/getting_started_in_kicad.html)
  (on <https://docs.kicad.org/>)  
  Official "Getting Started" guide for KiCAD.

    * mentioned on the [circuit/block-diagram drawing]
      (http://stackoverflow.com/questions/6422603/circuit-block-diagram-drawing)
      question (on <http://stackoverflow.com/>)

* [Ti<i>k</i>Z and PGF]
  (https://tikz.dev/)
  : complete online documentation for the TeX graphics package  
  This is really cool.  If I ever need to do automatic diagram generation,
  I'm going to give this a more serious try.

    * see also [TeXample.net examples]
      (https://texample.net/tikz/examples/)

* [Inkscape : Connector tool tutorial]
  (https://wiki.inkscape.org/wiki/Connector_tool_tutorial)  
  The open source vector graphics tool.  Not the _best_ for diagrams,
  but it works and I like it :) .

### Some Random Stuff

* [Computer Science Education Resource Guide]
  (https://www.computerscience.org/resources/computer-science-education-resource-guide/)  
  General info for those starting out with computer science.


-------------------------------------------------------------------------------


