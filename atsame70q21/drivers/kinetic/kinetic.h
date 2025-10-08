/**
 * @file            kinetic.h
 * @brief           Header for all kinetic related functions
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

#ifndef KINETIC_H
#define KINETIC_H

/* Includes */
#include <stdio.h>
#include <stdlib.h>

#include "arithmetic.h"
#include "delay.h"
#include "pio.h"
#include "pwm.h"
#include "interrupts.h"
#include "same70q21.h"

/* Defines and variables */
#define BLDC_MOTORS_TOTAL_COUNT 4
#define DC_MOTORS_TOTAL_COUNT   2
#define BLDC_MOTOR_DIR_CCW      0
#define BLDC_MOTOR_DIR_CW       1
#define DC_MOTOR_DIR_CW         0
#define DC_MOTOR_DIR_CCW        1

/*
 * Motor driver pin-out for all the BLDC motors on the robot
 * sda and scl are for the i2c communication pins of the motor driver
 * pwm is for the pwm signal pin to control the motor speed
 * dir is for the direction pin of the motor
 * reset is for the reset pin of the motor driver
 */
/* Motor 1, front left motor */
#define BLDC_MOTOR_FRONT_LEFT                0
#define BLDC_MOTOR_FRONT_LEFT_SDA_PIN        {PIOE, PIO_PE5}
#define BLDC_MOTOR_FRONT_LEFT_SCL_PIN        {PIOE, PIO_PE4}
#define BLDC_MOTOR_FRONT_LEFT_DIR_PIN        {PIOD, PIO_PD25}
#define BLDC_MOTOR_FRONT_LEFT_RESET_PIN      {PIOD, PIO_PD26}
#define BLDC_MOTOR_FRONT_LEFT_PWM_PIN        {PIOA, PIO_PA25}
#define BLDC_MOTOR_FRONT_LEFT_PWM_ALT        PIO_ALTB
#define BLDC_MOTOR_FRONT_LEFT_PWM_CONTROLLER PWM0
#define BLDC_MOTOR_FRONT_LEFT_PWM_CHANNEL    2

/* Motor 2, back left motor */
#define BLDC_MOTOR_BACK_LEFT                1
#define BLDC_MOTOR_BACK_LEFT_SDA_PIN        {PIOD, PIO_PD28}
#define BLDC_MOTOR_BACK_LEFT_SCL_PIN        {PIOA, PIO_PA27}
#define BLDC_MOTOR_BACK_LEFT_DIR_PIN        {PIOD, PIO_PD18}
#define BLDC_MOTOR_BACK_LEFT_RESET_PIN      {PIOA, PIO_PA5}
#define BLDC_MOTOR_BACK_LEFT_PWM_PIN        {PIOA, PIO_PA11}
#define BLDC_MOTOR_BACK_LEFT_PWM_ALT        PIO_ALTB
#define BLDC_MOTOR_BACK_LEFT_PWM_CONTROLLER PWM0
#define BLDC_MOTOR_BACK_LEFT_PWM_CHANNEL    0

/* Motor 3, back right motor */
#define BLDC_MOTOR_BACK_RIGHT                2
#define BLDC_MOTOR_BACK_RIGHT_SDA_PIN        {PIOA, PIO_PA4}
#define BLDC_MOTOR_BACK_RIGHT_SCL_PIN        {PIOD, PIO_PD17}
#define BLDC_MOTOR_BACK_RIGHT_DIR_PIN        {PIOC, PIO_PC11}
#define BLDC_MOTOR_BACK_RIGHT_RESET_PIN      {PIOA, PIO_PA1}
#define BLDC_MOTOR_BACK_RIGHT_PWM_PIN        {PIOA, PIO_PA2}
#define BLDC_MOTOR_BACK_RIGHT_PWM_ALT        PIO_ALTA
#define BLDC_MOTOR_BACK_RIGHT_PWM_CONTROLLER PWM0
#define BLDC_MOTOR_BACK_RIGHT_PWM_CHANNEL    1

/* Motor 4, front right motor */
#define BLDC_MOTOR_FRONT_RIGHT                3
#define BLDC_MOTOR_FRONT_RIGHT_SDA_PIN        {PIOC, PIO_PC8}
#define BLDC_MOTOR_FRONT_RIGHT_SCL_PIN        {PIOD, PIO_PD16}
#define BLDC_MOTOR_FRONT_RIGHT_DIR_PIN        {PIOA, PIO_PA0}
#define BLDC_MOTOR_FRONT_RIGHT_RESET_PIN      {PIOC, PIO_PC17}
#define BLDC_MOTOR_FRONT_RIGHT_PWM_PIN        {PIOC, PIO_PC21}
#define BLDC_MOTOR_FRONT_RIGHT_PWM_ALT        PIO_ALTB
#define BLDC_MOTOR_FRONT_RIGHT_PWM_CONTROLLER PWM0
#define BLDC_MOTOR_FRONT_RIGHT_PWM_CHANNEL    3

