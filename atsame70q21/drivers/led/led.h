/**
 * @file            led.h
 * @brief           Header for all LED related functions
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

#ifndef LED_H
#define LED_H

/* Includes */
#include <stdbool.h>

#include "same70q21.h"
#include "arithmetic.h"
#include "delay.h"
#include "pio.h"

/* Defines and variables */
#define LED_COLOUR_RED          1                       /*Set LED colour to red*/
#define LED_COLOUR_GREEN        2                       /*Set LED colour to green*/
#define LED_HOLD_ALL            0xFFFF                  /*Hold all LEDs*/
#define LED_HOLD_OFF            0x0000                  /*Turn hold off on all LEDs*/

static const pio_t LED_OE    = { PIOA, PIO_PA3  };      /*LED Enable*/ // TODO: Remove this pin after next revision
static const pio_t LED_SRCLR = { PIOC, PIO_PC11 };      /*LED Shift Register Clear*/
static const pio_t LED_SRCLK = { PIOA, PIO_PA2  };      /*LED Shift Register Clock*/
static const pio_t LED_RCLK  = { PIOD, PIO_PD12 };      /*LED Register Clock*/
static const pio_t LED_SER   = { PIOC, PIO_PC10 };      /*LED Serial Data Input*/

/*
    This union is used to store the state of all the LEDs
    The LEDs are stored in the following order
    LED1, LED2, LED3, LED4, LED5, LED6, LED7, LED8
    Each LED has 2 bits to store the color
    The colors are stored in the following order
    00 - Off
    01 - Red
    10 - Green
    11 - Off
*/
union led_gs
{
    uint16_t all;
    struct
    {
        uint8_t led0:2;     /* TODO change the names for all LEDs and assign a unique name to each*/
        uint8_t led1:2;
        uint8_t led2:2;
        uint8_t led3:2;
        uint8_t led4:2;
        uint8_t led5:2;
        uint8_t led6:2;
        uint8_t led7:2;
    } led;
};

extern union led_gs led_global;

/* Functions */

/**
 * @brief           Initialize the LED driver
 * @details         This function initializes all LED related IO pins
 * @return          true if initialization was successful, false otherwise
 * @warning         This function must be called before any other LED functions
 */
bool led_init(void);

/**
 * @brief           Clears all the LEDs
 * @details         This function clears all the LEDs
 * @return          true if initialization was successful, false otherwise
 */
bool led_clear(void);

/**
 * @brief           Sets the color for all the inputs
 * @details         This function interprets the hexadecimal or binary input to assign a value to all of the LEDs
 *                  In the input. The values are represented as below
 * @warning         To change what is printed please assign the correct value to global variable "LedGlobalState"               
 */
void led_print_all(void);

/**
 * @brief           Sets the color for a specific LED
 * @details         This function interprets the hexadecimal or binary input to assign a value to a specific LED
 * @param[in]       ledNumber, The LED number to be set
 * @param[in]       colour, The color to be set
 * @param[in]       hold, Wether or not to hold all the LEDs
 */
void led_print(uint8_t led_number, uint8_t colour, uint16_t hold);

/**
 * @brief           Runs the boot up sequence on the LEDs
 * @details         This function prints a boot up sequence on the LEDs
 */
void led_boot_sequence(void);

#endif /* LED_H */