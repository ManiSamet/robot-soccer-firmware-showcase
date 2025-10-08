/**
 * @file            spi.c
 * @brief           Source code for all SPI related functions
 */

/************************************************************************
 * Copyright (c) 2023 Bandits-FC SFURS                                  *
 *                                                                      *
 * Permission is hereby granted, free of charge, to any person          *
 * obtaining a copy of this software and associated documentation       *
 * files (the "Software"), to deal in the Software without restriction, *
 * including without limitation the rights to use, copy, modify, merge, *
 * publish, distribute, sublicense, and/or sell copies of the Software, *
 * and to permit persons to whom the Software is furnished to do so,    *
 * subject to the following conditions:                                 *
 *                                                                      *
 * The above copyright notice and this permission notice shall be       *
 * included in all copies or substantial portions of the Software.      *
 *                                                                      *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,      *
 * EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES      *
 * OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE                 *
 * AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT      *
 * HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY,         *
 * WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING         *
 * FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR        *
 * OTHER DEALINGS IN THE SOFTWARE.                                      *
 *                                                                      *
 * This file is part of library_name.                                   *
 *                                                                      *
 * Author:          Bandits-FC SFURS <sfurs@sfu.ca>                     *
 ************************************************************************/

 #include "spi.h"
 #include "pio.h"
 #include "common.h"
 #include "delay.h"
 
 volatile uint8_t spi_rx_byte = 0;  // or u can use a ring buffer if u want more data
 
 /// @brief configures the SPI
 /// @param spi_n is the SPI chosen
 /// @param bitrate is the rate of the bits being sent
 /// @param spi_mode 
 void spi_conf(Spi *spi_n, uint32_t bitrate, uint8_t spi_mode)
 {
         /* enable the spi clock through the pmc controller*/
     if (spi_n == SPI0 && !(PMC->PMC_PCER0 & PMC_PCER0_PID21)) PMC->PMC_PCER0 |= PMC_PCER0_PID21;
     else if (spi_n == SPI1 && !(PMC->PMC_PCER1 & PMC_PCER1_PID42)) PMC->PMC_PCER1 |= PMC_PCER1_PID42;
         /**
          * good practice to reset everything so that we know what is being changed 
          * also some registers need to be written to, even if we just want to use the default values 
          * spi_n->SPI_CR = 0; 
          */
     spi_n->SPI_CR = 0;
     spi_n->SPI_MR = 0;
     spi_n->SPI_CSR[0] = 0;
     spi_n->SPI_CSR[1] = 0;
     spi_n->SPI_CSR[2] = 0;
     spi_n->SPI_CSR[3] = 0;

    /* disable all the interrupts */
    spi_n->SPI_IDR = 0xff;

    // // enable interrupt in SPI peripheral
    // spi_n->SPI_IER = SPI_IER_RDRF;
    // if (spi_n == SPI0) {
    //     NVIC_EnableIRQ(SPI0_IRQn);
    // }



    // // enable interrupt in SPI peripheral
    // spi_n->SPI_IER = SPI_IER_RDRF;
    // if (spi_n == SPI0) {
    //     NVIC_EnableIRQ(SPI0_IRQn);
    // }


        /* disable the SPI, and hardware reset it */
    spi_n->SPI_CR = SPI_CR_SWRST;
    spi_n->SPI_CR = SPI_CR_SPIDIS;
    while(spi_n->SPI_SR & SPI_SR_SPIENS);
    spi_n->SPI_CR = SPI_CR_SWRST;
    spi_n->SPI_CR = SPI_CR_SPIDIS;
    while(spi_n->SPI_SR & SPI_SR_SPIENS);
        /* set the spi to master mode, disable mode fault protection */
    spi_n->SPI_MR |= (SPI_MR_MSTR | SPI_MR_MODFDIS);
         /* use the NPCS0 pin as the SS signal for the SPI */
     spi_n->SPI_MR |= SPI_MR_WDRBT;
    spi_n->SPI_MR &= (~SPI_MR_PCS_Msk); 
    spi_n->SPI_MR |= SPI_MR_PCS(1); 
         /* check to see if the programmer used the proper library definitions */
         /* SPI modes should be 0-3, all are valid values */
     if (spi_mode > 3) return;
         /* set the spi mode */

        // spi_n->SPI_CSR[0] = SPI_CSR_NCPHA | (48<<8);

    spi_n->SPI_CSR[1] |= (spi_mode & 3);
    /* configure the SPI to only transfer 8 bits per transfer */
    spi_n->SPI_CSR[1] |= SPI_CSR_BITS_8_BIT;
    //set cpol = 0, ncpah = 1
    //change this
    spi_n->SPI_CSR[1] &= (~SPI_CSR_CPOL | SPI_CSR_NCPHA);

         /** 
          * set the bit rate for the SPI transfer 
          * at 150MHz P_CLK, max bitrate is 150Mhz, min bitrate = 588kHz 
          * do not allow bitrate = 0 
          */
     if (bitrate == 0) bitrate = 1;
     
     uint8_t csr_val = ((F_PCLK / bitrate));

     if (csr_val == 0) csr_val = 1;
         /* update all the clocks just in case */
         
     spi_n->SPI_CSR[0] |= csr_val << 8;
     spi_n->SPI_CSR[1] |= csr_val << 8;
     spi_n->SPI_CSR[2] |= csr_val << 8;
     spi_n->SPI_CSR[3] |= csr_val << 8;
     
     if (spi_n == SPI0)
     {
         /**
          * sclk on pd22 (default)
          * gpio_conf(PIOD, PIO_PD22, PIO_DISABLE);
          * gpio_set_alt(PIOD, PIO_PD22, PIO_ALTB);
          * configure the mosi pin to do spi
          * mosi on pd21 (default)
          * gpio_conf(PIOD, PIO_PD21, PIO_DISABLE);
          * gpio_set_alt(PIOD, PIO_PD21, PIO_ALTB);
          * configure the miso pin to do spi
          * miso on pd20 (default)
          * gpio_conf(PIOD, PIO_PD20, PIO_DISABLE);
          * gpio_set_alt(PIOD, PIO_PD20, PIO_ALTB);
         */
           pio_init(BASESTATION_RF_MISO, PIO_DISABLE);
           pio_set_alt(BASESTATION_RF_MISO, PIO_ALTB);
 
           pio_init(BASESTATION_RF_MOSI, PIO_DISABLE);
           pio_set_alt(BASESTATION_RF_MOSI, PIO_ALTB);
 
           pio_init(BASESTATION_RF_SCLK, PIO_DISABLE);
           pio_set_alt(BASESTATION_RF_SCLK, PIO_ALTB);
         
           // For DEV board and motherboard NPCS pins are active low, so we set them low as an initialization, in Data sheet pin PD25 has peripheral B as the SPI NPCS 
           pio_init(BASESTATION_RF_NCS, PIO_DISABLE);
           pio_set_alt(BASESTATION_RF_NCS, PIO_ALTB);
         // For motherboard the NPCS pin is PA31, with peripheral A as its SPI NPCS pins, these are also active low, needs to be changed in common.h
         //   // Page 37 of at atsame70q21 data sheet
        //    pio_init(BASESTATION_RF_NCS, PIO_DISABLE);
        //    pio_set_alt(BASESTATION_RF_NCS, PIO_ALTA);
     }
     if (spi_n == SPI1)
     {
         // TODO: fill this in
     }
         
         /* wait for the state to be reflected in the status register */
    // volatile uint16_t dummy;
    // dummy = spi_n->SPI_RDR;
    spi_n->SPI_CR = SPI_CR_SPIEN;
     while(!(spi_n->SPI_SR & SPI_SR_SPIENS));
 }
 
 /// @brief sends byte to transmit data buffer
 /// @param spi_n is the SPI chosen
 /// @param data is a 16 bit number
 /// @param last_transfer set to 1 if this is the last transfer in a sequence
 void spi_send_byte(Spi *spi_n, uint8_t data, uint8_t last_transfer)
 {
     /* Peripheral Chip Select pin, the value passed to this is determines by which NPCS pin is being used. 
      *The table for this register is on page 38 of the atsame70q21 data sheet. 
      *For the Dev board is set to 1, for pin PD25
      *Needs to be set to 1 for motherboard code, pin PA31 is motherboard NPCS pin, these pins are changed in common.h */
    // while(!(spi_n->SPI_SR & SPI_SR_TDRE)){};
    while (!(SPI0->SPI_SR & SPI_SR_TDRE));
    spi_n->SPI_TDR = SPI_TDR_TD(data);


    /* wait until the transfer is complete */
    while(!(spi_n->SPI_SR & SPI_SR_RDRF)){};
    while(!(spi_n->SPI_SR & SPI_SR_TXEMPTY)){};

     /**
      *wait until the previous byte in SPI_TDR has been transferred to the shift register 
      *goes high when it is empty 
      */
         /**
          * it can hold a 16 bit number 
          * make sure to select device 0 when writing
          */
 }
 
 /// @brief checks to see if there is availability to send data
 /// @param spi_n is the SPI chosen
 /// @return the status register
 uint8_t spi_available(Spi *spi_n)
 {
    return (spi_n->SPI_SR & SPI_SR_RDRF);
 }
 
 
 // This function is private. User should use spi_transfer_byte() for all function calls.
 // See reasoning below.

 /// @brief initializes dummy to SPI_RDR
 /// @param spi_n is the SPI chosen 
 /// @return receive data register