#define DC_MOTORS_NCONN {PIOD, PIO_PD29} /* TODO: Check what these three lines do*/

#define DC_MOTOR_DRIBBLER                1
#define DC_MOTOR_DRIBBLER_DIR_PIN        {PIOA, PIO_PA30}
#define DC_MOTOR_DRIBBLER_EN_PIN         {PIOA, PIO_PA6}
#define DC_MOTOR_DRIBBLER_PORT_A_PIN     {PIOA, PIO_PA31} /* TODO: Check what this does*/
#define DC_MOTOR_DRIBBLER_PWM_PIN        {PIOD, PIO_PD3}
#define DC_MOTOR_DRIBBLER_PWM_ALT        PIO_ALTB
#define DC_MOTOR_DRIBBLER_PWM_CONTROLLER PWM1
#define DC_MOTOR_DRIBBLER_PWM_CHANNEL    1

#define DC_MOTOR_RESERVED                     2
#define DC_MOTOR_RESERVED_DIR_PIN             { PIOA, PIO_PA28 }
#define DC_MOTOR_RESERVED_EN_PIN              { PIOD, PIO_PD8  }
#define DC_MOTOR_RESERVED_PORT_B_PIN          { PIOC, PIO_PC19 }    /* TODO: Check what this does*/
#define DC_MOTOR_RESERVED_PWM_PIN             { PIOD, PIO_PD5  }
#define DC_MOTOR_RESERVED_PWM_ALT             PIO_ALTB
#define DC_MOTOR_RESERVED_PWM_CONTROLLER      PWM1
#define DC_MOTOR_RESERVED_PWM_CHANNEL         2

#define KICKER_DATA_ONE_PIN                   { PIOA, PIO_PA30 }  
#define KICKER_DATA_TWO_PIN                   { PIOA, PIO_PA6  }  
#define KICKER_DISCHARGE_KICKER_PIN           { PIOC, PIO_PC22 }  
#define KICKER_DISCHARGE_CHIPPER_PIN          { PIOA, PIO_PA29 }  
#define KICKER_LEVEL_ENABLE                   { PIOD, PIO_PD6  }

/*
 * structure to hold all the BLDC motor information
 * dir is the direction of the motor
 * position is the position of the motor on the robot
 *      1 - Front Left
 *      2 - Back  Left
 *      3 - Back  Right
 *      4 - Front Right
 * pwm_pio_mode is the pwm pin alternate IO setting
 * pwm_channel is the pwm channel of the motor
 * pwm_duty_cycle is the duty cycle of the pwm signal
 *
 * i2c_scl_pin is the i2c clock pin
 * i2c_sda_pin is the i2c data pin
 * pwm_pin is the pwm pin
 * dir_pin is the direction pin
 * reset_pin is the reset pin
 *
 * pwm_controller is the pwm controller of the motor
 */
typedef struct {
  bool dir;
  uint8_t pwm_duty_cycle;

  const uint8_t position;
  const uint8_t pwm_pio_mode;
  const uint8_t pwm_channel;

  const pio_t i2c_scl_pin;
  const pio_t i2c_sda_pin;
  const pio_t pwm_pin;
  const pio_t dir_pin;
  const pio_t reset_pin;

  Pwm *pwm_controller;
} bldc_motor_t;

/*
 * This union is used to store the fault status of the motor driver
 * The fault status is stored in the following order
 * Each motor has 2 fault detection pins
 * The interpretation of the fault detection pins is as follows
 * 0 - No fault
 * 1 - Fault
 */
union bldc_motor_fault
{
    uint8_t all;
    struct
    {
        uint8_t front_left_ff1  :1;
        uint8_t front_left_ff2  :1;
        uint8_t back_left_ff1   :1;
        uint8_t back_left_ff2   :1;
        uint8_t back_right_ff1  :1;
        uint8_t back_right_ff2  :1;
        uint8_t front_right_ff1 :1;
        uint8_t front_right_ff2 :1;
    } motor;
};

typedef struct {
  bool dir;
  uint8_t pwm_duty_cycle;

  const uint8_t position;
  const uint8_t pwm_pio_mode;
  const uint8_t pwm_channel;

  const pio_t pwm_pin;
  const pio_t dir_pin;
  const pio_t en_pin;

  Pwm *pwm_controller;
} dc_motor_t;

typedef struct {
    const pio_t  data_1;
    const pio_t  data_2;
    const pio_t  discharge_kicker;
    const pio_t  discharge_chipper;
    const pio_t level_enable;
} kicker_t;

// extern union bldc_motor_fault bldc_motor_fault_global;
extern bldc_motor_t *bldc_motors_global[BLDC_MOTORS_TOTAL_COUNT];
extern dc_motor_t *dc_motors_global[DC_MOTORS_TOTAL_COUNT];
extern kicker_t *kicker_global_ptr;

