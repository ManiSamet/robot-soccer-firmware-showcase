/**
 * @file            robot.h
 * @brief           Header for robot initialization and setup related functions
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

#ifndef ROBOT_H
#define ROBOT_H

#include <stdbool.h>

#include "same70q21.h"
#include "kinetic.h"
#include "led.h"
#include "power.h"
#include "pwm.h"
#include "rf.h"
#include "uart.h"
#include "rtt.h"
#include "scheduler.h"
#include "common.h"
#include "logging.h"


/* Defines and variables */
#define RF_SPI_ROBOT_BITRATE 1000000

void robot_main();

#endif /* ROBOT_H */