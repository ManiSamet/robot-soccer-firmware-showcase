/**
 * @file            scheduler.c
 * @brief           Source code for the Software timers using the RTT (Real-time-Timer) 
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
#include <stdio.h>
#include <stdlib.h>
#include "scheduler.h"
#include "uart.h"


// 10 chosen to limit # software timers in system
#define MAX_SOFTWARE_TIMERS 10

static timer_handle_t software_timers_base[MAX_SOFTWARE_TIMERS]; //global array of software timers
timer_handle_t (*software_timers)[MAX_SOFTWARE_TIMERS] = {&software_timers_base}; //global array of software timers
static uint32_t current_tic = 0; //Current execution tic

/**
 * @brief           Called by the RTT Counter Interrupt Handler, managing software_timers in system
 * @details         Checking if intterupt needs to be triggered for each software timer in array
 * @return          void
 */
static void software_timer_callback();


/**
 * @brief           Called by the initalizer to set up scheduler
 * @details         Passes the callback function to the RTT and zeros everything in the software timers array
 * @return          void
 */
void scheduler_init(){
    rtt_attach_callback(software_timer_callback);
    for (uint8_t i = 0; i < MAX_SOFTWARE_TIMERS; i++) {
        schedule_remove(i);
    }
}

/**
 * @brief           One-Shot Timer implementation
 * @details         locates and empty spot in the scheduler array, sets the relevant parameters of the timer that 
 *                  aren't required to be declared and adds it to the schedule
 * @return          The activity identifier
 */
int8_t alarm(uint32_t wait_time, software_callback_t callback){
    // add to the array to execute

    for (uint8_t i = 0; i < MAX_SOFTWARE_TIMERS; i++) {
        if (!software_timers[i]->in_use) {

            current_tic = rtt_get_counter();
            software_timers[i]->period = wait_time;
            software_timers[i]->callback = callback;
            software_timers[i]->type = type_single;
            software_timers[i]->next_execution = current_tic + software_timers[i]->period;
            software_timers[i]->active = true;
            software_timers[i]->in_use = true;

            rtt_set_next_counter(software_timers[i]->next_execution, false);

            return i;
        }
    }
    return -1;
}

/**
 * @brief           Given Function to check, execute callback once function is true
 * @details         sets the relevant parameters of the timer that aren't required to be declared and adds it to the
 *                  schedule
 * @param[in]       check_period -- WANRING, SETTING THE PERIOD TOO LOW WILL STRESS THE PROCESSOR
 * @return          The activity identifier
 */
int8_t wait_until(uint32_t check_period,software_callback_t callback,software_check_t check){
    // add to the array to execute
    for (uint8_t i = 0; i < MAX_SOFTWARE_TIMERS; i++) {
        if (!software_timers[i]->in_use) {
            current_tic = rtt_get_counter();
            software_timers[i]->period = check_period;
            software_timers[i]->callback = callback;
            software_timers[i]->type = type_wait;
            software_timers[i]->next_execution = current_tic + software_timers[i]->period;
            software_timers[i]->active = true;
            software_timers[i]->in_use = true;
            software_timers[i]->check = check;
            rtt_set_next_counter(software_timers[i]->next_execution, false);
            return i;
        }
    }
    return -1;
}

/**
 * @brief           Runs the function every "period"
 * @details         sets the relevant parameters of the timer that aren't required to be declared and adds it to the
 *                  schedule
 * @return          The activity identifier
 */
int8_t periodic(uint32_t period, software_callback_t callback){
    // add to the array to execute
    for (uint8_t i = 0; i < MAX_SOFTWARE_TIMERS; i++) {
        if (!software_timers[i]->in_use) {
            current_tic = rtt_get_counter();
            software_timers[i]->period = period;
            software_timers[i]->callback = callback;
            software_timers[i]->type = type_periodic;
            software_timers[i]->next_execution = current_tic + software_timers[i]->period;
            software_timers[i]->active = true;
            software_timers[i]->in_use = true;
            rtt_set_next_counter(software_timers[i]->next_execution, false);
            return i;
        }
    }
    return -1;
}

/**
 * @brief           Toggles whether an activity is active
 * @warning         Toggling non periodic schedule events results does nothing
 * @return          void
 */
void schedule_toggle(uint8_t event_id) {
    if (software_timers[event_id]->in_use)
        software_timers[event_id]->active = !software_timers[event_id]->active;
}

/**
 * @brief           Removes an activity from the schedule
 * @return          void
 */
void schedule_remove(uint8_t event_id) {
    software_timers[event_id]->period = 0;
    software_timers[event_id]->callback = 0;
    software_timers[event_id]->type = 0;
    software_timers[event_id]->next_execution = 0;
    software_timers[event_id]->check = 0;
    software_timers[event_id]->active = false;
    software_timers[event_id]->in_use = false;
}

/**
 * @brief           Managing software_timers in the system, called by the RTT Interrupt Handler when a schdule event is ready
 * @details         locates which of the scheduled activities need executing, executes it and tells the RTT when the 
 *                  next scheduler event is
 * @return          void
 */
void software_timer_callback(uint32_t ticks){


    current_tic = rtt_get_counter();
    rtt_set_next_counter(0x7fffffff, true);
    for (uint8_t i = 0; i < MAX_SOFTWARE_TIMERS; i++){

        if (software_timers[i]->in_use) {
            // periodic timer
            if (software_timers[i]->next_execution == current_tic && software_timers[i]->type == type_periodic
                    && software_timers[i]->active){
                if (software_timers[i]->active)
                    software_timers[i]->callback();
                software_timers[i]->next_execution = current_tic + software_timers[i]->period;
            }
            //single shot timer, destructed after execution
            if (software_timers[i]->next_execution == current_tic && software_timers[i]->type == type_single){
                software_timers[i]->callback();
                schedule_remove(i);
                continue;
            }
            //wait until check
            if (software_timers[i]->next_execution == current_tic && software_timers[i]->type == type_wait){
                if (software_timers[i]->check()) {
                    software_timers[i]->callback();
                    schedule_remove(i);
                    continue;
                }
                else 
                    software_timers[i]->next_execution = current_tic + software_timers[i]->period;
            }
            //Updates the RTT with the next execution of the current activity without force
            rtt_set_next_counter(software_timers[i]->next_execution, false); 
        }
    }

}