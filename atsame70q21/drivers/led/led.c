/**
 * @file            led.c
 * @brief           Source code for all LED related functions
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

#include "led.h"

#ifdef TEST_LOGGING
#include "logging.h"
#include "robot_assert.h"
#endif

union led_gs led_global;

/**
 * @brief           Initialize the LED driver
 * @details         This function initializes all LED related IO pins
 * @return          true if initialization was successful, false otherwise
 */
bool led_init(void) {
  /* Initializing the global state with all LEDs off */
  led_global.all = 0;

  /* Setting all of the related GPIO pins as output */
  pio_init(LED_OE, PIO_OUTPUT);
  pio_init(LED_RCLK, PIO_OUTPUT);
  pio_init(LED_SER, PIO_OUTPUT);
  pio_init(LED_SRCLK, PIO_OUTPUT);
  pio_init(LED_SRCLR, PIO_OUTPUT);

#ifdef TEST_LOGGING
  ASSERT_EQUALS(LED_OE.port->PIO_PER, LED_OE.pin, "Failed to init LED_OE");
  LOG("LED_OE is init to output");
  ASSERT_EQUALS(LED_RCLK.port->PIO_PER, LED_OE.pin, "Failed to init LED_RCLK");
  LOG("LED_RCLK is init to output");
  ASSERT_EQUALS(LED_SER.port->PIO_PER, LED_OE.pin, "Failed to init LED_SER");
  LOG("LED_SER is init to output");
  ASSERT_EQUALS(LED_SRCLK.port->PIO_PER, LED_OE.pin,
                "Failed to init LED_SRCLK");
  LOG("LED_SRCLK is init to output");
  ASSERT_EQUALS(LED_SRCLR.port->PIO_PER, LED_OE.pin, "Failed to init SRCLR");
  LOG("LED_SRCLR is init to output");
#endif

  // Clearing all the LEDs
  led_clear();

  return true;
}

/**
 * @brief           Clears all the LEDs
 * @details         This function clears all the LEDs
 * @return          true if initialization was successful, false otherwise
 */
bool led_clear(void) {
  /* Initializing the global state with all LEDs off */
  led_global.all = 0;

  /* The 595 shift register uses asynchronous reset */
  pio_clr(LED_SRCLR);
  pio_clr(LED_SER);
  pio_clr(LED_SRCLK);
  pio_clr(LED_RCLK);
  asm_delay_cycles(1);

  pio_set(LED_RCLK);
  asm_delay_cycles(1);

  pio_clr(LED_RCLK);
  pio_set(LED_SRCLR);

  led_print_all();

  return true;
}

/**
 * @brief           Sets the color for all the inputs
 * @details         This function interprets the hexadecimal or binary input to
 * assign a value to all of the LEDs In the input. The values are represented as
 * below
 * @warning         To change what is printed please assign the correct value to
 * global variable "led_global"
 */
void led_print_all(void) {
  uint16_t led_adjusted_values = 0;

  /*
   *	Setting the led_global
   *	Note: In order to simplify soldering, the LEDs on the motherboard
   *alternate in color. LED0,1 = correct, LED2,3 = reversed, LED4,5 = correct,
   *LED6,7 = reversed. The following line of code corrects for this.
   */
  led_adjusted_values |= led_global.led.led0;
  led_adjusted_values |= led_global.led.led1 << 2;
  led_adjusted_values |= ((~led_global.led.led2) & 0x3) << 4;
  led_adjusted_values |= ((~led_global.led.led3) & 0x3) << 6;
  led_adjusted_values |= led_global.led.led4 << 8;
  led_adjusted_values |= led_global.led.led5 << 10;
  led_adjusted_values |= ((~led_global.led.led6) & 0x3) << 12;
  led_adjusted_values |= ((~led_global.led.led7) & 0x3) << 14;

  pio_clr(LED_SRCLK);
  pio_clr(LED_RCLK);
  pio_set(LED_SRCLR);
  pio_set(LED_OE);
  asm_delay_cycles(2);

  for (uint8_t i = 0; i < 16; i++) {
    if (led_adjusted_values & (1 << i)) {
      pio_set(LED_SER);
    } else {
      pio_clr(LED_SER);
    }
    asm_delay_cycles(2);
    pio_set(LED_SRCLK);
    asm_delay_cycles(2);
    pio_clr(LED_SRCLK);
  }
  pio_set(LED_RCLK);
  pio_clr(LED_OE);
}

/**
 * @brief           Sets the color for a specific LED
 * @details         This function interprets the hexadecimal or binary input to
 * assign a value to a specific LED
 * @param[in]       ledNumber, The LED number to be set
 * @param[in]       colour, The color to be set
 * @param[in]       hold, Wether or not to hold all the LEDs
 */
void led_print(uint8_t led_number, uint8_t colour, uint16_t hold) {
  /* Hold all other LEDs color */
  led_global.all &= hold;

  /* Mask out the led_global.all variable where we want to over-write the LED
   * state */
  led_global.all &= ~(0b11 << (2 * led_number));

  /* Write the new LED state to led_global.all */
  led_global.all |= colour << (2 * led_number);

  /* Update all the LEDs as normal */
  led_print_all();
}

/**
 * @brief           Runs the boot up sequence on the LEDs
 * @details         This function prints a boot up sequence on the LEDs
 */
void led_boot_sequence(void) {
  for (int i = 0; i < 8; i++) {
    led_print(i, LED_COLOUR_RED, LED_HOLD_ALL);
    delay_ms(100 - (12 * i));
  }
  for (int i = 7; i >= 0; i--) {
    led_print(i, LED_COLOUR_GREEN, LED_HOLD_ALL);
    delay_ms(100 - (12 * i));
  }
  led_global.all = 0x5555;
  led_print_all();
  delay_ms(500);

  led_global.all = 0xAAAA;
  led_print_all();
  delay_ms(1000);

  led_global.all = 0x0000;
  led_print_all();
}
