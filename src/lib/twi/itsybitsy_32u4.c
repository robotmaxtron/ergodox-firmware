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
 *   (https://github.com/arduino/Arduino/tree/master/libraries/Wire/utility)
 *   - look for an older version if you need one that doesn't depend on all the
 *     other Arduino stuff
 * ----------------------------------------------------------------------------
 * Copyright (c) 2012 Max Whittingham <max.whittingham@gmail.com>
 * Released under The MIT License (MIT) (see "license.md")
 * Project located at <https://github.com/robotmaxtron/ergodox-firmware>
 * ------------------------------------------------------------------------- */


// ----------------------------------------------------------------------------
// conditional compile
#if MAKEFILE_BOARD == itsybitsy_32u4
// ----------------------------------------------------------------------------


#include <util/twi.h>
#include "./itsybitsy_32u4.h"

// ----------------------------------------------------------------------------

void twi_init(void) {
	// set the prescaler value to 0
	TWSR &= ~( (1<<TWPS1)|(1<<TWPS0) );
	// set the bit rate
	// - TWBR should be 10 or higher (datasheet section 20.5.2)
	// - TWI_FREQ should be 400000 (400kHz) max (datasheet section 20.1)
	// Formula from datasheet section 20.5.2:
	// SCL_freq = F_CPU / (16 + 2*TWBR*prescaler)
	// Solving for TWBR with prescaler=1: TWBR = ((F_CPU / SCL_freq) - 16) / 2
	TWBR = ((F_CPU / TWI_FREQ) - 16) / 2;
}

uint8_t twi_start(void) {
	// send start
	TWCR = (1<<TWINT)|(1<<TWEN)|(1<<TWSTA);
	// wait for transmission to complete with timeout
	uint16_t timeout = TWI_TIMEOUT;
	while (!(TWCR & (1<<TWINT)) && --timeout);
	if (!timeout) return TWI_ERROR_TIMEOUT;
	// if it didn't work, return the status code (else return 0)
	if ( (TW_STATUS != TW_START) &&
	     (TW_STATUS != TW_REP_START) )
		return TW_STATUS;  // error
	return 0;  // success
}

void twi_stop(void) {
	// send stop
	TWCR = (1<<TWINT)|(1<<TWEN)|(1<<TWSTO);
	// wait for transmission to complete with timeout
	uint16_t timeout = TWI_TIMEOUT;
	while ((TWCR & (1<<TWSTO)) && --timeout);
	// Note: timeout here is not critical as STOP always completes
}

uint8_t twi_send(uint8_t data) {
	// load data into the data register
	TWDR = data;
	// send data
	TWCR = (1<<TWINT)|(1<<TWEN);
	// wait for transmission to complete with timeout
	uint16_t timeout = TWI_TIMEOUT;
	while (!(TWCR & (1<<TWINT)) && --timeout);
	if (!timeout) return TWI_ERROR_TIMEOUT;
	// if it didn't work, return the status code (else return 0)
	if ( (TW_STATUS != TW_MT_SLA_ACK)  &&
	     (TW_STATUS != TW_MT_DATA_ACK) &&
	     (TW_STATUS != TW_MR_SLA_ACK) )
		return TW_STATUS;  // error
	return 0;  // success
}

uint8_t twi_read(uint8_t * data, uint8_t send_ack) {
	// read 1 byte to TWDR, send ACK or NACK based on parameter
	if (send_ack)
		TWCR = (1<<TWINT)|(1<<TWEN)|(1<<TWEA);  // send ACK
	else
		TWCR = (1<<TWINT)|(1<<TWEN);  // send NACK (for last byte)
	// wait for transmission to complete with timeout
	uint16_t timeout = TWI_TIMEOUT;
	while (!(TWCR & (1<<TWINT)) && --timeout);
	if (!timeout) return TWI_ERROR_TIMEOUT;
	// set data variable
	*data = TWDR;
	// if it didn't work, return the status code (else return 0)
	uint8_t expected_status = send_ack ? TW_MR_DATA_ACK : TW_MR_DATA_NACK;
	if (TW_STATUS != expected_status)
		return TW_STATUS;  // error
	return 0;  // success
}

void twi_reset(void) {
	// Disable TWI
	TWCR = 0;
	// Re-initialize TWI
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

