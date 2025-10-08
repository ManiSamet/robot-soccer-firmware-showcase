/**
 * @file            kinetic.c
 * @brief           Source code for all kinetic related functions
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

#include "kinetic.h"
#include "test_pins.h"

union bldc_motor_fault bldc_motor_fault_global;
/*Kicker duty cycle*/
volatile uint32_t duty_cycle = 0;

/*Kicker PWM State Machine*/
enum {
    STATE0,
    STATE1,
    STATE2,
    STATE3,
};

bldc_motor_t front_left_motor_global = {
    .position       = BLDC_MOTOR_FRONT_LEFT,
    .pwm_pio_mode   = BLDC_MOTOR_FRONT_LEFT_PWM_ALT,
    .pwm_channel    = BLDC_MOTOR_FRONT_LEFT_PWM_CHANNEL,
    .pwm_pin        = BLDC_MOTOR_FRONT_LEFT_PWM_PIN,
    .dir_pin        = BLDC_MOTOR_FRONT_LEFT_DIR_PIN,
    .reset_pin      = BLDC_MOTOR_FRONT_LEFT_RESET_PIN,
    .pwm_controller = BLDC_MOTOR_FRONT_LEFT_PWM_CONTROLLER
};
bldc_motor_t back_left_motor_global = {
    .position       = BLDC_MOTOR_BACK_LEFT,
    .pwm_pio_mode   = BLDC_MOTOR_BACK_LEFT_PWM_ALT,
    .pwm_channel    = BLDC_MOTOR_BACK_LEFT_PWM_CHANNEL,
    .pwm_pin        = BLDC_MOTOR_BACK_LEFT_PWM_PIN,
    .dir_pin        = BLDC_MOTOR_BACK_LEFT_DIR_PIN,
    .reset_pin      = BLDC_MOTOR_BACK_LEFT_RESET_PIN,
    .pwm_controller = BLDC_MOTOR_BACK_LEFT_PWM_CONTROLLER
};
bldc_motor_t back_right_motor_global = {
    .position       = BLDC_MOTOR_BACK_RIGHT,
    .pwm_pio_mode   = BLDC_MOTOR_BACK_RIGHT_PWM_ALT,
    .pwm_channel    = BLDC_MOTOR_BACK_RIGHT_PWM_CHANNEL,
    .pwm_pin        = BLDC_MOTOR_BACK_RIGHT_PWM_PIN,
    .dir_pin        = BLDC_MOTOR_BACK_RIGHT_DIR_PIN,
    .reset_pin      = BLDC_MOTOR_BACK_RIGHT_RESET_PIN,
    .pwm_controller = BLDC_MOTOR_BACK_RIGHT_PWM_CONTROLLER
};
bldc_motor_t front_right_motor_global = {
    .position       = BLDC_MOTOR_FRONT_RIGHT,
    .pwm_pio_mode   = BLDC_MOTOR_FRONT_RIGHT_PWM_ALT,
    .pwm_channel    = BLDC_MOTOR_FRONT_RIGHT_PWM_CHANNEL,
    .pwm_pin        = BLDC_MOTOR_FRONT_RIGHT_PWM_PIN,
    .dir_pin        = BLDC_MOTOR_FRONT_RIGHT_DIR_PIN,
    .reset_pin      = BLDC_MOTOR_FRONT_RIGHT_RESET_PIN,
    .pwm_controller = BLDC_MOTOR_FRONT_RIGHT_PWM_CONTROLLER
};

dc_motor_t dribbler_motor_global = {
    .position       = DC_MOTOR_DRIBBLER,
    .pwm_pio_mode   = DC_MOTOR_DRIBBLER_PWM_ALT,
    .pwm_channel    = DC_MOTOR_DRIBBLER_PWM_CHANNEL,
    .pwm_pin        = DC_MOTOR_DRIBBLER_PWM_PIN,
    .dir_pin        = DC_MOTOR_DRIBBLER_DIR_PIN,
    .en_pin         = DC_MOTOR_DRIBBLER_EN_PIN,
    .pwm_controller = DC_MOTOR_DRIBBLER_PWM_CONTROLLER
};

