// #include "rf.h"
// #include <stddef.h>
// #include <string.h>
// #include "logging.h"

// #define assert(expr) { if (!(expr)) { LOG("ASSERT FAILED: " #expr); } while (!(expr)) {} }

// #define RF_MODE_MASK (0xE0)
// #define RF_CMD_STATUS_MASK (0x1C)

// inline sx1280_mode_e rf_mode(uint8_t status)
// {
//     return (status & RF_MODE_MASK) >> 5;
// }

// inline sx1280_cmd_status_e rf_cmd_status(uint8_t status)
// {
//     return (status & RF_CMD_STATUS_MASK) >> 2;
// }

// static rf_board_t sx1280_global = {
//     .busy = BASESTATION_RF_BUSY,
//     .reset = BASESTATION_RF_D0,
//     .ncs = BASESTATION_RF_NCS,
//     .rf_spi = SPI0
// };
    

// rf_board_t *rf_board_ctor()
// {
//     return &sx1280_global;
// }


// /* STATIC FUNCTIONS */
// static void rf_tx_buffer_clear(rf_msg_buffer_t *msg_buffer)
// {
//     assert(msg_buffer != NULL);
//     for (uint16_t i = 0; i < RF_BUFFER_SIZE; i++)
//     {
//         msg_buffer->tx_buffer[i] = 0x00;
//     }
//     msg_buffer->tx_buffer_cursor = 0;
// }

// static bool rf_tx_buffer_pack_byte(rf_msg_buffer_t *msg_buffer, uint8_t byte)
// {
//     assert(msg_buffer != NULL);
//     if (msg_buffer->tx_buffer_cursor >= RF_BUFFER_SIZE)
//         return false;
//     msg_buffer->tx_buffer[msg_buffer->tx_buffer_cursor] = byte;
//     msg_buffer->tx_buffer_cursor++;
//     return true;
// }

// static int16_t rf_tx_buffer_pack_data(rf_msg_buffer_t *msg_buffer, void *data, uint16_t data_size)
// {
//     assert(msg_buffer != NULL);
//     assert(data != NULL || data_size == 0);
//     uint16_t i = 0;
//     for (; (i < data_size) && (msg_buffer->tx_buffer_cursor < RF_BUFFER_SIZE); i++)
//     {
//         msg_buffer->tx_buffer[msg_buffer->tx_buffer_cursor] = ((uint8_t *)data)[i];
//         msg_buffer->tx_buffer_cursor++;
//     }
//     return i;
// }

// static void rf_rx_buffer_clear(rf_msg_buffer_t *msg_buffer)
// {
//     assert(msg_buffer != NULL);
//     for (uint16_t i = 0; i < RF_BUFFER_SIZE; i++)
//     {
//         msg_buffer->rx_buffer[i] = 0x00;
//     }
// }

// static void rf_transmit_buffer(Spi *spi, rf_msg_buffer_t *msg_buffer, uint16_t command_length)
// {
//     assert(spi != NULL);
//     assert(msg_buffer != NULL);
//     assert(command_length <= RF_BUFFER_SIZE);
    
//     // Clear receive buffer before starting
//     rf_rx_buffer_clear(msg_buffer);
    
//     pio_clr(BASESTATION_RF_NCS);
//     while (pio_read(BASESTATION_RF_BUSY)); // wait until busy is 0
    
//     for (uint16_t i = 0; i < command_length; i++)
//     {
//         // Store received byte directly
//         msg_buffer->rx_buffer[i] = spi_transfer_byte(spi, msg_buffer->tx_buffer[i], 0);
//         msg_buffer->rx_buffer[i] = spi_transfer_byte(spi, msg_buffer->tx_buffer[i], 0);
//     }
    
//     pio_set(BASESTATION_RF_NCS);
// }

// bool sx1280_is_busy(rf_board_t *rf)
// {
//     uint32_t timeout = 5000;

//     volatile bool isBusy = pio_read(rf->busy);
//     while (isBusy == 1)
//     {
//         if (--timeout == 0)
//         {
//             return true;
//         }
//         delay_ms(1);
//         isBusy = pio_read(rf->busy);
//     }
//     return false;
// }

