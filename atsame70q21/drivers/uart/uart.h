/**
 * @file            uart.h
 * @brief           Header for all UART related functions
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

#ifndef UART_H
#define UART_H

/* Includes */
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "same70q21.h"
#include "pio.h"
#include "interrupts.h"
/* Defines and variables */
#define UART_DEFAULT_BAUD_RATE 115200

#define UART_EVEN_PARITY  0
#define UART_ODD_PARITY   1
#define UART_SPACE_PARITY 2
#define UART_MARK_PARITY  3
#define UART_NO_PARITY    4

/* Functions */

/**
 * @brief           Initialize the UART
 * @details         function initializes the UART and sets up the UART
 * @param[in]       uart_n is the UART number to be initialized
 * @param[in]       baud is the baud rate of the UART
 * @param[in]       parity is the parity of the UART
 * @return          true if initialization was successful, false otherwise
 * @warning         This function must be called before any other UART functions
 */
bool uart_init(Uart* uart_n, uint32_t baud, uint32_t parity);

/**
 * @brief           Enable the UART handler
 * @details         This function enables the UART handler specified in the input
 *                  for the UART number specified
 * @param[in]       uart_n is the UART number to be enabled
 * @param[in]       interruptHandler is the handler to be enabled
 */
void uart_enable_interrupt(Uart* uart_n, interrupt_config_t* interruptHandler);




/**
 * @brief           Transmit a byte over UART
 * @details         This function transmits a byte over UART number specified
 * @param[in]       uart_n is the UART number to be used
 * @param[in]       txChar is the character to be transmitted from the ASCII table
*/
void uart_transmit_byte(Uart* uart_n, uint8_t txChar);

/**
 * @brief           Transmit a string over UART
 * @details         This function transmits a string over UART number specified
 * @param[in]       uart_n is the UART number to be used
 * @param[in]       s is the string of characters to be transmitted
*/
void uart_transmit_string(Uart* uart_n, const char* s);

/**
 * @brief           Transmit a binary number over UART
 * @details         This function transmits a binary number over UART number specified
 * @param[in]       uart_n is the UART number to be used
 * @param[in]       b is the binary number to be transmitted
 * @param[in]       size is the number of bits to be transmitted
 * @example         uart_transmit_binary(UART0, 0b10101010, sizeof(uint8_t));
 */
void uart_transmit_binary(Uart* uart_n, uint32_t b, uint8_t size);

/**
 * @brief           Transmit a hexadecimal number over UART
 * @details         This function transmits a hexadecimal number over UART number specified
 * @param[in]       uart_n is the UART number to be used
 * @param[in]       h is the hexadecimal number to be transmitted
 * @param[in]       size is the number of bytes to be transmitted
 * @example         uart_transmit_hex(UART0, 0x1000, sizeof(uint16_t));
 */
void uart_transmit_hex(Uart* uart_n, uint32_t h, uint8_t size);

/**
 * @brief           Transmit a decimal number over UART
 * @details         This function transmits a decimal number over UART number specified
 * @param[in]       uart_n is the UART number to be used
 * @param[in]       h is the decimal number to be transmitted
 * @example         uart_transmit_hex(UART0, 0x1000, sizeof(uint16_t));
 */
void uart_transmit_dec(Uart* uart_n, uint32_t h);

/**
 * @brief           Receive a byte over UART
 * @details         This function receives a byte over UART number specified
 * @param[in]       uart_n is the UART number to be used
 * @return          the byte received over UART
*/
uint8_t uart_receive_byte(Uart* uart_n);


void uart0_config_interrupt();

void uart1_config_interrupt();
#endif /* UART_H */