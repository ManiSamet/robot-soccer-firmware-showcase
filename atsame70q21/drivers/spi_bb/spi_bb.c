/**
 * @file            spi_bb.c
 * @brief           Source code for SPI Bit Bang protocol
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

#include "spi_bb.h"

/* Defining the bit bang interfaces that we need */
spi_bb_t sx1280_spi_bb_global = {
    .mosi_pin = RF_SPI_BB_MOSI,
    .miso_pin = RF_SPI_BB_MISO,
    .sclk_pin = RF_SPI_BB_SCLK,
    .ncs_pin  = RF_SPI_BB_NCS,
    .bitrate  = RF_SPI_BB_DEFAULT_BITRATE
};

spi_bb_t* sx1280_spi_bb_global_ptr = &sx1280_spi_bb_global;

/**
 * @brief           Initialize the SPI Bit Bang protocol
 * @details         function initializes the SPI Bit Bang related pins
 * @param[in]       spi_bb is the set of IOs to be initialized
 * @return          true if initialization was successful, false otherwise
 * @warning         This function must be called before any other spi_bb functions
 */
bool 
spi_bb_init(spi_bb_t spi_bb) {
    pio_init(spi_bb.ncs_pin,  PIO_OUTPUT);
    pio_init(spi_bb.sclk_pin, PIO_OUTPUT);
    pio_init(spi_bb.mosi_pin, PIO_OUTPUT);
    pio_init(spi_bb.miso_pin, PIO_INPUT);

    pio_set(spi_bb.ncs_pin);
    pio_clr(spi_bb.sclk_pin);

    return true;
}

/**
 * @brief           Transfers a byte over SPI Bit Bang protocol
 * @details         function is to send and receive a byte through the SPI Bit Bang protocol
 * @param[in]       spi_bb is the set of IOs to be used as SPI
 * @param[in]       data   is the byte of data to be transferred over 
 * @return          byte of data if data is seen on the MISO pin
 */
uint8_t 
spi_bb_transfer_byte(spi_bb_t spi_bb, uint8_t data) {
    uint8_t recv_byte = 0;

    for (int i = 7; i >= 0; i--)
    {
        pio_write(spi_bb.mosi_pin, data & (1 << i));
        pio_read(spi_bb.miso_pin) ? recv_byte |= (1 << i) : 0;
        delay_us(1);
        pio_set(spi_bb.sclk_pin);
        delay_us(1); // TODO: Implement bitrate function
        pio_clr(spi_bb.sclk_pin);
    }
    return recv_byte;
}

/**
 * @brief           Write the state to chip select pin
 * @details         function is to set or clear the chip select pin in the SPI Bit Bang protocol
 * @param[in]       spi_bb is the set of IOs to be used as SPI
 * @param[in]       state  is weather set or clear depending on what is required
 */
void 
spi_bb_write_ncs(spi_bb_t spi_bb, uint8_t state) {
    pio_write(spi_bb.ncs_pin, state);
}

//Might not be necessary
void spi_bb_read(spi_bb_t spi, uint8_t *data, uint8_t length) {
    for (uint8_t i = 0; i < length; i++) {
        data[i] = spi_bb_transfer_byte(spi, 0xFF);  // Send dummy byte to receive data
    }
}

void spi_bb_write(spi_bb_t spi, uint8_t *data, uint8_t length) {
    for (uint8_t i = 0; i < length; i++) {
        spi_bb_transfer_byte(spi, data[i]);
    }
}