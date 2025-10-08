/**
 * @file            pio.c
 * @brief           Source code for all general purpose IO related functions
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

#include "pio.h"

/**
 * @brief           Initialize a PIO pin
 * @details         This function initializes a PIO pin with the direction provided
 *                  as well as the other settings set by the bit mapping of the setting input
 * @param[in]       pio is the PIO pin information to be initialized
 * @param[in]       setting allows for enabling and disabling different PIO features
 *                  such as pull-up, pull-down, input, output, etc. See defines above
 *                  for more information
 * @return          true if initialization was successful, false otherwise
 * @warning         This function must be called before any other PIO functions
 */
bool 
pio_init(pio_t pio, uint32_t setting) {

    /* Setting clock for PIO */
    if (pio.port == PIOA && !(PMC->PMC_PCSR0 & PMC_PCSR0_PID10))
        PMC->PMC_PCER0 |= PMC_PCER0_PID10;
    else if (pio.port == PIOB && !(PMC->PMC_PCSR0 & PMC_PCSR0_PID11))
        PMC->PMC_PCER0 |= PMC_PCER0_PID11;
    else if (pio.port == PIOC && !(PMC->PMC_PCSR0 & PMC_PCSR0_PID12))
        PMC->PMC_PCER0 |= PMC_PCER0_PID12;
    else if (pio.port == PIOD && !(PMC->PMC_PCSR0 & PMC_PCSR0_PID16))
        PMC->PMC_PCER0 |= PMC_PCER0_PID16;
    else if (pio.port == PIOE && !(PMC->PMC_PCSR0 & PMC_PCSR0_PID17))
        PMC->PMC_PCER0 |= PMC_PCER0_PID17;
    
    /* Take care because PIOB has some special pins (JTAG, ERASE) */
    if (pio.port == PIOB && pio.pin <= PIO_PB12)
        MATRIX->CCFG_SYSIO |= pio.pin;

    /* Enabling pins and setting their settings for each port */
    if (setting & PIO_INPUT)        /* Setting pin as input */
    {
        pio.port->PIO_PER |= pio.pin;
        pio.port->PIO_ODR |= pio.pin;
    }
    else if (setting & PIO_OUTPUT)  /* Setting pin as output */
    {
        pio.port->PIO_PER |= pio.pin;
        pio.port->PIO_OER |= pio.pin;

        /*  Enable writing to this pin */
        pio.port->PIO_OWER |= pio.pin;
    }
    else if (setting & PIO_DISABLE) /*  Disabling pin */
        pio.port->PIO_PDR |= pio.pin;

    if (setting & PIO_INPUT_PULLUP) /*  Set input pin to be pulled up */
    {
        pio.port->PIO_PPDDR |= pio.pin;
        pio.port->PIO_PUER |= pio.pin;
    }
    else if (setting & PIO_INPUT_PULLDOWN)  /*  Set input pin to be pulled down */
    {
        pio.port->PIO_PUDR |= pio.pin;
        pio.port->PIO_PPDER |= pio.pin;
    }
    else if (setting & PIO_INPUT_PULLX_DISABLE) /*  Don't pull-up or pull-down the pin */
    {
        pio.port->PIO_PUDR |= pio.pin; 
        pio.port->PIO_PPDDR |= pio.pin;
    }

    if (setting & PIO_INPUT_SCHMITT)  /*  Enable schmitt trigger for input */
    {
        pio.port->PIO_PER |= pio.pin;
        pio.port->PIO_ODR |= pio.pin;
        pio.port->PIO_SCHMITT |= pio.pin;
    }
    else if (setting & PIO_INPUT_SCHMITT_DISABLE)   /*  Disable schmitt trigger for input */
        pio.port->PIO_SCHMITT &= ~(pio.pin);

    if (setting & PIO_INPUT_FILTER)     /*  Turn the input filter on */
    {
        pio.port->PIO_PER |= pio.pin;   
        pio.port->PIO_ODR |= pio.pin;
        pio.port->PIO_IFER |= pio.pin;
    }
    else if (setting & PIO_INPUT_FILTER_DISABLE)    /*  Turn the input filter off */
        pio.port->PIO_IFER |= pio.pin;

    return true;
}

/**
 * @brief           Sets the value of a pin to high
 * @details         This function sets the value of a pin to high
 * @param[in]       pio is the PIO pin information to be set high
 */
void 
pio_set(pio_t pio) {
    pio.port->PIO_SODR = pio.pin;
}

/**
 * @brief           Sets the value of a pin to low
 * @details         This function sets the value of a pin to low
 * @param[in]       pio is the PIO pin information to be set low
 */
void 
pio_clr(pio_t pio) {
    pio.port->PIO_CODR = pio.pin;
}

/**
 * @brief           Sets the value of a pin to low or high
 * @details         This function sets the value of a pin to low or high 
 *                  depending on the value set in state
 * @param[in]       pio is the PIO pin to be adjusted
 * @param[in]       state is the value to be set to the pin
 *                  0 = PIO_SET_LOW
 *                  1 = PIO_SET_HIGH
 */
void 
pio_write(pio_t pio, bool state) {
    if (state) 
        pio_set(pio);
    else     
        pio_clr(pio);
}

/**
 * @brief           Reads the value of a pin
 * @details         This function reads the digital value of a pin, regardless of its state
 * @param[in]       pio is the PIO pin to be read
 * @return          the value of the pin
 *                  false = PIO_SET_LOW
 *                  true  = PIO_SET_HIGH
 */
volatile bool 
pio_read(pio_t pio) {
    if (pio.port->PIO_PDSR & pio.pin) 
        return true;
    return false;
}

/**
 * @brief           Sets the pin to an alternate state
 * @details         This function connects this pin to a peripheral in reference to the data sheet
 * @param[in]       pio is the PIO pin information to be set to an alternate state
 * @param[in]       state is the alternate state to be set
 *                  0 = PIO_ALTA - Peripheral A
 *                  1 = PIO_ALTB - Peripheral B
 *                  2 = PIO_ALTC - Peripheral C
 *                  3 = PIO_ALTD - Peripheral D
 */
void 
pio_set_alt(pio_t pio, uint8_t state) {
    /*  Disable PIO to set the peripheral */
    pio_init(pio, PIO_DISABLE);  

    if (state & 1) 
        pio.port->PIO_ABCDSR[0] |=   pio.pin;
    else           
        pio.port->PIO_ABCDSR[0] &= ~(pio.pin);
    if (state & 2) 
        pio.port->PIO_ABCDSR[1] |=   pio.pin;
    else           
        pio.port->PIO_ABCDSR[1] &= ~(pio.pin);
}
