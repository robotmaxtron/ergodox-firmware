#include "../framework/unity.h"
#include "../framework/fff.h"
#include <stdbool.h>
#include <stdint.h>

DEFINE_FFF_GLOBALS;

/* Mocking keyboard matrix dimensions */
#define KB_ROWS 6
#define KB_COLUMNS 14

/* Mocking TWI/I2C functions from src/lib/twi.h */
FAKE_VOID_FUNC(twi_init);
FAKE_VALUE_FUNC(uint8_t, twi_start);
FAKE_VOID_FUNC(twi_stop);
FAKE_VALUE_FUNC(uint8_t, twi_send, uint8_t);
FAKE_VALUE_FUNC(uint8_t, twi_read, uint8_t*, uint8_t);
FAKE_VOID_FUNC(twi_reset);
FAKE_VOID_FUNC(twi_bus_reset);

/* Forward declare the function under test */
uint8_t mcp23018_update_matrix(bool matrix[KB_ROWS][KB_COLUMNS]);

void setUp(void) {
    RESET_FAKE(twi_init);
    RESET_FAKE(twi_start);
    RESET_FAKE(twi_stop);
    RESET_FAKE(twi_send);
    RESET_FAKE(twi_read);
    RESET_FAKE(twi_reset);
}

void tearDown(void) {
}

void test_mcp23018_init_sequence(void) {
    bool matrix[KB_ROWS][KB_COLUMNS] = {0};
    uint8_t result = mcp23018_update_matrix(matrix);
    
    TEST_ASSERT_EQUAL(0, result);
    TEST_ASSERT_TRUE(twi_start_fake.call_count > 0);
    TEST_ASSERT_TRUE(twi_stop_fake.call_count > 0);
}

uint8_t custom_read(uint8_t* data, uint8_t ack) {
    (void)ack;
    *data = 0xFE; // bit 0 is low
    return 0;
}

void test_mcp23018_read_matrix_logic(void) {
    bool matrix[KB_ROWS][KB_COLUMNS] = {0};
    twi_read_fake.custom_fake = custom_read;
    
    mcp23018_update_matrix(matrix);
    
    /* With MCP23018__DRIVE_ROWS=1, the loop is:
       for (uint8_t row=0; row<KB_ROWS; row++) { ... }
       and it updates matrix[row][col] = !( data & (1<<col) );
       Since we mock 'data' to 0xFE for ALL reads, matrix[row][0] should be TRUE for all rows.
    */
    TEST_ASSERT_TRUE(matrix[5][0]);
}

int main(void) {
    UNITY_BEGIN();
    RUN_TEST(test_mcp23018_init_sequence);
    RUN_TEST(test_mcp23018_read_matrix_logic);
    return UNITY_END();
}
