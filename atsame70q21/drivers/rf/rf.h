// /**
//  * @file            rf.h
//  * @brief           Header for RF module related functions
//  */

// /************************************************************************
//  * Copyright (c) 2023 Bandits-FC SFURS                                  *
//  *                                                                      *
//  * Permission is hereby granted, free of charge, to any person          *
//  * obtaining a copy of this software and associated documentation       *
//  * files (the "Software"), to deal in the Software without restriction, *
//  * including without limitation the rights to use, copy, modify, merge, *
//  * publish, distribute, sublicense, and/or sell copies of the Software, *
//  * and to permit persons to whom the Software is furnished to do so,    *
//  * subject to the following conditions:                                 *
//  *                                                                      *
//  * The above copyright notice and this permission notice shall be       *
//  * included in all copies or substantial portions of the Software.      *
//  *                                                                      *
//  * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,      *
//  * EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES      *
//  * OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE                 *
//  * AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT      *
//  * HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY,         *
//  * WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING         *
//  * FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR        *
//  * OTHER DEALINGS IN THE SOFTWARE.                                      *
//  *                                                                      *
//  * This file is part of library_name.                                   *
//  *                                                                      *
//  * Author:          Bandits-FC SFURS <sfurs@sfu.ca>                     *
//  ************************************************************************/

// #ifndef RF_H
// #define RF_H

// /* Includes */
// #include <stdio.h>
// #include <stdlib.h>
// #include <common.h>
// #include <stdint.h>

// #include "same70q21.h"
// #include "delay.h"
// #include "pio.h"
// #include "spi_bb.h"
// #include "spi.h"
// #include "uart.h"

// /* Defines and variables */    

// #define RF_PACKET_TYPE_GFSK            0x00
// #define RF_PACKET_TYPE_LORA            0x01
// #define RF_PACKET_TYPE_RANGING         0x02
// #define RF_PACKET_TYPE_FLRC            0x03
// #define RF_PACKET_TYPE_BLE             0x04

// #define RF_IRQ_TX_DONE                                 (uint16_t)(0x1 << 0 )
// #define RF_IRQ_RX_DONE                                 (uint16_t)(0x1 << 1 )
// #define RF_IRQ_SYNC_WORD_VALID                         (uint16_t)(0x1 << 2 )        
// #define RF_IRQ_SYNC_WORD_ERROR                         (uint16_t)(0x1 << 3 )        
// #define RF_IRQ_HEADER_VALID                            (uint16_t)(0x1 << 4 )     
// #define RF_IRQ_HEADER_ERROR                            (uint16_t)(0x1 << 5 )    
// #define RF_IRQ_CRC_ERROR                               (uint16_t)(0x1 << 6 )  
// #define RF_IRQ_RANGING_SLAVE_RESPONSE_DONE             (uint16_t)(0x1 << 7 )                    
// #define RF_IRQ_RANGING_SLAVE_REQUEST_DISCARD           (uint16_t)(0x1 << 8 )                      
// #define RF_IRQ_RANGING_MASTER_RESULT_VALID             (uint16_t)(0x1 << 9 )                    
// #define RF_IRQ_RANGING_MASTER_TIMEOUT                  (uint16_t)(0x1 << 10)                
// #define RF_IRQ_RANGING_SLAVE_REQUEST_VALID             (uint16_t)(0x1 << 11)                     
// #define RF_IRQ_CAD_DONE                                (uint16_t)(0x1 << 12)  
// #define RF_IRQ_CAD_DETECT                              (uint16_t)(0x1 << 13)    
// #define RF_IRQ_RX_TX_TIMEOUT                           (uint16_t)(0x1 << 14)       
// #define RF_IRQ_PREAMBLE_DETECTED_ADVANCED_RANGING_DONE (uint16_t)(0x1 << 15)                                 

// #define RF_BUFFER_SIZE (256u)

