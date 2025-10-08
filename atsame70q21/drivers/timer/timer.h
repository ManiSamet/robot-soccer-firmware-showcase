/*! \file timer.h 
    \brief Header file for timer module
 
  Header file for activating the timer module and the channel of ATSAME70Q21.
  The ATSAME70Q21 has 4 timer modules and each time module has 3 timer channels.
*/


#ifndef TIMER_H
#define TIMER_H


#include "same70q21.h"

/*! \var extern int32_t encoderCount
    \brief A global variable for the the encoder counter

*/

/*! \fn void timer_conf(Tc* timerCounterModule, uint8_t channel)
    \brief Confiigures the timer module to be used
    \param timerCounterModule is used to choose which of the timer module is activated
    \param channel is used to choose which of the channel of the chosen timer module is activated
*/

/*! \fn void irq_handler_tc0(void)
    \brief interrupt resquest handler for timer module 0 channel 0

*/

/*! \fn void irq_handler_tc1(void)
    \brief interrupt request handler for timer module 0 channel 1
*/
#endif