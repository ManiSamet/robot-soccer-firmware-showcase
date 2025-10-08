/**
 * @file            uart.c
 * @brief           Source code for all UART related functions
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

#include "uart.h"
#include "interrupts.h"

/**
 * @brief           Initialize the UART
 * @details         function initializes the UART and sets up the UART
 * @param[in]       uart_n is the UART number to be initialized
 * @param[in]       baud is the baud rate of the UART
 * @param[in]       parity is the parity of the UART
 * @return          true if initialization was successful, false otherwise
 * @warning         This function must be called before any other UART functions
 */
bool
uart_init(Uart* uart_n, uint32_t baud, uint32_t parity) {
    /* Determining the right UART number to activate and activating using power management controller */
    if (uart_n == UART0)
    {
        PMC->PMC_PCER0 |= PMC_PCER0_PID7;
        /* 
         * configure the gpio lines to the right state
         * uart0 pins (144 pin package):
         * RX - PA9 (PIO Alternate Function A)
         * TX - PA10 (PIO Alternate Function A)
         */
        pio_t rx = {PIOA, PIO_PA9};
        pio_t tx = {PIOA, PIO_PA10};

        pio_set_alt(rx, PIO_ALTA);
        pio_set_alt(tx, PIO_ALTA);
    }
    else if (uart_n == UART1)
    {
        PMC->PMC_PCER0 |= PMC_PCER0_PID8;
        /*
         * uart1 pins (144 pin package):
         * RX - PA5 (Alternate Function C)
         * TX - PA4, PA6 (Alternate Function C), PD26 (Alternate Function D)
         */
        pio_t rx = {PIOA, PIO_PA5};
        pio_t tx = {PIOA, PIO_PA6};

        pio_set_alt(rx, PIO_ALTC);
        pio_set_alt(tx, PIO_ALTC);
    }
    else if (uart_n == UART2)
    {
        PMC->PMC_PCER1 |= PMC_PCER1_PID44;
        /*
         * uart2 pins (144 pin package):
         * RX - PD25 (Alternate Function C)
         * TX - PD26 (Alternate Function C)
         */
        pio_t rx = {PIOD, PIO_PD25};
        pio_t tx = {PIOD, PIO_PD26};

        pio_set_alt(rx, PIO_ALTC);
        pio_set_alt(tx, PIO_ALTC);
    }
    else if (uart_n == UART3)
    {
        PMC->PMC_PCER1 |= PMC_PCER1_PID45;
        /*
         * uart2 pins (144 pin package):
         * RX - PD28 (Alternate Function A)
         * TX - PD30 (Alternate Function A), PD31 (Alternate Function B)
         */
        pio_t rx = {PIOD, PIO_PD28};
        pio_t tx = {PIOD, PIO_PD30};

        pio_set_alt(rx, PIO_ALTA);
        pio_set_alt(tx, PIO_ALTA);
    }
    else if (uart_n == UART4)
    {
        PMC->PMC_PCER1 |= PMC_PCER1_PID46;
        /*
         * uart2 pins (144 pin package):
         * RX - PD18 (Alternate Function C)
         * TX - PD19 (Alternate Function C)
         */
        pio_t rx = {PIOD, PIO_PD18};
        pio_t tx = {PIOD, PIO_PD19};

        pio_set_alt(rx, PIO_ALTC);
        pio_set_alt(tx, PIO_ALTC);
    }
    /* change the parity to the user selected type */
    /* ensure a user error won't accidentally overwrite other critical bits */
    uart_n->UART_MR |= ((parity << 9) & (7 << 9));
    /* disabling all the interrupts */
    uart_n->UART_IDR = 0;
    /*
     * set the baud rate, use the formula:
     * UART_BRGR = PCLK / (16 * baudrate) (between 1 and 65535)
     * the PCLK (unless otherwise changed)
     * F_PCLK is defined in the Makefile, and matches the configuration in startup_same70.c
     */
    uart_n->UART_BRGR = F_PCLK / (16 * baud);
    /* enable the uart */
    uart_n->UART_CR &= ~(UART_CR_TXDIS | UART_CR_RXDIS);
    uart_n->UART_CR |=   UART_CR_TXEN  | UART_CR_RXEN;
    /* wait until the tx module is ready to transmit */
    while (!(uart_n->UART_SR & UART_SR_TXRDY));

    return true;
}

/**
 * @brief           Enable the UART handler
 * @details         This function enables the UART handler specified in the input
 *                  for the UART number specified
 * @param[in]       uart_n is the UART number to be enabled
 * @param[in]       interrupt_config is the interrupt config for the inerrupt which has the irqn and priority set 
 * @return          true if enabling was successful, false otherwise
 */
