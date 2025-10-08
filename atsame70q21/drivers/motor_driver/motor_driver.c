#include "motor_driver.h"
#include "kinetic.h"
#include "logging.h"
#include "robot_assert.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

/**
 * @brief sets the BLDC motors' direction and PWM to make the robot rotate
 * left/right
 * @param direction which direction the robot should rotate (left/right)
 * @param pwm_duty_cycle the PWM duty cycle the BLDC motors should be set to
 * @return true if the function completes, false if there is a error
 */
bool robot_rotate(eRotation direction, uint8_t pwm_duty_cycle) {
  // max duty cylce % is 100
  ASSERT((pwm_duty_cycle <= 100), "Max duty cycle must be less than or equal to 100");

  /*
      "clockwise" and "counterclockwise" are referring to the motor direction
     when viewed from the outside, NOT from the perspective of someone inside
     the robot driving it

      since the wheels are mounted tangent to the circular frame,
      rotating the robot means all wheels are working together

      looking at the robot from the front, when the front wheels are rotating
     CW, the robot is rotating CCW when viewed from the top CCW rotation viewed
     from above means the robot is turning its front to point towards the left

      when the front wheels are rotating CCW,
      the robot is rotating CW when viewed from the top
      CW rotation viewed from above means the robot is turning its front to
     point towards the right
  */

  // loop through all motors, starting with front left (1) -> back left (2) ->
  // back right (3) -> front right (4)

  switch (direction) {
  case LEFT_ROTATION:
    bldc_motors_global[BLDC_MOTOR_FRONT_LEFT]->dir = BLDC_MOTOR_DIR_CW;
    bldc_motors_global[BLDC_MOTOR_BACK_LEFT]->dir = BLDC_MOTOR_DIR_CW;
    bldc_motors_global[BLDC_MOTOR_BACK_RIGHT]->dir = BLDC_MOTOR_DIR_CW;
    bldc_motors_global[BLDC_MOTOR_FRONT_RIGHT]->dir = BLDC_MOTOR_DIR_CW;
    break;
  case RIGHT_ROTATION:
    bldc_motors_global[BLDC_MOTOR_FRONT_LEFT]->dir = BLDC_MOTOR_DIR_CCW;
    bldc_motors_global[BLDC_MOTOR_BACK_LEFT]->dir = BLDC_MOTOR_DIR_CCW;
    bldc_motors_global[BLDC_MOTOR_BACK_RIGHT]->dir = BLDC_MOTOR_DIR_CCW;
    bldc_motors_global[BLDC_MOTOR_FRONT_RIGHT]->dir = BLDC_MOTOR_DIR_CCW;
    break;
  default:
    ASSERT(false, "Invalid robot rotation direction.\nMust be either 0 (left) or 1 "
                  "(right)");
    return false; // don't write anything to the motors if the direction is
                  // invalid
    break;
  }

  // set the duty cycle (% throttle to apply to that motor)
  bldc_motors_global[BLDC_MOTOR_FRONT_LEFT]->pwm_duty_cycle = pwm_duty_cycle;
  bldc_motors_global[BLDC_MOTOR_BACK_LEFT]->pwm_duty_cycle = pwm_duty_cycle;
  bldc_motors_global[BLDC_MOTOR_BACK_RIGHT]->pwm_duty_cycle = pwm_duty_cycle;
  bldc_motors_global[BLDC_MOTOR_FRONT_RIGHT]->pwm_duty_cycle = pwm_duty_cycle;

  // write the duty cycle and direction to the driver board and spin the motor
  bldc_motor_individual_write(bldc_motors_global[BLDC_MOTOR_FRONT_LEFT]);
  bldc_motor_individual_write(bldc_motors_global[BLDC_MOTOR_BACK_LEFT]);
  bldc_motor_individual_write(bldc_motors_global[BLDC_MOTOR_BACK_RIGHT]);
  bldc_motor_individual_write(bldc_motors_global[BLDC_MOTOR_FRONT_RIGHT]);

  return true;
}

/**
 * @brief sets the BLDC motors' direction and PWM to make the robot move
 * forwards or backward
 * @param direction which direction the robot should move (forward/backward)
 * @param pwm_duty_cycle the PWM duty cycle the BLDC motors should be set to
 * @return true if the function completes, false if there is a error
 */
