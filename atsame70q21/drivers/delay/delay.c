/**
 * @file            delay.c
 * @brief           Source code for all delay related functions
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

#include "delay.h"

/**
 * @brief           This function delays the program by a given number of cycles
 * @details         The length of each cycle is defined by the DELAY_BASE_CYCLE_LENGTH macro
 *                  Assuming F_PCLK of 150MHz each cycle of this function is 20 nanoseconds long
 * @param[in]       number_of_cycles, the number of cycles to delay the program by                 
 * @warning         Changing the F_PCLK value will change the length of each cycle
 */
void 
asm_delay_cycles(volatile uint32_t number_of_cycles) {
	(void)(number_of_cycles);
	__asm volatile (
		"loop: DMB	      \n"
		"SUBS R0, R0, #1  \n"
		"BNE.N loop         "
	);
}

/**
 * @brief           This function delays the program by a given number of microseconds
 * @param[in]       microseconds, the number of microseconds to delay the program by
 */
void 
delay_us(uint32_t microseconds) {   
	// This function blocks the CPU from proceeding in microseconds
    asm_delay_cycles(microseconds * DELAY_MICROSECONDS_MULTIPLIER);
}

/**
 * @brief           This function delays the program by a given number of milliseconds
 * @param[in]       milliseconds, the number of milliseconds to delay the program by
 */
void 
delay_ms(uint32_t milliseconds) {   
    delay_us(milliseconds * 1000);
}

/**
 * @brief           This function delays the program by a given number of seconds
 * @param[in]       seconds, the number of seconds to delay the program by
 */
void 
delay_s(uint32_t seconds) {   
    delay_ms(seconds * 1000);
}

/**
 * @brief           This function uses the Real Time Timer block to create a delay
 * @details         By using the Real Time Timer block, this function works independently of the CPU clock
 *                  and is more accurate and true in time as its not affected by the CPU load  
 * @param[in]       milliseconds, the number of milliseconds to delay the program by 
 */
void 
rtt_delay_ms(uint32_t milliseconds) {
	#ifdef NO_IRQ

	delay_ms(milliseconds);

	#else

	uint32_t start_time = 0;

	start_time = rtt_get_counter();

    while (rtt_get_counter() != milliseconds + start_time);

	#endif
}

/**
 * @brief           This function uses the Real Time Timer block to create a delay
 * @details         By using the Real Time Timer block, this function works independently of the CPU clock
 *                  and is more accurate and true in time as its not affected by the CPU load  
 * @param[in]       seconds, the number of seconds to delay the program by 
 */
void 
rtt_delay_s(uint32_t seconds) {   
	rtt_delay_ms(seconds * 1000);
}