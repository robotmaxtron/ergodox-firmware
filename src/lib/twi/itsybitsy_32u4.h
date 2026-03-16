/* ----------------------------------------------------------------------------
 * Very simple ItsyBitsy TWI library : exports
 * ----------------------------------------------------------------------------
 * ------------------------------------------------------------------------- */


#ifndef TWI_ITSYBITSY_32U4_H
	#define TWI_ITSYBITSY_32U4_H

	// --------------------------------------------------------------------

	#ifndef TWI_FREQ
		#ifdef MAKEFILE_TWI_FREQ
			#define TWI_FREQ MAKEFILE_TWI_FREQ
		#else
			#define TWI_FREQ 100000  // default to 100kHz if not specified
		#endif
	#endif

	#ifndef TWI_TIMEOUT
		#define TWI_TIMEOUT 1000  // timeout iterations for blocking operations
	#endif

	// TWI status codes (error returns)
	#define TWI_ERROR_TIMEOUT 0xFF
	#define TWI_ERROR_NACK    0xFE

	// --------------------------------------------------------------------

	void    twi_init     (void);
	uint8_t twi_start    (void);
	void    twi_stop     (void);
	uint8_t twi_send     (uint8_t data);
	uint8_t twi_read     (uint8_t * data, uint8_t send_ack);
	void    twi_reset    (void);
	void    twi_bus_reset(void);
	uint8_t twi_write    (uint8_t address, uint8_t * data, uint8_t length);
	uint8_t twi_read_buf (uint8_t address, uint8_t * data, uint8_t length);

#endif

