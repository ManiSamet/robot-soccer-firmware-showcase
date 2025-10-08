/**
 * @file test_pins.h
 * @brief Header file for interacting with a test pin
 *
 */
/* Ensures contents of file is only included once */

#pragma once

/* Includes */
#include "robot.h"
#include "interrupts.h"
/**
 * @brief A macro to define the test pin, set to pin PIO_PA2 of port PIOA. Pin D7 on Evaluation Board.
 * @def TEST_PIN
 */

#define TEST_PIN (pio_t){PIOA, PIO_PA2}


/**
 * @brief Initializes the test pin as an output pin.
 * @details This function configures the test pin as an output pin. Then can be written to either high or low
 *
 */
void init_test_pin_as_output();

void init_test_pin_as_interrupt(pio_callback_t cb, pio_t pin);
bool read_test_pin();


/**
 * @brief Writes a state to the test pin
 * @details This function writes a value to the test pin setting it either high or low
 *
 * @param state represents the state to write to the pin, true is high, false is low
 */
void write_test_pin(bool state);
