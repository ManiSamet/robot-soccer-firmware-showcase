// rf_test_mock.c
#include "rf_refactor_testing.h"
#include "rf.h"
#include <string.h>

// Make mock state variables accessible to tests
uint8_t mock_busy_state = 0;
uint8_t mock_spi_data[256];
uint8_t mock_spi_index = 0;

// Add mock read buffer to store expected read values
uint8_t mock_spi_read_buffer[256];

// Mock implementations
bool spi_bb_init(spi_bb_t spi_bb) {
    // No need to do anything in mock
}

bool pio_read(pio_t pin) {
    return mock_busy_state;
}

void spi_bb_write(spi_bb_t spi, uint8_t *data, uint8_t len) {
    memcpy(&mock_spi_data[mock_spi_index], data, len);
    mock_spi_index += len;
}

uint8_t spi_bb_transfer_byte(spi_bb_t spi, uint8_t data) {
    mock_spi_data[mock_spi_index++] = data;
    return mock_spi_read_buffer[mock_spi_index - 1];
}

void spi_bb_write_ncs(spi_bb_t spi, uint8_t state) {
    // Mock implementation not needed
}

void spi_bb_read(spi_bb_t spi, uint8_t *data, uint8_t len) {
    if (data == NULL) return;
    memcpy(data, &mock_spi_read_buffer[mock_spi_index], len);
    mock_spi_index += len;
}

void delay_ms(uint32_t ms) {
    // Mock implementation not needed
}

bool pio_init(pio_t pin, uint32_t flags) {
    // Mock implementation not needed
}

void pio_clr(pio_t pin) {
    // Mock implementation not needed
}

void pio_set(pio_t pin) {
    // Mock implementation not needed
}

// Helper function to reset mock state
void reset_mock_state(void) {
    mock_busy_state = 0;
    mock_spi_index = 0;
    memset(mock_spi_data, 0, sizeof(mock_spi_data));
    memset(mock_spi_read_buffer, 0, sizeof(mock_spi_read_buffer));
}

// Mock protocol implementations
static void mock_gfsk_init(rf_board_t* rf) {}
static void mock_gfsk_transmit(rf_board_t* rf, uint8_t* data, uint8_t length) {}
static void mock_gfsk_receive(rf_board_t* rf, uint8_t* buffer, uint8_t* length) {}
static void mock_lora_init(rf_board_t* rf) {}
static void mock_lora_transmit(rf_board_t* rf, uint8_t* data, uint8_t length) {}
static void mock_lora_receive(rf_board_t* rf, uint8_t* buffer, uint8_t* length) {}

// Protocol structures
rf_protocol_t gfsk_protocol = {
    .init = mock_gfsk_init,
    .transmit = mock_gfsk_transmit,
    .receive = mock_gfsk_receive
};

rf_protocol_t lora_protocol = {
    .init = mock_lora_init,
    .transmit = mock_lora_transmit,
    .receive = mock_lora_receive
};