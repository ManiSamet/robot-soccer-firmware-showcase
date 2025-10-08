#include "boost.h"


// Boost Converter Configuration

// The motor boost converter is implemented using peripherals inside the PIC MCU.

// CCP: Compare/Capture/PWM
// CLC: Configurable Logic Cell
// DAC: Digital to Analog Converter
// TMR: Timer Counter

// TMR2 ----> CCP1 -----------------------> (1)
//                                           |
//                                           |----> CLC3 ----> RB3 (M_BST_PWM)
// DAC2 ---------------> (+)                 |
//                        |----> CMP2 ----> (2)
// RA0 && RA1 (M_FB) ---------> (-)


// Timer 2 is set to 62.5 kHz which controls the frequency that the
// MOSFET switches at.
// CMP2 is configured to pull node (2) low when M_FB rises above the reference
// voltage set by DAC2.
// The configurable logic cell is configured as an AND gate, which either allows
// or inhibits the PWM signal from CCP1 based on if the boost converter output
// voltage is below or above the setpoint, respectively.

/** 
 * @brief Initializes the Boost Convertor Firmware,
 *  Initializes Timer2, CCP1, DAC2, CMP2(Comparater), CLC3 by calling their respective initialization functions
 */
void boost_init(void)
{
    Timer2_Initalize();
    ccp1_init();
    dac2_init();
    cmp2_init();
    CLC3_init();
}

/**
 * @brief Initializes Timer2 which is used to generate the PWM signal in CCP. Also initializes NCO1 which is an input to the CLC
 * @details Configures the registers for what is needed.
 * The clock source selection must be Fosc/4 so it can be used with the CCP
 * Clock synchroniztion for the ON bit is enabled, so the software doesn't have to start the timer, T2HLT register
 * T2PR controls the period of timer, this must be calculated. (Formula in data sheet and Boost documentation)
 * NCO1INC register needs to be calculated (Formula in data sheet and Boost documentation)
 */

void Timer2_Initalize(void)
{
    // Timer Clock Source Selection, Choose Fosc/4 as the clock source for settings
    T2CLKCON = 0b00001;

    // Timer Hardware Limit Control Register
    T2HLT = 0x20;

    // Timer Period Register, the timer restarts to 0 when T2TMR reaches the T2PR value
    T2PR = 0xF; // Set it to 15

    // Timer Counter Register
    T2TMR = 0x00; // Set Timer2 to 0

    // Numerically Controlled Oscillator
    NCO1CONbits.POL = 0; // NCO output signal is not inverted

    NCO1CONbits.PFM = 1; // NCO operates in Pulse Frequency mode

    // NCO Input Clock Control Register
    NCO1CLKbits.PWS = 0b010; // NCO output is active for 4 input clock periods

    // NCO Clock Source Select
    NCO1CLKbits.CKS = 0b00000; // Set the input clock as Fosc

    // NCO Accumulator Register, record Accumulated sum of NCO additions
    NCO1ACC = 0; // Set the accumulator registers to zero

    // NCO Increment Register
    // The value by which the NCO1ACC is increased by each NCO clock
    NCO1INC = 16384; // 62.5Khz

    // *** Critical Section! ***
    // This is used to set the offset betweeen NCO1 and CCP2.
    asm("BANKSEL INTCON0");
    asm("CLRF INTCON0, 1");

    // Enable NCO1
    NCO1CONbits.EN = 1;

    for (volatile uint16_t i = 0; i < 10000; i++) Nop();

    // Enable timer2.
    T2CONbits.ON = 1;

    asm("BANKSEL INTCON0");
    asm("COMF INTCON0, 1, 1");
    // *** End Critical Section! ***

    GIE = 1; // Enable global interrupts

}

/**
 * @brief Allows us to generate PWM signals
 * @details The CCP generates PWM signals using Timer2
 * The duty value loaded into CCPR1 is a 10 bit value
 */

void ccp1_init(void)
{
    // Select PWM mode.
    CCP1CONbits.MODE = 0b1100;

    // Select right-aligned format.
    CCP1CONbits.FMT = 0;

    // Set the initial duty cycle value to 0
    CCPR1 = 0;

    // CCP Timers Selection Register
    // Set the CCP1 timer selection to timer2 (PWM mode).
    CCPTMRS0bits.C1TSEL = 0b01;
    
    // Enable CCP1.
    CCP1CONbits.EN = 1;
}

