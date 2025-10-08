#ifndef ROBOT_H
#define ROBOT_H

// The purpose of this file is to hold all the includes for every file, so that
// every file's functions and variables can be accessed by all other files.
// This is neccessary for various reasons, for exmample dac_write is called in
// tmr1's ISR.

// The robot's register definitions are also laid out in this file. These registers
// will be used to communicate with the SAM microcontroller and store data about the
// motor tachometers, motor boost converter set voltage, current limit as well as
// current voltage, current and temperature readings.

#include <xc.h>

#include "adc/adc.h"
#include "boost/boost.h"
#include "config/config.h"
#include "hostcomm/hostcomm.h"
#include "motortach/motortach.h"
#include "load_switch/load_switch.h"
#include "i2c_host/i2c_host.h"

// Initialize friendly name pointers for use in the
// TMR1_ISR(), IOC_ISR(), and main() functions.
#define REG_M_BST_CSOUT registers[0x00]
#define REG_M_CSOUT     registers[0x01]
#define REG_M_FB        registers[0x02]
#define REG_M_FB_SCALED registers[0x03]
#define REG_I_SENSE_LSW registers[0x04]
#define REG_M_TEMP      registers[0x05]
#define REG_M_TACHO     registers[0x06]
#define REG_M_DIRO      registers[0x07]
#define REG_M_TACHO_DIR registers[0x08]
#define REG_M_BST_V_SET registers[0x09]
#define REG_M_BST_I_SET registers[0x0A]
#define REG_M_BST_EN    registers[0x0B]
#define REG_M_LSW_EN    registers[0x0C]
#define REG_USR_LED     registers[0x0D]
//From bldc motor controller
#define REG_B_FF1       registers[0x0E]
#define REG_B_FF2       registers[0x0F]
#define REG_B_ESF       registers[0x10]
#define REG_B_REF       registers[0x11]
#define REG_B_COAST     registers[0x12]
#define REG_B_BREAK     registers[0x13]
#define REG_B_MODE      registers[0x14]

// Register Definitions
volatile uint16_t registers[64];

// Define a simple way to initialize and write to the indicator LED attached to
// the microcontroller. This is so simple that it doesn't have to be in it's
// own library.
#define LED_INIT() TRISCbits.TRISC4 = 0
#define LED_WRITE(state) LATCbits.LATC4 = state ? 1 : 0

// General macros for general functions
#define MAX(a, b) a > b ? a : b
#define MIN(a, b) a < b ? a : b

#endif