bool robot_translate(eTranslation direction, uint8_t pwm_duty_cycle) {
  // max duty cylce % is 100
  ASSERT((pwm_duty_cycle <= 100), "Max duty cycle must be less than or equal to 100");

  /*
      "clockwise" and "counterclockwise" are referring to the motor direction
     when viewed from the outside, NOT from the perspective of someone inside
     the robot driving it

      each of the wheels has many smaller wheels mounted on the ends that
     contact the ground these wheels rotate perpendiular to the main wheel thus
     allowing the main wheel to propel itself forwards and slide to the side at
     the same time

      since the wheels are mounted tangent to the circular frame,
      translating the robot means not all motors are spinning the same direction
      and none of the wheels can rotate such that any one directly pushes the
     robot forwards

think of an arrow representing the pointing towards the front of the robot
     and passing through its centroid the two front motors are angles inwards
     towards the center line of the robot, while the back motors are angles
     outwards away from the centerline

      to move forwards, the front motors have to spin in opposite directions
     such that the sideways (towards centerline) components of the velocity from
     each cancel out and the forward velocity components add together this means
     the front left motor spins counterclockwise and the front right motor spins
     clockwise

      the same logic applies to the back motors when moving forwards
      the velocity components pointing out away from the centerline cancel out,
     leaving only the forward components therefore the back right motor rotates
     clockwise and the back left motor rotates counterclockwise this can be
     thought of as the left half of the robot trying to rotate the robot to the
     right while the right half of the robot is trying to rotate to the left

      apply this logic when considering translating left/right/back and
     considering those directions to be "front"
  */
  // loop through all motors, starting with front left (1) -> back left (2) ->
  // back right (3) -> front right (4)

  switch (direction) {
  case FORWARD_TRANSLATION:
    bldc_motors_global[BLDC_MOTOR_FRONT_LEFT]->dir = BLDC_MOTOR_DIR_CCW;
    bldc_motors_global[BLDC_MOTOR_BACK_LEFT]->dir = BLDC_MOTOR_DIR_CCW;
    bldc_motors_global[BLDC_MOTOR_BACK_RIGHT]->dir = BLDC_MOTOR_DIR_CW;
    bldc_motors_global[BLDC_MOTOR_FRONT_RIGHT]->dir = BLDC_MOTOR_DIR_CW;
    break;
  case BACKWARD_TRANSLATION:
    bldc_motors_global[BLDC_MOTOR_FRONT_LEFT]->dir = BLDC_MOTOR_DIR_CW;
    bldc_motors_global[BLDC_MOTOR_BACK_LEFT]->dir = BLDC_MOTOR_DIR_CW;
    bldc_motors_global[BLDC_MOTOR_BACK_RIGHT]->dir = BLDC_MOTOR_DIR_CCW;
    bldc_motors_global[BLDC_MOTOR_FRONT_RIGHT]->dir = BLDC_MOTOR_DIR_CCW;
    break;
  default:
    ASSERT(false, "Invalid robot translation direction.\nMust be either 0 (forward) or 1 "
                  "(backward)");
    return false; // don't write anything to the motors if the direction is
                  // invalid
    break;
  }

  // set the duty cycle (% throttle to apply to each motor)
  bldc_motors_global[BLDC_MOTOR_FRONT_LEFT]->pwm_duty_cycle = pwm_duty_cycle;
  bldc_motors_global[BLDC_MOTOR_BACK_LEFT]->pwm_duty_cycle = pwm_duty_cycle;
  bldc_motors_global[BLDC_MOTOR_BACK_RIGHT]->pwm_duty_cycle = pwm_duty_cycle;
  bldc_motors_global[BLDC_MOTOR_FRONT_RIGHT]->pwm_duty_cycle = pwm_duty_cycle;

  // write the duty cycle and direction to the driver board and spin the motors
  bldc_motor_individual_write(bldc_motors_global[BLDC_MOTOR_FRONT_LEFT]);
  bldc_motor_individual_write(bldc_motors_global[BLDC_MOTOR_BACK_LEFT]);
  bldc_motor_individual_write(bldc_motors_global[BLDC_MOTOR_BACK_RIGHT]);
  bldc_motor_individual_write(bldc_motors_global[BLDC_MOTOR_FRONT_RIGHT]);

  return true;
}

/** @brief sets the BLDC motors' direction and PWM to make the robot move
 * diagonally
 * @param direction which diagonal corner the robot should move (top/bottom
 * left/right)
 * @param pwm_duty_cycle the PWM duty cycle the BLDC motors should be set to
 * @return true if the function completes, false if there is a error
 */
