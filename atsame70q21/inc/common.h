#define DEBUG_MODE 1
#define BASESTATION 1


// TODO: There are other defines in rf.h, try them since these pin don't seem to work
// pins have different names on the top and bottom silkscreens of the basestation board, bottom ones are authoritative
// basestation SPI defines

 #if BASESTATION == 1
// /* DEV board pins*/
#define BASESTATION_RF_MOSI (pio_t){ PIOD, PIO_PD21}
#define BASESTATION_RF_MISO (pio_t){ PIOD, PIO_PD20}
#define BASESTATION_RF_SCLK (pio_t){ PIOD, PIO_PD22}
#define BASESTATION_RF_NCS  (pio_t){ PIOD, PIO_PD25}
// #define BASESTATION_RF_BUSY (pio_t){ PIOC, PIO_PC19}
#define BASESTATION_RF_D0 (pio_t){ PIOD, PIO_PD11} 
#define BASESTATION_RF_DIO1 (pio_t){ PIOA, PIO_PA19}
#define BASESTATION_RF_EN (pio_t){ PIOC, PIO_PC19}
#define BASESTATION_RF_RESET (pio_t){ PIOD, PIO_PD26} //Reset pin

#else
/*Motherboard */
#define BASESTATION_RF_MOSI (pio_t){PIOD, PIO_PD21}
#define BASESTATION_RF_MISO (pio_t){PIOD, PIO_PD20}
#define BASESTATION_RF_SCLK (pio_t){PIOD, PIO_PD22}
#define BASESTATION_RF_NCS  (pio_t){PIOA, PIO_PA31}
#define BASESTATION_RF_BUSY (pio_t){ PIOD, PIO_PD30}
#define BASESTATION_RF_RESET (pio_t){ PIOA, PIO_PA17}
#define RF_PWR_LVL_EN (pio_t){PIOA, PIO_PA22}

#endif