// bool sx1280_execute_command(rf_board_t *rf, sx1280_opcode_t opcode, uint8_t *params, uint8_t params_length)
// {
//     assert(rf != NULL);
//     assert(params != NULL || params_length == 0);
//     // if (sx1280_is_busy(rf))
//     // {
//     //     LOG("SX1280 BUSY");
//     //     return false;
//     // }

//     // send opcode byte
//     rf_tx_buffer_clear(&rf->rf_msg_buffer);
//     rf_tx_buffer_pack_byte(&rf->rf_msg_buffer, opcode);
    
//     // then send args for opcode
//     rf_tx_buffer_pack_data(&rf->rf_msg_buffer, params, params_length);
//     rf_transmit_buffer(rf->rf_spi, &rf->rf_msg_buffer, RF_BUFFER_SIZE);
//     return true;
// }

// bool sx1280_set_rf_frequency(rf_board_t *rf, uint32_t frequency)
// {
//     LOG(__func__);
//     pio_clr(BASESTATION_RF_NCS);

//     spi_transfer_byte(rf->rf_spi, OP_SET_RF_FREQUENCY, 0);
//     delay_ms(1);
//     spi_transfer_byte(rf->rf_spi, (frequency >> 24) & 0xFF, 0);
//     delay_ms(1);
//     spi_transfer_byte(rf->rf_spi, (frequency >> 16) & 0xFF, 0);
//     delay_ms(1);
//     spi_transfer_byte(rf->rf_spi, (frequency >> 8) & 0xFF, 0);
//     delay_ms(1);
//     spi_transfer_byte(rf->rf_spi, frequency & 0xFF, 0);
//     delay_ms(1);

//     pio_set(BASESTATION_RF_NCS);
//     return 1;
// }

// static bool sx1280_set_buffer_base_address(rf_board_t *rf, uint8_t tx_base_addr, uint8_t rx_base_addr)
// {
//     LOG(__func__);
//     pio_clr(BASESTATION_RF_NCS);

//     spi_transfer_byte(rf->rf_spi, OP_SET_BUFFER_BASE_ADDRESS, 0);
//     delay_ms(1);
//     spi_transfer_byte(rf->rf_spi, tx_base_addr, 0);
//     delay_ms(1);
//     spi_transfer_byte(rf->rf_spi, rx_base_addr, 0);
//     delay_ms(1);

//     pio_set(BASESTATION_RF_NCS);
//     return 1;
// }

// static bool sx1280_set_modulation_params(rf_board_t *rf, uint8_t spreadingFactor, uint8_t bandwidth, uint8_t codingRate)
// {
//     LOG(__func__);
//     pio_clr(BASESTATION_RF_NCS);

//     spi_transfer_byte(rf->rf_spi, OP_SET_MODULATION_PARAMS, 0);
//     delay_ms(1);
//     spi_transfer_byte(rf->rf_spi, spreadingFactor, 0);
//     delay_ms(1);
//     spi_transfer_byte(rf->rf_spi, bandwidth, 0);
//     delay_ms(1);
//     spi_transfer_byte(rf->rf_spi, codingRate, 0);
//     delay_ms(1);

//     pio_set(BASESTATION_RF_NCS);
//     return 1;
// }

// static bool sx1280_set_packet_params(rf_board_t *rf, uint8_t *packet_params)
// {
//     LOG(__func__);
//     pio_clr(BASESTATION_RF_NCS);

//     spi_transfer_byte(rf->rf_spi, OP_SET_PACKET_PARAMS, 0);
//     delay_ms(1);

//     // For packet params length
//     for(int i = 0; i < 5; i++) 
//     {
//         spi_transfer_byte(rf->rf_spi, packet_params[i], 0);
//         delay_ms(1);
//     }
    
//     pio_set(BASESTATION_RF_NCS);
//     return 1;
// }

// static bool sx1280_set_tx_params(rf_board_t *rf, uint8_t power, uint8_t ramp_time)
// {
//     LOG(__func__);
//     uint8_t tx_params[2] = {power, ramp_time};
//     while(sx1280_is_busy(rf));

//     pio_clr(BASESTATION_RF_NCS);

//     spi_transfer_byte(rf->rf_spi, OP_SET_TX_PARAMS, 0);
//     delay_ms(1);
//     spi_transfer_byte(rf->rf_spi, tx_params[0], 0);
//     delay_ms(1);
//     spi_transfer_byte(rf->rf_spi, tx_params[1], 0);
//     delay_ms(1);
//     pio_set(BASESTATION_RF_NCS);
    
