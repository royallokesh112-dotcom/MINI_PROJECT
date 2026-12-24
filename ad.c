//ad.c
/*#include "types.h"
#include <LPC21xx.h>
#include "ADC_defines.h"
#include "delay.h"
void Init_ADC(void)
{
        //cfg pins p0.27 to p0.30
        //for SIN0-AIN1 pin functions
        PINSEL1&=~(0XFF<<(27-16)*2);
    PINSEL1|=AIN0_FUNC|AIN1_FUNC|AIN2_FUNC|AIN3_FUNC;
        //PINSEL1|=(1<<24);
        //cfg ADCR
        ADCR|=((1<<PDN_BIT)|(CLKDIV_VAL<<CLKDIV_BITS));
}
void Read_ADC(u8 chNo,u16*dval,f32*eAR)
{
        //clear any pre channel selection
        ADCR&=0xffffff00;       //4 channels
        //update on req channel selection
        //start sample for adc conversion
        ADCR|=(1<<ADC_CONV_START_BIT)|(1<<chNo);
        //wait for conv time
        delay_us(3);
        //check status of conv
        while(((ADDR>>DONE_BIT)&1)==0);
        //stop smapling &conv
        ADCR&=~(1<<ADC_CONV_START_BIT);
        //read extract digital data
        *dval=((ADDR>>DIGITAL_DATA_BITS)&1023);
        //represent in equvivalent voltage level
        *eAR=(((*dval)*3.3)/1023);
} */
#include <LPC21xx.h>
#include "types.h"
#include "ADC_defines.h"

void Init_ADC(void)
{
    // Configure P0.28 as AD0.1
    PINSEL1 &= ~(3U << 24);
    PINSEL1 |=  (1U << 24);

    // Configure ADC control register
    ADCR = 0;

    ADCR |= (1U << PDN_BIT);

    ADCR |= (CLKDIV_VAL << CLKDIV_BITS);
}

void Read_ADC(u8 chNo, u16 *dval, f32 *eAR)
{
    // Select ADC channel and configure ADC
    ADCR &= ~0xFF;

    ADCR |= (1U << chNo);

    // Start conversion immediately
    ADCR &= ~(7U << ADC_CONV_START_BIT);
    ADCR |= (1U << ADC_CONV_START_BIT);

    // Wait until conversion completes
    while(((ADDR >> DONE_BIT) & 1U) == 0);

    // Stop conversion
    ADCR &= ~(7U << ADC_CONV_START_BIT);

    // Read digital value
    *dval = (ADDR >> DIGITAL_DATA_BITS) & ADC_MAX_VALUE;

    // Convert digital value into voltage
    *eAR = ((*dval * ADC_REF_VOLTAGE) / ADC_MAX_VALUE);
}