// static uint16_t spi_read_byte(Spi *spi_n)
//  {
//      /* Wait for receive data register full flag */
//     //while (!spi_available(spi_n));
//     while (!(SPI0->SPI_SR & SPI_SR_RDRF));
//     volatile uint8_t dummy = SPI0->SPI_RDR & SPI_RDR_RD_Msk;

//     return dummy;
//  }
 
 /* The function spi_transfer_byte() should be the only function the user calls to
  * transfer data, since: "Data cannot be loaded in SPI_RDR without transmitting
  * data. If there is no data to transmit, dummy data can be used (SPI_TDR filled
  * with ones)".
 */

 uint8_t spi_get_status(Spi *spi_n)
{
    return spi_n->SPI_SR;  // Returns the entire status register
}
 
 /// @brief user calls to Transfer data
 /// @param spi_n is the SPI chosen 
 /// @param data is the data to be transferred
 /// @return dummy from spi_read_byte(Spi *spi_n)
 uint16_t spi_transfer_byte(Spi *spi_n, uint8_t data)
 {
    while (!(SPI0->SPI_SR & SPI_SR_TDRE));
    spi_n->SPI_TDR = SPI_TDR_TD(data);
    while (!(SPI0->SPI_SR & SPI_SR_RDRF));
    uint8_t dummy = SPI0->SPI_RDR & SPI_RDR_RD_Msk;

    return dummy;
 }

 void SPI0_Handler(void)
{
    uint16_t raw = SPI0->SPI_RDR;
    spi_rx_byte = raw & SPI_RDR_RD_Msk;
}