bool robot_diagonal(eDiagonal direction, uint16_t pwm_duty_cycle) {
  // certain motors will need to be zero so the robot does not rotate or move
  // weirdly The motors that have to be zero will change depending on which
  // diagonal corner we want to move to
  switch (direction) {
  case TOP_RIGHT_DIAGONAL:
    bldc_motors_global[BLDC_MOTOR_FRONT_LEFT]->dir = BLDC_MOTOR_DIR_CCW;
    bldc_motors_global[BLDC_MOTOR_BACK_RIGHT]->dir = BLDC_MOTOR_DIR_CW;

    // set the PWM duty cycles of each motor
    bldc_motors_global[BLDC_MOTOR_FRONT_LEFT]->pwm_duty_cycle = pwm_duty_cycle;
    bldc_motors_global[BLDC_MOTOR_BACK_LEFT]->pwm_duty_cycle = 0;
    bldc_motors_global[BLDC_MOTOR_BACK_RIGHT]->pwm_duty_cycle = pwm_duty_cycle;
    bldc_motors_global[BLDC_MOTOR_FRONT_RIGHT]->pwm_duty_cycle = 0;

    break;
  case TOP_LEFT_DIAGONAL:
    bldc_motors_global[BLDC_MOTOR_FRONT_RIGHT]->dir = BLDC_MOTOR_DIR_CW;
    bldc_motors_global[BLDC_MOTOR_BACK_LEFT]->dir = BLDC_MOTOR_DIR_CCW;

    // set the PWM duty cycles of each motor
    bldc_motors_global[BLDC_MOTOR_FRONT_LEFT]->pwm_duty_cycle = 0;
    bldc_motors_global[BLDC_MOTOR_BACK_LEFT]->pwm_duty_cycle = pwm_duty_cycle;
    bldc_motors_global[BLDC_MOTOR_BACK_RIGHT]->pwm_duty_cycle = 0;
    bldc_motors_global[BLDC_MOTOR_FRONT_RIGHT]->pwm_duty_cycle = pwm_duty_cycle;

    break;
  case BOTTOM_RIGHT_DIAGONAL:
    bldc_motors_global[BLDC_MOTOR_FRONT_RIGHT]->dir = BLDC_MOTOR_DIR_CCW;
    bldc_motors_global[BLDC_MOTOR_BACK_LEFT]->dir = BLDC_MOTOR_DIR_CW;

    // set the PWM duty cycles of each motor
    bldc_motors_global[BLDC_MOTOR_FRONT_LEFT]->pwm_duty_cycle = 0;
    bldc_motors_global[BLDC_MOTOR_BACK_LEFT]->pwm_duty_cycle = pwm_duty_cycle;
    bldc_motors_global[BLDC_MOTOR_BACK_RIGHT]->pwm_duty_cycle = 0;
    bldc_motors_global[BLDC_MOTOR_FRONT_RIGHT]->pwm_duty_cycle = pwm_duty_cycle;
    break;

  case BOTTOM_LEFT_DIAGONAL:
    bldc_motors_global[BLDC_MOTOR_FRONT_LEFT]->dir = BLDC_MOTOR_DIR_CW;
    bldc_motors_global[BLDC_MOTOR_BACK_RIGHT]->dir = BLDC_MOTOR_DIR_CCW;

    // set the PWM duty cycles of each motor
    bldc_motors_global[BLDC_MOTOR_FRONT_LEFT]->pwm_duty_cycle = pwm_duty_cycle;
    bldc_motors_global[BLDC_MOTOR_BACK_LEFT]->pwm_duty_cycle = 0;
    bldc_motors_global[BLDC_MOTOR_BACK_RIGHT]->pwm_duty_cycle = pwm_duty_cycle;
    bldc_motors_global[BLDC_MOTOR_FRONT_RIGHT]->pwm_duty_cycle = 0;
    break;
  default:
    ASSERT(false, "Invalid robot diagonal direction.\nMust be either 0 (top "
                  "right) or 1 (top left) or 2 (bottom right) or 3 (bottom left)");
    return false;
    break;
  }
  // write the duty cycle and direction to the driver board and spin the motors
  bldc_motor_individual_write(bldc_motors_global[BLDC_MOTOR_FRONT_LEFT]);
  bldc_motor_individual_write(bldc_motors_global[BLDC_MOTOR_BACK_LEFT]);
  bldc_motor_individual_write(bldc_motors_global[BLDC_MOTOR_BACK_RIGHT]);
  bldc_motor_individual_write(bldc_motors_global[BLDC_MOTOR_FRONT_RIGHT]);
  return true;
}

