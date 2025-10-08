#include <xc.h>    

#include <stdint.h>
#include <stdbool.h>

#include "i2c_host.h"

/**
 * @brief
 * Initializes the I2C Module in Host Mode
 * I/O is configured separately
 */
void I2C_initHost(void)
{
    //Enable 7-bit Host Mode
    I2C1CON0 = 0x00;
    I2C1CON0bits.MODE = 0b100;

    //Set ACKCNT to NACK when I2C1CNT = 0 during Receive
    I2C1CON1bits.ACKCNT = 0;
    
    //Default Settings - Auto-Load OFF, Address Buffers ON, 300ns Hold Time, 8 CLKs for BUSFREE
    I2C1CON2 = 0x00;
    
    //Default Settings - Standard Mode, ACNT = bits[7:0]
    I2C1CON3 = 0x00;
    
    //Disable Interrupts
    I2C1PIE = 0x00;
    
    //Clear all Interrupt Flags
    I2C1PIR = 0x00;
    
    //Clear error flags
    I2C1ERR = 0x00;
    
    //Select HFINTOSC as a clock source
    I2C1CLK = 0b00010;
    
    I2C1CON3bits.FME = 1;
    //~100kHz Clock from a 4 MHz oscillator
    I2C1BAUD = 9;
    
    //BTO is configured separately
    I2C1BTO = 0x00;
    
    //Enable I2C Module
    I2C1CON0bits.EN = 1;
}

/**
 * @brief
 * Initialize the bus timeout feature
 * Reset - enables whether the I2C module should reset on a timeout
 * Prescale - enables a 32x clock divider for the timeout
 * Timeout - the number of clock cycles before a timeout. Must be less than 64
 * Clock - Select the clock source used
 * @todo Fixme: Could cause the problem
 */
void I2C_initBTO(bool reset, bool prescale, uint8_t timeout, I2C_BTO_Clock clock)
{
    I2C1BTO = (reset << 7) | (prescale << 6) | (0x3F & timeout);
    I2C1BTOC = clock;
}

/**
 * @brief
 * Initializes the I/O pins for I2C
 */
void I2C_initPins(void)
{
    //RC3 - SCL
    //RC4 - SDA
    
    //Disable Analog Inputs
    ANSELBbits.ANSELB4 = 0;
    ANSELBbits.ANSELB5 = 0;
    
    //Configure as Open-Drain
    ODCONBbits.ODCB4 = 1;
    ODCONBbits.ODCB5 = 1;
    
    //FIXME: Could Cause the issue
    TRISBbits.TRISB4 = 0; // Set as outputs
    TRISBbits.TRISB5 = 0; 
    
  //  INTCON0bits.GIE = 0;        // Suspend interrupts, All interrupts must be disabled before starting sequence
 //   PPSLOCK = 0x55;             // Required Sequence
  //  PPSLOCK = 0xAA;             // Required Sequence
   // PPSLOCKbits.PPSLOCKED = 0;  // Clear PPSLOCKED bit and unlock
   // INTCON0bits.GIE = 1;        // Restore interrupts
    //Set PPS Inputs
    I2C1SCLPPS = 0b001100; //RB4
    I2C1SDAPPS = 0b001101; //RB5
    
    //Set PPS Outputs as RB4 and RB5
    RB4PPS = 0x20;
    RB5PPS = 0x21;

    //Shmitt Trigger Inputs
    //FIXME: Could Cause the issue
    INLVLBbits.INLVLB4 = 1;
    INLVLBbits.INLVLB5 = 1;
    
    //Standard Slew Rate
    SLRCONBbits.SLRB4 = 0;
    SLRCONBbits.SLRB5 = 0;    

    
    //Enable Internal Pullup resistors
#ifdef USE_INTERNAL_PULLUPS
    
    //10x Normal Pullup Strength
    RC3I2Cbits.PU = 0b10;
    RC4I2Cbits.PU = 0b10;
#endif
}

/**
 * @brief
 * Attempts to send 1 byte of DATA to a device at ADDR
 * Returns true if successful, or false if an error occurred
 */
bool I2C_sendByte(uint8_t addr, uint8_t data)
{
    return I2C_sendBytes(addr, &data, 1);
}

/**
 * @brief
 * Attempts to read 1 byte of DATA from a device at ADDR
 * Returns true if successful, or false if an error occurred
 */
bool I2C_readByte(uint8_t addr, uint8_t* data)
{
    return I2C_readBytes(addr, data, 1);
}


