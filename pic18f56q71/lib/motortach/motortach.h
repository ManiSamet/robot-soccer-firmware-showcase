#ifndef MOTORTACH_H
#define MOTORTACH_H

#include <xc.h>

#include "robot/robot.h"

#define MOTOR_I2C_ADDRESS 0b0100000
#define REG_MODE          0x01  // Mode register
#define REG_COAST         0x02  // Coast register
#define REG_BREAK         0x03  // Break register
#define REG_ESF           0x04  // Emergency stop/fault register



#define TOTAL_NUM_RISING_EDGE 5
#define CLOCK_PRESCALER 1
#define OUTPUT_POSTSCALER 1
//#define MODE 0b00000 //FIXME: Dont define like this as other registers cannot utilize the mode anymore
#define CLOCK_SOURCE 0b0011//HFINTOSC

void motortach_init(void);

void m_diro_init(void);

void ioc_init(void);

void __interrupt(irq(IOC)) IOC_ISR(void);

void tacho_check(void);


#endif