//     return 1;

// }
// bool sx1280_set_dio_irq_params(rf_board_t *rf, uint16_t irq_mask, uint16_t dio1_mask, uint16_t dio2_mask, uint16_t dio3_mask)
// {
//     uint8_t irq_params[8] = {
//         (uint8_t)(irq_mask >> 8) & 0x00FF, (uint8_t)irq_mask & 0x00FF,
//         (uint8_t)(dio1_mask >> 8) & 0x00FF, (uint8_t)dio1_mask & 0x00FF,
//         (uint8_t)(dio2_mask >> 8) & 0x00FF, (uint8_t)dio2_mask & 0x00FF,
//         (uint8_t)(dio3_mask >> 8) & 0x00FF, (uint8_t)dio3_mask & 0x00FF};

//     pio_clr(BASESTATION_RF_NCS);
//     spi_transfer_byte(rf->rf_spi,OP_SET_DIO_IRQ_PARAMS,0);
//     delay_ms(1);
//     for (uint8_t i = 0; i < 8; i++)
//     {
//         spi_transfer_byte(rf->rf_spi, irq_params[i], 0);
//         delay_ms(1);
//     }
//     pio_set(BASESTATION_RF_NCS);
//     return 1;
// }

// uint8_t lora_read_data_buffer(rf_board_t *rf, uint8_t *buffer, uint8_t *length)
// {
//     LOG(__func__);
//     uint8_t buffer_length, buffer_offset;
//     sx1280_get_rx_buffer_status(rf, &buffer_length, &buffer_offset);
//     sx1280_read_buffer(rf, buffer, buffer_offset, buffer_length);
//     *length = buffer_length;
//     return buffer_length;
// }

// /* PUBLIC FUNCTIONS */

// bool sx1280_get_rx_buffer_status(rf_board_t *rf, uint8_t *payload_length, uint8_t *rx_start_buffer_pointer)
// {
//     pio_clr(BASESTATION_RF_NCS);

//     uint8_t nops[3] = {OP_NOP, OP_NOP, OP_NOP};
//     spi_transfer_byte(rf->rf_spi, OP_GET_RX_BUFFER_STATUS, 0);
//     delay_ms(1);

//     spi_transfer_byte(rf->rf_spi, nops[0], 0);
//     delay_ms(1);
//     *payload_length = spi_transfer_byte(rf->rf_spi, nops[1], 0);
//     delay_ms(1);
//     *rx_start_buffer_pointer = spi_transfer_byte(rf->rf_spi, nops[2], 0);

//     return 1;
// }

// bool sx1280_set_regulator_mode(rf_board_t *rf, uint8_t mode)
// {
//     LOG(__func__);

//     // wait for busy pin to clear
//     while (sx1280_is_busy(rf));

//     // pull nCS low
//     pio_clr(rf->ncs);

//     // send opcode
//     spi_transfer_byte(rf->rf_spi, 0x96, 0); // OP_SET_REGULATOR_MODE = 0x96
//     delay_us(1);

//     // send mode
//     spi_transfer_byte(rf->rf_spi, mode, 0); // 0x00 = LDO, 0x01 = DC-DC
//     delay_us(1);

//     // set nCS high
//     pio_set(rf->ncs);

//     // wait again for radio ready
//     while (sx1280_is_busy(rf));

//     return true;
// }

// bool sx1280_read_register(rf_board_t *rf, uint16_t addr, uint8_t *data, uint8_t length)
// {
//     // wait for busy pin to go low
//     while (sx1280_is_busy(rf));

//     // pull CS low
//     pio_clr(rf->ncs);

//     // send read register opcode
//     spi_transfer_byte(rf->rf_spi, 0x19, 0); // OP_READ_REGISTER = 0x19
//     delay_us(1);

//     // send address MSB then LSB
//     spi_transfer_byte(rf->rf_spi, (addr >> 8) & 0xFF, 0); // MSB
//     spi_transfer_byte(rf->rf_spi, addr & 0xFF, 0);        // LSB
//     delay_us(1);

//     // send dummy byte for status
//     spi_transfer_byte(rf->rf_spi, 0x00, 0);
//     delay_us(1);

