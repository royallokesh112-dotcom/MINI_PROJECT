/*============================================================================
 * File        : main.c
 * Project     : Adaptive Street Light Control
 * Description : Controls street lights based on RTC time boundaries
 *               and ambient light intensity using an LDR.
 *============================================================================*/

#include "header_files.h"
#include "header.h"

/*------------------------ Macro Definitions -------------------------------*/

#define ADC_FUNC         0X15400000  // ADC pin function configuration
#define ADC_ChanNo       1           // ADC channel selection
#define EXT_PIN          1           // External interrupt pin definition

/*------------------------ Global Variables --------------------------------*/

/* External interrupt event flag */
extern volatile u32 external_int;

/* Default street light operating time: 07:00 PM to 06:30 AM */
s32 op, start_hour = 19, end_hour = 6,
        start_min = 0, end_min = 30;

/*------------------------ Main Function -----------------------------------*/

int main(void)
{
    u16 dVAL;    // ADC digital conversion value
    f32 eAR;     // ADC equivalent analog voltage

    /* Configure four street light pins as output */
    IODIR1 |= 0xF << STREET_LIGHTS;

    /* Initialize LCD and allow stabilization */
    Initlcd();
    delay_ms(100);

    /* Initialize keypad matrix */
    Initkpm();

    /* Initialize ADC peripheral for LDR sensing */
    Init_ADC();

    /* Configure external interrupt for user interaction */
    set_external_interrup();

    /* Configure RTC interrupt */
    RTC_IntSet();

    /* Display project title on LCD */
    Strlcd("ADAPTIVE STREET");
    Cmdlcd(GOTO_LINE2_POS0);
    Strlcd("LIGHT CONTROL....");

    /* Display welcome message for two seconds */
    delay_s(2);

    /* Clear LCD before normal operation */
    Cmdlcd(CLEAR_LCD);

    /* Continuous execution of street light control system */
    while(1)
    {
        /* Check whether an external interrupt has occurred */
        if(external_int == 1)
        {
            /* Process user configuration menu */
            external_int_occur();

            /* Update RTC alarm with configured time */
            set_alarm();

            /* Clear external interrupt event flag */
            external_int = 0;
        }

        /* Check whether current RTC time is within
           the configured street light operating boundary */
        if(check_boundary())
        {
            /* Read ambient light intensity through ADC */
            Read_ADC(ADC_ChanNo, &dVAL, &eAR);

            /* Control street lights based on LDR resistance
               and update the LCD accordingly */
            Read_adc_time_lights(eAR);
        }
        else
        {
            /* Turn OFF all street lights outside
               the configured operating time boundary */
            IOCLR1 = 0xF << STREET_LIGHTS;
        }

        /* Continuously display current RTC time on LCD */
        display_time();
    }
}
