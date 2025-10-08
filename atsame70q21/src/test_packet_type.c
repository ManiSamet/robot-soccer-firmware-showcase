// /**
//  * @file test_packet_type.c
//  * @brief Contains the functions implementations for RF (LORA / FSK) packet type in the RF module
//  * 
//  */
// #include "test_packet_type.h"

// /**
//  * @brief Function for Packet Type Setting in RF Module
//  * @param rf Pointer to the RF board structure
//  * @param packet_type The type of packet to set (TEST_PACKET_TYPE_LORA or TEST_PACKET_TYPE_FSK)
//  * 
//  * @return uint16_t
//  * 
//  * @warning Ensure proper SPI Configuration aswell as PIO initialization before doing this test.
//  */
// uint16_t test_set_packet_type(rf_board_t *rf, uint8_t packet_type)
// {
//     assert(rf != NULL);
//     assert(packet_type == TEST_PACKET_TYPE_LORA || packet_type == TEST_PACKET_TYPE_FSK);
//     pio_clr(rf->ncs); // Select device
    
//     uint8_t status = sx1280_set_packet_type(rf, packet_type);
    
//     if (status != 0) {
//         LOG("Failed to set packet type");
//         return status;
//     }
    
//     LOG("Packet type set successfully");

//     pio_set(rf->ncs); // Deselect device
//     delay_us(100); // Added for test safety
//     return 0;
// }

// /**
//  * @brief Function for Packet Type Getting in RF Module
//  * 
//  * @param rf Pointer to the RF board structure
//  * @param packet_type 
//  * @return uint16_t 
//  * 
//  * @warning Ensure proper SPI Configuration aswell as PIO initialization before doing this test.
//  */
// uint16_t test_get_packet_type(rf_board_t *rf, uint8_t *packet_type)
// {
//     assert(rf != NULL);
//     assert(packet_type != NULL);
//     pio_clr(rf->ncs); // Select device
//     // Wait for radio not busy
//     // while (pio_read(rf->busy));
    
//     uint8_t status = sx1280_get_packet_type(rf, packet_type);
    
//     if (status != 0) {
//         LOG("Failed to get packet type");
//         return status;
//     }
    
//     LOG("Packet type recieved successfully");
//     LOGd(*packet_type);

//     pio_set(rf->ncs); // Deselect device
//     return 0;
// }