/**
 * @file            rtt.c
 * @brief           Source code for all RTT related functions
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

 #include "rtt.h"
 #include "uart.h"

 volatile uint32_t rtt_counter_global;
 volatile static uint32_t rtt_next_counter;
 
 // this function will be called by the rtt interrupt handler
 static timer_callback_t rtt_callback = NULL;
 
 /**
  * @brief           Initialize the Real Time Timer block
  * @details         This function initializes the RTT block and enables the interrupt
  * @param[in]       prescaler is the value to divide the 32kHz clock by
  * @return          true if initialization was successful, false otherwise
  * @warning         This function must be called before any other RTT functions
  */
 bool 
 rtt_init(uint16_t prescaler) {
     /* RTT will tick every 32000/prescaler
      * bit 24 is to select the 16-bit prescaler
      * bit 20 is to enable RTT
      * bit 18 is to reset the counter value
      * bit 17 is to enable interrupt
      * bit 0-15 is the prescaler value (16-bit int)
      */
     RTT->RTT_MR = RTT_16_BIT_PRESCALER | RTT_ENABLE | RTT_RESET_COUNTER | RTT_DISABLE_INTERRUPT | RTT_DISABLE_ALARM_INTERRUPT | prescaler;
     
     /* By default disable the RTT alarm*/
     RTT->RTT_AR = 0;
 
     /* re-enable the alarm based on datasheet instructions */
     RTT->RTT_MR |= RTT_ENABLE_ALARM_INTERRUPT;
     NVIC_EnableIRQ(RTT_IRQn);
     rtt_counter_global = 0;
     rtt_next_counter = 0x7fffffff;
     return true;
 }
 
 /**
  * @brief           Insert a callback function that is called on every interrupt of the rtt
  * @details         The user function will receive the rtt count as an argument
  * @return          void
  */
 void rtt_attach_callback(timer_callback_t callback){
     rtt_callback = callback;
 }
 
 /**
  * @brief           Get the current value of the next rtt counter
  * @details         This function passes a tic which gets set to the next counter if its the soonest
  * @return          void
  * @param[in]       tics is the tic of the next interupt
  */
 void 
 rtt_set_next_counter(uint32_t tic, bool force){


     if (tic < rtt_next_counter || force)
        rtt_next_counter = tic;  

      
 }
 
 /**
  * @brief           Get the current value of the RTT counter
  * @details         This function returns the current value of the RTT counter
  *                  global variable
  * @return          The current value of the RTT counter will be returned
  */
 uint32_t 
 rtt_get_counter(void){
     return rtt_counter_global;
 }
 //#ifndef NO_IRQ
 
 /**
  * @brief           the RTT interrupt handler
  * @details         This function is called when the RTT interrupt is triggered
  */
 void 
 irq_handler_rtt(void) {


     rtt_counter_global++;

     RTT->RTT_MR |= RTT_RESET_COUNTER;        /* resetting the counter */
 
     volatile int read_interrupt = RTT->RTT_SR;  /* read to clear the interrupt */
     
     if (rtt_callback != NULL && rtt_counter_global == rtt_next_counter)
     {
         rtt_callback(rtt_counter_global);
     }
 
     if (read_interrupt == 0)       /* TODO: Find a way to not do this (It's just here to avoid warning) */
         return;
 }