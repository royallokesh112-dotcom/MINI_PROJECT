#include "header_files.h"
#include "ADC_defines.h"
#include "header.h"

extern s32 start_hour, end_hour, start_min, end_min, alarm;

/**
 * @brief Controls street lights based on LDR resistance and time schedule.
 *
 * @param[in] eAR ADC-measured voltage in volts.
 *
 * @details Estimates LDR resistance using the voltage divider formula.
 *          Street lights are enabled only within the configured operating
 *          interval when the resistance exceeds the defined threshold.
 *          Updates the LCD with light status and estimated resistance.
 */
void Read_adc_time_lights(f32 eAR)
{
    u32 LDR_RES;

    /* Avoid division by zero at or above the supply voltage. */
    if (eAR >= 3.3F)
        LDR_RES = (f32)TH_RES + 1.0F;
    else
        LDR_RES = FIXED_RES * (eAR / (3.3F - eAR));

    /* Enable LDR-based control only within the operating interval. */
    if (check_boundary())
    {
        if (LDR_RES > TH_RES)
        {
            /* Low ambient light: activate street lights. */
            IOSET1 = 0XF << STREET_LIGHTS;

            Cmdlcd(GOTO_LINE1_POS0 + 13);
            Strlcd("    ");
            Cmdlcd(GOTO_LINE1_POS0 + 13);
            Strlcd("ON");
        }
        else
        {
            /* Sufficient ambient light: deactivate street lights. */
            IOCLR1 = 0XF << STREET_LIGHTS;

            Cmdlcd(GOTO_LINE1_POS0 + 13);
            Strlcd("OFF");
        }
    }
    else
    {
        /* Keep street lights OFF outside the configured schedule. */
        IOCLR1 = 0XF << STREET_LIGHTS;

        Cmdlcd(GOTO_LINE1_POS0 + 13);
        Strlcd("OFF");
    }

    /* Display resistance in megaohms or kiloohms. */
    if (LDR_RES > 1000000)
    {
        Cmdlcd(GOTO_LINE2_POS0 + 9);
        Strlcd("       ");
        Cmdlcd(GOTO_LINE2_POS0 + 9);
        Strlcd("r:");
        U32lcd(LDR_RES / 1000000);
        Charlcd('M');
    }
    else
    {
        Cmdlcd(GOTO_LINE2_POS0 + 9);
        Strlcd("       ");
        Cmdlcd(GOTO_LINE2_POS0 + 9);
        Strlcd("r:");
        U32lcd(LDR_RES / 1000);
        Charlcd('K');
    }
}
