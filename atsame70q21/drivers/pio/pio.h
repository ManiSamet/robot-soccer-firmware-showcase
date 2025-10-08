/**
 * @file            pio.h
 * @brief           Header for all general purpose IO related functions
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

#ifndef PIO_H
#define PIO_H

/* Includes */
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#include "same70q21.h"

/* Defines and variables */

#define PIO_SET_LOW     0
#define PIO_SET_HIGH    1

/* These are used to enable a certain feature on the pin or port */
#define PIO_INPUT                   (0x1 << 0)
#define PIO_OUTPUT                  (0x1 << 1)
#define PIO_DISABLE                 (0x1 << 2)
#define PIO_INPUT_PULLUP            (0x1 << 3)
#define PIO_INPUT_PULLDOWN          (0x1 << 4)
#define PIO_INPUT_PULLX_DISABLE     (0x1 << 5)     /* Pull-up and pull-down disabled */
#define PIO_INPUT_SCHMITT           (0x1 << 6)
#define PIO_INPUT_SCHMITT_DISABLE   (0x1 << 7)
#define PIO_INPUT_FILTER            (0x1 << 8)
#define PIO_INPUT_FILTER_DISABLE    (0x1 << 9)

/* These are used to choose a peripheral capability of certain IO */
#define PIO_ALTA 0
#define PIO_ALTB 1
#define PIO_ALTC 2
#define PIO_ALTD 3

/**
 * @brief structure to hold the port and pin number for a certain PIO
 */
typedef struct
{
    Pio*      port;
    uint32_t  pin;
} pio_t;

/* Functions */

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
bool pio_init(pio_t pio, uint32_t setting);

/**
 * @brief           Sets the value of a pin to high
 * @details         This function sets the value of a pin to high
 * @param[in]       pio is the PIO pin information to be set high
 */
void pio_set(pio_t pio);

/**
 * @brief           Sets the value of a pin to low
 * @details         This function sets the value of a pin to low
 * @param[in]       pio is the PIO pin information to be set low
 */
void pio_clr(pio_t pio);

/**
 * @brief           Sets the value of a pin to low or high
 * @details         This function sets the value of a pin to low or high 
 *                  depending on the value set in state
 * @param[in]       pio is the PIO pin to be adjusted
 * @param[in]       state is the value to be set to the pin
 *                  0 = PIO_SET_LOW
 *                  1 = PIO_SET_HIGH
 */
void pio_write(pio_t pio, bool state);

/**
 * @brief           Reads the value of a pin
 * @details         This function reads the digital value of a pin, regardless of its state
 * @param[in]       pio is the PIO pin to be read
 * @return          the value of the pin
 *                  false = PIO_SET_LOW
 *                  true  = PIO_SET_HIGH
 */
volatile bool pio_read(pio_t pio);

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
void pio_set_alt(pio_t pio, uint8_t state);

#endif /* PIO_H */
