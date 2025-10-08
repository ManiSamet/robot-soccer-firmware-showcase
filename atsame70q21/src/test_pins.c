/**
 * @file test_pins.c
 * @brief Source code for test pin related functions
 */


/* Includes */
#include "test_pins.h"


/**
 * @brief Initializes the test pin as an output pin.
 * @details This function sets the test pin (PIOA, PIO_PA2) as an output pin then writes it to a low state.
 *          The pin is initialized using the `pio_init` function and the initial value is set to low using `pio_write`.
 */


void init_test_pin_as_output(){
    pio_init(TEST_PIN, PIO_OUTPUT);
    pio_write(TEST_PIN, PIO_SET_LOW); // ASK MANI IF THESE ARE PRE DEFINED?
}

void init_test_pin_as_interrupt(pio_callback_t cb, pio_t pin){

    pio_init(pin, PIO_INPUT);

    interrupt_config_t kicker_interrupt = {
        .irqn = PIOA_IRQn,
        .priority = 0,
        .callback = cb,
    };
    pio_interrupt_configure(pin, kicker_interrupt);
}


bool read_test_pin(){
    return pio_read(TEST_PIN);
}


/**
 * @brief Writes a state to the test pin
 * @details This function sets the test pin to the specificed state that is passed. Either high or low
 *
 * @param state Represents the state to write to the test pin, true for high, false for low
 */
void write_test_pin(bool state){
    return pio_write(TEST_PIN, state);
}