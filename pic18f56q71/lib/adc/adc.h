#ifndef ADC_H
#define ADC_H

#include <xc.h>

#include "robot/robot.h"

/* Rev D */
#define ADC_CHANNEL_M_BST_TEMP_L    0
#define ADC_CHANNEL_M_ISENSE        1
#define ADC_CHANNEL_M_BST_FB        2
#define ADC_CHANNEL_M_TEMP_SW       3
#define ADC_CHANNEL_CSCOUT          4
/* Rev C */
/*
#define ADC_CHANNEL_M_BST_CSOUT 0
#define ADC_CHANNEL_M_CSOUT     1
#define ADC_CHANNEL_M_FB        2
#define ADC_CHANNEL_ISENSE_LSW  3
#define ADC_CHANNEL_M_TEMP      4
*/
extern volatile uint8_t channel_sel[5];

extern volatile uint16_t adc_data[5];

void adc_init(void);

uint16_t adc_read(uint8_t channel);

void dma1_init(uint8_t priority);

void dma2_init(uint8_t priority);

#endif