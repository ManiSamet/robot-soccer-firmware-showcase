/*! \file timer.c
    \brief The Timer Module C File
 
    C file for activating the timer module and the channel of ATSAME70Q21.
    The ATSAME70Q21 has 4 timer modules and each time module has 3 timer channels.
 */

#include "timer.h"

/*! \var int32_t encoderCount = 0
    \brief A global variable for the the encoder counter
*/

/*! \fn void timer_conf(Tc* timerCounterModule, uint8_t channel)
    \brief Configures the timer module and the timer channel
    \param timerCounterModule chooses the time counter module (4 modules in ATSAME70Q21)
    \param channel chooses which channel in a timer counter module (3 channels per timer counter module)
*/

/*! \fn void irq_handler_tc0(void) 
    \brief interrupt resquest handler for timer module 0 channel 0
 */

 /*! \fn void irq_handler_tc1(void) 
     \brief interrupt request handler for timer module 0 channel 1
 */

int32_t encoderCount = 0;

void timer_conf(Tc* timerCounterModule, uint8_t channel) {
    PMC->PMC_PCER0 = PMC_PCER0_PID23; // enabling the pripheral clock for the timer
    timerCounterModule->TC_CHANNEL[channel].TC_CMR = TC_CMR_TCCLKS_XC0; //Choosing the External Clock 0 as the input clock
    timerCounterModule->TC_CHANNEL[channel].TC_CCR = TC_CCR_CLKEN | TC_CCR_SWTRG; //Reseting the counter and enabling the clock
    timerCounterModule->TC_BMR = TC_BMR_TC0XC0S_TCLK0; // Signal connected to XC0: 
    
    
}

void irq_handler_tc0(void) {
   
}

void irq_handler_tc1(void) {
   encoderCount++;
}
