# Makefile for running tests locally

# Framework directories
UNITY_DIR := framework
FFF_DIR := framework
UNIT_TEST_DIR := unit
MOCKS_DIR := mocks

# Source directory
SRC_DIR := ../src

# Tools
CC := gcc
CFLAGS := -I$(UNITY_DIR) -I$(FFF_DIR) -I$(SRC_DIR) -I$(MOCKS_DIR) -I.
CFLAGS += -DMAKEFILE_KEYBOARD=ergodox
CFLAGS += -DMAKEFILE_DEBOUNCE_TIME=5
CFLAGS += -DMAKEFILE_KEYBOARD_LAYOUT=qwerty-kinesis-mod
CFLAGS += -DMAKEFILE_LED_BRIGHTNESS=127
CFLAGS += -DUNIT_TESTING
CFLAGS += -D'F_CPU=16000000UL'
CFLAGS += -DMCP23018__DRIVE_ROWS=1
CFLAGS += -D'MAKEFILE_BOARD=itsybitsy_32u4'
CFLAGS += -Wall -Wextra

# Test source files
TEST_SOURCES := $(wildcard $(UNIT_TEST_DIR)/*.c)
# Test names (without directory and extension)
TEST_NAMES := $(TEST_SOURCES:$(UNIT_TEST_DIR)/%.c=%)

# Unity source
UNITY_SRC := $(UNITY_DIR)/unity.c

.PHONY: all clean run_tests $(TEST_NAMES)

all: $(TEST_NAMES)

# Rule to build each test binary
test_debounce: $(UNIT_TEST_DIR)/test_debounce.c $(UNITY_SRC)
	@echo "Building test_debounce..."
	$(CC) $(CFLAGS) $^ -o $@

test_mcp23018: $(UNIT_TEST_DIR)/test_mcp23018.c $(SRC_DIR)/keyboard/ergodox/controller/mcp23018.c $(UNITY_SRC)
	@echo "Building test_mcp23018..."
	$(CC) $(CFLAGS) $^ -o $@

test_macros: $(UNIT_TEST_DIR)/test_macros.c $(UNITY_SRC)
	@echo "Building test_macros..."
	$(CC) $(CFLAGS) $^ -o $@

test_autoshift: $(UNIT_TEST_DIR)/test_autoshift.c $(UNITY_SRC)
	@echo "Building test_autoshift..."
	$(CC) $(CFLAGS) $^ -o $@

# Run all tests
run_tests: $(TEST_NAMES)
	@for test in $(TEST_NAMES); do \
		echo "Running $$test..."; \
		./$$test; \
	done

clean:
	rm -f $(TEST_NAMES)
