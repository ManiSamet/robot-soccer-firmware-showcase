#ifndef SPI_H
#define SPI_H


#include "same70q21.h"
#include <stdbool.h>

#include <stdbool.h>


// Note that SPI_MODE_x != x (not 1:1 mapping!)
// the code will check if the user used these definitions or just typed '0'
// by and-ing with 8 and returning if not true
#define SPI_MODE_0 (2)    //  Clock idle low, data is sampled on the rising edge
#define SPI_MODE_1 (0)    //  Clock idle low, data is sampled on the falling edge
#define SPI_MODE_2 (3)    //  Clock idle high, data is sampled on the rising edge
#define SPI_MODE_3 (1)    //  Clock idle high, data is sampled on the falling edge
#define SPI_MODE_0 (2)    //  Clock idle low, data is sampled on the rising edge
#define SPI_MODE_1 (0)    //  Clock idle low, data is sampled on the falling edge
#define SPI_MODE_2 (3)    //  Clock idle high, data is sampled on the rising edge
#define SPI_MODE_3 (1)    //  Clock idle high, data is sampled on the falling edge

void spi_conf(Spi *spi, uint32_t bit_rate, uint8_t spi_mode);
void spi_send_byte(Spi *spi_n, uint8_t data, uint8_t last_transfer);
void spi_conf(Spi *spi, uint32_t bit_rate, uint8_t spi_mode);
void spi_send_byte(Spi *spi_n, uint8_t data, uint8_t last_transfer);
uint8_t spi_available(Spi *spi_n);
uint16_t spi_transfer_byte(Spi *spi_n, uint8_t data);
uint8_t spi_get_status(Spi *spi_n);

#endif