dc_motor_t reserved_motor_global = {
    .position       = DC_MOTOR_RESERVED,
    .pwm_pio_mode   = DC_MOTOR_RESERVED_PWM_ALT,
    .pwm_channel    = DC_MOTOR_RESERVED_PWM_CHANNEL,
    .pwm_pin        = DC_MOTOR_RESERVED_PWM_PIN,
    .dir_pin        = DC_MOTOR_RESERVED_DIR_PIN,
    .en_pin         = DC_MOTOR_RESERVED_EN_PIN,
    .pwm_controller = DC_MOTOR_RESERVED_PWM_CONTROLLER
};

kicker_t kicker_global = {
    .data_1             = KICKER_DATA_ONE_PIN,          
    .data_2             = KICKER_DATA_TWO_PIN,         
    .discharge_kicker   = KICKER_DISCHARGE_KICKER_PIN,
    .discharge_chipper  = KICKER_DISCHARGE_CHIPPER_PIN,
    .level_enable       = KICKER_LEVEL_ENABLE,
    .discharge_chipper  = KICKER_DISCHARGE_CHIPPER_PIN,
    .level_enable       = KICKER_LEVEL_ENABLE
};

bldc_motor_t* bldc_motors_global[BLDC_MOTORS_TOTAL_COUNT] = {
    &front_left_motor_global,
    &back_left_motor_global,
    &back_right_motor_global,
    &front_right_motor_global
};

dc_motor_t* dc_motors_global[DC_MOTORS_TOTAL_COUNT] = {
    &dribbler_motor_global,
    &reserved_motor_global
};

kicker_t* kicker_global_ptr = &kicker_global;

static void kicker_pwm_callback(uint32_t data);

void init_kicker_interrupt(pio_callback_t cb, kicker_t *kicker){

    pio_init(kicker->data_2, PIO_INPUT);

    init_test_pin_as_interrupt(cb, kicker->data_2);
}

/**
 * @brief           Initialize the BLDC motors
 * @details         function initializes the BLDC motor related pins and PWM
 * @param[in]       motors is the array of motors to be initialized
 * @return          true if initialization was successful, false otherwise
 * @warning         This function must be called before any other BLDC motor functions
 */
bool 
bldc_motors_init(bldc_motor_t* motors[]) {
    for (uint8_t i = 0; i < BLDC_MOTORS_TOTAL_COUNT; i++)
    {
        /* Initializing the IO */
        pio_init(motors[i]->reset_pin, PIO_OUTPUT);
        pio_init(motors[i]->dir_pin,   PIO_OUTPUT);
        pwm_channel_init(motors[i]->pwm_controller, motors[i]->pwm_channel, PWM_BLDC_MOTOR_CHANNEL_PERIOD);
        pio_init(motors[i]->dir_pin, PIO_OUTPUT);
        pio_set_alt(motors[i]->pwm_pin, motors[i]->pwm_pio_mode);

        /* Applying default values */
        //Strart in a known state
        pio_clr(motors[i]->reset_pin);
        rtt_delay_ms(10);
        pio_set(motors[i]->reset_pin);
        motors[2]->pwm_duty_cycle = 0;
        motors[2]->dir = BLDC_MOTOR_DIR_CCW;
        bldc_motor_individual_write(motors[i]);
        rtt_delay_ms(1);
    }

    // bldc_motor_fault_global.all = 0;

    return true;
}

/**
 * @brief           Sets the direction and speed of an individual BLDC motor
 * @details         This function sets the direction and speed of an individual BLDC motor
 * @param[in]       motor is the motor to set the direction of
 * @example         bldc_motor_individual_write(&motor_FL);
 * @warning         The motor boost converters have to be turned on before these motors functioning
 * @anchor          motorboost.c
 */
void 
bldc_motor_individual_write(bldc_motor_t* motor) {
    if (motor->pwm_duty_cycle > 100) 
        motor->pwm_duty_cycle = 100; /* unsigned int can't go below 0 */

    pio_write(motor->dir_pin, motor->dir);

    pwm_channel_set_duty(motor->pwm_controller, motor->pwm_channel, motor->pwm_duty_cycle);
}

