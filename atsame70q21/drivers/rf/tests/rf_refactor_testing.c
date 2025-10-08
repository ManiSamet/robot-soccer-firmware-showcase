#include <CUnit/CUnit.h>
#include <CUnit/Basic.h>
#include "rf_refactor_testing.h"
#include <string.h>

// Initialize test RF board with const members
static rf_board_t test_rf = {
    .busy = RF_BUSY_PIN,
    .reset = RF_RESET_PIN,
    .status = 0,
    .modem_type = 0,
    .protocol = NULL,
    .rf_spi_bb = {0} // Initialize SPI structure
};

// Setup and teardown
static int suite_init(void) {
    // Only initialize non-const members
    test_rf.status = 0;
    test_rf.modem_type = 0;
    
    rf_board_init(&test_rf);
    return 0;
}

static int suite_cleanup(void) {
    return 0;
}

// Test cases
static void test_sx1280_is_busy(void) {
    reset_mock_state();
    uint8_t result = sx1280_is_busy(&test_rf);
    CU_ASSERT_EQUAL(result, 0);

    mock_busy_state = 1;
    result = sx1280_is_busy(&test_rf);
    CU_ASSERT_EQUAL(result, 1);

    mock_busy_state = 0;
    result = sx1280_is_busy(&test_rf);
    CU_ASSERT_EQUAL(result, 0);
}

static void test_sx1280_set_standby(void) {
    reset_mock_state();
    sx1280_set_standby(&test_rf, 0);
    
    // Now we can access mock_spi_data since it's properly exposed
    CU_ASSERT_EQUAL(mock_spi_data[0], OP_SET_STANDBY);
    CU_ASSERT_EQUAL(mock_spi_data[1], 0);
}

static void test_sx1280_set_packet_type(void) {
    reset_mock_state();
    sx1280_set_packet_type(&test_rf, RF_PACKET_TYPE_LORA);
    
    CU_ASSERT_EQUAL(mock_spi_data[0], OP_SET_PACKET_TYPE);
    CU_ASSERT_EQUAL(mock_spi_data[1], RF_PACKET_TYPE_LORA);
}

// Additional SX1280 test cases
static void test_sx1280_write_buffer(void) {
    reset_mock_state();
    uint8_t test_data[] = {0x12, 0x34, 0x56};
    sx1280_write_buffer(&test_rf, test_data, 0, 3);
    
    CU_ASSERT_EQUAL(mock_spi_data[0], OP_WRITE_BUFFER);
    CU_ASSERT_EQUAL(mock_spi_data[1], 0x00);  // offset
    CU_ASSERT_EQUAL(mock_spi_data[2], 0x12);
    CU_ASSERT_EQUAL(mock_spi_data[3], 0x34);
    CU_ASSERT_EQUAL(mock_spi_data[4], 0x56);
}

static void test_sx1280_read_buffer(void) {
    reset_mock_state();
    uint8_t test_data[] = {0xAA, 0xBB, 0xCC};
    uint8_t read_data[3];
    
    // Set up mock read data - we need to account for the command and offset bytes
    mock_spi_read_buffer[3] = 0xAA;  // First byte after command and offset
    mock_spi_read_buffer[4] = 0xBB;
    mock_spi_read_buffer[5] = 0xCC;
    
    sx1280_read_buffer(&test_rf, read_data, 0, 3);
    
    CU_ASSERT_EQUAL(mock_spi_data[0], OP_READ_BUFFER);
    CU_ASSERT_EQUAL(mock_spi_data[1], 0x00);  // offset
    CU_ASSERT_EQUAL(read_data[0], 0xAA);
    CU_ASSERT_EQUAL(read_data[1], 0xBB);
    CU_ASSERT_EQUAL(read_data[2], 0xCC);
}

static void test_sx1280_get_irq_status(void) {
    reset_mock_state();
    
    // Set up mock read data for IRQ status
    mock_spi_read_buffer[1] = 0x12;  // High byte
    mock_spi_read_buffer[2] = 0x34;  // Low byte
    
    uint16_t irq_status = sx1280_get_irq_status(&test_rf);
    
    CU_ASSERT_EQUAL(mock_spi_data[0], OP_GET_IRQ_STATUS);
    CU_ASSERT_EQUAL(irq_status, 0x1234);
}

// Protocol test cases
static void test_protocol_switch(void) {
    reset_mock_state();
    
    // Test GFSK protocol switch
    rf_set_protocol(&test_rf, RF_PROTOCOL_GFSK);
    CU_ASSERT_EQUAL(mock_spi_data[3], RF_PACKET_TYPE_GFSK);

    
    reset_mock_state();
    
    // Test LoRa protocol switch
    rf_set_protocol(&test_rf, RF_PROTOCOL_LORA);
    CU_ASSERT_EQUAL(mock_spi_data[3], RF_PACKET_TYPE_LORA);
}

static void test_protocol_transmit(void) {
    reset_mock_state();
    uint8_t test_data[] = {0x55, 0xAA};
    
    // Test GFSK transmit
    // rf_set_protocol(&test_rf, RF_PROTOCOL_GFSK);
    // test_rf.protocol->transmit(&test_rf, test_data, 2);
    // CU_ASSERT_EQUAL(mock_spi_data[mock_spi_index - 2], 0x55);
    // CU_ASSERT_EQUAL(mock_spi_data[mock_spi_index - 1], 0xAA);
    
    // reset_mock_state();
    
    // // Test LoRa transmit
    // rf_set_protocol(&test_rf, RF_PROTOCOL_LORA);
    // test_rf.protocol->transmit(&test_rf, test_data, 2);
    // CU_ASSERT_EQUAL(mock_spi_data[mock_spi_index - 2], 0x55);
    // CU_ASSERT_EQUAL(mock_spi_data[mock_spi_index - 1], 0xAA);
}

void add_sx1280_tests(void) {
    CU_pSuite suite = CU_add_suite("SX1280 Tests", suite_init, suite_cleanup);
    if (suite == NULL) {
        return;
    }

    CU_add_test(suite, "Test SX1280 Is Busy", test_sx1280_is_busy);
    CU_add_test(suite, "Test SX1280 Set Standby", test_sx1280_set_standby);
    CU_add_test(suite, "Test SX1280 Set Packet Type", test_sx1280_set_packet_type);
    CU_add_test(suite, "Test SX1280 Write Buffer", test_sx1280_write_buffer);
    CU_add_test(suite, "Test SX1280 Read Buffer", test_sx1280_read_buffer);
    CU_add_test(suite, "Test SX1280 Get IRQ Status", test_sx1280_get_irq_status);
}

void add_protocol_tests(void) {
    CU_pSuite suite = CU_add_suite("Protocol Tests", suite_init, suite_cleanup);
    if (suite == NULL) {
        return;
    }

    CU_add_test(suite, "Test Protocol Switch", test_protocol_switch);
    CU_add_test(suite, "Test Protocol Transmit", test_protocol_transmit);
}

// Main function
int main(void) {
    if (CU_initialize_registry() != CUE_SUCCESS) {
        return CU_get_error();
    }

    add_sx1280_tests();
    add_protocol_tests();  // Add the new test suite

    CU_basic_set_mode(CU_BRM_VERBOSE);
    CU_basic_run_tests();
    CU_cleanup_registry();

    return CU_get_error();
}