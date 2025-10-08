#ifndef RF_REFACTOR_TESTING_H
#define RF_REFACTOR_TESTING_H

#include <stdint.h>
#include <stdbool.h>
#include "rf.h"

// Expose mock state for tests
extern uint8_t mock_spi_data[256];
extern uint8_t mock_spi_index;
extern uint8_t mock_busy_state;
extern uint8_t mock_spi_read_buffer[256];

// Test helper functions
void reset_mock_state(void);

// Test suites declarations
void add_sx1280_tests(void);
void add_protocol_tests(void);

#endif /* RF_REFACTOR_TESTING_H */