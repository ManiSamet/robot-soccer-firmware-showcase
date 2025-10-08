#include "lora.h"
#include "delay.h"
#include "logging.h"

#define REG_FIFO                 0x00
#define REG_OP_MODE              0x01
#define REG_FRF_MSB              0x06
#define REG_FRF_MID              0x07
#define REG_FRF_LSB              0x08
#define REG_PA_CONFIG            0x09
#define REG_LNA                  0x0C
#define REG_FIFO_ADDR_PTR        0x0D
#define REG_FIFO_TX_BASE_ADDR    0x0E
#define REG_FIFO_RX_BASE_ADDR    0x0F
#define REG_FIFO_RX_CURRENT_ADDR 0x10
#define REG_IRQ_FLAGS            0x12
#define REG_RX_NB_BYTES          0x13
#define REG_PKT_RSSI_VALUE       0x1A
#define REG_PKT_SNR_VALUE        0x1B
#define REG_MODEM_CONFIG_1       0x1D
#define REG_MODEM_CONFIG_2       0x1E
#define REG_PAYLOAD_LENGTH       0x22
#define REG_IRQ_FLAGS_MASK       0x11
#define REG_VERSION              0x42

#define MODE_LONG_RANGE_MODE     0x80
#define MODE_SLEEP               0x00
#define MODE_STDBY               0x01
#define MODE_TX                  0x03
#define MODE_RX_CONTINUOUS       0x05

#define PA_BOOST                 0x80

#define MAX_PKT_LENGTH           255
_Static_assert(MAX_PKT_LENGTH == 255, "MAX_PKT_LENGTH must match buffer size (255)");
static lora_t lora_instance;

/**
 * @brief           Creates a new LoRa object and initializes hardware connections
 * @param[in]       spi is a pointer to the specified SPI peripheral
 * @param[in]       ncs is the active low chip select pin to be initialized
 * @param[in]       reset is the reset pin to be initialized
 * @param[in]       enable is the power enable pin to be initialized
 * @return          A pointer to the initialized lora object
 */
lora_t *lora_create(Spi *spi, pio_t ncs, pio_t reset, pio_t enable) 
{
    lora_t *lora = &lora_instance;
    
    // Initialize and enable the power control pin
    lora->enable = enable;
    pio_init(enable, PIO_OUTPUT);
    pio_set(enable);

    // Store SPI and control pins in the LoRa struct
    lora->ncs = ncs;
    lora->reset = reset;
    lora->spi = spi;

    // Set default opeating frequency 
    lora->frequency = 915E6;

    // Initialize NCS and Reset pins as outputs and set high
    pio_init(ncs,PIO_OUTPUT);
    pio_init(reset,PIO_OUTPUT);
    pio_set(ncs);
    pio_set(reset);

    return lora;
}

/**
 * @brief           Initializes the LoRa module and verifies communication
 * @param[in]       spi is a pointer to the specified SPI peripheral
 * @param[in]       lora is a pointer to the LoRa module object
 * @param[in]       frequency is the LoRa operating frequency in Hz (We use 915E6)
 * @return          True if successful, False otherwise
 */
bool lora_begin(lora_t *lora, long frequency) {
    
    // Reset the LoRa module
    if (lora->reset.port) {
        pio_clr(lora->reset);
        delay_ms(10);
        pio_set(lora->reset);
        delay_ms(10);
    }

    // Check if device is responding
    uint8_t version = lora_read_register(lora, REG_VERSION);
    if (version != 0x12) {
        LOGh(version);
        return false; // Device not found
    }

    // Set into sleep mode
    lora_sleep(lora);

    // Setting LoRa operational frequency
    lora_set_frequency(lora, frequency);

    // Configure FIFO base addresses
    lora_write_register(lora, REG_FIFO_TX_BASE_ADDR, 0);
    lora_write_register(lora, REG_FIFO_RX_BASE_ADDR, 0);

    // Enable LNA boost
    uint8_t lna = lora_read_register(lora, REG_LNA);
    lora_write_register(lora, REG_LNA, lna | 0x03);

    // Set standby mode
    lora_idle(lora);

    return true;
}


/**
 * @brief           Ends LoRa operation and puts the LoRa module into sleep mode
 * @param[in]       lora is a pointer to the LoRa module object
 */
void lora_end(lora_t *lora) {
    lora_sleep(lora);
}

/**
 * @brief           Sets the LoRa module in sleep mode
 * @param[in]       lora is a pointer to the LoRa module object
 */
void lora_sleep(lora_t *lora) {
    lora_write_register(lora, REG_OP_MODE, MODE_LONG_RANGE_MODE | MODE_SLEEP);
}

/**
 * @brief           Sets the LoRa module into idle (standby) mode
 * @param[in]       lora is a pointer to the LoRa module object
 */
void lora_idle(lora_t *lora) {
    lora_write_register(lora, REG_OP_MODE, MODE_LONG_RANGE_MODE | MODE_STDBY);
}

/**
 * @brief           Sets the LoRa operating frequency
 * @param[in]       lora is a pointer to the LoRa module object
 * @param[in]       frequency is the LoRa operating frequency in Hz (We use 915E6)
 */
void lora_set_frequency(lora_t *lora, long frequency) {
    lora->frequency = frequency;
    uint64_t frf = ((uint64_t)frequency << 19) / 32000000;
    lora_write_register(lora, REG_FRF_MSB, (uint8_t)(frf >> 16));
    lora_write_register(lora, REG_FRF_MID, (uint8_t)(frf >> 8));
    lora_write_register(lora, REG_FRF_LSB, (uint8_t)(frf >> 0));
}