/**
 * @brief           Resets the motor daughter card specified
 * @details         This function resets the motor daughter card if needed
 * @param[in]       motor is the motor daughter card to reset
 */
void 
bldc_motor_reset(bldc_motor_t* motor) {
    pio_clr(motor->reset_pin);
    rtt_delay_ms(10);
    pio_set(motor->reset_pin);
    rtt_delay_ms(10);
}

/**
 * @brief           Resets all the motor daughter cards
 * @details         This function resets all the motor daughter cards if needed
 * @param[in]       motors is the array of motors to reset
 */
void
bldc_motor_reset_all(bldc_motor_t* motors[]){
    for (uint8_t motornumber = 0; motornumber < BLDC_MOTORS_TOTAL_COUNT; motornumber++)
        bldc_motor_reset(motors[motornumber]);
}

// TODO GET RID OF THE FUNCTION BELOW
/**
 * @brief           Function to return the fault status of the motor daughter card
 * @details         This function returns the fault status of the motor daughter card
 *                  by reading the fault detection pins and reporting it in bldc_motor_fault union format
 * @param[in]       motor is the motor daughter card to check the fault status of
 * @return          0 if no fault, 1 if fault according to the bitmap for bldc_motor_fault union
 * @warning         Calling this function clears the previous faults read
 */
// union bldc_motor_fault 
// bldc_motor_fault_status(bldc_motor_t* motors[]) {
//     bldc_motor_fault_global.all = 0;

//     if (pio_read(motors[0]->ff1_pin)) 
//         bldc_motor_fault_global.motor.front_left_ff1  = 1;
//     if (pio_read(motors[0]->ff2_pin)) 
//         bldc_motor_fault_global.motor.front_left_ff2  = 1;
//     if (pio_read(motors[1]->ff1_pin)) 
//         bldc_motor_fault_global.motor.back_left_ff1   = 1;
//     if (pio_read(motors[1]->ff2_pin)) 
//         bldc_motor_fault_global.motor.back_left_ff2   = 1;
//     if (pio_read(motors[2]->ff1_pin)) 
//         bldc_motor_fault_global.motor.back_right_ff1  = 1;
//     if (pio_read(motors[2]->ff2_pin)) 
//         bldc_motor_fault_global.motor.back_right_ff2  = 1;
//     if (pio_read(motors[3]->ff1_pin)) 
//         bldc_motor_fault_global.motor.front_right_ff1 = 1;
//     if (pio_read(motors[3]->ff2_pin)) 
//         bldc_motor_fault_global.motor.front_right_ff2 = 1;

//     return bldc_motor_fault_global;
// }

/**
 * @brief           Sets the general direction of the robot
 * @details         This function assigns a value to all the motors to set the direction of the robot
 *                  using speed, theta, and omega values
 * @param[in]       motors is the array of motors to set the direction of
 * @param[in]       speed is the velocity of the robot
 * @param[in]       theta is the angle of the robot
 * @param[in]       omega is the angular velocity of the robot
 */
void 
robot_direction_write(bldc_motor_t* motors[], uint8_t speed, int16_t theta, int16_t omega) {
    /* TODO: This function needs to be rewritten to work correctly utilizing the PID code*/
    if (speed > 100) speed = 100;
    int8_t duty;

    for (uint8_t i = 0; i < 4; i++)
    {
        if (motors[i]->position == BLDC_MOTOR_FRONT_LEFT) duty = speed * fast_sin(theta + 60) + omega;
        else
        if (motors[i]->position == BLDC_MOTOR_FRONT_RIGHT) duty = speed * fast_sin(theta - 60) + omega;
        else
        if (motors[i]->position == BLDC_MOTOR_BACK_LEFT) duty = speed * fast_sin(theta + 135) + omega;
        else
        if (motors[i]->position == BLDC_MOTOR_BACK_RIGHT) duty = speed * fast_sin(theta - 135) + omega;
        else break;  // not a valid motor location
        motors[i]->pwm_duty_cycle = _abs(duty);
        motors[i]->dir = _sign(duty);
        bldc_motor_individual_write(motors[i]);
    }
}

