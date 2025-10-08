#include "motortach.h"
#include<stdbool.h>

void motortach_init(void)
{
    m_diro_init();
   // ioc_init();
 //  tacho_check();
}

// TODO: Explain this
void m_diro_init(void)
{
    // Configure RA4 (M_DIRO) as an input and disable the analog input buffer.
    TRISAbits.TRISA4 = 1; // 1 input ---- 0 output
    ANSELAbits.ANSELA4 = 0;
    // Initialize the variables to the correct values.
    REG_M_TACHO = 0;
    REG_M_DIRO = 0;
    REG_M_TACHO_DIR = 0;
}

// IOC = Interrupt On Change, the ISR is called every time the pin state changes
// from 0 -> 1, or 1 -> 0 (the motor changes commutation state). This corresponds
// to a 60 degree rotation in the motor shaft.
/*REV C*/
/*
void ioc_init(void)
{
    // Disable global interrupts.
    INTCON0bits.GIE = 0;
    // Configure RA5 (M_TACHO) as an input and disable the analog input buffer.
    TRISAbits.TRISA5 = 1;
    ANSELAbits.ANSELA5 = 0;
    // Generate interrupt on the rising edge of RA5.
    IOCAPbits.IOCAP5 = 1;
    // Generate interrupt on the falling edge of RA5.
    IOCANbits.IOCAN5 = 1;
    // Reset the interrupt flag for RA5.
    IOCAFbits.IOCAF5 = 0;
    // Enable global interrupts.
    INTCON0bits.GIE = 1;
}

void __interrupt(irq(IOC)) IOC_ISR(void)
{
    // m_diro_ptr state depends on the DIRO pin (RA4).
    // Note that since this is a uint16_t, the value 65535 is represented as -1.
    REG_M_DIRO = PORTAbits.RA4 ? 1 : 65535;
    // Add the value of the contents of m_diro_ptr to m_tacho_dir_ptr. This will
    // either be 1, or 65535, which is the equivalent of subtracting by 1 due to
    // integer overflow.
    REG_M_TACHO_DIR += REG_M_DIRO;
    // The register m_tacho_ptr doesn't care about direction, it always increments
    // when the tacho output changes.
    REG_M_TACHO++;
    // Reset the interrupt flag for RA5.
    IOCAFbits.IOCAF5 = 0;
}
*/


// REV D Tacho state checking (falling and rising)
// Polling
void tacho_check(void)
{
    // Could be 8 bits (check)
    static uint16_t previous_state = 0; // To store previous state of RF2, M_TACHo_DIV
    uint16_t current_state = PORTFbits.RF2;

if (current_state != previous_state) // Detect any state change (either rising or falling edge)
{
        // m_diro_ptr state depends on the DIRO pin (RA4).
    // Note that since this is a uint16_t, the value 65535 is represented as -1.
    REG_M_DIRO = PORTFbits.RF1 ? 1 : 65535; // Would need to be changed to REV D

    // Add the value of the contents of m_diro_ptr to m_tacho_dir_ptr. This will
    // either be 1, or 65535, which is the equivalent of subtracting by 1 due to
    // integer overflow.
    REG_M_TACHO_DIR += REG_M_DIRO; // Would need to be changed for REV D

    // The register m_tacho_ptr doesn't care about direction, it always increments
    // when the tacho output changes.    
    REG_M_TACHO++;
}
    previous_state = current_state; // update state of RF2 pin;
}

// void tmr2_init(void){

//     // Disable global interrupts.
//     INTCON0bits.GIE = 0;

//     T2TMR = 0; // reset the timer just in case
//     T2PR = TOTAL_NUM_RISING_EDGE;

//     T2CONbits.ON = 1;

//     T2CONbits.CKPS = CLOCK_PRESCALER;

//     T2CONbits.OUTPS = OUTPUT_POSTSCALER;

//     T2HLTbits.PSYNC = 1; // Prescaler sync

//     T2HLTbits.CPOL = 0; // Clock Polarity
//     T2HLTbits.CSYNC = 1; // Clock Sync
//     T2HLTbits.MODE = MODE; // TODO: Check if this is correct
    
//     T2CLKCONbits.CS = CLOCK_SOURCE; // Clock Source
//     // Reset timer2 interrupt.
//     PIR3bits.TMR2IF = 0;
//     // Enable the timer2 interrupt.
//     PIEbits.TMR2IE = 1;
//     // Enable global interrupts.
//     INTCON0bits.GIE = 1;
// }

/* Verify this?*/
// bool start_motor(uint8_t mode, bool coast, bool brake, bool esf) {
//     uint8_t data[4];
//     data[0] = mode;          // Set the mode (e.g., forward, reverse, etc.)
//     data[1] = coast ? 1 : 0; // Enable or disable coasting
//     data[2] = brake ? 1 : 0; // Enable or disable braking
//     data[3] = esf ? 1 : 0;   // Set emergency stop/fault flag

//     // Send data to the motor controller
//     return I2C1_Write(MOTOR_I2C_ADDRESS, data, sizeof(data));
// }