//     // read back data
//     for (uint8_t i = 0; i < length; i++) {
//         data[i] = spi_transfer_byte(rf->rf_spi, 0x00, 1);
//         delay_us(1);
//     }

//     // release CS
//     pio_set(rf->ncs);

//     // wait for busy pin to go low again
//     while (sx1280_is_busy(rf));

//     return true;
// }



// void lora_init(rf_board_t *rf)
// {
//     while (sx1280_is_busy(rf))
//     {
//         delay_ms(1);
//     }

//     LOG(__func__);

//     // if (!sx1280_set_standby(rf, 0x01))
//     // {
//     //     LOG("Set standby fail");
//     // } // RF_MODE_STDBY_RC should be 0x00

//     // sx1280_set_regulator_mode(rf, 0x01); // Set regulator mode to DC-DC

//     // Set FS
//     spi_transfer_byte(rf->rf_spi, OP_SET_FS, 0);
//     delay_ms(1);

//     uint8_t status = sx1280_get_status(rf);
//     LOG("Setting Standby to FS:");
//     LOGh(status);

//     while (sx1280_is_busy(rf))
//     {
//         delay_ms(1);
//     }

//     if (!sx1280_set_standby(rf, 0x00))
//     {
//         LOG("Set standby fail");
//     } // RF_MODE_STDBY_RC should be 0x00

//     status = sx1280_get_status(rf);
//     LOG("Setting Standby to RC:");
//     LOGh(status);

//     // Wait for the radio to be ready
//     // while (sx1280_is_busy(rf))
//     // {
//     //     delay_ms(1);
//     // }

//     // Set packet type to LoRa
//     if (!sx1280_set_packet_type(rf, 0x01))
//     {
//         LOG("Set packet type fail");
//     }

//     //Set RF frequency to 2.4GHz band
//     if (!sx1280_set_rf_frequency(rf, 0xB89D89))
//     {
//         LOG("RF Frequency set failure");
//     }

//     // Wait for the radio to be ready
//     while (sx1280_is_busy(rf))
//     {
//         delay_ms(1);
//     }

//     // set TX power and ramp time
//     if (!sx1280_set_tx_params(rf, 0x1F, 0xE0)) // Max power, 200us ramp
//     {
//         LOG("lora_tx_init: set tx params failed\n");
//     }

//     // Set buffer base addresses
//     if (!sx1280_set_buffer_base_address(rf, 0x00, 0x00))
//     {
//         LOG("Set buffer bade address fail");
//     }

//     status = sx1280_get_status(rf);
//     LOG("\nSET BUFFER BASE ADDRESS:");
//     LOGh(status);

//     // Wait for the radio to be ready
//     while (sx1280_is_busy(rf))
//     {
//         delay_ms(1);
//     }

//     //Configure modulation
//     if (!sx1280_set_modulation_params(rf, 
//         0x70,   // SF7
//         0x0A,   // 812.5 kHz bandwidth
//         0x01    // CR 4/5
//     ))
//     {
//         LOG("Set modulation params fail");
//     }

//     status = sx1280_get_status(rf);
//     LOG("\nSET MOD PARAMS:");
//     LOGh(status);

//     // Write register

//     uint8_t reg_data[1] = {0x37};
//     if (!sx1280_write_register(rf, 0x925, reg_data, sizeof(reg_data))) {
//         LOG("Write register fail");
//     }

//     status = sx1280_get_status(rf);
//     LOG("\nSET REG1:");
//     LOGh(status);

//     reg_data[0] = 0x01;
//     if (!sx1280_write_register(rf, 0x093C, reg_data, sizeof(reg_data))) {
//         LOG("Write register fail");
//     }

//     status = sx1280_get_status(rf);
//     LOG("\nSET REG2:");
//     LOGh(status);

//     // Wait for the radio to be ready
//     while (sx1280_is_busy(rf))
//     {
//         delay_ms(1);
//     }

//     // Configure packet parameters
//     uint8_t packet_params[5] = {
//         0x0C,
//         0x00,
//         0x0B,   // 11 bytes
//         0x20,   // CRC enabled (0x20 for ON)
//         0x40
//     };

//     sx1280_set_packet_params(rf, packet_params);

//     // Wait for the radio to be ready
//     while (sx1280_is_busy(rf))
//     {
//         delay_ms(1);
//     }

    
// }

