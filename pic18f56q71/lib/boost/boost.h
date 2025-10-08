#ifndef BOOST_H
#define BOOST_H

#include <xc.h>

#include "robot/robot.h"

/**
 * @brief Initializes the boost convertor, by calling the initialization functions for the peripherals and modules used
 * 
 */
void boost_init(void);

/**
 * @brief Initilazies timer2 to be used with CCP to generate the PWM signal
 */

void Timer2_Initalize(void);

/**
 * @brief Initializes the Compare/Capture/PWM module to generate a PWM signal
 */
void ccp1_init(void);

/**
 * @brief Sets the duty value for the PWM signal generated from the CCP
 * 
 * @param duty is the duty value
 */
void ccp1_set_duty(uint16_t duty);

/**
 * @brief Initializes the 8bit DAC
 */
void dac2_init(void);

/**
 * @brief Sets the DAC value to control output voltage of the DAC
 * 
 * @param val Is the DAC value
 */
void dac2_write(uint8_t val);

/**
 * @brief Initalizes the Comparator that is used to compare the feedback signal with the DAC output voltage
 */
void cmp2_init(void);

/**
 * @brief Initializes the Configurable Logic Cell used to generate the PWM signal that controls the FET
 */
void CLC3_init(void);

#endif