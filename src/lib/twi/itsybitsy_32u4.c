/* ----------------------------------------------------------------------------
 * Very simple Adafruit ItsyBitsy 32u4 TWI library : code
 *
 * - This is mostly straight from the datasheet, section 20.6.6, figure 20-11
 *   (the code example in C), and section 20.8.1, figure 20-12
 * - Also see the documentation for `<util/twi.h>` at
 *   <http://www.nongnu.org/avr-libc/user-manual/group__util__twi.html#ga8d3aca0acc182f459a51797321728168>
 *
 * Some other (more complete) TWI libraries for the Adafruit ItsyBitsy 32u4 (and other Atmel
 * processors):
 * - [i2cmaster] (http://homepage.hispeed.ch/peterfleury/i2cmaster.zip)
 *   - written by [peter-fleury] (http://homepage.hispeed.ch/peterfleury/)
 * - [the arduino twi library]
 *   (https://github.com/arduino/Arduino/tree/main/libraries/Wire/utility)
 *   - look for an older version if you need one that doesn't depend on all the
 *     other Arduino stuff
 * ----------------------------------------------------------------------------
 * ------------------------------------------------------------------------- */


// ----------------------------------------------------------------------------
// conditional compile
#ifdef MAKEFILE_BOARD_itsybitsy_32u4
// ----------------------------------------------------------------------------


#include <util/twi.h>
#include <util/delay.h>
#include "./itsybitsy_32u4.h"
#include "./i2c_controller.h"

// ----------------------------------------------------------------------------

void twi_init(void) {
	i2c_init(TWI_FREQ);
}

uint8_t twi_start(void) {
	// Send START condition
	TWCR = (1<<TWINT)|(1<<TWEN)|(1<<TWSTA);
	// wait for transmission to complete with timeout
	uint16_t timeout = TWI_TIMEOUT;
	while (!(TWCR & (1<<TWINT)) && --timeout);
	if (!timeout) return TWI_ERROR_TIMEOUT;
	
	// if it didn't work, return the status code (else return 0)
	uint8_t status = TW_STATUS;
	if ( (status != TW_START) &&
	     (status != TW_REP_START) )
		return status;  // error
	return 0;  // success
}

void twi_stop(void) {
	TWCR = (1<<TWINT)|(1<<TWEN)|(1<<TWSTO);
	// Wait for stop condition to be executed (TWSTO is cleared automatically)
	uint16_t timeout = TWI_TIMEOUT;
	while ((TWCR & (1<<TWSTO)) && --timeout);
}

uint8_t twi_send(uint8_t data) {
	TWDR = data;
	TWCR = (1<<TWINT)|(1<<TWEN);
	// wait for transmission to complete with timeout
	uint16_t timeout = TWI_TIMEOUT;
	while (!(TWCR & (1<<TWINT)) && --timeout);
	if (!timeout) return TWI_ERROR_TIMEOUT;

	uint8_t status = TW_STATUS;
	if ((status != TW_MT_SLA_ACK) && 
	    (status != TW_MR_SLA_ACK) && 
	    (status != TW_MT_DATA_ACK))
		return status;
	return 0;
}

uint8_t twi_read(uint8_t * data, uint8_t send_ack) {
	if (send_ack)
		TWCR = (1<<TWINT)|(1<<TWEN)|(1<<TWEA);
	else
		TWCR = (1<<TWINT)|(1<<TWEN);

	// wait for transmission to complete with timeout
	uint16_t timeout = TWI_TIMEOUT;
	while (!(TWCR & (1<<TWINT)) && --timeout);
	if (!timeout) return TWI_ERROR_TIMEOUT;

	*data = TWDR;

	uint8_t status = TW_STATUS;
	uint8_t expected_status = send_ack ? TW_MR_DATA_ACK : TW_MR_DATA_NACK;
	if (status != expected_status)
		return status;
	return 0;
}

void twi_reset(void) {
	// Disable TWI
	TWCR = 0;
	// Re-initialize TWI
	twi_init();
}

void twi_bus_reset(void) {
	// Disable TWI hardware to use pins as GPIO
	TWCR = 0;

	// SCL is PD0, SDA is PD1 on ItsyBitsy 32u4
	// Set SCL as output, SDA as input (with pull-up)
	DDRD |= (1 << DDD0);    // SCL Output
	PORTD |= (1 << PORTD0); // SCL High
	
	DDRD &= ~(1 << DDD1);   // SDA Input
	PORTD |= (1 << PORTD1); // SDA Pull-up High

	_delay_us(5);

	// Clock SCL 9 times
	for (uint8_t i = 0; i < 9; i++) {
		PORTD &= ~(1 << PORTD0); // SCL Low
		_delay_us(5);
		PORTD |= (1 << PORTD0);  // SCL High
		_delay_us(5);
		
		// If SDA is high, the target has released the bus
		if (PIND & (1 << PIND1)) {
			break;
		}
	}

	// Generate a STOP condition manually
	PORTD &= ~(1 << PORTD0); // SCL Low
	_delay_us(5);
	DDRD |= (1 << DDD1);     // SDA Output
	PORTD &= ~(1 << PORTD1); // SDA Low
	_delay_us(5);
	PORTD |= (1 << PORTD0);  // SCL High
	_delay_us(5);
	PORTD |= (1 << PORTD1);  // SDA High
	_delay_us(5);

	// Restore TWI
	twi_init();
}

uint8_t twi_write(uint8_t address, uint8_t * data, uint8_t length) {
	uint8_t ret;

	// Send START condition
	ret = twi_start();
	if (ret) return ret;

	// Send address with write bit
	ret = twi_send((address << 1) | TW_WRITE);
	if (ret) {
		twi_stop();
		return ret;
	}

	// Send data bytes
	for (uint8_t i = 0; i < length; i++) {
		ret = twi_send(data[i]);
		if (ret) {
			twi_stop();
			return ret;
		}
	}

	// Send STOP condition
	twi_stop();
	return 0;
}

uint8_t twi_read_buf(uint8_t address, uint8_t * data, uint8_t length) {
	uint8_t ret;

	if (length == 0) return 0;

	// Send START condition
	ret = twi_start();
	if (ret) return ret;

	// Send address with read bit
	ret = twi_send((address << 1) | TW_READ);
	if (ret) {
		twi_stop();
		return ret;
	}

	// Read data bytes
	for (uint8_t i = 0; i < length; i++) {
		// Send ACK for all bytes except the last one
		uint8_t send_ack = (i < length - 1) ? 1 : 0;
		ret = twi_read(&data[i], send_ack);
		if (ret) {
			twi_stop();
			return ret;
		}
	}

	// Send STOP condition
	twi_stop();
	return 0;
}


// ----------------------------------------------------------------------------
#endif
// ----------------------------------------------------------------------------

