/**
 * @file            motorpower.h
 * @brief           Header for all motor power control related functions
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

#ifndef POWER_H
#define POWER_H

/* Includes */

#include <stdbool.h>

#include "same70q21.h"
#include "delay.h"
#include "pio.h"
#include "pwm.h"

/* Defines and variables */
#define BLDC_MOTORS_POWER_TOTAL_COUNT   4
#define LOAD_SWITCH_TOTAL_COUNT         2

#define BLDC_MOTOR_FRONT_LEFT_POWER_SCL_PIN         { PIOC, PIO_PC13 }
#define BLDC_MOTOR_FRONT_LEFT_POWER_SDA_PIN         { PIOC, PIO_PC15 }

#define BLDC_MOTOR_BACK_LEFT_POWER_SCL_PIN          { PIOC, PIO_PC1  }
#define BLDC_MOTOR_BACK_LEFT_POWER_SDA_PIN          { PIOA, PIO_PA22 }

#define BLDC_MOTOR_BACK_RIGHT_POWER_SCL_PIN         { PIOD, PIO_PD16 }
#define BLDC_MOTOR_BACK_RIGHT_POWER_SDA_PIN         { PIOA, PIO_PA4  }

#define BLDC_MOTOR_FRONT_RIGHT_POWER_SCL_PIN        { PIOA, PIO_PA0  }
#define BLDC_MOTOR_FRONT_RIGHT_POWER_SDA_PIN        { PIOD, PIO_PD10 }
/* AUX pins for Rev C */
//#define AUX_LOAD_SWITCH_ENABLE_PIN                  { PIOC, PIO_PC18 }
// #define AUX_LOAD_SWITCH_PWM_PIN                     { PIOA, PIO_PA11 }
// #define AUX_LOAD_SWITCH_PWM_ALT                     PIO_ALTC
// #define AUX_LOAD_SWITCH_PWM_CONTROLLER              PWM1
// #define AUX_LOAD_SWITCH_PWM_CHANNEL                 0
/* PWM previous pins for Rev C */
//#define KICKER_LOAD_SWITCH_ENABLE_PIN               { PIOA, PIO_PA12 } 
//#define KICKER_LOAD_SWITCH_PWM_PIN                  { PIOA, PIO_PA24 } 
//#define KICKER_LOAD_SWITCH_PWM_ALT                  PIO_ALTB
//#define KICKER_LOAD_SWITCH_PWM_CONTROLLER           PWM0
//#define KICKER_LOAD_SWITCH_PWM_CHANNEL              1

/* Aux pins for Rev D */
#define AUX_LOAD_SWITCH_ENABLE_PIN                  { PIOB, PIO_PB1 } // New
#define AUX_PRE_ENABLE_PIN                          { PIOC, PIO_PC15 } // New
#define AUX_LOAD_SWITCH_PG_PIN                      { PIOA, PIO_PA20 } // New


/* Kicker pins for Rev D */
#define KICKER_PRE_ENABLE_PIN                       { PIOD, PIO_PD19 }// new
#define KICKER_LOAD_SWITCH_ENABLE_PIN               { PIOA, PIO_PA12 }// new
#define KICKER_LOAD_SWITCH_POWER_GOOD_PIN           { PIOD, PIO_PD24 }// new

#define RF_POWER_EN_PIN                             { PIOA, PIO_PA22 } // new

/*
 *  Below is the address for each register on the motor power controller PIC
 *  To control the PIC through the bit banged I2C protocol, the address of the register
 *  must be used along side the appropriate value for each address.
 *  The valid range of values and their unit is also listed below
 */

/** @brief      Current sense output of boost converter
  * @details    The unit is in mA
  */
#define BLDC_MOTOR_PIC_BOOST_CONVERTER_CSOUT        0x00

/** @brief      Current sense output of motor
  * @details    The unit is in mA
  */
#define BLDC_MOTOR_PIC_CSOUT                        0x01

/** @brief      Feedback of the boost converter
  * @details    The unit is in mV, the value is before the 
  *             multiplier
  */
#define BLDC_MOTOR_PIC_FEEDBACK                     0x02

/** @brief      Feedback of the boost converter
  * @details    The unit is in mV, the value is after the 
  *             multiplier and should be relevant to the 
  *             voltage that the motor daughter card sees
  */
#define BLDC_MOTOR_PIC_FEEDBACK_SCALED              0x03

/** @brief      Load switch sense output
  * @details    // TODO: add details
  */
#define BLDC_MOTOR_PIC_SENSE_LOAD_SWITCH            0x04

/** @brief      Temperature of the boost converter inductor
  * @details    The unit is in C
  * @warning    This should not get hotter than 50C for longevity
  *             of the boost converter and should not get hotter than
  *             80C for safety reasons
  */
#define BLDC_MOTOR_PIC_TEMPERATURE                  0x05

/** @brief      Tachometer output
  * @details    The unit is in RPM
  */
#define BLDC_MOTOR_PIC_TACHOMETER_OUT               0x06

/** @brief      Direction of the motor
  * @details    0x01 is forward, 0x00 is reverse 
  */
#define BLDC_MOTOR_PIC_DIRECTION_OUT                0x07