/**
 * @brief           Sets the transmission power for the LoRa module
 * @param[in]       lora is a pointer to the LoRa module object
 * @param[in]       level is the specified power level in dbm (2–17 dBm with PA_BOOST, 0–14 dbm without PA_BOOST)
 * @param[in]       use_pa_boost is a PA_BOOST flag (Set to True when using PA Boost, and False when not using PA Boost)
 */
void lora_set_tx_power(lora_t *lora, int level, bool use_pa_boost) {
    if (use_pa_boost) {
        if (level < 2) level = 2;
        if (level > 17) level = 17;
        lora_write_register(lora, REG_PA_CONFIG, PA_BOOST | (level - 2));
    } else {
        if (level < 0) level = 0;
        if (level > 14) level = 14;
        lora_write_register(lora, REG_PA_CONFIG, level);
    }
}


/**
 * @brief           Reads a register from the LoRa module
 * @param[in]       lora is a pointer to the LoRa module object
 * @param[in]       address is the specified register address to be read from
 * @return          An unsigned integer byte value that is read from register
 */
uint8_t lora_read_register(lora_t *lora, uint8_t address) {
    return lora_transfer(lora, address & 0x7F, 0x00);
}

/**
 * @brief           Writes into a register from the LoRa module
 * @param[in]       lora is a pointer to the LoRa module object
 * @param[in]       address is the specified register address to be written into
 * @param[in]       value is the unsigned integer byte being written into the register
 */
void lora_write_register(lora_t *lora, uint8_t address, uint8_t value) {
    lora_transfer(lora, address | 0x80, value);
}

/**
 * @brief           Helper function for transfering a byte over SPI to the LoRa register
 * @param[in]       lora is a pointer to the LoRa module object
 * @param[in]       address is the specified register address 
 * @param[in]       value is the unsigned integer byte being written into the register (Ignored when reading registers)
 * @return          A unsigned integer response byte
 */
uint8_t lora_transfer(lora_t *lora, uint8_t address, uint8_t value) {
    uint8_t response;

    // Sets chip select low to begin SPI transfer
    pio_clr(lora->ncs);
    
    // Send address byte, followed by a response or value byte depending on read or write
    delay_us(1);
    spi_transfer_byte(lora->spi, address);
    response = spi_transfer_byte(lora->spi, value);
    delay_us(1);

    // Set chip select high to end SPI transfer
    pio_set(lora->ncs);           
    return response;
}

/**
 * @brief           Sends a data packet over LoRa
 * @param[in]       lora is a pointer to the LoRa module object
 * @param[in]       data is a pointer to the data buffer
 * @param[in]       length is the number of bytes being set (<= 255)
 */
void lora_send_packet(lora_t *lora, const uint8_t *data, uint8_t length) {
    // go to standby mode
    lora_idle(lora);

    // lora_write_register(lora, REG_IRQ_FLAGS_MASK, 0x8);

    // clear IRQ flags
    lora_write_register(lora, REG_IRQ_FLAGS, 0xFF);

    // set FIFO pointer
    lora_write_register(lora, REG_FIFO_ADDR_PTR, 0x00);
    
    // write payload to FIFO
    for (int i = 0; i < length; i++) {
        lora_write_register(lora, REG_FIFO, data[i]);
    }

    // set payload length
    lora_write_register(lora, REG_PAYLOAD_LENGTH, length);

    // start transmitting
    lora_write_register(lora, REG_OP_MODE, MODE_LONG_RANGE_MODE | MODE_TX);

    // wait for transmission to complete
    while ((lora_read_register(lora, REG_IRQ_FLAGS) & 0x08) == 0);

    // clear flags   
    lora_write_register(lora, REG_IRQ_FLAGS, 0xFF);

    // go back to idle
    lora_idle(lora);
}

/**
 * @brief           Receives a data packet from LoRa and reads into data buffer
 * @param[in]       lora is a pointer to the LoRa module object
 * @param[out]      buffer is the data buffer that stores the received bytes
 * @return          The total number of bytes received
 */
uint8_t lora_receive_packet(lora_t *lora, uint8_t *buffer){

    // Clear IRQ flags
    lora_write_register(lora, REG_IRQ_FLAGS, 0xFF);

    //Set to RX continuous mode
    lora_write_register(lora, REG_OP_MODE, MODE_LONG_RANGE_MODE | MODE_RX_CONTINUOUS);
    
    // Wait for RX_done flag 
    while ((lora_read_register(lora, REG_IRQ_FLAGS) & 0x40) == 0);

    // set FIFO pointer to current RX address start
    uint8_t fifo_address = lora_read_register(lora, REG_FIFO_RX_CURRENT_ADDR);
    lora_write_register(lora, REG_FIFO_ADDR_PTR, fifo_address);

    // Prevents reading more than the maximum allowed packet size (buffer is 255 bytes)
    uint8_t length = lora_read_register(lora, REG_RX_NB_BYTES);
    if(length > MAX_PKT_LENGTH){
        length = MAX_PKT_LENGTH;
    }

    // read data into buffer
    for (uint8_t i = 0; i < length; i++) {
        buffer[i] = lora_read_register(lora, REG_FIFO);
    }

    // Clear IRQ flags 
    lora_write_register(lora, REG_IRQ_FLAGS, 0xFF);

    return length;
 }