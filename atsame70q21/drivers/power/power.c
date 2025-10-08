
/**
 * @file            power.c
 * @brief           Source code for all power related functions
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

#include "power.h"

bldc_motor_power_t front_left_motor_power_global = {
    .scl_pin = BLDC_MOTOR_FRONT_LEFT_POWER_SCL_PIN,
    .sda_pin = BLDC_MOTOR_FRONT_LEFT_POWER_SDA_PIN
};

bldc_motor_power_t back_left_motor_power_global = {
    .scl_pin = BLDC_MOTOR_BACK_LEFT_POWER_SCL_PIN,
    .sda_pin = BLDC_MOTOR_BACK_LEFT_POWER_SDA_PIN
};

bldc_motor_power_t back_right_motor_power_global = {
    .scl_pin = BLDC_MOTOR_BACK_RIGHT_POWER_SCL_PIN,
    .sda_pin = BLDC_MOTOR_BACK_RIGHT_POWER_SDA_PIN
};

bldc_motor_power_t front_right_motor_power_global = {
    .scl_pin = BLDC_MOTOR_FRONT_RIGHT_POWER_SCL_PIN,
    .sda_pin = BLDC_MOTOR_FRONT_RIGHT_POWER_SDA_PIN
};
/* Rev D load switches */
load_switch_t aux_load_switch = {
    .LSWenable_pin         = AUX_LOAD_SWITCH_ENABLE_PIN,
    .prePower_pin       = AUX_PRE_ENABLE_PIN,
    .powerGood_pin      = AUX_LOAD_SWITCH_PG_PIN
};
load_switch_t kicker_load_switch = {
    .LSWenable_pin        = KICKER_LOAD_SWITCH_ENABLE_PIN,
    .prePower_pin      = KICKER_PRE_ENABLE_PIN,
    .powerGood_pin     = KICKER_LOAD_SWITCH_POWER_GOOD_PIN
};
/* Rev C load switches */
/*
load_switch_t aux_load_switch = {
    .enable_pin     = AUX_LOAD_SWITCH_ENABLE_PIN,
    .pwm_pin        = AUX_LOAD_SWITCH_PWM_PIN,
    .pwm_pio_mode   = AUX_LOAD_SWITCH_PWM_ALT,
    .pwm_channel    = AUX_LOAD_SWITCH_PWM_CHANNEL,
    .pwm_controller = AUX_LOAD_SWITCH_PWM_CONTROLLER
};

load_switch_t kicker_load_switch = {
    .enable_pin     = KICKER_LOAD_SWITCH_ENABLE_PIN,
    .pwm_pin        = KICKER_LOAD_SWITCH_PWM_PIN,
    .pwm_pio_mode   = KICKER_LOAD_SWITCH_PWM_ALT,
    .pwm_channel    = KICKER_LOAD_SWITCH_PWM_CHANNEL,
    .pwm_controller = KICKER_LOAD_SWITCH_PWM_CONTROLLER
};
*/
bldc_motor_power_t* bldc_motors_power_global[BLDC_MOTORS_POWER_TOTAL_COUNT] = {
    &front_left_motor_power_global,
    &back_left_motor_power_global,
    &back_right_motor_power_global,
    &front_right_motor_power_global
};

load_switch_t* load_switch_global[LOAD_SWITCH_TOTAL_COUNT] = {
    &aux_load_switch,
    &kicker_load_switch
};

/**
 * @brief           Initialize the motor power control
 * @details         This function initializes the motor power control
 * @param[in]       motors_power[] is an array of pointers to the motor power control structs
 * @return          true if initialization was successful, false otherwise
 * @warning         This function must be called before any other motor power control functions
 *                  and also before any other bldc motor related functions
 */
bool 
bldc_motors_power_init(bldc_motor_power_t* motors_power[]) {
    uint16_t read_data = 0;

    for (int i = 0; i < BLDC_MOTORS_POWER_TOTAL_COUNT; i++) {
        pio_init(motors_power[i]->scl_pin, PIO_OUTPUT);
        pio_init(motors_power[i]->sda_pin, PIO_OUTPUT);
        pio_clr(motors_power[i]->scl_pin);
        pio_clr(motors_power[i]->sda_pin);

        /* Enable multi-drive (open-drain) on these IO lines to be able to do bit banged I2C communication */
        motors_power[i]->scl_pin.port->PIO_MER |= (1 << motors_power[i]->scl_pin.pin);
        motors_power[i]->sda_pin.port->PIO_MER |= (1 << motors_power[i]->sda_pin.pin);
    }

    /* Turn all the LEDs for motor power controller units */
    bldc_motor_power_write_broadcast(motors_power, BLDC_MOTOR_PIC_LED, 1);

    delay_ms(2000); /* FIXME: remove as its for demo purposes - add a demo build flag to activate demo features */

    /* Turn all the motor power controller units on and check for validity */
    bldc_motor_power_write_broadcast(motors_power, BLDC_MOTOR_PIC_LOAD_SWITCH_ENABLE, 1);

    for (int i = 0; i < BLDC_MOTORS_POWER_TOTAL_COUNT; i++) {
        read_data = bldc_motor_power_read(*motors_power[i], 0x0D);

        if (read_data != 1)
            return false;
    }

    return true;
}

