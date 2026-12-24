//adc_defines.h

/*#define FOSC 12000000
#define CCLK (FOSC*5)
#define PCLK (CCLK/4)
#define ADC_CLK 3000000

//defines for ADCR sfr
#define CLKDIV_BITS        8//8-15
#define PDN_BIT            21
#define ADC_CONV_START_BIT 24
#define CLKDIV_VAL ((PCLK/ADC_CLK)-1)

//defines for ADDR sfr
#define DIGITAL_DATA_BITS  6 //6-15
#define DONE_BIT           31

#define AIN0_FUNC 0x00400000
#define AIN1_FUNC 0x01000000
#define AIN2_FUNC 0x04000000
#define AIN3_FUNC 0x10000000
*/
#define FIXED_RES 10000
#define TH_RES 30000

#ifndef ADC_DEFINES_H
#define ADC_DEFINES_H

#define ADC_PCLK        15000000
#define ADC_CLK         3000000

#define CLKDIV_VAL      ((ADC_PCLK / ADC_CLK) - 1)
#define CLKDIV_BITS     8

#define PDN_BIT         21
#define ADC_CONV_START_BIT  24
#define DONE_BIT        31
#define DIGITAL_DATA_BITS  6

#define ADC_MAX_VALUE   1023
#define ADC_REF_VOLTAGE 3.3F

#define AIN0_FUNC       (1U << 0)   // P0.27
#define AIN1_FUNC       (1U << 2)   // P0.28
#define AIN2_FUNC       (1U << 4)   // P0.29
#define AIN3_FUNC       (1U << 6)   // P0.30

#define ADC_CH0         0
#define ADC_CH1         1
#define ADC_CH2         2
#define ADC_CH3         3

#endif