// uint8_t sx1280_get_status(rf_board_t *rf)
// {
//     LOG(__func__);
//     assert(rf != NULL);
//     while (sx1280_is_busy(rf))
//     {
//         continue;
//     }
//     pio_clr(rf->ncs);
//     delay_ms(1);

//     uint8_t status = spi_transfer_byte(rf->rf_spi, OP_GET_STATUS, 1);
//     delay_ms(1);
//     pio_set(rf->ncs);
//     delay_ms(1);
//     return status;
// }
// bool sx1280_set_standby(rf_board_t *rf, uint8_t standby_config)
// {
//     bool result = false;
//     LOG(__func__);
//     while(pio_read(rf->busy)); 
//     pio_clr(rf->ncs);
//     spi_transfer_byte(rf->rf_spi, OP_SET_STANDBY, 0);
//     delay_ms(1);
//     result = spi_transfer_byte(rf->rf_spi, standby_config, 1);
//     delay_ms(1);

//     pio_set(rf->ncs);
//     return result;
    
    
//     //return sx1280_execute_command(rf, OP_SET_STANDBY, &standby_config, 1);
// }
// uint8_t sx1280_set_sleep(rf_board_t *rf, uint8_t sleep_config)
// {
//     LOG(__func__);
//     while(pio_read(BASESTATION_RF_BUSY)); // wait busy
//     pio_clr(BASESTATION_RF_NCS);

//     spi_transfer_byte_simple(rf->rf_spi, OP_SET_SLEEP);
//     uint8_t status = spi_transfer_byte_simple(rf->rf_spi, sleep_config);

//     pio_set(BASESTATION_RF_NCS);
//     return status;
// }

// uint8_t sx1280_set_packet_type(rf_board_t *rf, uint8_t packetType)
// {
//     LOG(__func__);
//     assert(rf != NULL);

//     while(pio_read(rf->busy)); // wait busy
//     pio_clr(rf->ncs);
//     delay_us(100);
//     // [first, second, third] -> rdr: [status or nth, nth, data (get_packet_type)]
//     // rdr: [status, status, status] ????
//     uint8_t status = spi_transfer_byte(rf->rf_spi, OP_SET_PACKET_TYPE, 0);
//     // LOG("SPI Transfer: Received byte 1");
//     delay_ms(1);
//     // LOGh(status);
//     status = spi_transfer_byte(rf->rf_spi, packetType, 1);
//     delay_ms(1);
//     // LOG("SPI Transfer: Received byte 2");
//     // LOGh(status);

//     // uint8_t params[] = {packetType};
//     // sx1280_execute_command(rf, OP_SET_PACKET_TYPE, params, 1);
//     delay_us(100);
//     pio_set(rf->ncs);
//     //while(pio_read(rf->busy));
//     return status;
//     // return sx1280_execute_command(rf, OP_SET_PACKET_TYPE, &packetType, 1);
// }


// uint8_t sx1280_get_packet_type(rf_board_t *rf, uint8_t *packet_type) 
// {
//     LOG(__func__);

//     // Wait for radio not busy
//     //while(pio_read(rf->busy));
    
//     // Select device
//     pio_clr(rf->ncs);
//     delay_ms(1);

//     uint8_t status = spi_transfer_byte(rf->rf_spi, 0x03, 0);
//     LOG("GET PACKET TYPE, STATUS 1:");
//     LOGd(status);
//     delay_ms(1);

//     status = spi_transfer_byte(rf->rf_spi, 0x00, 0);
//     LOG("GET PACKET TYPE, STATUS 2:");
//     LOGd(status);
//     delay_ms(1);

//     *packet_type = spi_transfer_byte(rf->rf_spi, 0x00, 1);
//     LOG("GET PACKET TYPE, PACKET TYPE:");
//     LOGd(*packet_type);
//     delay_ms(1);
    
//     // Deselect device
//     delay_us(100);
//     pio_set(rf->ncs);
    

//     // while(pio_read(rf->busy)){
//     //     continue;
//     // };
    
//     return *packet_type;
// }