/** @brief      Tachometer plus direction of the motor
  * @details    This value acts more like a derivitive of the tachometer
  *             of the motor since the last reading. At each pulse of the 
  *             tachometer the value is incremented or decremented depending
  *             on the direction of the motor.
  */
#define BLDC_MOTOR_PIC_TACH_DIR_OUT                 0x08

/** @brief      Set the voltage of the boost converter
  * @details    The unit is in mV
  * @warning    The value of boost converter voltage can be set 
  *             in the 0-50V range but the boost converter only 
  *             gets activated when the voltage is above the main 
  *             power rail voltage.
  *             DO NOT SET THE BOOST CONVERTER VOLTAGE TO A VALUE
  *             GREATER THAN THE BLDC MOTOR RATED VOLTAGE
  */
#define BLDC_MOTOR_PIC_BOOST_CONVERTER_VOLTAGE_SET  0x09

/** @brief      Set the current limit of the boost converter
  * @details    The unit is in mA // TODO: Add limit of the current that is safe
  */
#define BLDC_MOTOR_PIC_BOOST_CONVERTER_CURRENT_SET  0x0A

/** @brief      Enable the boost converter
  * @details    0x00 is disable, 0x01 is enable
  *             This has to be enabled if any power regulation 
  *             is needed.
  * @warning    The value of boost converter voltage and current 
  *             limit has to be set before enabling the boost 
  *             converter and make sure that the voltage and
  *             current limit is within the range of the boost
  *             converter capabilities.
  */
#define BLDC_MOTOR_PIC_BOOST_CONVERTER_ENABLE       0x0B

/** @brief      Enable the load switch
  * @details    0x00 is disable, 0x01 is enable
  *             This will enable flow of power to the motor
  *             daughter cards. If this variable is enabled 
  *             and the boost converter is disabled, the motor
  *             daughter cards will still be powered but the
  *             voltage on the motor daughter cards will be 
  *             same as the voltage on the main power rail.
  */
#define BLDC_MOTOR_PIC_LOAD_SWITCH_ENABLE           0x0C

/** @brief      Enable the LED
  * @details    0x00 is disable, 0x01 is enable
  *             This can be used to indicate if the PIC is working or not
  */
#define BLDC_MOTOR_PIC_LED                          0x0D

/* FIXME: This should be removed after utilizing the i2c_bb library*/
#define SCL_LOW  pio_init(motorpower.scl_pin, PIO_OUTPUT)
#define SCL_HIGH pio_init(motorpower.scl_pin, PIO_INPUT)
#define SDA_LOW  pio_init(motorpower.sda_pin, PIO_OUTPUT)
#define SDA_HIGH pio_init(motorpower.sda_pin, PIO_INPUT)
#define SDA_READ pio_read(motorpower.sda_pin)

/* TODO: add definition of each address as well as the value that they can take */

typedef struct
{
    pio_t scl_pin;
    pio_t sda_pin;
} bldc_motor_power_t;

/* New load switch struct for Rev D */
typedef struct 
{
  const pio_t   LSWenable_pin;
  const pio_t   prePower_pin;
  const pio_t   powerGood_pin;
} load_switch_t;
/*
typedef struct
{
    const pio_t   enable_pin;
    const pio_t   pwm_pin;
    const uint8_t pwm_pio_mode;
    const uint8_t pwm_channel;

    Pwm*  pwm_controller;
} load_switch_t;
*/
extern bldc_motor_power_t* bldc_motors_power_global[BLDC_MOTORS_POWER_TOTAL_COUNT];
extern load_switch_t*      load_switch_global[LOAD_SWITCH_TOTAL_COUNT];

/* Functions */

/**
 * @brief           Initialize the motor power control
 * @details         This function initializes the motor power control
 * @param[in]       motors_power[] is an array of pointers to the motor power control structs
 * @return          true if initialization was successful, false otherwise
 * @warning         This function must be called before any other motor power control functions
 *                  and also before any other bldc motor related functions
 */
bool bldc_motors_power_init(bldc_motor_power_t* motors_power[]);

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
void bldc_motor_power_write(bldc_motor_power_t motorpower, uint8_t addr, uint16_t data);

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
void bldc_motor_power_write_broadcast(bldc_motor_power_t* motors_power[], uint8_t addr, uint16_t data);

/**
 * @brief           Read data from the motor power control
 * @details         This function reads data from the motor power control through 
 *                  the bit banged I2C protocol
 * @param[in]       motorpower is a pointer to the motor power control struct
 * @param[in]       addr is the address of the register to read from
 * @return          the data read from the register  
 */
uint16_t bldc_motor_power_read(bldc_motor_power_t motorpower, uint8_t addr);

/**
 * @brief           Initialize the load switches
 * @details         This function initializes the aux daughter card and kicker daughter card
 *                  load switch to enable power delivery to the aux daughter card and kicker daughter card
 * @param[in]       load_switch[] is an array of pointers to the load switch structs
 * @return          true if initialization was successful, false otherwise
 * @warning         This function must be called before aux daughter card and kicker daughter card related functions
 */
bool load_switch_power_init(load_switch_t* load_switch[]);


#endif /* POWER_H */