void uart_enable_interrupt(Uart* uart_n,interrupt_config_t* interrupt_config) {
    /* TODO: Code is here to get rid of compiler warnings (temporary) */
    // TODO: Safely ensure user defines the ISR
    
    /* Enable interrupt in NVIC */
    
    NVIC_ClearPendingIRQ(interrupt_config->irqn);
    NVIC_EnableIRQ(interrupt_config->irqn);

    /* Enable interrupt at peripheral level */
    uart_n->UART_IER |= 1 << 0;
    uart_n->UART_IER = UART_IER_RXRDY;
    // TODO: assert(uart_n->UART_IMR |= 1 << 0);
}



/**
 * @brief           Transmit a byte over UART
 * @details         This function transmits a byte over UART number specified
 * @param[in]       uart_n is the UART number to be used
 * @param[in]       txChar is the character to be transmitted from the ASCII table
 */
void 
uart_transmit_byte(Uart* uart_n, uint8_t txChar) {
    /* wait to be ready for another character transmit */
    while (!(uart_n->UART_SR & UART_SR_TXRDY));
    /* send the character to the tx buffer register */
    uart_n->UART_THR = txChar;
}

/**
 * @brief           Transmit a string over UART
 * @details         This function transmits a string over UART number specified
 * @param[in]       uart_n is the UART number to be used
 * @param[in]       s is the string of characters to be transmitted
 */
void 
uart_transmit_string(Uart* uart_n, const char* s) {
    /* send the characters until we hit the null character at the end */
    while (*s) uart_transmit_byte(uart_n, *s++);
}

/**
 * @brief           Transmit a binary number over UART
 * @details         This function transmits a binary number over UART number specified
 * @param[in]       uart_n is the UART number to be used
 * @param[in]       b is the binary number to be transmitted
 * @param[in]       size is the number of bits to be transmitted
 * @example         uart_transmit_binary(UART0, 0b10101010, sizeof(uint8_t));
 */
void 
uart_transmit_binary(Uart* uart_n, uint32_t b, uint8_t size) {
    size *= 8;

    uart_transmit_string(uart_n, "0b");

    for (uint8_t byteNumber = size-1; byteNumber >= 0; byteNumber--)
    {
        if (b & (1 << byteNumber)) 
            uart_transmit_byte(uart_n, '1');
        else                       
            uart_transmit_byte(uart_n, '0');
    }
}

/**
 * @brief           Transmit a hexadecimal number over UART
 * @details         This function transmits a hexadecimal number over UART number specified
 * @param[in]       uart_n is the UART number to be used
 * @param[in]       h is the hexadecimal number to be transmitted
 * @param[in]       size is the number of bytes to be transmitted
 * @example         uart_transmit_hex(UART0, 0x1000, sizeof(uint16_t));
 */
void 
uart_transmit_hex(Uart* uart_n, uint32_t h, uint8_t size) {
    /* TODO - implement this algorithm */
    char base[20];
    itoa(h, base, 16);

    uart_transmit_string(uart_n, base);

    size++; /* to get rid of compiler warning */
}

/**
 * @brief           Transmit a decimal number over UART
 * @details         This function transmits a decimal number over UART number specified
 * @param[in]       uart_n is the UART number to be used
 * @param[in]       h is the decimal number to be transmitted
 * @example         uart_transmit_hex(UART0, 0x1000, sizeof(uint16_t));
 */
void 
uart_transmit_dec(Uart* uart_n, uint32_t h) {
    /* TODO - implement this algorithm */
    char base[20];
    itoa(h, base, 10);

    uart_transmit_string(uart_n, base);
}

/**
 * @brief           Receive a byte over UART
 * @details         This function receives a byte over UART number specified
 * @param[in]       uart_n is the UART number to be used
 * @return          the byte received over UART
 */
uint8_t 
uart_receive_byte(Uart* uart_n) {
    /* wait for data to be available for read */
    while (!(uart_n->UART_SR & UART_SR_RXRDY));

    /* get the data, this will automatically reset UART_SR_TXRDY, or transfer in the next byte */
    return uart_n->UART_RHR & 255;
}


void uart_config_interrupt(Uart* UARTN, IRQn_Type irqn, void (*callback_function)(uint32_t)) {
    interrupt_config_t uart_interrupt = {
        .irqn = irqn,
        .priority = 0,
        .callback = callback_function
    };

    uart_interrupt_configure(UARTN, uart_interrupt);
    uart_enable_interrupt(UARTN, &uart_interrupt); 
}

void uart0_config_interrupt(void (*callback_function)(uint32_t)) {
    uart_config_interrupt(UART0, UART0_IRQn, callback_function);
}

void uart1_config_interrupt(void (*callback_function)(uint32_t)) {
    uart_config_interrupt(UART1, UART1_IRQn, callback_function);
}