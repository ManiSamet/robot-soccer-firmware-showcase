#ifndef LORA_H
#define LORA_H

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include "same70q21.h"
#include "spi.h"
#include "pio.h"


/*!
* Radio LoRa modem parameters
*/
typedef struct
{
    int8_t   Power;
    uint32_t Bandwidth;
    uint32_t Datarate;
    bool     LowDatarateOptimize;
    uint8_t  Coderate;
    uint16_t PreambleLen;
    bool     FixLen;
    uint8_t  PayloadLen;
    bool     CrcOn;
    bool     FreqHopOn;
    uint8_t  HopPeriod;
    bool     IqInverted;
    bool     RxContinuous;
    uint32_t TxTimeout;
    bool     PublicNetwork;
}RadioLoRaSettings_t;

/*!
 * Radio LoRa packet handler state
 */
typedef struct
{
    int8_t SnrValue;
    int16_t RssiValue;
    uint8_t Size;
}RadioLoRaPacketHandler_t;

/*!
 * Radio Settings
 */
typedef struct
{
    //RadioState_t             State;
    // RadioModems_t            Modem;
    uint32_t                 Channel;
    RadioLoRaSettings_t      LoRa;
    RadioLoRaPacketHandler_t LoRaPacketHandler;
}RadioSettings_t;

typedef struct {
    Spi *spi;          // SPI peripheral (SPI0 or SPI1)
    pio_t ncs;         // Chip select pin
    pio_t reset;       // Reset pin
    pio_t dio0;        // DIO0 pin (for RX done IRQ)
    pio_t enable;
    long frequency;    // Frequency in Hz
    int implicit_header_mode;
    int packet_index;
    int packet_length;
    RadioSettings_t settings;
} lora_t;

// Initialization and config
lora_t *lora_create(Spi *spi, pio_t ncs, pio_t reset, pio_t enable); 
bool lora_begin(lora_t *lora, long frequency);
void lora_end(lora_t *lora);

// Transmission
bool lora_begin_packet(lora_t *lora, bool implicit_header);
bool lora_end_packet(lora_t *lora);
size_t lora_write(lora_t *lora, const uint8_t *buffer, size_t size);

// Reception
int lora_parse_packet(lora_t *lora, int size);
int lora_available(lora_t *lora);
uint8_t lora_read(lora_t *lora);

// Settings
void lora_sleep(lora_t *lora);
void lora_idle(lora_t *lora);
void lora_receive(lora_t *lora, int size);
void lora_set_frequency(lora_t *lora, long frequency);
void lora_set_tx_power(lora_t *lora, int level, bool use_pa_boost);
void lora_set_spreading_factor(lora_t *lora, int sf);
void lora_set_signal_bandwidth(lora_t *lora, long sbw);
void lora_enable_crc(lora_t *lora);
void lora_disable_crc(lora_t *lora);

// Low-level
uint8_t lora_read_register(lora_t *lora, uint8_t address);
void lora_write_register(lora_t *lora, uint8_t address, uint8_t value);
uint8_t lora_transfer(lora_t *lora, uint8_t address, uint8_t value);
void lora_send_packet(lora_t *lora, const uint8_t *data, uint8_t length);
uint8_t lora_receive_packet(lora_t *lora, uint8_t *buffer);

#endif




