/**
 * @file interrupts.h
 * @brief Header file for configuring PIO interupts and UART interrupts
 */

/* Header guard */
#ifndef INTERRUPTS_H
#define INTERRUPTS_H
/* Includes */
#include "pio.h"
#include "basestation.h"


/**
 * @brief       Type definition for the callback of interupts
 * @details     This typedef defines a pointer to a function that will be called when an interrupt occurs.
 *              The callback function takes a 32-bit unsigned integer data argument.
 * @param data  Represents the data that is passed when the interrupt is triggered, containing the PIO state or other information
 * @return      void
 */
typedef void (*pio_callback_t)(uint32_t data);


/**
 * @brief   Structure for configuring an interrupt.
 * @details This structure holds the configuration parameters for setting up an interrupt.
 *          It includes the interrupt request number
 *          The priority of the interrupt
 *          The callback function
 */
typedef struct{
    IRQn_Type irqn;
    uint32_t priority;
    pio_callback_t callback;
} interrupt_config_t;


/**
 * @brief       Configures a PIO interrupt
 * @details     The function configures the interrupt for a PIO pin.
 * @param[in]   pio represents the PIO pin for which the interrupt will be configured.
 * @param[in]   config represents the interrupt configuration structure containing the interrupt request(IRQ) number, priority, and callback function
 */
void pio_interrupt_configure(pio_t pio, interrupt_config_t config);

/**
 * @brief Configures a UART interrupt
 * @details The functions configures an interrupt for a UART instance
 * @param uart_n represents a pointer to the UART channel, such as UART0
 * @param config represents the interrupt configuration structure containing the the interrupt request(IRQ) number, priority, and callback function
 */
void uart_interrupt_configure(Uart* uart_n, interrupt_config_t config);


#endif /* INTERRUPTS_H, is header guard, ensures only contents of file is only included once */