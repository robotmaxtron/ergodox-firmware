#include "i2c_controller.h"

#include <avr/iom32u4.h>
#include <util/twi.h>

void i2c_init(uint32_t scl_freq) {
    // Prescaler = 1 (TWPS = 0)
    TWSR &= ~((1<<TWPS1)|(1<<TWPS0));
    
    // TWBR = ((F_CPU / SCL_freq) - 16) / 2
    // For 16MHz F_CPU
    TWBR = (uint8_t)(((F_CPU / scl_freq) - 16) / 2);
    
    // Enable TWI
    TWCR = (1 << TWEN);
}

uint8_t i2c_start(uint8_t address) {
    // Send START condition
    TWCR = (1 << TWINT) | (1 << TWSTA) | (1 << TWEN);
    
    // Wait for TWINT flag set
    while (!(TWCR & (1 << TWINT)));
    
    // Check value of TWI Status Register
    uint8_t status = TW_STATUS & 0xF8;
    if ((status != TW_START) && (status != TW_REP_START)) return 1;
    
    // Load address into TWDR
    TWDR = address;
    // Clear TWINT to start transmission of address
    TWCR = (1 << TWINT) | (1 << TWEN);
    
    // Wait for TWINT flag set
    while (!(TWCR & (1 << TWINT)));
    
    // Check if device acknowledged
    status = TW_STATUS & 0xF8;
    if ((status != TW_MT_SLA_ACK) && (status != TW_MR_SLA_ACK)) return 1;
    
    return 0;
}

uint8_t i2c_rep_start(uint8_t address) {
    return i2c_start(address);
}

void i2c_stop(void) {
    // Send STOP condition
    TWCR = (1 << TWINT) | (1 << TWSTO) | (1 << TWEN);
    
    // Wait for stop condition to be executed (TWSTO is cleared automatically)
    while (TWCR & (1 << TWSTO));
}

uint8_t i2c_write(uint8_t data) {
    // Load data into TWDR
    TWDR = data;
    // Clear TWINT to start transmission
    TWCR = (1 << TWINT) | (1 << TWEN);
    
    // Wait for TWINT flag set
    while (!(TWCR & (1 << TWINT)));
    
    // Check if device acknowledged
    if ((TW_STATUS & 0xF8) != TW_MT_DATA_ACK) return 1;
    
    return 0;
}

uint8_t i2c_read_ack(void) {
    // Start TWI, enable ACK bit
    TWCR = (1 << TWINT) | (1 << TWEN) | (1 << TWEA);
    
    // Wait for TWINT flag set
    while (!(TWCR & (1 << TWINT)));
    
    return TWDR;
}

uint8_t i2c_read_nack(void) {
    // Start TWI (NACK automatically when TWEA=0)
    TWCR = (1 << TWINT) | (1 << TWEN);
    
    // Wait for TWINT flag set
    while (!(TWCR & (1 << TWINT)));
    
    return TWDR;
}