/**
 * @brief           Initialize the DC motors
 * @details         function initializes the DC motor related pins and PWM
 * @param[in]       motors is the array of motors to be initialized
 * @return          true if initialization was successful, false otherwise
 * @warning         This function must be called before any other DC motor functions
 */
bool 
dc_motors_init(dc_motor_t* motors[]) {
    for (uint8_t i = 0; i < DC_MOTORS_TOTAL_COUNT; i++)
    {
        /* Initializing the IO */
        pio_init(motors[i]->dir_pin, PIO_OUTPUT);
        pio_init(motors[i]->en_pin,  PIO_OUTPUT);
        pwm_channel_init(motors[i]->pwm_controller, motors[i]->pwm_channel, PWM_DC_MOTOR_CHANNEL_PERIOD);
        pio_set_alt(motors[i]->pwm_pin, motors[i]->pwm_pio_mode);

        /* Applying default values */
        pio_set(motors[i]->en_pin);
        motors[i]->pwm_duty_cycle = 0;
        motors[i]->dir = DC_MOTOR_DIR_CW;
        dc_motor_individual_write(motors[i]);
        rtt_delay_ms(1);
    }

    return true;
}

/**
 * @brief           Sets the direction and speed of an individual DC motor
 * @details         This function sets the direction and speed of an individual DC motor
 * @param[in]       motor is the motor to set the direction of
 * @example         dc_motor_write_individual(&motor_FL);
 * @warning         The motor boost converters have to be turned on before these motors functioning
 *                  The value for speed and direction of the motor has to be assigned before calling this function
 * @anchor          motorboost.c
 */
void 
dc_motor_individual_write(dc_motor_t* motor) {
    if (motor->pwm_duty_cycle > 100) 
        motor->pwm_duty_cycle = 100; /* unsigned int can't go below 0 */

    pio_write(motor->dir_pin, motor->dir);

    pwm_channel_set_duty(motor->pwm_controller, motor->pwm_channel, motor->pwm_duty_cycle);
}

/**
 * @brief           Initialize the kicker daughter card
 * @details         function initializes the kicker related pins
 * @param[in]       kicker is the kicker to be initialized
 * @return          true if initialization was successful, false otherwise
 * @warning         This function must be called before any other kicker functions
 */
bool 
kicker_init(kicker_t* kicker){
    pio_init(kicker->level_enable, PIO_OUTPUT);
    pio_init(kicker->data_1, PIO_OUTPUT);
    pio_init(kicker->data_2, PIO_INPUT);
    pio_init(kicker->discharge_kicker, PIO_OUTPUT);
    pio_init(kicker->discharge_chipper, PIO_OUTPUT);

    pio_set(kicker->level_enable);
    pio_clr(kicker->data_1);
    pio_set(kicker->discharge_kicker);
    pio_set(kicker->discharge_chipper);

    // 32 Khz rtt. we only care about duty cycle not frequency 
	rtt_init(1); 

    init_kicker_interrupt(kicker_pwm_callback, kicker);

    return true;
}

/**
 * @brief           Charging the kicker capacitor
 * @details         this function charges the kicker capacitor to a certain voltage
 * @param[in]       kicker is the kicker to be initialized
 * @param[in]       voltage is the voltage that we want the capacitor to get charged to
 */
void 
kicker_charge(kicker_t* kicker, uint16_t maxVoltage) {

    /* Charging begins 
     * this will also make the data_2 pin to read the PWM coming out of the kicker daughter card
     * so the timer counter block in the next step can determine the capacitor voltage 
     */
    uint16_t voltage = 0;
    pio_set(kicker->level_enable);
    pio_set(kicker->data_1);
    delay_ms(25);
    // Update estimated current capacitor voltage based off of duty cycle
    pio_clr(kicker->data_1);
    delay_ms(5);
    voltage = (uint16_t)(duty_cycle * (427U / 100U)); //MAYBE CHANGE MAX VOLTAGE FROM CIRCUIT HERE (427)
    pio_set(kicker->data_1);
    while(voltage < maxVoltage){

        // Start charging capacitor
        pio_set(kicker->data_1);
        delay_ms(3);


        // Stop charging to check duty cycle of DATA2
        pio_clr(kicker->data_1);
        delay_ms(5);

        // Update estimated current capacitor voltage based off of duty cycle
        voltage = (uint16_t)(duty_cycle * (427U / 100U)); //MAYBE CHANGE MAX VOLTAGE FROM CIRCUIT HERE (427)
    
        // Check for fault while charging
        if(kicker_fault_status(kicker)){
            break;
        }
    }

    /* Charging stops*/
    pio_clr(kicker->data_1);
}

