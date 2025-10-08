#include "adc.h"

// Note that ADC_CHANNEL_M_FB is stored in channel_sel[1],
// however ADC_CHANNEL_M_FB = 2. This is because the DMA
// controllers update both ADPCH and obtain the value of
// ADRES after each conversion. The value stored in ADRES 
// actually corresponds to the result from the previous
// channel, however we want to update the ADC to select
// the next channel.
volatile uint8_t channel_sel[5] =
{
    0b010000,    // RC0 = M_CSOUT
    0b010011,    // RC3 = M_FB
    0b010110,    // RC6 = ISENSE_LSW
    0b010111,    // RC7 = MTEMP
    0b001101     // RB5 = M_BST_CSOUT
};

// The DMA transfers the raw ADC data from each conversion into
// this array. Then, the PIC transfers this data to the appropriate
// register[] when a transfer is not taking place. This "double buffer"
// prevents old data from being partially read from the communication
// registers during a transfer, updated mid-transfer, and the new data
// bring partially read out during the remainder of the transfer, which
// would result in corrupted data.
volatile uint16_t adc_data[5] = { 0 };


// Initialize the ADC module (one ADC instance converts on all 5 channels, and
// samples each channel sequentially. When the final channel is reached, the
// channel selector loops back to the first channel for the next conversion).
/* REV D */
void adc_init(void)
{
    // Initialize all I/O pins to inputs and set the pin functionality to analog.
    // M_BST_FB 
    // Initializes RA0 and RA1

    // M_BST_TEMP_L
    TRISFbits.TRISF5 = 1;
    ANSELFbits.ANSELF5 = 1;
    // M_BST_TEMP_SW
    TRISEbits.TRISE0 = 1;
    ANSELEbits.ANSELE0 = 1;
    // M_BST_ISENSE
    TRISFbits.TRISF3 = 1;
    ANSELFbits.ANSELF3 = 1;
    // M_CSOUT
    TRISCbits.TRISC2 = 1;
    ANSELCbits.ANSELC2 = 1;
    // Enable the ADC.
    ADCON0bits.ON = 1;
    // Select right-justified data.
    ADCON0bits.FM = 1;
    // ADC operates continuously.
    ADCON0bits.CONT = 0;
    // Set the ADC clock divider, ADCLK = FOSC / (2 * (value + 1))
    // FOSC / 32 is the minimum divisor possible at 64MHz.
    ADCLK = 15;
    // Select 4.096V for FVR Buffer 1 (ADC).
    FVRCONbits.ADFVR = 0b11;
    // Enable the FVR module.
    FVRCONbits.EN = 1;
    // Ensure the ADC positive and negative references are set up as follows:
    // NREF -> AVSS;
    // PREF -> FVR Module.
    ADREF = 3;
    // Initially connect the ADC to analog ground.
    ADPCH = 0b111011;
    // Ensure pre-charging of the sample & hold capacitor is disabled.
    ADPRE = 0;
    // Allow for some acquisition time (10 clocks of FOSC).
    ADACQ = 10;
    // Give the DMA higher priority to the bus than the CPU.
    dma1_init(7);
    dma2_init(7);
    // Software write to ADPCH triggers next conversion.
    ADACT = 0b11001;
    // Start first conversion.
    ADCON0bits.GO = 1;
}
/* Rev C */
/* 
void adc_init(void)
{
    // Initialize all I/O pins to inputs and set the pin functionality to analog.
    // M_BST_CSOUT
    TRISBbits.TRISB5 = 1;
    ANSELBbits.ANSELB5 = 1;
    // M_CSOUT
    TRISCbits.TRISC0 = 1;
    ANSELCbits.ANSELC0 = 1;
    // M_FB
    TRISCbits.TRISC3 = 1;
    ANSELCbits.ANSELC3 = 1;
    // ISENSE_LSW
    TRISCbits.TRISC6 = 1;
    ANSELCbits.ANSELC6 = 1;
    // M_TEMP
    TRISCbits.TRISC7 = 1;
    ANSELCbits.ANSELC7 = 1;
    // Enable the ADC.
    ADCON0bits.ON = 1;
    // Select right-justified data.
    ADCON0bits.FM = 1;
    // ADC operates continuously.
    ADCON0bits.CONT = 0;
    // Set the ADC clock divider, ADCLK = FOSC / (2 * (value + 1))
    // FOSC / 32 is the minimum divisor possible at 64MHz.
    ADCLK = 15;
    // Select 4.096V for FVR Buffer 1 (ADC).
    FVRCONbits.ADFVR = 0b11;
    // Enable the FVR module.
    FVRCONbits.EN = 1;
    // Ensure the ADC positive and negative references are set up as follows:
    // NREF -> AVSS;
    // PREF -> FVR Module.
    ADREF = 3;
    // Initially connect the ADC to analog ground.
    ADPCH = 0b111011;
    // Ensure pre-charging of the sample & hold capacitor is disabled.
    ADPRE = 0;
    // Allow for some acquisition time (10 clocks of FOSC).
    ADACQ = 10;
    // Give the DMA higher priority to the bus than the CPU.
    dma1_init(7);
    dma2_init(7);
    // Software write to ADPCH triggers next conversion.
    ADACT = 0b11001;
    // Start first conversion.
    ADCON0bits.GO = 1;
}
*/
void dma1_init(uint8_t priority)
{
    // Select DMA1.
    DMASELECT = 0;
    // ADRESL is before ADRESH in memory. Start by
    // transferring ADRESL, then increment and
    // transfer ADRESH.
    DMAnSSA = (uint24_t)(&ADRESL);
    // Destination address.
    DMAnDSA = (uint16_t)(adc_data);
    // Increment the source pointer after each transfer,
    // increment the destination pointer after each transfer.
    DMAnCON1bits.SMODE = 0b01;
    DMAnCON1bits.DMODE = 0b01;
    // Source Message Size: 2.
    DMAnSSZ = 2;
    // Destination Message Size: 10.
    DMAnDSZ = 10;
    // Start Trigger: AD.
    DMAnSIRQ = 0x0A;
    // Abort Trigger: None.
    DMAnAIRQ = 0x00;
    
    INTCON0bits.GIE = 0;
    // This function is dependant on the PR1WAY CONFIG bit
	PRLOCK = 0x55;
	PRLOCK = 0xAA;
	PRLOCKbits.PRLOCKED = 0;
	DMA1PR = priority & 0b111;
	PRLOCK = 0x55;
	PRLOCK = 0xAA;
	PRLOCKbits.PRLOCKED = 1;
    INTCON0bits.GIE = 1;
    // Enable the DMA controller.
    DMAnCON0bits.SIRQEN = 1;
    DMAnCON0bits.EN = 1;
}

