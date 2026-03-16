/* ----------------------------------------------------------------------------
 * ergoDOX : controller: MCP23018 specific code
 * ----------------------------------------------------------------------------
 * ------------------------------------------------------------------------- */


#include <stdbool.h>
#include <stdint.h>
#include <util/twi.h>
#include "../../../lib/twi.h"  // `TWI_FREQ` defined in "itsybitsy_32u4.c"
#include "../options.h"
#include "../matrix.h"
#include "./mcp23018--functions.h"

// ----------------------------------------------------------------------------

// check options
#if  (MCP23018__DRIVE_ROWS && MCP23018__DRIVE_COLUMNS)	\
 || !(MCP23018__DRIVE_ROWS || MCP23018__DRIVE_COLUMNS)
	#error "See 'Pin drive direction' in 'options.h'"
#endif

// ----------------------------------------------------------------------------

// register addresses (see "mcp23018.md")
#define IODIRA 0x00  // i/o direction register
#define IODIRB 0x01
#define GPPUA  0x0C  // GPIO pull-up resistor register
#define GPPUB  0x0D
#define GPIOA  0x12  // general purpose i/o port register (write modifies OLAT)
#define GPIOB  0x13
#define OLATA  0x14  // output latch register
#define OLATB  0x15

// IOCON register (I/O control register)
#define IOCON  0x0A

// TWI aliases
#define TWI_ADDR_WRITE ( (MCP23018_TWI_ADDRESS<<1) | TW_WRITE )
#define TWI_ADDR_READ  ( (MCP23018_TWI_ADDRESS<<1) | TW_READ  )

// ----------------------------------------------------------------------------

/* returns:
 * - success: 0
 * - failure: twi status code
 *
 * notes:
 * - `twi_stop()` must be called *exactly once* for each twi block, the way
 *   things are currently set up.  this may change in the future.
 */
uint8_t mcp23018_init(void) {
	uint8_t ret;

	// set pin direction
	// - unused: input : 1
	// - input: input : 1
	// - driving: output : 0
	ret = twi_start();
	if (ret) goto out;
	ret = twi_send(TWI_ADDR_WRITE);
	if (ret) goto out;  // make sure we got an ACK
	ret = twi_send(IODIRA);
	if (ret) goto out;
	#if MCP23018__DRIVE_ROWS
		ret = twi_send(0b11111111);  // IODIRA
		if (ret) goto out;
		ret = twi_send(0b11000000);  // IODIRB
		if (ret) goto out;
	#elif MCP23018__DRIVE_COLUMNS
		ret = twi_send(0b10000000);  // IODIRA
		if (ret) goto out;
		ret = twi_send(0b11111111);  // IODIRB
		if (ret) goto out;
	#endif
	twi_stop();

	// set pull-up
	// - unused: on : 1
	// - input: on: 1
	// - driving: off: 0
	ret = twi_start();
	if (ret) goto out;
	ret = twi_send(TWI_ADDR_WRITE);
	if (ret) goto out;  // make sure we got an ACK
	ret = twi_send(GPPUA);
	if (ret) goto out;
	#if MCP23018__DRIVE_ROWS
		ret = twi_send(0b11111111);  // GPPUA
		if (ret) goto out;
		ret = twi_send(0b11000000);  // GPPUB
		if (ret) goto out;
	#elif MCP23018__DRIVE_COLUMNS
		ret = twi_send(0b10000000);  // GPPUA
		if (ret) goto out;
		ret = twi_send(0b11111111);  // GPPUB
		if (ret) goto out;
	#endif
	twi_stop();

	// configure IOCON (I/O control register)
	// - SEQOP = 0 (sequential operation enabled)
	// - DISSLW = 1 (slew rate control disabled for high speed)
	// - ODR = 1 (open-drain output - important for MCP23018)
	ret = twi_start();
	if (ret) goto out;
	ret = twi_send(TWI_ADDR_WRITE);
	if (ret) goto out;
	ret = twi_send(IOCON);
	if (ret) goto out;
	ret = twi_send(0b00010100);
	if (ret) goto out;
	twi_stop();

	// set logical value (doesn't matter on inputs)
	// - unused: hi-Z: 1
	// - input: hi-Z: 1
	// - driving: hi-Z: 1
	ret = twi_start();
	if (ret) goto out;
	ret = twi_send(TWI_ADDR_WRITE);
	if (ret) goto out;  // make sure we got an ACK
	ret = twi_send(OLATA);
	if (ret) goto out;
	ret = twi_send(0b11111111);  //OLATA
	if (ret) goto out;
	ret = twi_send(0b11111111);  //OLATB
	if (ret) goto out;
	twi_stop();

out:
	if (ret) twi_stop();
	return ret;
}

