/**
 * @file            rtt.h
 * @brief           Header for all RTT related functions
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

 #ifndef RTT_H
 #define RTT_H
 
 /* Includes */
 #include <stdio.h>
 #include <stdlib.h>
 #include <stdbool.h>
 
 #include "same70q21.h"
 
 /* Defines and variables */
 
 #define RTT_ENABLE_ALARM_INTERRUPT  (0x1 << 16)     /* Disable the RTT alarm interrupt */
 #define RTT_DISABLE_ALARM_INTERRUPT (0x0 << 16)     /* Disable the RTT alarm interrupt */
 #define RTT_ENABLE_INTERRUPT        (0x1 << 17)     /* Asserts the RTT interrupt */
 #define RTT_DISABLE_INTERRUPT       (0x0 << 17)     /* No effect on the RTT interrupt */
 #define RTT_RESET_COUNTER           (0x1 << 18)     /* Reset the counter value */
 #define RTT_DISABLE                 (0x1 << 20)     /* Disable the RTT block*/
 #define RTT_ENABLE                  (0x0 << 20)     /* Enable the RTT block*/
 #define RTT_1HZ_CLOCK               (0x1 << 24)     /* Choose the 1HZ reference clock */
 #define RTT_16_BIT_PRESCALER        (0x0 << 24)     /* Choose the 16-bit prescaler */
 
 extern volatile uint32_t rtt_counter_global;
 typedef void (*timer_callback_t)(uint32_t);
 
 /* Functions */
 
 /**
  * @brief           Initialize the Real Time Timer block
  * @details         This function initializes the RTT block and enables the interrupt
  * @param[in]       prescaler is the value to divide the 32kHz clock by
  * @return          true if initialization was successful, false otherwise
  * @warning         This function must be called before any other RTT functions
  */
 bool rtt_init(uint16_t prescaler);
 
 /**
  * @brief           Insert a callback function that is called on every interrupt of the rtt
  * @details         The user function will receive the rtt count as an argument
  * @return          void
  */
 void rtt_attach_callback(timer_callback_t callback);
 
 /**
  * @brief           Get the current value of the RTT counter
  * @details         This function returns the current value of the RTT counter
  *                  global variable
  * @return          The current value of the RTT counter will be returned
  */
 uint32_t rtt_get_counter(void);
 
 /**
  * @brief           Get the current value of the next rtt counter
  * @details         This function passes a tic which gets set to the next counter if its the soonest
  * @return          void
  * @param[in]       tics is the tic of the next interupt
  */
 void 
 rtt_set_next_counter(uint32_t tic, bool force);
 
 #ifndef NO_IRQ
 
 /**
  * @brief           the RTT interrupt handler
  * @details         This function is called when the RTT interrupt is triggered
  */
 void irq_handler_rtt(void);
 
 #endif
 
 #endif /* RTT_H */