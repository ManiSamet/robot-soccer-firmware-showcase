/**
 * @file            pwm.h
 * @brief           Header for all PWM related functions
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

#ifndef PWM_H
#define PWM_H

/* Includes */

#include <stdbool.h>

#include "same70q21.h"

/* Defines and variables */
#define PWM_TOTAL_NUMBER        2     /* Total number of PWM blocks */
#define PWM_MAX_CHANNELS        4     /* Maximum number of channels per PWM block */

#define PWM_ALIGN_LEFT          0 << 8
#define PWM_ALIGN_CENTER        1 << 8
#define PWM_POLARITY_LOW        0 << 9
#define PWM_POLARITY_HIGH       1 << 9

#define PWM_BLDC_MOTOR_CHANNEL_PERIOD   1000  /* Period of the PWM channel for the BLDC motors */
#define PWM_DC_MOTOR_CHANNEL_PERIOD     1500  /* Period of the PWM channel for the DC motors*/
#define LOAD_SWITCH_CHANNEL_PERIOD      1500  /* Period of the PWM channel for the load switches */

#define LOAD_SWITCH_DEFAULT_DUTY_CYCLE  10

/* Functions */

/**
 * @brief           Initialize the PWM block
 * @details         Function initializes the PWM block functionalities
 * @param[in]       pwm is the PWM number to be initialized
 * @param[in]       freq is the reference frequency of the PWM
 * @return          true if initialization was successful, false otherwise
 * @warning         This function must be called before any other PWM functions
 */
bool pwm_init(Pwm *pwm, uint32_t freq);

/**
 * @brief           Initialize a PWM channel
 * @details         Function initializes the specified channel in the PWM block
 * @param[in]       pwm is the PWM number that has the channel required
 * @param[in]       ch is the specific channel number to be initialized
 * @param[in]       period is the period of the PWM channel based on ATSAM70Q21 datasheet
 * @return          true if initialization was successful, false otherwise
 * @warning         This function must be called after pwm_init and before any other PWM functions
 */
bool pwm_channel_init(Pwm *pwm, uint8_t ch, uint32_t period);

/**
 * @brief           Disable a PWM channel
 * @details         Function disables the specified channel in the PWM block
 * @param[in]       pwm is the PWM number that has the channel required
 * @param[in]       ch is the specific channel number to be disabled
 * @return          true if initialization was successful, false otherwise
 */
bool pwm_channel_disable(Pwm *pwm, uint8_t ch);

/**
 * @brief           Set the duty cycle of a PWM channel
 * @details         Function sets the duty cycle of the specified channel in the PWM block
 * @param[in]       pwm is the PWM number that has the channel required
 * @param[in]       ch is the specific channel number that we want to set the duty cycle of
 * @param[in]       duty is the duty cycle of the PWM channel
 * @return          true if initialization was successful, false otherwise
 */
bool pwm_channel_set_duty(Pwm *pwm, uint8_t ch, float duty);

/**
 * @brief Check if a PWM channel is enabled and running
 * @param pwm_block PWM peripheral block (PWM0 or PWM1)
 * @param channel PWM channel number
 * @return true if channel is enabled and running, false otherwise
 */
bool pwm_channel_is_enabled(Pwm* pwm_block, uint32_t channel);

#endif /* PWM_H */
