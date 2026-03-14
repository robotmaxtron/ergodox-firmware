# Documentation : Adafruit ItsyBitsy 32u4 5V 16MHz

## Board Information

* **Manufacturer**: Adafruit Industries
* **Product**: ItsyBitsy 32u4 - 5V 16MHz
* **Product ID**: 3677
* **Microcontroller**: ATmega32U4
* **Clock Speed**: 16 MHz
* **Operating Voltage**: 5V
* **Logic Level**: 5V
* **USB**: Micro USB
* **Dimensions**: 35.0mm x 18.0mm x 4.1mm (1.4" x 0.7" x 0.2")
* **Weight**: 2.6g
* **RAM**: 2.5 KB
* **Flash**: 28 KB (32 KB with 4 KB bootloader)
* **Reference**: https://github.com/adafruit/Adafruit-ItsyBitsy-32u4-PCB
* **Product Page**: https://www.adafruit.com/product/3677
* **Learn Guide**: https://learn.adafruit.com/introducting-itsy-bitsy-32u4

## Pinout and Pin assignments

* `+` indicates connected pin
* `o` indicates unconnected pin
* `=` is used to list other things the pin is connected to
* `-`s inserted between some of the pin functions for readability
* `OC**` pins enclosed in parenthesis had lines over them in the pinout

### ATmega32U4 Pin Mapping (ItsyBitsy 32u4)

The ItsyBitsy 32u4 uses the same ATmega32U4 microcontroller as the Teensy 2.0,
providing full pin compatibility for this application.

                              GND +---.....---+ Vcc
                           SS PB0 +           + PF0 ADC0
                         SCLK PB1 +           + PF1 ADC1
                         MOSI PB2 +           + PF4 ADC4
                         MISO PB3 +  +     +  + PF5 ADC5
    RTS  OC1C  OC0A --------- PB7 + PE6  AREF + PF6 ADC6
               OC0B  INT0 SCL PD0 + AIN0      + PF7 ADC7
                     INT1 SDA PD1 + INT6      + PB6 ADC13 OC1B  OC4B
    RXD1 ----------- INT2 --- PD2 +           + PB5 ADC12 OC1A (OC4B)
    TXD1 ----------- INT3 --- PD3 +           + PB4 ADC11
         OC3A (OC4A) -------- PC6 +           + PD7 ADC10 T0 -- OC4D
    ICP3 ----- OC4A --------- PC7 +-+-+-+-+-+-+ PD6 ADC9  T1 - (OC4D) onboardLED
                     CTS XCK1 PD5 --/ | | | \-- PD4 ADC8 ------------ ICP1
                Vcc ------------------/ | \-------------- RST
                GND --------------------/

### ItsyBitsy 32u4 Pin Assignments for ErgoDox

              power_negative  GND +---.....---+ Vcc  power_positive
                    column_7  PB0 +           + PF0  row_5
                    column_8  PB1 +           + PF1  row_4
                    column_9  PB2 +           + PF4  row_3
                    column_A  PB3 +  o     o  + PF5  row_2
                (OC1C) LED_3  PB7 + PE6  AREF + PF6  row_1
                 (SCL)   I2C  PD0 +           + PF7  row_0
                 (SDA)   I2C  PD1 +           + PB6  LED_2 (OC1B)
                    column_B  PD2 +           + PB5  LED_1 (OC1A)
                    column_C  PD3 +           + PB4  = Vcc
                    column_D  PC6 +           o PD7
                              PC7 o-o-o-o-o-o-+ PD6  onboardLED = GND
                              PD5 --/ | | | \-- PD4
                              Vcc ----/ | \---- RST
                              GND-------/

* notes:
    * Row and column assignments are to matrix positions, which may or may
      not correspond to the physical position of the key: e.g. the key
      where `row_4` and `column_2` cross will be scanned into the matrix at
      `[4][2]`, wherever it happens to be located on the keyboard.  Mapping
      from one to the other (which only matters for defining layouts) is
      handled elsewhere.
    * LEDs are labeled using numbers (starting with '1') instead of letters
      (starting with 'A') as on the PCB.
    * **SCL and SDA**: Need external pull-up resistors. The ItsyBitsy 32u4 does
      NOT have built-in pull-ups on the I2C pins (as confirmed by Adafruit docs).
      External pull-ups are required: 2.2kΩ-10kΩ recommended for 400kHz I²C,
      with 2.2kΩ being ideal for this application.
      - SDA = PD1 (Arduino Pin 2)
      - SCL = PD0 (Arduino Pin 3)
    * The ItsyBitsy 32u4 has an onboard red LED connected to PD6 (Arduino pin 13)


## ItsyBitsy 32u4 Specific Features

### USB HID Optimization

The firmware includes a highly optimized USB HID implementation specifically tailored for the ATmega32U4 on the ItsyBitsy 32u4 5V:

* **Hardware-Specific Macros**: USB and PLL configurations are locked to the 16MHz ATmega32U4 (PLLCSR = 0x12), ensuring reliable enumeration and clock stability.
* **Streamlined Implementation**: Support for legacy AVR chips (e.g., AT90USB162) has been removed to reduce code size and complexity.
* **Performance Enhancements**: 
    * **Inline Configuration Checks**: `usb_configured()` is now a `static inline` function to provide zero-overhead evaluation within time-critical matrix scanning loops.
    * **Enhanced Endpoint Handling**: Added `usb_ack_receive_setup()` for more efficient and robust management of USB Control Endpoint setup packets.
    * **High-Speed Polling**: 1ms polling interval (bInterval=1) for both keyboard and extra HID interfaces to minimize input lag.
    * **64-Byte Control Endpoint**: Increased `ENDPOINT0_SIZE` to 64 bytes to speed up device enumeration and descriptor transfers.

### GPIO
* **Total GPIO**: 23 pins
* **Analog Input**: 6 pins (A0-A5)
* **PWM**: 4 pins with PWM capability
* **SPI**: 1 hardware SPI port
* **I2C**: 1 hardware I2C port (Wire library)
* **Serial**: 1 hardware UART (Serial1)
* **Pin Spacing**: Standard 0.1" (2.54mm) for breadboard compatibility

### Power
* **USB Power**: 5V from Micro USB connector
* **Battery Input**: Can accept 3.5-16V DC on BAT pin
* **5V Regulator**: On-board regulator with 150mA output capability
  - Ultra-low dropout
  - Reverse-polarity protection
  - Thermal and current-limit protection
* **3.3V Output**: From on-chip regulator (~10mA max, do not exceed)
* **USB Current**: Up to 500mA (if enumerated)

### Reset
* Hardware reset button onboard
* Double-tap reset for bootloader mode (Arduino-compatible)
* **LED Indicator**: Red LED pulses when in bootloader mode

### Bootloader
* Pre-flashed with **Caterina bootloader** (AVR109 compatible)
* Arduino Leonardo compatible
* Can be programmed via Arduino IDE or avrdude
* Shows up as "Adafruit ItsyBitsy 32u4 5V 16MHz" in Arduino IDE
* Bootloader occupies 4 KB of flash memory


## Notes about Registers

### General I/O (see ATmega32U4 datasheet section 10.2.1)

    DDRxn  function  PORTxn  function
    1      output    1       drive high
                     0       drive low
    0      input     1       internal pull-up on
                     0       internal pull-up off

    PINxn  action   function
           write 1  toggles the value of PORTxn
           read     returns the logical value (1|0) of the pin

* notes:
    * Unused pins should be set as input, with internal pullup enabled in order
      to give them a defined level (see datasheet section 10.2.6).
    * PD6 (the onboard LED) already has a defined level (low), so there's no
      reason to set internal pull-up enabled on it.  If we do, it will source
      current to the LED, which is fine, but unnecessary.
    * Initially, we want either columns or rows (see <../options.h>) set as
      hi-Z without pull-ups, and the other set of pins set as input with
      pull-ups.  During the update function, we'll cycle through setting the
      first set low and checking each pin in the second set.
        * To set a pin hi-Z on this board, set it as input with pull-up
          disabled.
        * Switching the driving pins (the first set of pins) between hi-Z and
          drive low (treating them as if they were open drain) seems just as
          good as, and a little safer than, driving them high when they're not
          active.
    * We need to delay for at least 1 μs between changing the column pins and
      reading the row pins.  This allows the pins time to stabilize.
        * Thanks to [hasu] (http://geekhack.org/member.php?3412-hasu)
          for the suggestion [here]
          (http://geekhack.org/showthread.php?22780-Interest-Check-Custom-split-ergo-keyboard&p=606415&viewfull=1#post606415),
          and [PrinsValium] (http://geekhack.org/member.php?6408-PrinsValium)
          for noting that his firmware had erratic behavior without the delays
          [here]
          (http://geekhack.org/showthread.php?22780-Interest-Check-Custom-split-ergo-keyboard&p=606426&viewfull=1#post606426).
          DOX tried it and confirmed that it worked for his protoype PCB (as of
          3 June 2012) [here]
          (http://geekhack.org/showthread.php?22780-Interest-Check-Custom-split-ergo-keyboard&p=606865&viewfull=1#post606865).
          Before adding a delay we were having [strange problems with ghosting]
          (http://geekhack.org/showthread.php?22780-Interest-Check-Custom-split-ergo-keyboard&p=605857&viewfull=1#post605857).


### PWM on ports OC1(A|B|C) (see ATmega32U4 datasheet section 14.10)

* notes: settings:
    * PWM pins should be set as outputs.
    * we want Waveform Generation Mode 5
      (fast PWM, 8-bit)
      (see table 14-5)
        * set `TCCRB[4,3],TCCRA[1,0]` to `0,1,0,1`
    * we want "Compare Output Mode, Fast PWM" to be `0b10`
      "Clear OCnA/OCnB/OCnC on compare match, set OCnA/OCnB/OCnC at TOP"
      (see table 14-3)
      this way higher values of `OCR1(A|B|C)` will mean longer 'on' times for
      the LEDs (provided they're hooked up to GND; other way around if they're
      hooked up to Vcc)
        * when in a fast PWM mode, set `TCCR1A[7,6,5,4,3,2]` to `1,0,1,0,1,0`
    * we want "Clock Select Bit Description" to be `0b001`
      "clkI/O/1 (No prescaling)"
      (see table 14-6)
        * set `TCCR1B[2,1,0]` to `0,0,1`
        * LEDs will be at minimum brightness until OCR1(A|B|C) are changed
          (since the default value of all the bits in those registers is 0)

* notes: behavior:
    * The pins source current when on, and sink current when off.  They aren't
      set to high impediance for either.
    * In Fast PWM mode setting `OCR1(A|B|C)` to `0` does not make the output on
      `OC1(A|B|C)` constant low; just close.  Per the datasheet, this isn't
      true for every PWM mode.

* abbreviations:
    * OCR = Output Compare Register
    * TCCR = Timer/Counter Control Register


## Programming the ItsyBitsy 32u4

### Using Arduino IDE
1. Install the Arduino IDE
2. Add Adafruit board support:
   - File → Preferences → Additional Board Manager URLs
   - Add: `https://adafruit.github.io/arduino-board-index/package_adafruit_index.json`
3. Install "Adafruit AVR Boards" via Board Manager
4. Select "Adafruit ItsyBitsy 32u4 5V 16MHz" as the board
5. Upload via USB (double-tap reset button if needed)

### Using avrdude
```bash
avrdude -p atmega32u4 -c avr109 -P /dev/ttyACM0 -U flash:w:firmware.hex:i
```

### Entering Bootloader Mode
* **Method 1**: Double-tap the reset button
* **Method 2**: Bridge RST to GND briefly, twice in quick succession
* **LED Indicator**: Red LED pulses when in bootloader mode

-------------------------------------------------------------------------------


Updated for Adafruit ItsyBitsy 32u4 - 2026
