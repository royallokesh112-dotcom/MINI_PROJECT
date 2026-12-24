#include <LPC21xx.h>
#include "ad.h"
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
