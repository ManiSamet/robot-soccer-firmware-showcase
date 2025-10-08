#include "test_motor.h"
#include "kinetic.h"
#include "logging.h"
#include "motor_driver.h"
#include "robot.h"

#define TEST_SPEED 25

#define TOTAL_TEST_TIME 2000

void test_motor(bldc_motor_t *motor_ptr, uint8_t maxSpeed) {
  LOG("Start test_motor code");

  if (maxSpeed > 100)
    maxSpeed = 100; // this is the max PWM duty cycle given to ESCs
  uint16_t pauseDelay =
      1000; // how many ms in between each rampup to hold at max speed
  uint8_t rampDelay =
      ((TOTAL_TEST_TIME / 2) - pauseDelay) /
      maxSpeed; // Total test time = 2*(rampDelay*maxspeed + pauseDelay)

  // change postion of motor to CCW
  motor_ptr->dir = BLDC_MOTOR_DIR_CCW;
  bldc_motor_individual_write(motor_ptr);

  // spin motor up to max CCW over (maxSpeed * rampDelay) milliseconds
  for (int i = 0; i < maxSpeed; i++) {
    motor_ptr->pwm_duty_cycle = i;
    bldc_motor_individual_write(motor_ptr);
    rtt_delay_ms(rampDelay);
  }

  // pause at max speed then stop motor
  rtt_delay_ms(pauseDelay);
  motor_ptr->pwm_duty_cycle = 0;
  bldc_motor_individual_write(motor_ptr);

  // change postion of frontleft motor to CW
  motor_ptr->dir = BLDC_MOTOR_DIR_CW;
  bldc_motor_individual_write(motor_ptr);

  // spin front left motor up to max CW over (maxSpeed * rampDelay) milliseconds
  for (int i = 0; i < maxSpeed; i++) {
    motor_ptr->pwm_duty_cycle = i;
    bldc_motor_individual_write(motor_ptr);
    rtt_delay_ms(rampDelay);
  }

  // pause at max speed then stop motor
  rtt_delay_ms(pauseDelay);
  motor_ptr->pwm_duty_cycle = 0;
  bldc_motor_individual_write(motor_ptr);
}

int gtest_motor(bldc_motor_t *motor_ptr, uint8_t maxSpeed) {
  LOG("Start test_motor code");

  // int array[4];

  if (maxSpeed > 100)
    maxSpeed = 100; // this is the max PWM duty cycle given to ESCs
  uint16_t pauseDelay =
      1000; // how many ms in between each rampup to hold at max speed
  uint8_t rampDelay =
      ((TOTAL_TEST_TIME / 2) - pauseDelay) /
      maxSpeed; // Total test time = 2*(rampDelay*maxspeed + pauseDelay)
  // array[3] = rampDelay;
  // array[0] = maxSpeed;
  // change postion of motor to CCW
  motor_ptr->dir = BLDC_MOTOR_DIR_CCW;
  bldc_motor_individual_write(motor_ptr);

  // spin motor up to max CCW over (maxSpeed * rampDelay) milliseconds
  for (int i = 0; i < maxSpeed; i++) {
    motor_ptr->pwm_duty_cycle = i;
    bldc_motor_individual_write(motor_ptr);
    rtt_delay_ms(rampDelay);
  }
  // array[1] = motor_ptr->pwm_duty_cycle;
  // pause at max speed then stop motor
  rtt_delay_ms(pauseDelay);
  motor_ptr->pwm_duty_cycle = 0;
  bldc_motor_individual_write(motor_ptr);

  // change postion of frontleft motor to CW
  motor_ptr->dir = BLDC_MOTOR_DIR_CW;
  bldc_motor_individual_write(motor_ptr);

  // spin front left motor up to max CW over (maxSpeed * rampDelay) milliseconds
  for (int i = 0; i < maxSpeed; i++) {
    motor_ptr->pwm_duty_cycle = i;
    bldc_motor_individual_write(motor_ptr);
    rtt_delay_ms(rampDelay);
  }
  // array[2] = motor_ptr->pwm_duty_cycle;
  // pause at max speed then stop motor
  rtt_delay_ms(pauseDelay);
  motor_ptr->pwm_duty_cycle = 0;
  bldc_motor_individual_write(motor_ptr);

  return maxSpeed;
}

