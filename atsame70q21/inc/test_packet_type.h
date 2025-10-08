/**
 * @file test_packet_type.h
 * @brief Contains the function declarations for setting and getting the packet type
 * 
 */

#ifndef TEST_PACKET_TYPE_H
#define TEST_PACKET_TYPE_H

#include <stdint.h>
#include "robot.h"


#define TEST_PACKET_TYPE_LORA 0x01
#define TEST_PACKET_TYPE_FSK  0x02


#define assert(expr) { if (!(expr)) { LOG("ASSERT FAILED: " #expr); } while (!(expr)) {} }

/**
 * @brief Function for Packet Type Setting in RF Module
 * 
 */
uint16_t test_set_packet_type(rf_board_t *rf, uint8_t packet_type);

/**
 * @brief Function for Packet Type Getting in RF Module
 * 
 */
uint16_t test_get_packet_type(rf_board_t *rf, uint8_t *packet_type);

#endif // TEST_PACKET_TYPE_H