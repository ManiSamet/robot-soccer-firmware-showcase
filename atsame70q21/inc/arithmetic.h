#ifndef ARITHMETIC_H
#define ARITHMETIC_H

#include "same70q21.h"

#define PI 3.14159265

float fast_sin(int32_t in); // fast sin, it's just a LUT
int8_t _sign(int32_t x);
uint32_t _abs(int32_t x);
float lpf(float prev, float curr, float atten);
float deg_to_rad(float degree);
float rad_to_deg(float radian);

#endif // ARITHMETIC_H
