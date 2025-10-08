/**
 * @file            scheduler.h
 * @brief           Header for the Software timers using the RTT (Real-time-Timer) 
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

 #pragma once
 #include "rtt.h"
 #include "stdint.h"
 #include "stdbool.h"
 #include "logging.h"
 
 typedef void (*software_callback_t)();
 typedef bool (*software_check_t)();
 
 //possible types of activity for the scheduler
 enum execution_type {
     type_single,
     type_wait,
     type_periodic
 };
 
 //default activity structure for the scheduler
 typedef struct timer_handle_t{
     uint32_t next_execution;
     uint32_t period;
     software_callback_t callback;
     software_check_t check;
     bool active;
     bool in_use;
     enum execution_type type;
 }timer_handle_t;

 
 /**
  * @brief           Initializes scheduler module
  * @details         Attaches the software_timer_callback to RTT Interrupt 
  * @return          void
  */
 void scheduler_init();
 
 /**
  * @brief           One-Shot Timer implementation
  * @details         sets the relevant parameters of the timer that aren't required to be declared and adds it to the
  *                  schedule
  * @return          The activity identifier
  * @param[in]       wait_time -- time until function is called in ms
  * @param[in]       callback -- funtion to be called, must be pointer to void function with no inputs
  */
 int8_t alarm(uint32_t wait_time, software_callback_t callback);
 
 /**
  * @brief           Given Function to check, executes callback once function is true
  * @details         sets the relevant parameters of the timer that aren't required to be declared and adds it to the
  *                  schedule
  * @warning         Setting the check period too low will greatly increase the processing power required by the scheduler, think carefully about the value you choose
  * @param[in]       check_period how often the check funtion will be checked 
  * @param[in]       callback function to be called when check funtion is true, must be pointer to void function with no inputs
  * @param[in]       check function to be called the check whether to call the callback, must be a pointer to a function that returns bool and takes no inputs
  * @return          The activity identifier
  */
 int8_t wait_until(uint32_t check_period,software_callback_t callback,software_check_t check);
 
 /**
  * @brief           Runs the function every "period"
  * @details         sets the relevant parameters of the timer that aren't required to be declared and adds it to the
  *                  schedule
  * @param[in]       period how long bettween calling the callback funtions
  * @param[in]       callback function to be called periodically, must be a pointer to a function that returns void and takes no inputs
  * @return          The activity identifier
  */
 int8_t periodic(uint32_t period, software_callback_t callback);
 
 /**
  * @brief           Toggles whether a timer is active
  * @warning         Toggling non periodic schedule events results does nothing
  * @param[in]       event_id the ID of the timer to be removed, this ID is returned by the function that creates this timer
  * @return          void
  */
 void schedule_toggle(uint8_t event_id);
 
 /**
  * @brief           Removes a timer from the schedule
  * @param[in]       event_id the ID of the timer to be removed, this ID is returned by the function that creates this timer
  * @return          void
  */
 void schedule_remove(uint8_t event_id);