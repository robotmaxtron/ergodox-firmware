/* ----------------------------------------------------------------------------
 * Very simple ItsyBitsy 2.0 TWI library : exports
 * ----------------------------------------------------------------------------
 * Copyright (c) 2012 Max Whittingham <max.whittingham@gmail.com>
 * Released under The MIT License (MIT) (see "license.md")
 * Project located at <https://github.com/robotmaxtron/ergodox-firmware>
 * ------------------------------------------------------------------------- */


#ifndef TWI_ITSYBITSY_32U4_H
	#define TWI_ITSYBITSY_32U4_H

	// --------------------------------------------------------------------

	#ifndef TWI_FREQ
		#define TWI_FREQ 100000  // in Hz
	#endif

	#ifndef TWI_TIMEOUT
		#define TWI_TIMEOUT 10000  // timeout iterations for blocking operations
	#endif

	// TWI status codes (error returns)
	#define TWI_ERROR_TIMEOUT 0xFF

	// --------------------------------------------------------------------

	void    twi_init     (void);
	uint8_t twi_start    (void);
	void    twi_stop     (void);
	uint8_t twi_send     (uint8_t data);
	uint8_t twi_read     (uint8_t * data, uint8_t send_ack);
	void    twi_reset    (void);
	uint8_t twi_write    (uint8_t address, uint8_t * data, uint8_t length);
	uint8_t twi_read_buf (uint8_t address, uint8_t * data, uint8_t length);

#endif

