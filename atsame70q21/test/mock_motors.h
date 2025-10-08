#ifndef MOCK_MOTORS_H
#define MOCK_MOTORS_H

#include <stdint.h>

// Define constants and macros used in test_motor.h
#define MOCK_BLD_MOTORS_TOTAL_COUNT 4
#define MOCK_BLD_MOTOR_DIR_CCW 0
#define MOCK_BLD_MOTOR_DIR_CW  1
#define TEST_PWM_VALUE 128
#define TOTAL_TEST_TIME 2000

typedef struct {
    int pwm_duty_cycle; // Just an example field
    int dir;
} mock_bldc_motor_t;

extern mock_bldc_motor_t* mock_bldc_motors_global[MOCK_BLD_MOTORS_TOTAL_COUNT];

// Mock function declarations
void mock_bldc_motor_individual_write(mock_bldc_motor_t* motor);
void mock_rtt_delay_ms(uint16_t ms);
void mock_bldc_motor_turn_clockwise(mock_bldc_motor_t* motor, uint32_t pwm);


#endif 
