#include <avr/eeprom.h>
#include "eeprom_util.h"

void eeprom_util_init(void) {
    // Check if EEPROM is initialized
    if (eeprom_read_byte(EEPROM_MAGIC_ADDR) != EEPROM_MAGIC_VALUE) {
        // Not initialized, set defaults
        eeprom_update_byte(EEPROM_MAGIC_ADDR, EEPROM_MAGIC_VALUE);
        eeprom_update_byte(EEPROM_LAYER_ADDR, 0); // Default layer 0
    }
}

void eeprom_util_save_default_layer(uint8_t layer) {
    eeprom_update_byte(EEPROM_LAYER_ADDR, layer);
}

uint8_t eeprom_util_load_default_layer(void) {
    if (eeprom_read_byte(EEPROM_MAGIC_ADDR) == EEPROM_MAGIC_VALUE) {
        return eeprom_read_byte(EEPROM_LAYER_ADDR);
    }
    return 0; // Default to layer 0 if not initialized
}