void dma2_init(uint8_t priority)
{
    // Select DMA2.
    DMASELECT = 1;
    // Iterate through each of the ADC channels used on the board
    // every time an ADC transfer is complete.
    DMAnSSA = (uint24_t)(&channel_sel[0]);
    // Destination address.
    DMAnDSA = (uint16_t)(&ADPCH);
    // Increment the source pointer after each transfer,
    // keep the destination pointer unchanged after each transfer.
    DMAnCON1bits.SMODE = 0b01;
    DMAnCON1bits.DMODE = 0b00;
    // Source Message Size: 5.
    DMAnSSZ = 5;
    // Destination Message Size: 1.
    DMAnDSZ = 1;
    // Start Trigger: AD.
    DMAnSIRQ = 0x0A;
    // Abort Trigger: None.
    DMAnAIRQ = 0x00;
    
    INTCON0bits.GIE = 0;
    // This function is dependant on the PR1WAY CONFIG bit
	PRLOCK = 0x55;
	PRLOCK = 0xAA;
	PRLOCKbits.PRLOCKED = 0;
	DMA2PR = priority & 0b111;
	PRLOCK = 0x55;
	PRLOCK = 0xAA;
	PRLOCKbits.PRLOCKED = 1;
    INTCON0bits.GIE = 1;
    // Enable the DMA controller.
    DMAnCON0bits.SIRQEN = 1;
    DMAnCON0bits.EN = 1;
}