/**
 * @file            robot.c
 * @brief           Source code for robot initialization and setup related
 * functions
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

#include "robot.h"
#include "delay.h"
#include "interrupts.h"
#include "kinetic.h"
#include "robot.h"
#include "robot_assert.h"
#include "test_kicker_pwm.h"
#include "test_motor.h"

#ifdef TEST_LOGGING
#include "uart.h"
#endif

void uart_rx_callback(uint32_t data) { LOG((char *)&data); }

/**
 * @brief           Initialize the robot
 * @details         function initializes all peripherals and sets up the robot
 * @return          true if initialization was successful, false otherwise
 * @warning         This function must be called as the first function in the
 * main function
 */
static bool robot_init(void) {

  /* SYSTEM TIMERS */
  rtt_init(DELAY_RTT_BLOCK_MULTIPLIER);

  /* COMMUNICATION PROTOCOLS */
  /* Logging initialization */
  /* TODO: all init functions have to have assertion handling */
  log_init();
  LOG("Robot Initialization Started\n");

#ifdef TEST_LOGGING
  ASSERT_EQUALS(UART_DEFAULT_BAUD_RATE, 250000,
                "Baudrate is not set to 250000");
  LOG("Uart is initialized\n");
#endif

  /* PERIPHERALS */
  /* LED initialization and boot up sequence*/
  LOG("Initializing LEDs\n");
  led_init();
  led_boot_sequence();

  /* PWM controllers initialization */
  LOG("Initializing PWM0 and PWM1 blocks\n");
  // should we need to test this one?
  pwm_init(PWM0, F_PCLK);
  pwm_init(PWM1, F_PCLK);

    /* KINETIC */
    
    /* Enable power to motors first */
    LOG("Initializing load switches\n");
    load_switch_power_init(load_switch_global);
    
    /* BLDC motor power initialization - Must be done before motor init */
    LOG("Initializing power of BLDC motors\n");
    bldc_motors_power_init(bldc_motors_power_global);

    /* BLDC motor related initialization*/
    LOG("Initializing the BLDC motor daughter cards\n");
    bldc_motors_init(bldc_motors_global);

  /* DC motor related initialization */
  LOG("Initializing the DC motor daughter card\n");
  dc_motors_init(dc_motors_global);
  // Test default value
#ifdef TEST_LOGGING
  for (uint8_t i = 0; i < BLDC_MOTORS_TOTAL_COUNT; i++) {
    /* pio_set(dc_motors_global[i]->reset_pin); */
    ASSERT_EQUALS(dc_motors_global[i]->pwm_duty_cycle, 0,
                  "Failed to reset motor duty cycle to 0");
    ASSERT_EQUALS(dc_motors_global[i]->dir, BLDC_MOTOR_DIR_CCW,
                  "Failed to set motor direction to CCW");
  }
  LOG("Motor is set up correctly");
#endif

    /* Kicker related initialization */
    LOG("Initializing the kicker daughter card\n");
    kicker_init(kicker_global_ptr);

  /* Aux daughter card and kicker daughter card load switch initialization */
  LOG("Initializing the load switches\n");
  load_switch_power_init(load_switch_global);

  /* RF Module initialization */
  LOG("Initializing the RF Module...\n");


  LOG("Initialization Complete\n");

  return true;
}
/* Motherboard Code Entry*/
void robot_main() {

  robot_init();
  while (1) {
  }
}