// uint8_t sx1280_get_packet_status(rf_board_t *rf, uint8_t *packet_status)
// {
//     LOG(__func__);
//     assert(packet_status);
//     pio_clr(BASESTATION_RF_NCS);
//     // This has to send 6 NOP commands
//     // to get the packet status
//     // The first two bytes are status and command status
//     // The next 5 bytes are the packet status
//     // The last byte is the CRC status
//     uint8_t nops[] = {OP_NOP, OP_NOP, OP_NOP, OP_NOP, OP_NOP, OP_NOP};
//     spi_transfer_byte(rf->rf_spi, OP_GET_PACKET_STATUS, 0);
//     delay_ms(1);
//     for (int i = 0; i < 6; i++)
//     {
//         spi_transfer_byte(rf->rf_spi, nops[i], 0);
//         delay_ms(1);
//     }
//     pio_set(BASESTATION_RF_NCS);
//     // Wait for the command to complete
//     return 1;
// }

// uint16_t sx1280_get_irq_status(rf_board_t *rf)
// {
//     pio_clr(BASESTATION_RF_NCS);

//     spi_transfer_byte(rf->rf_spi, OP_GET_IRQ_STATUS, 0);
//     delay_ms(1);

//     spi_transfer_byte(rf->rf_spi, OP_NOP, 0); // dummy read for status
//     delay_ms(1);

//     uint8_t irq_msb = spi_transfer_byte(rf->rf_spi, OP_NOP, 0);
//     delay_ms(1);
//     uint8_t irq_lsb = spi_transfer_byte(rf->rf_spi, OP_NOP, 1);
//     delay_ms(1);

//     pio_set(BASESTATION_RF_NCS);

//     return (irq_msb << 8) | irq_lsb;
// }


// bool sx1280_clear_irq_status(rf_board_t *rf, uint16_t irqMask)
// {
//     pio_clr(BASESTATION_RF_NCS);
//     uint8_t clear_params[2] = {
//         (irqMask & 0xFF00) >> 8,
//         irqMask & 0x00FF};
//     spi_transfer_byte(rf->rf_spi, OP_CLR_IRQ_STATUS, 0);
//     delay_ms(1);
//     spi_transfer_byte(rf->rf_spi, clear_params[0], 0);
//     delay_ms(1);  
//     spi_transfer_byte(rf->rf_spi, clear_params[1], 1);
//     delay_ms(1);
//     pio_set(BASESTATION_RF_NCS);  
//     return 1;
// }

// bool sx1280_write_buffer(rf_board_t *rf, uint8_t *data, uint8_t offset, uint8_t length)
// {

//     while(sx1280_is_busy(rf));

//     pio_clr(BASESTATION_RF_NCS);

//     spi_transfer_byte(rf->rf_spi, OP_WRITE_BUFFER, 0);
//     delay_ms(1);
//     spi_transfer_byte(rf->rf_spi, offset, 0);
//     delay_ms(1);
//     for (uint8_t i = 0; i < length; i++)
//     {
//         spi_transfer_byte(rf->rf_spi, data[i], 0);
//         delay_ms(1);
//     }

//     pio_set(BASESTATION_RF_NCS);
//     delay_ms(1);

//     while(sx1280_is_busy(rf));

//     return 1;
// }

// bool sx1280_read_buffer(rf_board_t *rf, uint8_t *data, uint8_t offset, uint8_t length)
// {
//     pio_clr(BASESTATION_RF_NCS);

//     spi_transfer_byte(rf->rf_spi, OP_READ_BUFFER, 0);
//     delay_ms(1);
//     spi_transfer_byte(rf->rf_spi, offset, 0);
//     delay_ms(1);
//     spi_transfer_byte(rf->rf_spi, OP_NOP, 0);
//     delay_ms(1);

//     for (uint8_t i = 0; i < length; i++)
//     {
//         data[i] = spi_transfer_byte(rf->rf_spi, OP_NOP, 1);
//         delay_ms(1);
//     }

//     pio_set(BASESTATION_RF_NCS);

//     return 1;
// }

// bool sx1280_set_lora_tx(rf_board_t *rf, uint8_t periodBase, uint16_t periodBaseCount)
// {
//     LOG(__func__);
//     pio_clr(BASESTATION_RF_NCS);
//     uint8_t tx_params[3] = {
//         periodBase,
//         (periodBaseCount >> 8) & 0xFF,
//         periodBaseCount & 0xFF};

