#ifndef PID_H
#define PID_H

#include "same70q21.h"

extern float kp, ki, kd;

void set_pid_params(float, float, float);

// void pid(float, float, float, uint8_t*, int16_t*, int16_t*);
void pid(float, int16_t, int16_t*);

#endif