void test_all_motors(bldc_motor_t *motors[], uint8_t maxSpeed) {
  // loop through all motors and run motor_test on each one
  for (uint8_t motorPosition = 0; motorPosition <= BLDC_MOTORS_TOTAL_COUNT;
       motorPosition++) {
    // TODO: Make translation function from speed to control signals
    LOGd(motorPosition);
    test_motor(bldc_motors_global[motorPosition], TEST_SPEED);
  }

  LOG("Finished!");
}

void test_movement_selection() {
  int movement_type;
  int direction;
  uint16_t pwm_duty_cycle = 50;

  /*METHOD 1 - INDIVIDUAL SELECTION OF MOVEMENT*/

  // ***** BELOW ARE SOME TEST CASES TO SHOWCASE THE DIFFERENT MOVEMENTS THE
  // ROBOT CAN DO. UNCOMMENT A SPECIFIC MOVEMENT TYPE AND ONLY 1 CORRESPONDING
  // DIRECTION. *****

  // movement_type = TRANSLATION;
  // direction = FORWARD_TRANSLATION;
  // direction = BACKWARD_TRANSLATION;

  // movement_type = ROTATION;
  // direction = LEFT_ROTATION;
  // direction = RIGHT_ROTATION;

  // movement_type = DIAGONAL;
  // direction = TOP_RIGHT_DIAGONAL;
  // direction = TOP_LEFT_DIAGONAL;
  // direction = BOTTOM_RIGHT_DIAGONAL;
  // direction = BOTTOM_LEFT_DIAGONAL;

  // movement_type = STRAFE;
  // direction = RIGHT_MOVEMENT;
  // direction = LEFT_MOVEMENT;

  // robot_choose_movement( direction, movement_type,  pwm_duty_cycle);

  /*METHOD 2 - Automatic selection*/

  int pause = 5000; // 5000 ms = 5 sec

  movement_type = TRANSLATION;
  direction = FORWARD_TRANSLATION;
  robot_choose_movement(direction, movement_type, pwm_duty_cycle);
  rtt_delay_ms(
      pause); // holds the same movement for a certain amount in ms (delay)

  direction = BACKWARD_TRANSLATION;
  robot_choose_movement(direction, movement_type, pwm_duty_cycle);
  rtt_delay_ms(pause);

  movement_type = ROTATION;
  direction = LEFT_ROTATION;
  robot_choose_movement(direction, movement_type, pwm_duty_cycle);
  rtt_delay_ms(pause);

  direction = RIGHT_ROTATION;
  robot_choose_movement(direction, movement_type, pwm_duty_cycle);
  rtt_delay_ms(pause);

  movement_type = DIAGONAL;
  direction = TOP_RIGHT_DIAGONAL;
  robot_choose_movement(direction, movement_type, pwm_duty_cycle);
  rtt_delay_ms(pause);

  direction = TOP_LEFT_DIAGONAL;
  robot_choose_movement(direction, movement_type, pwm_duty_cycle);
  rtt_delay_ms(pause);

  direction = BOTTOM_RIGHT_DIAGONAL;
  robot_choose_movement(direction, movement_type, pwm_duty_cycle);
  rtt_delay_ms(pause);

  direction = BOTTOM_LEFT_DIAGONAL;
  robot_choose_movement(direction, movement_type, pwm_duty_cycle);
  rtt_delay_ms(pause);

  movement_type = STRAFE;
  direction = RIGHT_MOVEMENT;
  robot_choose_movement(direction, movement_type, pwm_duty_cycle);
  rtt_delay_ms(pause);

  direction = LEFT_MOVEMENT;
  robot_choose_movement(direction, movement_type, pwm_duty_cycle);
  rtt_delay_ms(pause);
}
