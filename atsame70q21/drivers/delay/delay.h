/**
 * @file            delay.h
 * @brief           Header for all delay related functions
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

#ifndef DELAY_H
#define DELAY_H

/* Includes */

#include "same70q21.h"
#include "rtt.h"

/* Defines and variables */
#define DELAY_BASE_CYCLE_LENGTH         (uint8_t)(3 / F_PCLK)   /* 3 * (1 / F_PCLK) = 2 * 10 ^ -8 or 20 nanoseconds assuming F_PCLK of 150MHz */
#define DELAY_MICROSECONDS_MULTIPLIER   (uint8_t)(50) //(1 / (DELAY_BASE_CYCLE_LENGTH * 1000000)) /* DELAY_BASE_CYCLE_LENGTH is 20 ns/cycle so 1/(20ns/cycle * 1000000) = 50 cycles/us */
#define DELAY_RTT_BLOCK_MULTIPLIER      (uint8_t)(32000 / 1000)    

/* Functions */

/**
 * @brief           This function delays the program by a given number of cycles
 * @details         The length of each cycle is defined by the DELAY_BASE_CYCLE_LENGTH macro
 *                  Assuming F_PCLK of 150MHz each cycle of this function is 20 nanoseconds long
 * @param[in]       number_of_cycles, the number of cycles to delay the program by                 
 * @warning         Changing the F_PCLK value will change the length of each cycle
 */
void asm_delay_cycles(volatile uint32_t number_of_cycles);

/**
 * @brief           This function delays the program by a given number of microseconds
 * @param[in]       microseconds, the number of microseconds to delay the program by
 */
void delay_us(uint32_t microseconds);

/**
 * @brief           This function delays the program by a given number of milliseconds
 * @param[in]       milliseconds, the number of milliseconds to delay the program by
 */
void delay_ms(uint32_t milliseconds);

/**
 * @brief           This function delays the program by a given number of seconds
 * @param[in]       seconds, the number of seconds to delay the program by
 */
void delay_s(uint32_t seconds);

/**
 * @brief           This function uses the Real Time Timer block to create a delay
 * @details         By using the Real Time Timer block, this function works independently of the CPU clock
 *                  and is more accurate and true in time as its not affected by the CPU load  
 * @param[in]       milliseconds, the number of milliseconds to delay the program by 
 */
void rtt_delay_ms(uint32_t milliseconds);

/**
 * @brief           This function uses the Real Time Timer block to create a delay
 * @details         By using the Real Time Timer block, this function works independently of the CPU clock
 *                  and is more accurate and true in time as its not affected by the CPU load  
 * @param[in]       seconds, the number of seconds to delay the program by 
 */
void rtt_delay_s(uint32_t seconds);

#endif /* DELAY_H */