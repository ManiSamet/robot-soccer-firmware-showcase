#include "pid.h"

float kp, ki, kd;

void set_pid_params(float proportional, float integral, float derivative)
{
	kp = (proportional > 0) ? proportional : 0;
	ki = (integral > 0) ? integral : 0;
	kd = (derivative > 0) ? derivative : 0;
}

//void pid(float accelX, float accelY, float gyro, uint8_t* speed, int16_t* theta, int16_t* omega)
void pid(float gyro, int16_t goalOmega, int16_t* omega)
{
	static float prior_integral;
	static float prior_error;
	// input is gyro, output is omega
	float error = gyro - (float)goalOmega;
	float p = kp * error;
	float i = prior_integral + ki * error;
	float d = (error - prior_error) * kd;
	
	float pid = p + i + d;
	if (pid > 30) pid = 30;
	if (pid < -30) pid = -30;

	*omega = (int16_t)(pid);
	
	prior_integral = i;
	prior_error = error;
}