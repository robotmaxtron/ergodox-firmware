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
#if MAKEFILE_BOARD == itsybitsy_32u4
// ----------------------------------------------------------------------------


#include <util/twi.h>
#include "./itsybitsy_32u4.h"
#include "./i2c_controller.h"

// ----------------------------------------------------------------------------

void twi_init(void) {
	i2c_init(TWI_FREQ);
}

uint8_t twi_start(void) {
	// The new i2c_start takes an address and performs the full start sequence
	// including address transmission. However, the existing twi_start is
	// expected to only send the START condition.
	
	// Send START condition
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
	i2c_stop();
}

uint8_t twi_send(uint8_t data) {
	return i2c_write(data) ? TW_STATUS : 0;
}

uint8_t twi_read(uint8_t * data, uint8_t send_ack) {
	if (send_ack)
		*data = i2c_read_ack();
	else
		*data = i2c_read_nack();
	
	// Since i2c_read_ack/nack don't return status, and they wait indefinitely,
	// we assume success or check TW_STATUS if needed.
	// The original code checked status.
	uint8_t expected_status = send_ack ? TW_MR_DATA_ACK : TW_MR_DATA_NACK;
	if (TW_STATUS != expected_status)
		return TW_STATUS;
	return 0;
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