/**
 * @brief           Write data to the motor power control
 * @details         This function writes data to the motor power control through 
 *                  the bit banged I2C protocol
 * @param[in]       motorpower is a pointer to the motor power control struct
 * @param[in]       addr is the address of the register to write to
 * @param[in]       data is the data to write to the register
 * @warning         WRITING THE WRONG DATA TO THE WRONG REGISTER CAN DAMAGE THE MOTOR DAUGHTER BOARD
 *                  OR ANY OTHER COMPONENT ON THE MOTHERBOARD  
 */
void 
bldc_motor_power_write(bldc_motor_power_t motorpower, uint8_t addr, uint16_t data) {
    /* FIXME: Rewrite this entire function using the i2c_bb library */
    /* Initial pulse (indicate SAM is not in reset) */
    SDA_LOW;
    delay_us(10);
    SCL_HIGH;
    delay_us(10);
    SCL_LOW;

    /* Address range 0-64 */
    for (int i = 0; i < 6; i++)
    {
        if (addr & (1 << i)) SDA_HIGH; else SDA_LOW;
        delay_us(10);
        SCL_HIGH;
        delay_us(10);
        SCL_LOW;
    }

    /* Indicate this is a write transfer */
    SDA_LOW;
    delay_us(10);
    SCL_HIGH;
    delay_us(10);
    SCL_LOW;

    /* Send 16-bit data */
    for (int i = 0; i < 16; i++)
    {
        if (data & (1 << i)) SDA_HIGH; else SDA_LOW;
        delay_us(10);
        SCL_HIGH;
        delay_us(10);
        SCL_LOW;
    }

    /* Pull the line low (idle). */
    SDA_LOW;

    /* Last pulse to tell the PIC that we are done reading the last bit */
    delay_us(10);
    SCL_HIGH;
    delay_us(10);
    SCL_LOW;
}

/**
 * @brief           Write data to all of the motor power controllers
 * @details         This function writes data to all of the motor power controllers through 
 *                  the bit banged I2C protocol
 * @param[in]       motors_power[] is an array of pointers to the motor power control structs
 * @param[in]       addr is the address of the register to write to
 * @param[in]       data is the data to write to the register
 * @warning         WRITING THE WRONG DATA TO THE WRONG REGISTER CAN DAMAGE THE MOTOR DAUGHTER BOARD
 *                  OR ANY OTHER COMPONENT ON THE MOTHERBOARD  
 */
void 
bldc_motor_power_write_broadcast(bldc_motor_power_t* motors_power[], uint8_t addr, uint16_t data) {
    for (int i = 0; i < BLDC_MOTORS_POWER_TOTAL_COUNT; i++) {
        bldc_motor_power_write(*motors_power[i], addr, data);
    }
}

/**
 * @brief           Read data from the motor power control
 * @details         This function reads data from the motor power control through 
 *                  the bit banged I2C protocol
 * @param[in]       motorpower is a pointer to the motor power control struct
 * @param[in]       addr is the address of the register to read from
 * @return          the data read from the register  
 */
uint16_t 
bldc_motor_power_read(bldc_motor_power_t motorpower, uint8_t addr) {
    uint16_t data = 0;

    // Initial pulse (indicate SAM is not in reset)
    SDA_LOW;
    delay_us(10);
    SCL_HIGH;
    delay_us(10);
    SCL_LOW;

    // Address range 0-64
    for (int i = 0; i < 6; i++)
    {
        if (addr & (1 << i)) SDA_HIGH; else SDA_LOW;
        delay_us(10);
        SCL_HIGH;
        delay_us(10);
        SCL_LOW;
    }

    // Indicate this is a read transfer
    SDA_HIGH;
    delay_us(10);
    SCL_HIGH;
    delay_us(10);
    SCL_LOW;

    // Receive 16 data bits
    for (int i = 0; i < 16; i++)
    {
        delay_us(10);
        SCL_HIGH;
        delay_us(10);
        SCL_LOW;
        data |= SDA_READ ? (1 << i) : 0;
    }

    // Pull the line low (idle).
    SDA_LOW;

    // Last pulse to tell the PIC that we are done reading the last bit.
    delay_us(10);
    SCL_HIGH;
    delay_us(10);
    SCL_LOW;

    return data;
}

/**
 * @brief           Initialize the load switches
 * @details         This function initializes the aux daughter card and kicker daughter card
 *                  load switch to enable power delivery to the aux daughter card and kicker daughter card
 * @param[in]       load_switch[] is an array of pointers to the load switch structs
 * @return          true if initialization was successful, false otherwise
 * @warning         This function must be called before aux daughter card and kicker daughter card related functions
 */
/* Rev D load switch initialization */
bool load_switch_power_init(load_switch_t* load_switch[])
{
    for(uint8_t i = 0; i < LOAD_SWITCH_TOTAL_COUNT; i++)
    {
        /* Initializing the enable pin */
        pio_init(load_switch[i]->prePower_pin, PIO_OUTPUT);
        pio_set(load_switch[i]-> prePower_pin); // Set the pin as high to enable power to the load switch
        
        pio_init(load_switch[i]->powerGood_pin, PIO_INPUT); 
        pio_init(load_switch[i]->LSWenable_pin, PIO_OUTPUT); // Enable the load switch

        // Wait until powerGood pin is high
        while(!pio_read(load_switch[i]->powerGood_pin));

        pio_set(load_switch[i]->LSWenable_pin);
        
        
    }
    return true; // Return true is all initializations were successful
}