/**
 *  @brief sets the BLDC motors' direction and PWM to make the robot move to the
 * left or right
 * @param direction which side the robot should move (left/right)
 * @param pwm_duty_cycle the PWM duty cycle the BLDC motors should be set to
 * @return true if the function completes, false if there is a error
 */
bool robot_strafe(eStrafe direction, uint16_t pwm_duty_cycle) {
  switch (direction) // left or right
  {
  case RIGHT_MOVEMENT:
    bldc_motors_global[BLDC_MOTOR_FRONT_LEFT]->dir = BLDC_MOTOR_DIR_CCW;
    bldc_motors_global[BLDC_MOTOR_BACK_LEFT]->dir = BLDC_MOTOR_DIR_CW;
    bldc_motors_global[BLDC_MOTOR_BACK_RIGHT]->dir = BLDC_MOTOR_DIR_CW;
    bldc_motors_global[BLDC_MOTOR_FRONT_RIGHT]->dir = BLDC_MOTOR_DIR_CCW;

    break;
  case LEFT_MOVEMENT:
    bldc_motors_global[BLDC_MOTOR_FRONT_LEFT]->dir = BLDC_MOTOR_DIR_CW;
    bldc_motors_global[BLDC_MOTOR_BACK_LEFT]->dir = BLDC_MOTOR_DIR_CCW;
    bldc_motors_global[BLDC_MOTOR_BACK_RIGHT]->dir = BLDC_MOTOR_DIR_CCW;
    bldc_motors_global[BLDC_MOTOR_FRONT_RIGHT]->dir = BLDC_MOTOR_DIR_CW;
    break;
  default:
    ASSERT(false, "Invalid robot strafe direction.\nMust be either 0 (right) "
                  "or 1 (left)");
    return false; // don't write anything to the motors if the direction is
                  // invalid
    break;
  }
  // set the PWM duty cycles of each motor
  bldc_motors_global[BLDC_MOTOR_FRONT_LEFT]->pwm_duty_cycle = pwm_duty_cycle;
  bldc_motors_global[BLDC_MOTOR_BACK_LEFT]->pwm_duty_cycle = pwm_duty_cycle;
  bldc_motors_global[BLDC_MOTOR_BACK_RIGHT]->pwm_duty_cycle = pwm_duty_cycle;
  bldc_motors_global[BLDC_MOTOR_FRONT_RIGHT]->pwm_duty_cycle = pwm_duty_cycle;

  // write the duty cycle and direction to the driver board and spin the motors
  bldc_motor_individual_write(bldc_motors_global[BLDC_MOTOR_FRONT_LEFT]);
  bldc_motor_individual_write(bldc_motors_global[BLDC_MOTOR_BACK_LEFT]);
  bldc_motor_individual_write(bldc_motors_global[BLDC_MOTOR_BACK_RIGHT]);
  bldc_motor_individual_write(bldc_motors_global[BLDC_MOTOR_FRONT_RIGHT]);
  return true;
}

/**
 * @brief Calls on the correct movement function. NOTE: MAKE SURE THE DIRECTION
 * PARAM IS SET ACCORDINGLY TO THE TYPE OF MOVEMENT.
 * @brief IF DIRECTION IS NOT WITHIN BOUNDS OF THE ANTICIPATED ENUM, ERRORS MAY
 * OCCUR
 * @param direction chooses how the robot will move within a certain movement
 * @param movement_type chooses the type of movement the robot should make
 * (translation/Strafe/diagonal/rotation)
 * @param pwm_duty_cycle the PWM duty cycle the BLDC motors should be set to
 * @return true if the function completes, false if there is a error
 */
bool robot_choose_movement(int direction, eMovement movement_type, uint16_t pwm_duty_cycle) {

  // Need to type cast the direction integer to the proper enum that was used in
  // each movement function. Enum's were used to help with understanding and
  // readability.

  switch (movement_type) {
  case TRANSLATION:
    robot_translate((eTranslation)direction, pwm_duty_cycle);
    break;

  case STRAFE:
    robot_strafe((eStrafe)direction, pwm_duty_cycle);
    break;

  case ROTATION:
    robot_rotate((eRotation)direction, pwm_duty_cycle);
    break;

  case DIAGONAL:
    robot_diagonal((eDiagonal)direction, pwm_duty_cycle);
    break;
  default:
    ASSERT(false, "Invlaid robot Movement type. \nMust be either 0 "
                  "(translation), 1 (strafe), 2 (rotate), 3 (diagonal)");
    return false;
    break;
  }
  return true;
}