/**
 * @brief
 * Addresses a device at ADDR and reads 1 byte. Returns 0x00 if an error occurs
 */
uint8_t I2C_readByteNoWarn(uint8_t addr)
{
    uint8_t data = 0x00;
    I2C_readBytes(addr, &data, 1);
    return data;
}

/**
 * @brief
 * Attempts to send 1 byte of data REGADDR to the device at ADDR, then restarts and reads LEN bytes to READDATA
 * @return true if successful, or false if an error occurred
 */
bool I2C_registerWriteRead(uint8_t addr, uint8_t regAddr, uint8_t* readData, uint8_t len)
{    
    //Load Address
    I2C1ADB1 = (addr << 1);
    
    //Load Data Byte
    I2C1TXB = regAddr;
    
    //Set Data Length
    I2C1CNTL = 1;

    //Reset Status and Error
    I2C1STAT1 = 0x00;
    I2C1ERR = 0x00;
        
    //Set Restart Enable
    I2C1CON0bits.RSEN = 1;
    
    //Start Communication
    I2C1CON0bits.S = 1;
    
    uint8_t index = 0;
    
    //Wait for Start!
    while (I2C1CON0bits.S);
    
    //While in host mode...
    while (I2C1STAT0bits.MMA)
    {
        if (I2C1CON0bits.MDR)
        {
            if (I2C1STAT1bits.RXBF)
            {
                //Read Data
                readData[index] = I2C1RXB;
                index++;
            }
            else
            {
                //Set Read address
                I2C1ADB1 |= 0b1;
                
                //Set # of Bytes
                I2C1CNTL = len;

                //Start Communication
                I2C1CON0bits.S = 1;
                
                //Wait for Start!
                while (I2C1CON0bits.S);

                //Clear Restart Flag
                I2C1CON0bits.RSEN = 0;
                
            }
        }
        
    }
    
    if (I2C1STAT1bits.RXBF)
    {
        //Read last byte
        readData[index] = I2C1RXB;
        index++;
    }
    
    return (I2C1CNTL == 0);

}

/**
 * @brief
 * Attempts to send LEN bytes of DATA to a device at ADDR
 * @return true if successful, or false if an error occurred
 */
bool I2C_sendBytes(uint8_t addr, uint8_t* data, uint8_t len)
{
    //Load Address
    I2C1ADB1 = (addr << 1);
    
    //clearing bu8ffer
    // I2C1STAT1bits.CLRBF = 1;
    //Load 1st Byte
    I2C1TXB = data[0];
    
    //Set Data Length
    I2C1CNTL = len;
                
    //Send Start Condition
    I2C1CON0bits.S = 1;
    
    uint8_t index = 1;
    
   // Wait for Start!
    while (I2C1CON0bits.S); // Is one when Set by write to I2CxTXB or S bit, communication resumes with restart condition, MMA = 1, MDR = 1
   // Host Mode Active Status, is 1 when Host mode is active, Set when host state machine asserts a Start condition, page 734
    while (I2C1STAT0bits.MMA)
    {
        if (I2C1CON0bits.MDR) // Host state machine pauses until data are read/written (SCL is held low)
        {
            // Transmit Write Empty Status, is 1 when I2CxTxB is empty(cleared by writing to the I@cxTXB register)
            if (I2C1STAT1bits.TXBE)
            {
                if (index >= len)
                {
                    //Somehow we got here... probably a junk byte
                    I2C1TXB = 0x00;
                }
                else
                {
                    //Load next byte
                    I2C1TXB = data[index];
                    index++;
                }
            }
        }
    }
        
    return (I2C1CNTL == 0);
    // return 0;
}

/**
 * @brief
 * Attempts to read LEN bytes of DATA from the I2C with address ADDR
 * @return true if successful, or false if an error occurred
 */
bool I2C_readBytes(uint8_t addr, uint8_t* data, uint8_t len)
{
    //Load Address
    I2C1ADB1 = ((addr << 1) | 0b1);
    
    //Set Data Length
    I2C1CNTL = len;
        
    //Start Communication
    I2C1CON0bits.S = 1;
        
    uint8_t index = 0;
    
    //Wait for Start!
    while (I2C1CON0bits.S);
    
    //While in host mode...
    while (I2C1STAT0bits.MMA)
    {
        if (I2C1STAT1bits.RXBF)
        {
            //Read Data
            data[index] = I2C1RXB;
            index++;
        }
    }
    
    return (I2C1CNTL == 0);
}
