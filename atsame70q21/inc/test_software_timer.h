/**
 * @file test_software_timer.h
 * @brief Definitions of software timer test callbacks for LED and UART operations.
 *
 * This file contains callback functions used to test software timers, periodic tasks, 
 * and hardware abstraction. It provides a way to toggle an LED, 
 * transmit UART messages, and integrate with our scheduler, using the RTT for timing.
 */

#ifndef TEST_SOFTWARE_TIMER_H
#define TEST_SOFTWARE_TIMER_H


/************************************************************************/
#include "robot.h"
#pragma once

#define LED  (pio_t){ PIOC, PIO_PC8 } //DEV Board LED
#define PIN_TEST (pio_t){ PIOA, PIO_PA3 } //Test pin for testing purposes

/**
 * @brief Initializes all required peripherals and the scheduler for software timer tests.
 *
 * This function sets up the RTT (Real-Time Timer), initializes the LED pin (on the DEV board)
 * as an output, configures the UART for serial communication, and initializes 
 * the software scheduler for task management.
 *
 * @note This function should be called before using any of the other callback functions
 * to ensure the hardware peripherals and scheduler are properly configured.
 * Pin can also be changed in `test_software_timer.h`
 *
 * @return None
 */
void test_software_timer_init(void);

/**
 * @brief Turns the LED ON and sends a UART message.
 *
 * This callback clears the LED pin to drive the LED ON, and transmits string over UART0. 
 * Designed for use with software timers or as a test routine to verify hardware behavior.
 *
 *
 * @return None
 */
void pon(void);

/**
 * @brief Turns the LED OFF and sends a UART message.
 *
 * This callback sets the LED GPIO pin to drive the LED OFF, and transmits string over UART0. 
 * Intended for use as a software timer callback or test function.
 *
 * @return None
 */
void poff(void);

/**
 * @brief Reads the current state of a test pin.
 *
 * This callback invokes the `read_test_pin()` function to read the value of a 
 * test GPIO pin. It can be used as a periodic task to monitor pin state.
 *
 * @warning The `read_test_pin()` function must be implemented elsewhere and 
 * correctly configured for this callback to work.
 * 
 * @note Test Pin is not the LED, yet a separate pin used for testing purposes on the dev board
 * Pin can be changed in `test_pins.h`
 *
 * @return None
 */
void pcheck(void);

/**
 * @brief Schedules the `poff()` function to run periodically.
 *
 * This callback creates a periodic task that calls `poff()` every 1000 milliseconds.
 * It demonstrates how to use the `periodic()` API to schedule recurring actions.
 *
 * @note The periodic scheduler must be initialized with `scheduler_init()` 
 * before calling this function.
 *
 * @return None
 */
void pcall(void);

 #endif
