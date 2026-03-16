# -----------------------------------------------------------------------------
# makefile for the ergodox-firmware firmware
#
# - .h file dependencies are automatically generated
#
# - This makefile was originally (extensively) modified from the WinAVR
#   makefile template, mostly by removing stuff.  The copy I used was from
#   [pjrc : usb_keyboard] (http://pjrc.com/teensy/usb_keyboard.zip).
# -----------------------------------------------------------------------------


include Makefile-options

# --- TARGET override for simulation
ifeq ($(SIMULATION),1)
	TARGET := firmware-sim
else
	TARGET := $(strip $(TARGET))
endif

# firmware stuff
SRC  := $(wildcard *.c)
$(info TARGET is $(TARGET))
$(info SRC is $(SRC))

# --- simulation support
ifeq ($(SIMULATION),1)
	SRC += ../tests/simulation/usb_keyboard_mock.c
	CFLAGS += -DSIMULATION
else
	SRC += $(wildcard lib/pjrc/usb_keyboard/*.c)
endif

FORMAT := ihex        # the program binary's format
MCU    := atmega32u4  # processor type (for ItsyBitsy 32u4); must match real life
BOARD  := itsybitsy_32u4  # see the libraries you're using for what's available
F_CPU  := 16000000    # processor speed, in Hz (ItsyBitsy 32u4 5V 16MHz)
# keyboard and layout stuff
# --- remove whitespace from vars
KEYBOARD := $(strip $(KEYBOARD))
LAYOUT   := $(strip $(LAYOUT))
# --- include stuff
SRC += $(wildcard keyboard/$(KEYBOARD)*.c)
SRC += $(wildcard keyboard/$(KEYBOARD)/*.c)
SRC += $(wildcard keyboard/$(KEYBOARD)/controller/*.c)
SRC += $(wildcard keyboard/$(KEYBOARD)/layout/$(LAYOUT)*.c)
# library stuff
# - should be last in the list of files to compile, in case there are default
#   macros that have to be overridden in other source files
# - add more "*/*/..."s as necessary to compile everything.
# - parts of the stuff under "lib" may not be necessary, depending on other
#   options, but it's all included here.  hopefully any unnecessary stuff gets
#   compiled out.  else, the makefile will have to become more complicated.
SRC += $(wildcard lib/*.c)
SRC += $(wildcard lib/*/*.c)
SRC += $(wildcard lib/*/*/*.c)
SRC += $(wildcard lib/*/*/*/*.c)
# --- filter out lib/pjrc/usb_keyboard/ if in simulation mode
ifeq ($(SIMULATION),1)
	SRC := $(filter-out lib/pjrc/usb_keyboard/%.c,$(SRC))
endif

OBJ = $(SRC:%.c=%.o)


# . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
CFLAGS := -mmcu=$(MCU)      # processor type; must match real life
CFLAGS += -I.
CFLAGS += -I..
CFLAGS += -DF_CPU=$(F_CPU)  # processor frequency; must match initialization
			    #   in source
# . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
CFLAGS += -DMAKEFILE_BOARD='$(strip $(BOARD))'
CFLAGS += -DMAKEFILE_BOARD_$(strip $(BOARD))
CFLAGS += -DMAKEFILE_KEYBOARD='$(strip $(KEYBOARD))'
CFLAGS += -DMAKEFILE_KEYBOARD_LAYOUT='$(strip $(LAYOUT))'
CFLAGS += -DMAKEFILE_DEBOUNCE_TIME='$(strip $(DEBOUNCE_TIME))'
CFLAGS += -DMAKEFILE_TWI_FREQ='$(strip $(TWI_FREQ))'
CFLAGS += -DMAKEFILE_LED_BRIGHTNESS='$(strip $(LED_BRIGHTNESS))'
CFLAGS += -DMAKEFILE_DEBOUNCE_STRATEGY='$(strip $(DEBOUNCE_STRATEGY))'
# . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
CFLAGS += -std=gnu17  # use C17 plus GCC extensions
CFLAGS += -Os         # optimize for size
CFLAGS += -flto       # link-time optimization for better size/performance
# . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
CFLAGS += -Wall                # enable lots of common warnings
CFLAGS += -Wextra              # enable extra warnings
CFLAGS += -Wstrict-prototypes  # "warn if a function is declared or defined
			       #   without specifying the argument types"
CFLAGS += -Wshadow             # warn about variable shadowing
CFLAGS += -Wundef              # warn if undefined identifier is used in #if
CFLAGS += -Wduplicated-cond    # warn about duplicated conditions
CFLAGS += -Wlogical-op         # warn about suspicious logical operations
CFLAGS += -Wnull-dereference   # warn about null pointer dereferences
# . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
CFLAGS += -fpack-struct  # "pack all structure members together without holes"
CFLAGS += -fshort-enums  # "allocate to an 'enum' type only as many bytes as it
			 #   needs for the declared range of possible values"
# . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
CFLAGS += -ffunction-sections  # \ "place each function or data into its own
CFLAGS += -fdata-sections      # /   section in the output file if the
			       #     target supports arbitrary sections."  for
			       #     linker optimizations, and discarding
			       #     unused code.
# . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
# . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
LDFLAGS := -Wl,-Map=$(strip $(TARGET)).map,--cref  # generate a link map, with
						   #   a cross reference table
LDFLAGS += -Wl,--relax        # for some linker optimizations
LDFLAGS += -Wl,--gc-sections  # discard unused functions and data
LDFLAGS += -flto              # link-time optimization (must match CFLAGS)
LDFLAGS += -Wl,--print-memory-usage  # show memory usage at link time
# . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
# . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .
GENDEPFLAGS += -MMD -MP -MF $@.dep  # generate dependency files
# . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . . .


CC      := avr-gcc
OBJCOPY := avr-objcopy
SIZE    := avr-size


# remove whitespace from some of the options
FORMAT := $(strip $(FORMAT))


# -----------------------------------------------------------------------------
# -----------------------------------------------------------------------------

.PHONY: all clean simulation

all: $(TARGET).hex $(TARGET).eep

simulation:
	$(MAKE) SIMULATION=1 TARGET=firmware-sim all
	@echo
	@echo '---------------------------------------------------------------'
	@echo '------- done --------------------------------------------------'
	@echo
	$(SIZE) --target=$(FORMAT) $(TARGET)-sim.hex
	@echo
	$(SIZE) --target=$(FORMAT) $(TARGET)-sim.eep
	@echo
	@echo 'you can use "$(TARGET)-sim.hex" with the simulation tools in'
	@echo '"tests/simulation/"'
	@echo
	@echo '---------------------------------------------------------------'
	@echo

clean:
	@echo
	@echo --- cleaning ---
	git clean -dX -f # remove ignored files and directories

# -----------------------------------------------------------------------------

.SECONDARY:

$(TARGET).hex: $(TARGET).elf
	@echo
	@echo --- making $@ ---
	# from the WinAVR makefile template (modified)
	$(OBJCOPY) -O $(FORMAT) \
		-R .eeprom -R .fuse -R .lock -R .signature \
		$< $@

$(TARGET).eep: $(TARGET).elf
	@echo
	@echo --- making $@ ---
	# from the WinAVR makefile template (modified)
	-$(OBJCOPY) -O $(FORMAT) \
		-j .eeprom \
		--set-section-flags=.eeprom="alloc,load" \
		--change-section-lma .eeprom=0 \
		--no-change-warnings \
		$< $@ || exit 0

$(TARGET).elf: $(OBJ)
	@echo
	@echo --- making $@ ---
	$(CC) $(strip $(CFLAGS)) $(strip $(LDFLAGS)) $^ --output $@

%.o: %.c
	@echo
	@echo --- making $@ ---
	mkdir -p $(dir $@)
	$(CC) -c $(strip $(CFLAGS)) $(strip $(GENDEPFLAGS)) $< -o $@ 

# -----------------------------------------------------------------------------

-include $(OBJ:%=%.dep)

