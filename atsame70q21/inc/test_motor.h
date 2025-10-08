/*  test_motor.h

    February 12th 2024
    Dan Renardson
    SFU Robot Soccer
*/
#ifndef TEST_MOTOR_H
#define TEST_MOTOR_H

#include "kinetic.h"
#include "motor_driver.h"
/*
    motor test consists of a ramp up to max power in CCW direction, stop, then
   ramp up in CW direction
*/
void test_motor(bldc_motor_t *motor_ptr, uint8_t maxSpeed);

int gtest_motor(bldc_motor_t *motor_ptr, uint8_t maxSpeed);

/*
    loops through all 4 BLDC motors and runs motor_test for each
    motors are tested in order -> front left -> back left -> back right -> front
   right (1, 2, 3, 4)
*/
void test_all_motors(bldc_motor_t *motors[], uint8_t maxSpeed);

/**
@brief: Motherboard Revision D SAM Motor Control Test
@warning: Purposefully written to not call any other robot functions, this is a
test function
*/
void test_motor_revD();
void test_movement_selection();

#endif // TEST_MOTOR_H
