#include <stddef.h> 
#include "mock_motors.h"
#include <stdio.h>

 mock_bldc_motor_t* mock_bldc_motors_global[MOCK_BLD_MOTORS_TOTAL_COUNT];

 void mock_bldc_motor_individual_write(mock_bldc_motor_t* motor) {
     if (motor != NULL) {
        motor->dir = MOCK_BLD_MOTOR_DIR_CCW;  
    }
}
void test_motor(mock_bldc_motor_t* motor_ptr, uint8_t maxSpeed) {
 
     printf("Start test_motor code\n");

     if (maxSpeed > 100) maxSpeed = 100; 
        uint16_t pauseDelay = 1000;  
        uint8_t rampDelay = ((TOTAL_TEST_TIME / 2) - pauseDelay) / maxSpeed;  

    // Changes position of the motor to CCW
    motor_ptr->dir = MOCK_BLD_MOTOR_DIR_CCW;
    mock_bldc_motor_individual_write(motor_ptr);  

     for (int i = 0; i < maxSpeed; i++) {
        motor_ptr->pwm_duty_cycle = i;  
        mock_bldc_motor_individual_write(motor_ptr); 
        mock_rtt_delay_ms(rampDelay);  
    }

     mock_rtt_delay_ms(pauseDelay);
    motor_ptr->pwm_duty_cycle = 0; // Stop motor
    mock_bldc_motor_individual_write(motor_ptr);  

    // Change position of the motor to CW
    motor_ptr->dir = MOCK_BLD_MOTOR_DIR_CW;
    mock_bldc_motor_individual_write(motor_ptr);  

    // Spin motor up to max CW over (maxSpeed * rampDelay) milliseconds
    for (int i = 0; i < maxSpeed; i++) {
        motor_ptr->pwm_duty_cycle = i;  
        mock_bldc_motor_individual_write(motor_ptr);  
        mock_rtt_delay_ms(rampDelay);  
    }

    // Pause at max speed then stop motor
    mock_rtt_delay_ms(pauseDelay);
    motor_ptr->pwm_duty_cycle = 0; // Stop motor
    mock_bldc_motor_individual_write(motor_ptr);  
}

void mock_rtt_delay_ms(uint16_t ms) {
    (void)ms; // Suppresses unused parameter warning
}