// /*
//  * structure to hold all the RF Module related information
//  * status is holding the value for the current state of the rf module
//  * based off of the possible sates in the state machine. Possible options:
//  * MODE_SLEEP       - radio is in sleep
//  * MODE_CALIBRATION - radio is in calibration mode
//  * MODE_STDBY_RC    - radio is in standby mode
//  * MODE_STDBY_XOSC  - radio is in standby with DC-DC regulator
//  * MODE_FS          - radio is in frequency synthesizer mode
//  * MODE_RX          - radio is in receiver mode
//  * MODE_TX          - radio is in transmission mode
//  * MODE_CAD         - radio is in CAD mode
//  * 
//  * modem_type is holding the type of modem that the radio is being set to.
//  * possible options are:
//  * PACKET_TYPE_GFSK    - modem is in GFSK mode
//  * PACKET_TYPE_LORA    - modem is in LoRa (Long range) mode
//  * PACKET_TYPE_RANGING - modem is in Ranging mode (for ranging applications)
//  * PACKET_TYPE_FLRC    - modem is in FLRC mode
//  * PACKET_TYPE_BLE     - modem is in BlueTooth Low Energy mode
//  * 
//  * rf_spi_bb is the set of spi bit bang protocol IOs
//  * 
//  * busy  pin is connected to busy pin of the SX1280
//  * reset pin is connected to reset pin of the SX1280
// */

// typedef enum {
//     RF_MODE_RESERVED0 = 0x00,
//     RF_MODE_RESERVED1,
//     RF_MODE_STDBY_RC,
//     RF_MODE_STDBY_XOSC,
//     RF_MODE_FS,
//     RF_MODE_RX,
//     RF_MODE_TX,
// } sx1280_mode_e;

// typedef enum {
//     RF_STATUS_RESERVED = 0x00,
//     RF_STATUS_CMD_SUCCESS,
//     RF_STATUS_DATA_AVAILABLE,
//     RF_STATUS_CMD_TIMEOUT,
//     RF_STATUS_CMD_PROC_ERROR,
//     RF_STATUS_CMD_EXE_ERROR,
//     RF_STATUS_TX_DONE,
// } sx1280_cmd_status_e;

// typedef enum {
//     OP_NOP = 0x00, // TODO: not sure if NOP is 0x00 or 0xFF.
//     OP_SET_SLEEP = 0x84,
//     OP_SET_STANDBY = 0x80,
//     OP_SET_FS = 0xC1,
//     OP_SET_TX = 0x83,
//     OP_SET_RX = 0x82,
//     OP_SET_PACKET_TYPE = 0x8A,
//     OP_SET_RF_FREQUENCY = 0x86,
//     OP_SET_TX_PARAMS = 0x8E,
//     OP_SET_BUFFER_BASE_ADDRESS = 0x8F,
//     OP_SET_MODULATION_PARAMS = 0x8B,
//     OP_SET_PACKET_PARAMS = 0x8C,
//     OP_SET_DIO_IRQ_PARAMS = 0x8D,
//     OP_GET_IRQ_STATUS = 0x15,
//     OP_CLR_IRQ_STATUS = 0x97,
//     OP_WRITE_BUFFER = 0x1A,
//     OP_READ_BUFFER = 0x1B,
//     OP_GET_RX_BUFFER_STATUS = 0x17,
//     OP_GET_PACKET_STATUS = 0x1D,
//     OP_GET_STATUS = 0xC0,
//     OP_WRITE_REGISTER = 0x18,
//     OP_READ_REGISTER = 0x19,
//     OP_SET_RX_DUTY_CYCLE = 0x94,
//     OP_SET_LONG_PREAMBLE = 0x9B,
//     OP_SET_CAD = 0xC5,
//     OP_SET_TX_CONTINUOUS_WAVE = 0xD1,
//     OP_SET_TX_CONTINUOUS_PREAMBLE = 0xD2,
//     OP_SET_AUTO_TX = 0x98,
//     OP_SET_AUTO_FS = 0x9E,
//     OP_GET_PACKET_TYPE = 0x03,
//     OP_SET_CAD_PARAMS = 0x88,
//     OP_GET_RSSI_INST = 0x1F,
//     OP_SET_UART_SPEED = 0x9D,
//     OP_SET_ADVANCED_RANGING = 0x9A,
// } sx1280_opcode_t;

// typedef struct rf_board rf_board_t;

// typedef struct {
//     void (*init)(rf_board_t *rf);
//     void (*transmit)(rf_board_t *rf, uint8_t *data, uint8_t length);
//     void (*receive)(rf_board_t *rf, uint8_t *buffer, uint8_t *length);
// } rf_protocol_t;

