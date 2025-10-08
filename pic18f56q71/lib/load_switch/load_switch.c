#include "load_switch.h"

#define TIMEOUT_COUNT 150000
unsigned int timercount = 0;

/**
 * @brief       Function to initialize the load switch on the PCI18F56Q71 microcontroller
 * @details     The function intiallizes the LSW.PRE.EN, LSW.PG, and LSW.EN pins. The sequence is, set the PRE.EN pin high to enable power to the load switch, 
 *              wait until the LSW.PG pin goes high, then set the LSW.EN pin to high to enable the load switch
 */
bool load_switch_PIC_init(void)
{
    //Level shift output enable
    TRISBbits.TRISB2 = 0;
    LATBbits.LATB2 = 1;
 // Initialize the pre-power-enable pin to output, pin RF4 on PIC
    TRISFbits.TRISF4 = 0;
    // Set pre-power-enable pin high to enable power to the load switch
    LATFbits.LATF4 = 1;
    // Initialize LSW-PG pin as input, pin RD7 on PIC
    // ANSELDbits.ANSELD7 = 0;
    TRISDbits.TRISD7 = 1;
    // Initialize the load switch enable pin as output, pin RB1 on PIC
    TRISBbits.TRISB1 = 0;

    // Wait until the power good pin goes high
    // unsigned int timeout_ms = 1000;  // 1 second timeout

    // while (PORTDbits.RD7 != 1);  // Wait for RD7 to go high

    // Set load switch enable pin high to enable the load switch
    LATBbits.LATB1 = 1;


    return true;
}

