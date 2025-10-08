#include "delay.h"
#include "pio.h"
#include "lora.h"
#include "spi.h"
#include "robot_assert.h"
#include "logging.h"
#include "interrupts.h"
#include "basestation.h"
#include "test_pins.h"
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "common.h"
#include "uart.h"
#include "scheduler.h"

// rf_board_t *rf = NULL;
// rf_protocol_t tx_lora_protocol = {.init = lora_tx_init, .receive = lora_receive, .transmit = lora_transmit};

#define RX_BUFFER_SIZE 1026
uint8_t lora_buffer[RX_BUFFER_SIZE]; //unsure of size
uint8_t lora_buffer_length_received;
uint16_t count= 0 ; 

rf_command_packet_t rf_command_packet_global = {0};

volatile unsigned short command_byte_counter = 0;
volatile bool cmd_msg_ready = false;
volatile uint8_t rx_buffer[RX_BUFFER_SIZE];
volatile uint16_t rx_head = 0;
volatile uint16_t rx_tail = 0;

void uart_handler(uint8_t data);
void print_command(rf_command_packet_t* cmd);



/**
 * @brief Takes the command bytes from an array and populates a rf_command_packet type object 
 * @param bytes The array of the recieved command bytes
 * @param out The rf_command
 * Maps each byte into the correct command fields.
 */

void unmask_command(const uint8_t* bytes, rf_command_packet_t* out) {
    out->crc      = bytes[0] | (bytes[1] << 8);
    out->id       = bytes[2] & 0x0F;
    out->forward  = (bytes[2] >> 4) & 0x0F;
    out->left     = bytes[3] & 0x0F;
    out->rotation = (bytes[3] >> 4) & 0x0F;
    out->dribbler = bytes[4] & 0x03;
    out->chipper  = (bytes[4] >> 2) & 0x03;
    out->kicker   = (bytes[4] >> 4) & 0x0F;

}


/**
 * @brief UART interrupt handler 
 *
 * Places a byte recieved over UART into a circular array
 *
 * @param data The byte received on the UART RX line.
 */

void uart_handler(uint8_t data) {
        uint16_t next_head = (rx_head + 1) % RX_BUFFER_SIZE;
        if (next_head != rx_tail) {
            rx_buffer[rx_head] = data;
            rx_head = next_head;
        }
}

/**
 * @brief Assembles complete packets byte-by-byte.
 *
 * Adds a recieved byte into the global command packet. 
 * Once a full command is assembled, it sets the cmd_msg_ready flag.
 *  It ignores input if a packet is incomplete. 
 *
 * @param data The next byte from the UART buffer
 */

void rx_handler(int8_t data) {

        if (cmd_msg_ready) {
            //wait until the current command is procesed before overwriting fields from the previous packet 
            return;
        }

    rf_command_packet_global.bytes[command_byte_counter] = data;
    command_byte_counter++;

    if (command_byte_counter >= COMMAND_SIZE) {
        command_byte_counter = 0;
        cmd_msg_ready = true;
    }
}

/**
 * @brief Main polling loop
 * 
 * Takes bytes from the UART buffer, processes command bytes,
 * verifies CRC, and prints parsed command if valid.
 */
void loop(void) {

    if (rx_tail == rx_head){
        return;
    }
    // LOG("inside loop");
    int8_t data; 

    __disable_irq(); 
    data = rx_buffer[rx_tail];
    rx_tail = (rx_tail + 1) % RX_BUFFER_SIZE;
    __enable_irq();   
    
    rx_handler(data);

    if (cmd_msg_ready) {
        cmd_msg_ready = false;
        //get the crc from the last three bytes
        uint16_t crc_calc = crc16_ccitt(&rf_command_packet_global.bytes[2], 3);

        //reconstruct the stored crc from the first two bytes

        uint16_t crc_received = rf_command_packet_global.bytes[0] | (rf_command_packet_global.bytes[1] << 8);
        rf_command_packet_t cmd_packet = {0};
        
        unmask_command(rf_command_packet_global.bytes, &cmd_packet);

        if (crc_calc == crc_received) {
            print_command(&cmd_packet);
        }else {
            LOG("CRC does not match. Calculated= ");
            LOGd(crc_calc);
            LOG("Received = ");
            LOGd(cmd_packet.crc);
        }

    }
}



