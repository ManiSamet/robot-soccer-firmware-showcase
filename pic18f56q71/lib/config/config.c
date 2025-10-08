#include "config.h"

// CONFIG1
#pragma config FEXTOSC = OFF // External Oscillator mode selection 
#pragma config RSTOSC = 110 // Reset default value for COSC

// CONFIG2
#pragma config CLKOUTEN = OFF // Clock out enablebit->CLKOUT is enabled
#pragma config PR1WAY = ON // PRLCOKED One-way set enable bit->PRLOCK bit can be cleared and set only once
//#pragma config BBENN = OFF // Boot Block enable pin-> Boot block is enabled
#pragma config CSWEN = ON // Clock switch enable pin-> Writing to NOSC and NDIV is allowed
#pragma config FCMEN = ON // Fail-safe Clock Monitor Enable bit-> Fail-Safe Clock Monitor enabled
#pragma config FCMENP = ON // Fail-Safe Clock Monitor Enable- Primary XTAL Enable pin-> is enabled, the timer will flag the FSCMP bit and OSSFIF interrupt on EXTOSC failure
#pragma config FCMENS = ON // Fail-Safe Clock Monitor Enable, Secondary XTAL Enable pin-> enabled, the time will flag the FSCMS bit and OSFIF interrupt on SOSC failure

// CONFIG3
#pragma config MCLRE = EXTMCLR // MCLR Enable bit-> IF LVP = 0, RE3 pin function is port-defined; If LVP = 1, RE3 pin function is MCLR
#pragma config PWRTS = PWRT_OFF // Power-up timer selection bits-> PWRT is disabled
#pragma config MVECEN = ON // Multi-vector enable bit-> Vector table is used for interrupts
#pragma config IVT1WAY = ON // IVTLOCK bit one-way set enable bit-> IVTLOCK bit can be cleared and set only once
#pragma config LPBOREN = OFF // Low Power BOR enable bit-> Low-POwer Brown-out Reset is enabled
#pragma config BOREN = SBORDIS // Brown-out Reset Enable bits-> Brown-out Reset enabled, the SBOREN bit is ignored

// CONFIG4
#pragma config BORV = VBOR_1P9 // Brown-out Reset voltage is set to 1.90V
#pragma config ZCD = OFF // ZCD Disable bit-> ZCD akways enabled, PMDx[ZCDMD] bit is ignored
#pragma config PPS1WAY = ON // PPSLOCKED One-Way Set Enable bit-> The PPSLOCKED bit can only be set once after an unlocking sequence is executed; once PPSLOCK is set, all future changes to PPS registers are prevented
#pragma config STVREN = ON // Stack Overflow/Underflow Reset Enable-> Stack OVerflow or Underflow will cause a reset
#pragma config LVP = ON // Low-VOltage Programming Enable-> Low-Voltage Programming enabled. MCLR/VPP pin function is MCLR. The MCLRE Configuration bit is ignored.
#pragma config DEBUG = OFF // Debugger Enable bit-> Background debugger enabled
#pragma config XINST = OFF // Extended Instruction Set Enable bit -> Extended Instruction Set and Indexed Addressing mode enabled

// CONFIG5
#pragma config WDTCPS = WDTCPS_31 // WDT period selecting bits-> Divided ratio of 1:65536, software control of WDTPS
#pragma config WDTE = OFF // WDT Operating Mode->WDT disabled; the SEN bit in WDTCON0 is ignored

// CONFIG6
#pragma config WDTCWS = WDTCWS_7 // WDT Window Select-> window always open (100%); software control; 
#pragma config WDTCCS = SC // WDT Input Clock Selector->Software Control

// CONFIG7
#pragma config BBSIZE = BBSIZE_512 // Boot Block Size Selection-> Boot Block size is 512 words, bits can only be changed when BBEN = 1
//#pragma config BBEN = OFF-REV C
// #pragma config SAFEN = OFF-REV C
// #pragma config DEBUG = OFF-REV C

// CONFIG8 
#pragma config SAFSZ = 0xFE // Storage Area Flash (SAF) block selection-> SAF block size is 128 words; Bulk-erase; Self write, dependent on WRTSAF(This Is size of REV C, do we want it fully allocated?)

// CONFIG 9 only applicable is BBEN = OFF, and SAFSZ not equal 0xFF
// CONFIG9
#pragma config WRTB = OFF // Boot Block Write Protection-> Boot Block is write protected
#pragma config WRTC = OFF // Configuration Register Write Protection-> Configuration registres are write protected
#pragma config WRTD = OFF // Data EEPROM Write Protection-> Data EEPROM is write protected
#pragma config WRTSAF = OFF // Storage Area Flash (SAF) write protection-> SAF is write protected
#pragma config WRTAPP = OFF // Application Block Write Protection->Application block is write-protected

// CONFIG10
#pragma config CPD = OFF // User Data EEPROM Code Protection-> User Data EEPROM code protection is enabled

// CONFIG11
#pragma config CP = OFF // User Program Flash Memory Code Proection-> User Program Flash Memory code protection is enabled

// CONFIG9
//#pragma config CP = OFF-REV C

void __interrupt(irq(default)) default_handler(void)
{
    // Do nothing here.
}
