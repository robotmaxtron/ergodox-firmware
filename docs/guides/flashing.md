# Load Firmware onto the Controller

This firmware supports the **Adafruit ItsyBitsy 32u4 (5V 16MHz)** board. The original Teensy 2.0 support is retained but not actively maintained.

## For ItsyBitsy 32u4

Before beginning, make sure:

* Your ItsyBitsy 32u4 is plugged into your computer via USB
* You have either:
  * The Arduino IDE with Adafruit board support installed, OR
  * `avrdude` command-line tool

### To flash the firmware

* **Using Arduino IDE:**
  * Select Tools → Board → "Adafruit ItsyBitsy 32u4 (5V 16MHz)"
  * Select Tools → Programmer → "AVRISP mkII"
  * Use Sketch → Upload Using Programmer (or hold Shift and click Upload)

* **Using avrdude:**
  ```bash
  avrdude -p atmega32u4 -c avr109 -P /dev/tty.usbmodem* -U flash:w:firmware.hex:i
  ```

* **The bootloader can be activated by:**
  * Double-pressing the reset button on the ItsyBitsy, OR
  * Using the keyboard shortcut (if already flashed with this firmware)

-------------------------------------------------------------------------------

