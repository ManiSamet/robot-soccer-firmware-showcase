/**
 * @file            spi_bb.h
 * @brief           Header for SPI Bit Bang protocol
 */

/************************************************************************
 * Copyright (c) 2023 Bandits-FC SFURS                                  *
 *                                                                      *
 * Permission is hereby granted, free of charge, to any person          *
 * obtaining a copy of this software and associated documentation       *
 * files (the "Software"), to deal in the Software without restriction, *
 * including without limitation the rights to use, copy, modify, merge, *
 * publish, distribute, sublicense, and/or sell copies of the Software, *
 * and to permit persons to whom the Software is furnished to do so,    *
 * subject to the following conditions:                                 *
 *                                                                      *
 * The above copyright notice and this permission notice shall be       *
 * included in all copies or substantial portions of the Software.      *
 *                                                                      *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,      *
 * EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES      *
 * OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE                 *
 * AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT      *
 * HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY,         *
 * WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING         *
 * FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR        *
 * OTHER DEALINGS IN THE SOFTWARE.                                      *
 *                                                                      *
 * This file is part of library_name.                                   *
 *                                                                      *
 * Author:          Bandits-FC SFURS <sfurs@sfu.ca>                     *
 ************************************************************************/

#ifndef SPI_BB_H
#define SPI_BB_H

/* Includes */


#include "same70q21.h"
#include "delay.h"
#include "pio.h"

/* Defines and variables */

#define RF_SPI_BB_MOSI  { PIOC, PIO_PC5  }
#define RF_SPI_BB_MISO  { PIOD, PIO_PD22 }
#define RF_SPI_BB_SCLK  { PIOD, PIO_PD4  }
#define RF_SPI_BB_NCS   { PIOD, PIO_PD21 }

#define RF_SPI_BB_DEFAULT_BITRATE 1000000

/*
 * structure to hold all the SPI Bit Bang information
 * 
 * bitrate  the speed that we want the bit bang protocol to function at in Mbits/s
 * mosi_pin the IO pin to act as MOSI
 * miso_pin the IO pin to act as MISO
 * sclk_pin the IO pin to act as clock
 * ncs_pin  the IO pin to act as chip select
*/
typedef struct {
    uint32_t    bitrate;

    pio_t mosi_pin;
    pio_t miso_pin;
    pio_t sclk_pin;
    pio_t ncs_pin;
} spi_bb_t;

extern spi_bb_t* sx1280_spi_bb_global_ptr;

/* Functions */

/**
 * @brief           Initialize the SPI Bit Bang protocol
 * @details         function initializes the SPI Bit Bang related pins
 * @param[in]       spi_bb is the set of IOs to be initialized
 * @return          true if initialization was successful, false otherwise
 * @warning         This function must be called before any other spi_bb functions
 */
bool spi_bb_init(spi_bb_t spi_bb);

/**
 * @brief           Transfers a byte over SPI Bit Bang protocol
 * @details         function is to send and receive a byte through the SPI Bit Bang protocol
 * @param[in]       spi_bb is the set of IOs to be used as SPI
 * @param[in]       data   is the byte of data to be transferred over 
 * @return          byte of data if data is seen on the MISO pin
 */
uint8_t spi_bb_transfer_byte(spi_bb_t spi_bb, uint8_t data);

/**
 * @brief           Write the state to chip select pin
 * @details         function is to set or clear the chip select pin in the SPI Bit Bang protocol
 * @param[in]       spi_bb is the set of IOs to be used as SPI
 * @param[in]       state  is weather set or clear depending on what is required
 */
void spi_bb_write_ncs(spi_bb_t sensorBoardSPI, uint8_t state);
/**
 * @brief           Read multiple bytes over SPI Bit Bang protocol
 * @param[in]       spi    the set of IOs to be used as SPI
 * @param[out]      data   pointer to buffer to store read data
 * @param[in]       length number of bytes to read
 */
void spi_bb_read(spi_bb_t spi, uint8_t *data, uint8_t length);

/**
 * @brief           Write multiple bytes over SPI Bit Bang protocol
 * @param[in]       spi    the set of IOs to be used as SPI
 * @param[in]       data   pointer to data to write
 * @param[in]       length number of bytes to write
 */
void spi_bb_write(spi_bb_t spi, uint8_t *data, uint8_t length);
#endif