/* Functions */

/* BLDC Motors*/
/**
 * @brief           Initialize the BLDC motors
 * @details         function initializes the BLDC motor related pins and PWM
 * @param[in]       motors is the array of motors to be initialized
 * @return          true if initialization was successful, false otherwise
 * @warning         This function must be called before any other BLDC motor
 * functions
 */
bool bldc_motors_init(bldc_motor_t *motors[]);

/**
 * @brief           Sets the direction and speed of an individual BLDC motor
 * @details         This function sets the direction and speed of an individual
 * BLDC motor
 * @param[in]       motor is the motor to set the direction of
 * @example         bldc_motor_individual_write(&motor_FL);
 * @warning         The motor boost converters have to be turned on before these
 * motors functioning The value for speed and direction of the motor has to be
 * assigned before calling this function
 * @anchor          motorboost.c
 */
void bldc_motor_individual_write(bldc_motor_t *motor);

/**
 * @brief           Resets the motor daughter card specified
 * @details         This function resets the motor daughter card if needed
 * @param[in]       motor is the motor daughter card to reset
 */
void bldc_motor_reset(bldc_motor_t *motor);

/**
 * @brief           Resets all the motor daughter cards
 * @details         This function resets all the motor daughter cards if needed
 * @param[in]       motors is the array of motors to reset
 */
void bldc_motor_reset_all(bldc_motor_t *motors[]);

/**
 * @brief           Function to return the fault status of the motor daughter
 * card
 * @details         This function returns the fault status of the motor daughter
 * card by reading the fault detection pins and reporting it in bldc_motor_fault
 * union format
 * @param[in]       motor is the motor daughter card to check the fault status
 * of
 * @return          0 if no fault, 1 if fault according to the bitmap for
 * bldc_motor_fault union
 * @warning         Calling this function clears the previous faults read
 */
// union bldc_motor_fault bldc_motor_fault_status(bldc_motor_t* motors[]);

/**
 * @brief           Sets the general direction of the robot
 * @details         This function assigns a value to all the motors to set the
 * direction of the robot using speed, theta, and omega values
 * @param[in]       motors is the array of motors to set the direction of
 * @param[in]       speed is the velocity of the robot
 * @param[in]       theta is the angle of the robot
 * @param[in]       omega is the angular velocity of the robot
 */
void robot_direction_write(bldc_motor_t *motors[], uint8_t speed, int16_t theta, int16_t omega);

/*DC Motors*/

/**
 * @brief           Initialize the DC motors
 * @details         function initializes the DC motor related pins and PWM
 * @param[in]       motors is the array of motors to be initialized
 * @return          true if initialization was successful, false otherwise
 * @warning         This function must be called before any other DC motor
 * functions
 */
bool dc_motors_init(dc_motor_t *motors[]);

/**
 * @brief           Sets the direction and speed of an individual DC motor
 * @details         This function sets the direction and speed of an individual
 * DC motor
 * @param[in]       motor is the motor to set the direction of
 * @example         dc_motor_write_individual(&motor_FL);
 * @warning         The motor boost converters have to be turned on before these
 * motors functioning The value for speed and direction of the motor has to be
 * assigned before calling this function
 * @anchor          motorboost.c
 */
void dc_motor_individual_write(dc_motor_t *motor);

/**
 * @brief           Initialize the kicker daughter card
 * @details         function initializes the kicker related pins
 * @param[in]       kicker is the kicker to be initialized
 * @return          true if initialization was successful, false otherwise
 * @warning         This function must be called before any other kicker
 * functions
 */
bool kicker_init(kicker_t *kicker);

/**
 * @brief           Charging the kicker capacitor
 * @details         this function charges the kicker capacitor to a certain
 * voltage
 * @param[in]       kicker is the kicker to be charged
 * @param[in]       maxVoltage is the voltage that we want the capacitor to get
 * charged to
 */
void kicker_charge(kicker_t *kicker, uint16_t maxVoltage);

/**
 * @brief           Discharging the kicker capacitor
 * @details         this function discharges the kicker capacitor into the
 * kicker solenoid
 * @param[in]       kicker is the kicker to be discharged
 */
void kicker_discharge(kicker_t *kicker);

/**
 * @brief           Discharging the kicker capacitor
 * @details         this function discharges the kicker capacitor into the
 * chipper solenoid
 * @param[in]       kicker is the kicker to be discharged
 */
void chipper_discharge(kicker_t *kicker);

/**
 * @brief           Reads the fault pin on LT3751
 * @details         function returns the fault pin value coming out of the
 * kicker daughter card
 * @param[in]       kicker is the kicker to be checked for fault status
 * @return          true if fault is not triggered, false if false is triggered
 */
bool kicker_fault_status(kicker_t* kicker);

// Old kicker charging function using set delay times
void kicker_charge_timed(kicker_t* kicker);

#endif /* KINETIC_H */
