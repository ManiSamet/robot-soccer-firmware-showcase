#include "hostcomm.h"

/**
 * @brief
 * Counter variable stores where we are in the current data transaction.
 */
volatile uint8_t c = 0;

/**
 * @brief
 * Stores the register address currently being accessed.
 */
volatile uint8_t reg_adr = 0;

/**
 * @brief
 * We do not write directly to the registers. Instead, read/write to this
 * variable in the ISR and then when the communication finishes, copy to the
 * actual register array.
 */
volatile uint16_t reg_val = 0;

void hostcomm_init(void)
{
    // Initialize all registers to 0.
    for (uint8_t i = 0; i < 64; i++)
    {
        registers[i] = 0;
    }
    // Initialize external interrupt 0 (detects clock pulses from the SAM).
    int0_init();
    // Initialize timer 0 (used for error correction and stalled packets).
    tmr0_init();
    // Initialize level shifter communication so that SAM <-> PIC can talk to each other.
    lvl_shift_init();
}

/**
 * @brief
 * Initialize communication with the level shifter.
 * The pin on needs to be initialized to an output, and we can set the initial state to off.
 */
void lvl_shift_init(void)
{
    // Set the level shift pin to an output
    TRISBbits.TRISB2 = 0;
    // Set the initial state to high
    LVL_SHIFT_WRITE(1);
}

/* Wrong
// Initialize external interrupt 0.
// This interrupt is fired on the falling edge of the clock pin.
void int2_init(void)
{
    // Disable global interrupts
    INTCON0bits.GIE = 0;
    // INT2 triggers on rising edge
    INTCON0bits.INT2EDG = 1;
    // Reset INT2 flag
    PIR10bits_INT2IE = 0;
    // Enable INT2 interrupt
    PIE10bits.INT2IF = 1;
    // Set the PPS register to use RC4
    INT2PPSbits.PORT = 0b010; // C port
    INT2PPSbits.PIN = 0b100; // Pin 4
    // Clear the analog function for the data and clock pins for supervisor lines
    ANSELCbits.ANSELC4 = 0;
    ANSELCbits.ANSELC5 = 0;
    // Set the pins to inputs
    TRISCbits.TRISC4 = 1;
    TRISCbits.TRISC5 = 1;
    // Write 0 to the data pin output register so that it operates in OD mode
    LATCbits.LATC4 = 0;
    LATCbits.LATC5 = 0;
    // Enable global interrupts
    INT2CON0bits.GIE = 1;
}
*/


/**
 * @brief
 * Initialize the level shifter communication.
 * This is used to communicate between the PIC and the SAM.
*/
void int0_init(void)
{
    // Disable global interrupts.
    INTCON0bits.GIE = 0;
    // INT0 triggers on rising edge.
    INTCON0bits.INT0EDG = 1;
    // Reset INT0 flag.
    PIR1bits.INT0IF = 0;
    // Enable INT0 interrupt.
    PIE1bits.INT0IE = 1;
    // Set the PPS register to use RC4.
    INT0PPSbits.PORT = 0b010;
    INT0PPSbits.PIN = 0b100;
    // Clear the analog function for the clock and data pin respectively.
    ANSELCbits.ANSELC4 = 0;
    ANSELCbits.ANSELC5 = 0;
    // Set the pins to be inputs.
    TRISCbits.TRISC4 = 1;
    TRISCbits.TRISC5 = 1;
    // Write 0 to the data pin output register so that it operates in OD mode.
    LATCbits.LATC4 = 0;
    LATCbits.LATC5 = 0;
    // Enable global interrupts.
    INTCON0bits.GIE = 1;
}
/**
 * @brief
 * Initialize the timer0 module.
 * This is used for error correction during a transmitted frame,
 * if for some reason we do not fire an interrupt on one of the
 * falling edge, the data gets corrupted. Reset the communication
 * iterator (c) after a period of communication inactivity.
 */