/**
 * @brief Loads the duty register with the duty value we are looking to use, This must be a 10 bit value. 
 * 
 * @param duty represents the duty value we want to use for our PWM signal
 */

void ccp1_set_duty(uint16_t duty)
{
    // Set the duty cycle. Note the formula for determining
    // resolution based on T2PR value:
    // Resolution = log(4(T2PR + 1)) / log(2) bits.
    CCPR1 = duty;
}

/**
 * @brief Initialize 8 bit DAC which supplies a variable voltage reference that is ratiometric with the input source
 * @details Uses a 1.024V as a fixed voltage reference. This can be increased depending on the voltage needed on output of boost
 * 1.024V with the boost circuit gain value limits the output voltage to 24V, which is the rating of the motors
 * The positive reference is the 1.024V and the negative reference is ground
 */
void dac2_init(void)
{
    // Select 1.024V for FVR Buffer 2 (DAC).
    FVRCONbits.CDAFVR = 0b01;

    // Enable the FVR module.
    FVRCONbits.EN = 1;

    // Reference DAC2 positive reference to the FVR buffer 2.
    DAC2CONbits.PSS = 0b10;

    // Reference DAC2 negative reference to VSS.
    DAC2CONbits.NSS = 0;

    // Set the DAC voltage to 0V.
    DAC2DATL = 0;

    // Enable DAC2.
    DAC2CONbits.EN = 1;
}

/**
 * @brief Sets the value of the DAC and hence the output voltage of the DAC
 * 
 * @param val Is the DAC value 
 */
void dac2_write(uint8_t val)
{
    // Write the value passed to the DAC2DATL register.
    DAC2DATL = val;
}

/**
 * @brief Initializes the Comparter module to compare the output voltage of the DAC and the scaled down voltage from the boost
 * @details Utilizes the analog feedback from RA1 and compares the voltage from the DAC to this feedback signal
 * Using CMP2 because of the comparter that is available on A port pins
 */
void cmp2_init(void)
{
    // Enable comparator hysteresis of 10mV
    CM2CON0bits.HYS = 1;

    // Inverting input connected to C2IN1- RA1, Mx.BST.FB
    // PPS is not used for this function.
    CM2NCH = 0b001; 

    // Ensure RA0 and RA1 are both analog inputs
    TRISAbits.TRISA0 = 1;
    ANSELAbits.ANSELA0 = 1;
    TRISAbits.TRISA1 = 1;
    ANSELAbits.ANSELA1 = 1;

    // Non-inverting input connected to DAC2OUT.
    CM2PCH = 0b100;

    // Enable CMP2.
    CM2CON0bits.EN = 1;
}

/**
 * @brief Initalizes the Configurable Logic Cell
 * @details Uses CLC3 because availablity of B port pins
 * The CLC takes inputs:
 * PWM signal form CCP1
 * Output of the Comparator, CMP2
 * The Pulse signal from NCO1
 * The specific circuit diagram of the logic cell is in the Boost documentation
 */

void CLC3_init(void)
{
    // CLC Instance Selection Register. Selects which CLC instance is accessed by the CLC registers
    CLCSELECT = 2; // Select CLC3, Register does n + 1

    CLCnCONbits.EN = 0;

    // Set the functionial mode to an SR Latch
    CLCnCONbits.MODE = 0b011;

    // The output of the CLC is not inverted
    CLCnPOL = 0;

    // Input selection registers
    CLCnSEL0 = 0b00010111; // Choose CCP1 as the input source 0
    CLCnSEL1 = 0b00100001; // Choose CMP2 as input source 1
    CLCnSEL2 = 0b00011111; // Choose NCO1 as input source 2
    // Input 3 is left unconnected
    CLCnSEL3 = 0;

   // Logic gate control registers
   // S input to the SR latch (connect to NCO1).
   CLCnGLS0 = 0b0010000;
   // S input to the SR latch (unconnected).
   CLCnGLS1 = 0;
   // R input to the SR latch (connect to NOT(CMP2) || NOT(CCP1)).
   CLCnGLS2 = 0b00000101;
   // R input to the SR latch (unconnected).
   CLCnGLS3 = 0;

   // Ensure RB3 is configured by the PPS module to show the state of CLC3OUT.
   RB3PPS = 0x03;
   // Enable the output on RB3.
   TRISBbits.TRISB3 = 0;

   // Enable the CLC
   CLCnCONbits.EN = 1;

}

