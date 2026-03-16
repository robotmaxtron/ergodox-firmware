#ifndef EEPROM_UTIL_H
#define EEPROM_UTIL_H

#include <stdint.h>

/**
 * EEPROM Layout:
 * 0x00: Magic Byte (0x55 if initialized)
 * 0x01: Default Layer ID
 */

#define EEPROM_MAGIC_ADDR  (uint8_t*)0x00
#define EEPROM_LAYER_ADDR  (uint8_t*)0x01
#define EEPROM_MAGIC_VALUE 0x55

void eeprom_util_init(void);
void eeprom_util_save_default_layer(uint8_t layer);
uint8_t eeprom_util_load_default_layer(void);

#endif
