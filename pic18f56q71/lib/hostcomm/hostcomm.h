#ifndef HOSTCOMM_H
#define HOSTCOMM_H

#include <xc.h>

#include "robot/robot.h"
/* REV C */
//#define LVL_SHIFT_WRITE(state) LATBbits.LATB4 = state ? 1 : 0
/* REV D */

/* Defines */
#define LVL_SHIFT_WRITE(state) LATBbits.LATB2 = state ? 1 : 0;

/* Variables */

/**
 * @brief
 * Counter variable stores where we are in the current data transaction.
 */
extern volatile uint8_t c;

/**
 * @brief
 * Stores the register address currently being accessed.
 */
extern volatile uint8_t reg_adr;

/**
 * @brief
 * We do not write directly to the registers. Instead, read/write to this
 * variable in the ISR and then when the communication finishes, copy to the
 * actual register array.
 */
extern volatile uint16_t reg_val;

void hostcomm_init(void);

/**
 * @brief
 * Initialize communication with the level shifter.
 * The pin on needs to be initialized to an output, and we can set the initial state to off.
 */
void lvl_shift_init(void);

/**
 * @brief
 * Initialize the level shifter communication.
 * This is used to communicate between the PIC and the SAM.
*/
void int0_init(void);

void tmr0_init(void);

void __interrupt(irq(INT2)) INT2_ISR(void);

void __interrupt(irq(INT0)) INT0_ISR(void);

void __interrupt(irq(TMR0)) TMR0_ISR(void);

#endif