/**
 * @brief           Discharging the kicker capacitor
 * @details         this function discharges the kicker capacitor into the kicker solenoid
 * @param[in]       kicker is the kicker to be discharged
 */
void 
kicker_discharge(kicker_t* kicker) {
    /* Discharge the capacitor */
    
    pio_clr(kicker->discharge_kicker);
    /* wait for discharge to complete */
    delay_ms(2000);
    pio_set(kicker->discharge_kicker);

    /* Set the pin back high so the IGBT is not kept open */
    // pio_clr(kicker->level_enable);
}

/**
 * @brief           Discharging the kicker capacitor
 * @details         this function discharges the kicker capacitor into the chipper solenoid
 * @param[in]       kicker is the kicker to be discharged
 */
void 
chipper_discharge(kicker_t* kicker) {
    /* Discharge the capacitor */
    pio_clr(kicker->discharge_chipper);
    
    /* wait for discharge to complete */
    delay_ms(2000);
    pio_set(kicker->discharge_chipper);

    /* Set the pin back high so the IGBT is not kept open */
    // pio_clr(kicker->level_enable);
}

// TODO GET RID OF THE CODE BELOW
/**
 * @brief           Reads the fault pin on LT3751
 * @details         function returns the fault pin value coming out of the kicker daughter card
 * @return          true if fault is not triggered, false if false is triggered
 */
bool 
kicker_fault_status(kicker_t* kicker)
{
    /* Making sure the output from data_2 is the fault status and not PWM */
    // pio_clr(kicker->data_1);
    if (pio_read(kicker->data_1)){
    return pio_read(kicker->data_2);
    } else{
        return false;
    }
}

/**
 * @brief           Charging the Kicker Capacitor 
 * @details         this function charges the kicker capacitor for a five seconds
 * @param kicker 
 */
void kicker_charge_timed(kicker_t* kicker)
{
       /* Charging begins 
     * this will also make the data_2 pin to read the PWM coming out of the kicker daughter card
     * so the timer counter block in the next step can determine the capacitor voltage 
     */
    pio_set(kicker->level_enable);
    pio_set(kicker->data_1);

    /* Charging keeps going until capacitor voltage is equal to the maxVoltage */
    /* FIXME: this has to change to a function that keeps reading the voltage using data_2 
     * pin and timer counter block of the microcontroller
     * pseudo code:
     * while (voltage < maxVoltage){
     *  voltage = timer_counter_read(kicker->data_2);
     * }
     */
    delay_ms(5000); 

    /* Charging stops*/
    pio_clr(kicker->data_1);

}

/**
 * @brief Kicker PWM callback function
 * @details ISR for the kicker PWM calculation from the data_2 pin 
 * 
 * @param data 
 */
static void kicker_pwm_callback(uint32_t data){
    
    static uint32_t state = STATE0;
    static uint32_t t1 = 0;
    static uint32_t t2 = 0;
    static uint32_t t3 = 0;

    pio_t data2 = KICKER_DATA_TWO_PIN;

    bool rising = data & data2.pin;

    switch (state)
    {
    case STATE0:
        if (rising){
            t1 = rtt_get_counter();
            state = STATE1;
        }
        break;
    case STATE1:
        if (!rising){
            t2 = rtt_get_counter();
            state = STATE2;
        }
        break;
    
    case STATE2:
        if (rising){
            t3 = rtt_get_counter();
            state = STATE3;
        }
        break;
    case STATE3:
            // div by zero
            if (t1 != t3){
                duty_cycle = 100*(t2-t1)/(t3-t1);
            }
            state = STATE0;
        break;
    default:
        break;
    }
}