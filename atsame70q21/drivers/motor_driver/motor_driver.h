/*


*/
#ifndef MOTOR_DRIVER_H
#define MOTOR_DRIVER_H

#include <stdio.h>
#include <stdlib.h>
#include<stdbool.h>
#include "kinetic.h"
#include "logging.h"
#include "robot_assert.h"

// Using direction number codes from kinetic.h
// Commented out to avoid redefinition error
// #define BLDC_MOTOR_DIR_CCW      0   // TODO: Check if this is the correct direction 
// #define BLDC_MOTOR_DIR_CW       1

// Using motor designation codes from kinetic.h
// Commented out to avoid redefinition error
// #define BLDC_MOTOR_FRONT_LEFT   1
// #define BLDC_MOTOR_BACK_LEFT    2
// #define BLDC_MOTOR_BACK_RIGHT   3
// #define BLDC_MOTOR_FRONT_RIGHT  4


// Defines for directions that robot can rotate
// rotation directions are measured with respect to the front of the robot where the kicker is
// kicker moves to face left == left rotation, etc
typedef enum {
    LEFT_ROTATION,
    RIGHT_ROTATION
}eRotation;

// Directions that robot can translate
typedef enum {
    FORWARD_TRANSLATION,
    BACKWARD_TRANSLATION
}eTranslation;

//Directions the robot can diagonally translate
typedef enum {
    TOP_RIGHT_DIAGONAL,
    TOP_LEFT_DIAGONAL,
    BOTTOM_RIGHT_DIAGONAL,
    BOTTOM_LEFT_DIAGONAL
}eDiagonal;

// type of movement the robot should preform
typedef enum{
    TRANSLATION,
    STRAFE,
    ROTATION,
    DIAGONAL
}eMovement;

//Direction the robot should move horizontally
typedef enum{
    RIGHT_MOVEMENT,
    LEFT_MOVEMENT
}eStrafe;


// Makes all the motors spin in the same direction such that the robot rotates
// pwm_duty_cycle must be from zero to 100
bool robot_rotate(eRotation direction, uint8_t pwm_duty_cycle);

// Spins all motors such that the robot moves in one cardinal direction relative to itself
// pwm_duty_cycle must be from zero to 100
bool robot_translate(eTranslation direction, uint8_t pwm_duty_cycle);

bool robot_diagonal(eDiagonal direction, uint16_t pwm_duty_cycle);

bool robot_strafe(eStrafe direction, uint16_t pwm_duty_cycle);

bool robot_choose_movement(int direction, eMovement movement_type, uint16_t pwm_duty_cycle);

#endif // MOTOR_DRIVER_H