static bool basestation_init() {
    log_init_uartn(UART1);
    LOG("Initialization Started\n");

    rtt_init(DELAY_RTT_BLOCK_MULTIPLIER);

    /* COMMUNICATION PROTOCOLS */
    /* Logging initialization */ 
    log_init();
    LOG("Initialization Started\n");

    /* SYSTEM TIMERS */
    rtt_init(DELAY_RTT_BLOCK_MULTIPLIER);

    /* RF Module initialization */
    LOG("Initializing the RF Module\n");


    LOG("Initializing UART Module\n");
    uart_init(UART0, 250000, 0);

    uart0_config_interrupt(uart_handler);

    LOG("Basestation Initialization Complete\n");
    return true;
}

static void lora_init(lora_t *lora){

    LOG("Initializing LoRa\n");
    if (!lora_begin(lora, 915E6)) {
        LOG("LoRa initialization failed\n");
        while (1);
    }
    
    LOG("Initialization Successful\n");
}

void transmit(lora_t *lora) {
    lora_set_tx_power(lora, 17, true);  // 17 dBm using PA_BOOST
    LOG("Transmitting\n");

    uint8_t msg[] = "hello world";
    lora_send_packet(lora, msg, sizeof(msg) - 1);
}


void receive(lora_t *lora) {
    LOG("Checking for packet...\n");

    lora_buffer_length_received = lora_receive_packet(lora, lora_buffer);

    if (lora_buffer_length_received == 0) {
        LOG("No packet received\n");
    } else {
        cmd_msg_ready = true;
        LOG("Packet received: ");
        LOG((char*)lora_buffer);
    }
}


bool check(){
    return (rx_head != rx_tail); 

}
void basestation_main() {
  
    basestation_init();
    LOG("Initializing scheduler ... ");
    scheduler_init();

    delay_ms(1000);
    spi_conf(SPI0, 8000000, SPI_MODE_0);

    // Make LoRa Object
    lora_t *lora = lora_create(SPI0, BASESTATION_RF_NCS, BASESTATION_RF_RESET, BASESTATION_RF_EN);

    // Initialize LoRa
    lora_init(lora);

    //periodic works with the loop fucntion being called every 10ms 
    void (*loop_ptr)() = &loop;

    //setting period to 1ms -> very fast, prints all commands at once but basically polling 
    //setting period to 10ms -> prints each command one by one but still right away 
    //setting epriod to 100ms -> prints commands slower but probably better since it allows time to schedule tasks for each id in between each command packet 

    periodic(10,loop_ptr);

    //wait_until currently doesnt work 
    // bool (*check_ptr) () = &check;
    // wait_until(10, loop_ptr, check_ptr);

    // For transmission RF card
    transmit(lora);

    while (1) {

    // receive(lora);
    delay_ms(1000);
    }

}


/**
 * @brief Log all fields of a parsed command packet
 */
void print_command(rf_command_packet_t* cmd) {
    LOG("Command received:\n");
    LOG("CRC: ");     LOGd(cmd->crc);
    LOG("ID: ");      LOGd(cmd->id);
    LOG("Forward: "); LOGd(cmd->forward);
    LOG("Left: ");    LOGd(cmd->left);
    LOG("Rotation: ");LOGd(cmd->rotation);
    LOG("Dribbler: ");LOGd(cmd->dribbler);
    LOG("Chipper: "); LOGd(cmd->chipper);
    LOG("Kicker: ");  LOGd(cmd->kicker);
}


/**
 * @brief CRC-16-CCITT implementation
 * 
 * Polynomial used : 0x1021, initial value: 0xFFFF
 */

uint16_t crc16_ccitt(const uint8_t* data, size_t length) {
    uint16_t crc = 0xFFFF;
    for (size_t i = 0; i < length; ++i) {
        crc ^= (uint16_t)data[i] << 8;
        for (uint8_t j = 0; j < 8; j++) {
            if (crc & 0x8000)
                crc = (crc << 1) ^ 0x1021;
            else
                crc <<= 1;
        }
    }
    return crc;
}