void tmr0_init(void)
{
    // Disable global interrupts.
    INTCON0bits.GIE = 0;
    // Set timer0 to be an 8-bit timer.
    T0CON0bits.MD16 = 0;
    // Set the output post-scaler to be 1:16.
    T0CON0bits.OUTPS = 0b1111;
    // Set the clock source to be the internal 500kHz oscillator.
    T0CON1bits.CS = 0b101;
    // Set the pre-scaler to be 1:16.
    T0CON1bits.CKPS = 0b100;
    // The timer must count to 255 before an interrupt is generated.
    // 500,000 / 16 / 255 = 122.549Hz
    TMR0H = 255;
    // Set the starting position for the timer.
    TMR0L = 0;
    // Reset timer0 interrupt.
    PIR3bits.TMR0IF = 0;
    // Enable the timer0 interrupt.
    PIE3bits.TMR0IE = 1;
    // Enable timer0.
    T0CON0bits.EN = 1;
    // Enable global interrupts.
    INTCON0bits.GIE = 1;
}

/**
 * @brief
 * This interrupt handler handles the communication between the PIC
 * microcontroller and the master. A custom protocol inspired by I2C is used,
 * sending 25 bits total (1 SOF bit, 6 address bits, 1 R/W bit, 16 data bits, 1 stop bit)
 */
void __interrupt(irq(INT0)) INT0_ISR(void)
{
    // If c == 0, a communication is not already in progress. We should receive an SOF bit.
    if (c == 0)
    {
        // Reset the reg_adr variable.
        reg_adr = 0;
        // Reset the reg_val variable.
        reg_val = 0;
        // Not an SOF bit!
        if (PORTCbits.RC5 == 1)
        {
            // The SAM was detected to be in a reset. This should have been the start of frame packet,
            // which must be logic '0' on the data line. Since this is not the case, then we need to
            // cut power to the motor daughter card immediately. Also, reset the state of all the
            // other registers.
            for (uint8_t i = 0; i <= 0x14; i++) registers[i] = 0;
            // Since this was not a valid communication, reset the counter (rolls over to 0 later).
            c = 255;
        }
    }
    // This section handles reading the register address to read/write to.
    else if (c < 8)
    {
        // Shift in the register address (LSB first).
        reg_adr |= (uint8_t)((PORTCbits.RC5) << (c - 1));
    }
    // This section handles either:
    // - Writing data from the register specified by the master to the bus;
    // - Reading the data from the master and storing it in the register contents.
    else if (c < 24)
    {
        if (reg_adr & (1 << 6))
        {
            // Master wants to read the value.
            // Write to the TRIS register to control the pin in OD mode.
            TRISCbits.TRISC5 = registers[reg_adr & 0x3F] & (1 << (c - 8)) ? 1 : 0;
        }
        else
        {
            // Master wants to write the value.
            // Set the data pin as an input.
            TRISCbits.TRISC5 = 1;

            // Read the value that the master is sending.
            reg_val |= (uint16_t)((PORTCbits.RC5) << (c - 8));
        }
    }
    // This section executes when the transaction finishes
    // (all 24 bits have been sent / received).
    else if (c == 24)
    {
        // Reset the counter (rolls over to 0 later).
        c = 255;
        // Master wanted to write the value, store into the register once
        // the communication completed successfully.
        if (!(reg_adr & (1 << 6))) registers[reg_adr & 0x3F] = reg_val;
        // Release the line (SAM will pull this line low).
        TRISCbits.TRISC5 = 1;
    }
    // Increment the counter.
    c++;
    // Reset the TMR0 counter so that the communication failure interrupt
    // does not trigger.
    TMR0L = 0;
    // Reset INT0 flag.
    PIR1bits.INT0IF = 0;
}

void __interrupt(irq(TMR0)) TMR0_ISR(void)
{
    // Reset the communication iterator in case of a sync-loss
    // (device is waiting for a bit that the transmitter already sent).
    c = 0;
    // Set the data pin as an input.
    TRISCbits.TRISC5 = 1;
    // Reset timer0 interrupt.
    PIR3bits.TMR0IF = 0;
}