// typedef enum {
//     RF_PROTOCOL_GFSK,
//     RF_PROTOCOL_LORA
// } rf_protocol_type_t;

// typedef struct rf_msg_buffer_t {
//     uint8_t tx_buffer[RF_BUFFER_SIZE];
//     uint8_t rx_buffer[RF_BUFFER_SIZE];
//     uint16_t tx_buffer_cursor;
// } rf_msg_buffer_t;

// struct rf_board
// {
//     uint8_t         status;
//     uint8_t         modem_type;
//     rf_protocol_t  *protocol;
//     Spi            *rf_spi;
//     rf_msg_buffer_t rf_msg_buffer;
//     const pio_t       busy;      
//     const pio_t       reset;     
//     const pio_t       ncs;      
// };


// /* Functions */
// sx1280_mode_e rf_mode(uint8_t status);
// sx1280_cmd_status_e rf_cmd_status(uint8_t status);

// rf_board_t *rf_board_ctor();

// void rf_board_init(rf_board_t *rf, Spi *spi, uint32_t bit_rate, uint16_t spi_mode, rf_protocol_t *protocol);
// uint8_t sx1280_get_status(rf_board_t *r);
// void sx1280_gfsk_init(void);
// void sx1280_gfsk_tx(void);
// void sx1280_gfsk_rx(void);

// bool sx1280_is_busy(rf_board_t *rf);
// bool sx1280_execute_command(rf_board_t *rf, sx1280_opcode_t opcode, uint8_t *params, uint8_t params_length);
// bool sx1280_set_lora_tx(rf_board_t *rf, uint8_t period_base, uint16_t period_base_count);
// bool sx1280_set_lora_rx(rf_board_t *rf, uint8_t period_base, uint16_t period_base_count);
// bool sx1280_check_irq_flags(rf_board_t *rf, uint16_t flag_mask);
// uint16_t sx1280_get_irq_status(rf_board_t *rf);
// bool sx1280_clear_irq_status(rf_board_t *rf, uint16_t irq_mask);
// bool sx1280_write_buffer(rf_board_t *rf, uint8_t *data, uint8_t offset, uint8_t length);
// bool sx1280_read_buffer(rf_board_t *rf, uint8_t *data, uint8_t offset, uint8_t length);
// bool sx1280_get_rx_buffer_status(rf_board_t *rf, uint8_t *payload_length, uint8_t *rx_start_buffer_pointer);
// bool sx1280_set_standby(rf_board_t *rf, uint8_t mode);
// void rf_set_protocol(rf_board_t *rf,rf_protocol_type_t protocol_type);
// bool sx1280_write_register(rf_board_t *rf, uint16_t addr, uint8_t *data, uint8_t length);
// bool sx1280_read_register(rf_board_t *rf, uint16_t addr, uint8_t *data, uint8_t length);

// bool sx1280_set_dio_irq_params(rf_board_t *rf, uint16_t irq_mask, uint16_t dio1_mask, uint16_t dio2_mask, uint16_t dio3_mask);
// uint8_t sx1280_set_packet_type(rf_board_t *rf, uint8_t packet_type);
// uint8_t sx1280_get_packet_type(rf_board_t *rf, uint8_t *packet_type);
// uint8_t sx1280_get_packet_status(rf_board_t *rf, uint8_t *packet_status);
// bool sx1280_set_rf_frequency(rf_board_t *rf, uint32_t frequency);
// uint8_t sx1280_set_sleep(rf_board_t *rf, uint8_t sleep_config);

// void gfsk_init(rf_board_t *rf);
// void gfsk_transmit(rf_board_t *rf, uint8_t *data, uint8_t length);
// void gfsk_receive(rf_board_t *rf, uint8_t *buffer, uint8_t *length);

// void lora_init(rf_board_t *rf);
// void lora_tx_init(rf_board_t *rf);
// void lora_rx_init(rf_board_t *rf);
// void lora_transmit(rf_board_t *rf, uint8_t *data, uint8_t length);
// void lora_receive(rf_board_t *rf, uint8_t *buffer, uint8_t *length);

// void spi_write(spi_bb_t spi, uint8_t data);
// void spi_bb_read(spi_bb_t spi, uint8_t *data, uint8_t length);
// void spi_bb_write(spi_bb_t spi, uint8_t *data, uint8_t length);
// #endif /* RF_H */