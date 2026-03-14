#ifndef I2C_CONTROLLER_H
#define I2C_CONTROLLER_H

#include <avr/io.h>
#include <stdint.h>

/**
 * @brief Initialize the I2C (TWI) hardware at a specific frequency.
 * 
 * Formula: SCL_freq = F_CPU / (16 + 2 * TWBR * 4^TWPS)
 * For 16MHz clock:
 * 100kHz: TWBR = 72, TWPS = 0
 * 400kHz: TWBR = 12, TWPS = 0
 * 800kHz: TWBR = 2,  TWPS = 0 (Requires good pull-ups)
 * 
 * @param scl_freq Target SCL frequency in Hz
 */
void i2c_init(uint32_t scl_freq);

/**
 * @brief Send I2C Start condition
 * @return 0 on success, non-zero on failure
 */
uint8_t i2c_start(uint8_t address);

/**
 * @brief Send I2C Repeated Start condition
 * @return 0 on success, non-zero on failure
 */
uint8_t i2c_rep_start(uint8_t address);

/**
 * @brief Send I2C Stop condition
 */
void i2c_stop(void);

/**
 * @brief Write a byte to the I2C bus
 * @param data Byte to write
 * @return 0 if ACK received, 1 if NACK received
 */
uint8_t i2c_write(uint8_t data);

/**
 * @brief Read a byte from the I2C bus and send ACK
 * @return Received byte
 */
uint8_t i2c_read_ack(void);

/**
 * @brief Read a byte from the I2C bus and send NACK (last byte)
 * @return Received byte
 */
uint8_t i2c_read_nack(void);

#endif // I2C_CONTROLLER_H
