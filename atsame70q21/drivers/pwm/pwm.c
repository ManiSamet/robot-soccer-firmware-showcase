/**
 * @file            pwm.c
 * @brief           Source code for all PWM related functions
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

#include "pwm.h"

// pwm period to be used when calculating the duty cycle
// this value is initialized when the pwm starts up and remains constant
static int pwm_period[PWM_TOTAL_NUMBER][PWM_MAX_CHANNELS] = { 0 };

/**
 * @brief           Generate the PWM clock register value
 * @details         Find prescaler and divisor values that closely match our frequency input
 *                  return a value that is directly pluggable into the register
 * @param[in]       freq is the reference frequency of the PWM
 * @return          The prescaler and divisor values that can be used to generate the PWM clock
 */
static uint32_t pwm_clocks_generate(uint32_t freq)
{
	uint32_t divisors[11] = { 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024 };
	uint32_t prescaler = 0;
	uint32_t div;
    
	do {
		div = (F_PCLK / divisors[prescaler]) / freq;
		if (div <= 256) break;
		prescaler++;
	} while (prescaler < 11);

	if (prescaler < 11)
        return (div | (prescaler << 8));
	else 
        return 0;
}

/**
 * @brief           Initialize the PWM block
 * @details         Function initializes the PWM block functionalities
 * @param[in]       pwm is the PWM number to be initialized
 * @param[in]       freq is the reference frequency of the PWM
 * @return          true if initialization was successful, false otherwise
 * @warning         This function must be called before any other PWM functions
 */
bool 
pwm_init(Pwm *pwm, uint32_t freq) {
	/* enable the peripheral clock through power management controller */
    if (pwm == PWM0) 
        PMC->PMC_PCER0 |= PMC_PCER0_PID31;
    else if (pwm == PWM1) 
        PMC->PMC_PCER1 |= PMC_PCER1_PID60;
    else 
        return false;      /* unsupported pwm channel */

    /* disable channels before reconfiguring */
    pwm->PWM_DIS = 0b1111;

    /* set up the prescaler and divider according to our frequency parameter */
    uint32_t reg_val = pwm_clocks_generate(freq);

    /* if we returned an error generating a suitable clock, the pwm can't be set up */
    if (!reg_val) 
        return false;

    /* set the clock register */
    pwm->PWM_CLK = reg_val;

    return true;
}

/**
 * @brief           Initialize a PWM channel
 * @details         Function initializes the specified channel in the PWM block
 * @param[in]       pwm is the PWM number that has the channel required
 * @param[in]       ch is the specific channel number to be initialized
 * @param[in]       period is the period of the PWM channel based on ATSAM70Q21 datasheet
 * @return          true if initialization was successful, false otherwise
 * @warning         This function must be called after pwm_init and before any other PWM functions
 */
bool 
pwm_channel_init(Pwm *pwm, uint8_t ch, uint32_t period) {
	/* update the period variable so that it can be used to calculate duty cycle */
	pwm_period[pwm == PWM0 ? 0 : 1][ch] = period;

    /* use PWM clock A as source clock, left aligned, start waveform at low */
    pwm->PWM_CH_NUM[ch].PWM_CMR = PWM_CMR_CPRE_CLKA | PWM_ALIGN_LEFT | PWM_POLARITY_LOW;

    /* initial duty cycle should be 0 */
	pwm->PWM_CH_NUM[ch].PWM_CDTY = 100;

    /* set the period register */
	pwm->PWM_CH_NUM[ch].PWM_CPRD = period;

    /* don't care about setting the dead time */
    /* don't enable output override */
    pwm->PWM_OS = 0;

    /* make this channel an asynchronous channel (not dependent on PWM0 clock) */
    pwm->PWM_SCM &= ~(1 << ch);

    /* force pwm output to low when fault occurs */
    /* change this for both pwmh and pwml outputs */
    pwm->PWM_FPV1 &= (~(1 << ch) | ~(1 << (ch + 16)));

    /* don't go to high Z on fault */
    pwm->PWM_FPV2 &= (~(1 << ch) | ~(1 << (ch + 16)));

    /* disable all fault protections */
    pwm->PWM_FPE &= ~(0xFF << (ch * 8));

    /* disable push/pull mode */
    pwm->PWM_CH_NUM[ch].PWM_CMR &= (~PWM_CMR_PPM);

	/* enable the pwm channel */
	pwm->PWM_ENA = (1 << ch); 

    return true;
}

/**
 * @brief           Disable a PWM channel
 * @details         Function disables the specified channel in the PWM block
 * @param[in]       pwm is the PWM number that has the channel required
 * @param[in]       ch is the specific channel number to be disabled
 * @return          true if initialization was successful, false otherwise
 */
bool 
pwm_channel_disable(Pwm *pwm, uint8_t ch) {
    /* disable this pwm channel */
	pwm->PWM_DIS = (1 << ch);

    return true;
}

/**
 * @brief           Set the duty cycle of a PWM channel
 * @details         Function sets the duty cycle of the specified channel in the PWM block
 * @param[in]       pwm is the PWM number that has the channel required
 * @param[in]       ch is the specific channel number that we want to set the duty cycle of
 * @param[in]       duty is the duty cycle of the PWM channel
 * @return          true if initialization was successful, false otherwise
 */
bool 
pwm_channel_set_duty(Pwm *pwm, uint8_t ch, float duty) {
	uint32_t reg_val = (uint32_t)(pwm_period[pwm == PWM0 ? 0 : 1][ch] - (float)(pwm_period[pwm == PWM0 ? 0 : 1][ch] * duty / 100.0));
	pwm->PWM_CH_NUM[ch].PWM_CDTY = reg_val;

    return true;
}

bool pwm_channel_is_enabled(Pwm* pwm_block, uint32_t channel) {
    // Check if PWM is enabled for this channel
    if (!(pwm_block->PWM_SR & (1 << channel))) {
        return false;
    }
    
    // Check if channel is in enabled state
    if (!(pwm_block->PWM_ENA & (1 << channel))) {
        return false;
    }
    
    // Check if output is enabled
    if (pwm_block->PWM_DIS & (1 << channel)) {
        return false;
    }

    return true;
}