//     spi_transfer_byte(rf->rf_spi,OP_SET_TX,0);
//     delay_ms(1);
//     spi_transfer_byte(rf->rf_spi, tx_params[0], 0);
//     delay_ms(1);
//     spi_transfer_byte(rf->rf_spi, tx_params[1], 0);
//     delay_ms(1);
//     spi_transfer_byte(rf->rf_spi, tx_params[2], 1);
//     delay_ms(1);
//     pio_set(BASESTATION_RF_NCS);
//     return 1;
// }

// bool sx1280_set_lora_rx(rf_board_t *rf, uint8_t periodBase, uint16_t periodBaseCount)
// {
//     pio_clr(BASESTATION_RF_NCS);
//     uint8_t rx_params[3] = {
//         periodBase,
//         (periodBaseCount >> 8) & 0xFF,
//         periodBaseCount & 0xFF};

//     spi_transfer_byte(rf->rf_spi, OP_SET_RX, 0);
//     delay_ms(1);
//     spi_transfer_byte(rf->rf_spi, rx_params[0], 0);
//     delay_ms(1);
//     spi_transfer_byte(rf->rf_spi, rx_params[1], 0);
//     delay_ms(1);   
//     spi_transfer_byte(rf->rf_spi, rx_params[2], 0);
//     delay_ms(1);
//     pio_set(BASESTATION_RF_NCS);
//     return 1;
// }

// bool sx1280_write_register(rf_board_t *rf, uint16_t addr, uint8_t *data, uint8_t length)
// {
//     // respect busy pin before starting
//     while (sx1280_is_busy(rf));
//     pio_clr(rf->ncs);

//     // opcode for write register
//     spi_transfer_byte(rf->rf_spi, 0x18, 0); // OP_WRITE_REGISTER = 0x18
//     delay_us(1);

//     // 2 bytes: address MSB first
//     spi_transfer_byte(rf->rf_spi, (addr >> 8) & 0xFF, 0); // MSB
//     spi_transfer_byte(rf->rf_spi, addr & 0xFF, 0);        // LSB
//     delay_us(1);

//     // write data bytes
//     for (uint8_t i = 0; i < length; i++) {
//         spi_transfer_byte(rf->rf_spi, data[i], 0);
//     }

//     pio_set(rf->ncs);

//     // respect busy pin after
//     while (sx1280_is_busy(rf));
//     return true;
// }


// void lora_transmit(rf_board_t *rf, uint8_t *data, uint8_t length)
// {
//     LOG(__func__); // Log that we're entering lora_transmit

//     sx1280_set_dio_irq_params(rf,
//         RF_IRQ_RX_DONE | RF_IRQ_RX_TX_TIMEOUT,
//         RF_IRQ_RX_DONE,
//         RF_IRQ_RX_TX_TIMEOUT,
//         0);

//     uint8_t status = sx1280_get_irq_status(rf);
//     LOG("After setting DIO IRQ:");
//     LOGh(status);

    

//     sx1280_clear_irq_status(rf, 0xFFFF); // Clear any previous IRQs


//     // Write the actual data to be transmitted into the radio's TX buffer
//     if (!sx1280_write_buffer(rf, data, 0, length)) {
//         LOG("write buffer failed");
//     }

//     sx1280_clear_irq_status(rf, 0xFFFF);

//     // Finally, start the transmission with a timeout
//     // 0x02 = period base (15.625us steps), 0x01F4 = 500 steps ≈ 7.8ms TX window
//     if (!sx1280_set_lora_tx(rf, 0x03, 0x01)) {
//         LOG("set lora tx failed");
//     }
//     status = sx1280_get_status(rf);
//     LOG("After setting LORA TX:");
//     LOGh(status);

//     status = sx1280_get_irq_status(rf);
//     LOG("IRQ Status after setting LORA tx:");
//     LOGh(status);


//     // Confirm function finished
//     LOG("End of Lora Transmit");
// }


// void lora_receive(rf_board_t *rf, uint8_t *buffer, uint8_t *length)
// {
//     // Configure IRQs for reception
//     sx1280_set_dio_irq_params(rf,
//         RF_IRQ_RX_DONE | RF_IRQ_RX_TX_TIMEOUT,
//         RF_IRQ_RX_DONE,
//         RF_IRQ_RX_TX_TIMEOUT,
//         0);
    
//     sx1280_set_lora_rx(rf, 0x02, 0);

