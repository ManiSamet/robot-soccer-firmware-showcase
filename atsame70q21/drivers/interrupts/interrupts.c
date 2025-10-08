/**
 * @file interrupts.c
 * @brief Source code for interrupt related functions
 */
/* Includes */
#include "interrupts.h"
#include "robot_assert.h"
#include "logging.h"
#include "pio.h"
#include "uart.h"
/**
 * @brief Array to store the callback functions for each interrupt request number
 * @details The index of the array corresponds to the interrupt request number(IRQ),
 *          and the values at that index is the callback function that will be called
 *          when an interrupt occurs for that IRQ.
 *          The size of the array is determined by how many IRQ's there are.
 */
static pio_callback_t SW_VIM[PERIPH_COUNT_IRQn];


/**
 * @brief   Attaches an interrupt handler to the specific IRQ
 * @details This function stores the callback function for the interrupt in the SW_VIM array
 *          and enables the interrupt at the peripheral, NVIC, and global level
 * @return void
 * @param config represents the interrupt configuration that contains the IQR number, priority and callback function
 */
static void interrupt_attach(interrupt_config_t config){

    SW_VIM[config.irqn] = config.callback;

    /* Enable interrupt at peripheral, NVIC, and global level*/
    NVIC_EnableIRQ(config.irqn);
    __enable_irq(); 
}


/**
 * @brief   Configures a PIO interrupt
 * @details This function configures the PIO interrupt for a specific pin.
 *          It sets up the interrupt as a rising edge and the priority of the interrupt.
 *          It also enables the interrupt and attaches the interrupt handler.
 * @param pio Represents the pin configuration
 * @param config Represents the interrupt configuration structure containing IRQ number, priority, and callback function
 */
void pio_interrupt_configure(pio_t pio, interrupt_config_t config){
    /* Disable, clear pending, and set priority for the interrupt */
    NVIC_DisableIRQ(config.irqn);
    NVIC_ClearPendingIRQ(config.irqn);
    NVIC_SetPriority(config.irqn, config.priority);


    /* Configure interrupt as rising edge */
    pio.port->PIO_ESR = pio.pin;
    pio.port->PIO_REHLSR = pio.pin;
    pio.port->PIO_IER |= pio.pin;


    // Log pull up configuration
    LOGd(pio.port->PIO_PUDR & pio.pin);


    LOGd(pio.port->PIO_PPDDR & pio.pin);


    interrupt_attach(config);
}


/**
 * @brief      Configures a UART interrupt.
 * @details    This function configures the UART interrupt for a specific UART instance.
 *             It sets the interrupt priority.
 *             It also enables the interrupt and attaches the interrupt handler.
 * @param uart_n Represents a pointer to the UART peripheral.
 * @param config Represents the interrupt configuration containing IRQ number, priority, and callback function.
 */
void uart_interrupt_configure(Uart* uart_n, interrupt_config_t config) {
     /* Disable, clear pending, and set priority for the interrupt */
    NVIC_DisableIRQ(config.irqn);
    NVIC_ClearPendingIRQ(config.irqn);
    NVIC_SetPriority(config.irqn, config.priority);


    /* Enable interrupt at peripheral level */
    uart_n->UART_IER |= 1 << 0;

    interrupt_attach(config);
}



/**
 * @brief Interrupt handler for UART0
 * @details This function is the interrupt service routine for UART0 interrupts
 *          It calls the callback function from the SW_VIM for the specific IQR number, passing the recieving byte of data
 *
 */
void irq_handler_uart0(){
    SW_VIM[UART0_IRQn](uart_receive_byte(UART0));
}

/**
 * @brief Interrupt handler for UART0
 * @details This function is the interrupt service routine for UART0 interrupts
 *          It calls the callback function from the SW_VIM for the specific IQR number, passing the recieving byte of data
 *
 */
void irq_handler_uart1(){
    SW_VIM[UART1_IRQn](uart_receive_byte(UART1));
}
/**
 * @brief Interrupt handler for PIOA
 * @details This function is the ISR for PIOA interrupts.
 *          It clears the interrupt status register
 *
 */
void irq_handler_pioa(void){


    // clear interrupt
    volatile int x = PIOA->PIO_ISR;
   
    SW_VIM[PIOA_IRQn](PIOA->PIO_PDSR);


    if (x == 0)
        return;
   
}
