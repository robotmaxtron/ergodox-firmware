#ifndef MOCK_PGMSPACE_H
#define MOCK_PGMSPACE_H
#define PROGMEM
#define pgm_read_byte(addr) (*(const uint8_t *)(addr))
#define pgm_read_word(addr) (*(const uint16_t *)(addr))
#define pgm_read_ptr(addr) (*(void **)(addr))
#endif