//     // Wait for reception or timeout
//     // while (!sx1280_check_irq_flags(rf, RF_IRQ_RX_DONE)) {
//     //     if (sx1280_check_irq_flags(rf, RF_IRQ_RX_TX_TIMEOUT | RF_IRQ_CRC_ERROR)) {
//     //         *length = 0;
//     //         return;
//     //     }
//     //     delay_ms(1);
//     // }

//     // Clear any pending IRQs
//     sx1280_clear_irq_status(rf, 0xFFFF);

//     // Read received data
//     uint8_t rx_length, rx_offset;
//     sx1280_get_rx_buffer_status(rf, &rx_length, &rx_offset);
//     sx1280_read_buffer(rf, buffer, rx_offset, rx_length);
//     *length = rx_length;


//     // Clear IRQ flags
//     sx1280_clear_irq_status(rf, RF_IRQ_RX_DONE | RF_IRQ_RX_TX_TIMEOUT | RF_IRQ_CRC_ERROR);
// }

// // Main RF board initialization function
// void rf_board_init(rf_board_t *rf, Spi *spi, uint32_t bit_rate, uint16_t spi_mode, rf_protocol_t *protocol)
// {
//     LOG("RF Module: initializing SPI");
//     // Initialize spi
//     rf->rf_spi = spi;                         // TODO: confirm if rf uses SPI0 or SPI1
//     spi_conf(rf->rf_spi, bit_rate, spi_mode); //bitrate is correct, spi mode is correct
//     delay_ms(1000); // needed for SPI to setup

//     // rf->protocol = protocol;

//     // pio_init(rf->busy, PIO_INPUT);
//     // pio_init(rf->reset, PIO_OUTPUT);

//     // delay_ms(1000);
 
//     // if (sx1280_is_busy(rf)) {
//     //     LOG("PRE-RESET: BUSY IS HIGH");
//     // } else {
//     //     LOG("PRE-RESET: BUSY IS LOW");
//     // }

//     // pio_clr(rf->reset);
//     // delay_ms(1);
//     // pio_set(rf->reset);
//     // delay_ms(1);

//     // if (sx1280_is_busy(rf)) {
//     //     LOG("POST-RESET: BUSY IS HIGH");
//     // } else {
//     //     LOG("POST-RESET: BUSY IS LOW");
//     // }

//     // LOG("RF Module: initializing LORA Protocol");
//     // rf->protocol->init(rf);
// }

// /*
// Lora related initialization functions
// */

// void lora_tx_init(rf_board_t *rf)
// {
//     lora_init(rf);

//     LOG(__func__);

    

//     // Wait for the radio to be ready
//     while (sx1280_is_busy(rf))
//     {
//         delay_ms(1);
//     }

//     // Configure IRQ for TX
//     if (sx1280_set_dio_irq_params(rf,
//         RF_IRQ_TX_DONE | RF_IRQ_RX_TX_TIMEOUT,  // IRQ mask (only TX done & timeout)
//         RF_IRQ_TX_DONE,                         // DIO1 mask (only TX done)
//         RF_IRQ_RX_TX_TIMEOUT,                   // DIO2 mask (only timeout)
//         0))                                     // DIO3 not used
//         {
//             LOG("lora_tx_init: set dio irq params failed\n");
//         }

//     while (sx1280_is_busy(rf))
//     {
//         delay_ms(1);
//     }
// }

// void lora_rx_init(rf_board_t *rf)
// {
//     LOG(__func__);
//     lora_init(rf);

//     // Configure IRQ for lora
//     if(!sx1280_set_dio_irq_params(rf,
//         RF_IRQ_RX_DONE | RF_IRQ_RX_TX_TIMEOUT | RF_IRQ_CRC_ERROR,
//         RF_IRQ_RX_DONE,
//         RF_IRQ_RX_TX_TIMEOUT | RF_IRQ_CRC_ERROR,
//         0)){
//         LOG("lora_rx_init: set dio irq params failed\n");
//         };
// }

// bool sx1280_check_irq_flags(rf_board_t *rf, uint16_t flag_mask) {
//     uint16_t irq_status = sx1280_get_irq_status(rf);
//     return (irq_status & flag_mask) != 0;
// }


// void sx1280_wait_for_busy(rf_board_t *rf) {
//     LOG(__func__);
//     while(sx1280_is_busy(rf));
// }