/* returns:
 * - success: 0
 * - failure: twi status code
 */
#if KB_ROWS != 6 || KB_COLUMNS != 14
	#error "Expecting different keyboard dimensions"
#endif
uint8_t mcp23018_update_matrix(bool matrix[KB_ROWS][KB_COLUMNS]) {
	static bool initialized = false;
	static uint8_t error_count = 0;
	uint8_t ret = 0, data;

	// initialize once on first call or retry on error
	if (!initialized) {
		twi_bus_reset();
		ret = mcp23018_init();
		if (ret == 0) {
			initialized = true;
			error_count = 0;
		}
	}

	// if there was an error
	if (ret) {
		error_count++;
		if (error_count > 10) {
			initialized = false; // force full reset on next call
		}
		// clear our part of the matrix
		for (uint8_t row=0; row<KB_ROWS; row++)
			for (uint8_t col=0; col<(KB_COLUMNS/2); col++)
				matrix[row][col] = 0;

		return ret;
	}


	// --------------------------------------------------------------------
	// update our part of the matrix

	#if MCP23018__DRIVE_ROWS
		for (uint8_t row=0; row<KB_ROWS; row++) {
			// update row and prepare for read in one transaction
			ret = twi_start();
			if (ret) goto out_error;
			ret = twi_send(TWI_ADDR_WRITE);
			if (ret) goto out_error;
			ret = twi_send(GPIOB);
			if (ret) goto out_error;
			ret = twi_send( 0xFF & ~(1<<((KB_ROWS-1)-row)) );
			if (ret) goto out_error;
			
			ret = twi_start(); // repeated start
			if (ret) goto out_error;
			ret = twi_send(TWI_ADDR_WRITE);
			if (ret) goto out_error;
			ret = twi_send(GPIOA);
			if (ret) goto out_error;
			
			ret = twi_start(); // repeated start
			if (ret) goto out_error;
			ret = twi_send(TWI_ADDR_READ);
			if (ret) goto out_error;
			ret = twi_read(&data, 0);  // send NACK
			if (ret) goto out_error;
			twi_stop();

			// update matrix
			for (uint8_t col=0; col<(KB_COLUMNS/2); col++) {
				matrix[row][col] = !( data & (1<<col) );
			}
		}

		// set all rows hi-Z: 1
		ret = twi_start();
		if (ret) goto out_error;
		ret = twi_send(TWI_ADDR_WRITE);
		if (ret) goto out_error;
		ret = twi_send(GPIOB);
		if (ret) goto out_error;
		ret = twi_send(0xFF);
		if (ret) goto out_error;
		twi_stop();

	#elif MCP23018__DRIVE_COLUMNS
		for (uint8_t col=0; col<(KB_COLUMNS/2); col++) {
			// update column and prepare for read in one transaction
			ret = twi_start();
			if (ret) goto out_error;
			ret = twi_send(TWI_ADDR_WRITE);
			if (ret) goto out_error;
			ret = twi_send(GPIOA);
			if (ret) goto out_error;
			ret = twi_send( 0xFF & ~(1<<col) );
			if (ret) goto out_error;
			
			ret = twi_start(); // repeated start
			if (ret) goto out_error;
			ret = twi_send(TWI_ADDR_WRITE);
			if (ret) goto out_error;
			ret = twi_send(GPIOB);
			if (ret) goto out_error;
			
			ret = twi_start(); // repeated start
			if (ret) goto out_error;
			ret = twi_send(TWI_ADDR_READ);
			if (ret) goto out_error;
			ret = twi_read(&data, 0);  // send NACK
			if (ret) goto out_error;
			twi_stop();

			// update matrix
			for (uint8_t row=0; row<KB_ROWS; row++) {
				matrix[row][col] = !( data & (1<<((KB_ROWS-1)-row)) );
			}
		}

		// set all columns hi-Z: 1
		ret = twi_start();
		if (ret) goto out_error;
		ret = twi_send(TWI_ADDR_WRITE);
		if (ret) goto out_error;
		ret = twi_send(GPIOA);
		if (ret) goto out_error;
		ret = twi_send(0xFF);
		if (ret) goto out_error;
		twi_stop();

	#endif

	// /update our part of the matrix
	// --------------------------------------------------------------------

	error_count = 0; // reset error count on success
	return 0;  // success

out_error:
	twi_stop();
	error_count++;
	if (error_count > 10) {
		initialized = false;
	}
	return ret;
}

