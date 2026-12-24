//ldr.c
#include "header_files.h"
#include "ADC_defines.h"
#include "header.h"

/*============================================================================
GLOBEL varibles are declard somehere i am assessing them using extern keyword
==============================================================================*/
extern s32 start_hour,end_hour,start_min,end_min,alarm;

/* Estimate LDR resistance from the sampled voltage, then update lights and LCD. */

void Read_adc_time_lights(f32 eAR)            
{
 u32 LDR_RES;
     /* Calculate before the boundary recheck so the LCD has a defined value. */
	if(eAR>=3.3F)
       LDR_RES=(f32)TH_RES+1.0F;
     else                                 //taking the one variable to callate the resistance of the LDR
       LDR_RES=FIXED_RES*(eAR/(3.3F-eAR));          //caluclating the LDR resistance using the voltage divider formula
         if(check_boundary())
				 {
					 if(LDR_RES>TH_RES)
         {
         	IOSET1 = 0XF<<STREET_LIGHTS;
			Cmdlcd(GOTO_LINE1_POS0+13);
			Strlcd("    ");
			Cmdlcd(GOTO_LINE1_POS0+13);
			Strlcd("ON");
         }
         else
         {
         	IOCLR1 = 0XF<<STREET_LIGHTS;
			Cmdlcd(GOTO_LINE1_POS0+13);
			Strlcd("OFF");
         }
         }
         else
         {
         	IOCLR1 = 0XF<<STREET_LIGHTS;
			Cmdlcd(GOTO_LINE1_POS0+13);
			Strlcd("OFF");
         }
		 if(LDR_RES>1000000)
		 {
		 	Cmdlcd(GOTO_LINE2_POS0+9);
			Strlcd("       ");
			Cmdlcd(GOTO_LINE2_POS0+9);
			Strlcd("r:");
			U32lcd(LDR_RES/1000000);
			Charlcd('M');
		 }
		 else
		 {
		 	Cmdlcd(GOTO_LINE2_POS0+9);
			Strlcd("       ");
			Cmdlcd(GOTO_LINE2_POS0+9);
			Strlcd("r:");
			U32lcd(LDR_RES/1000);
			Charlcd('K');
		 }
}

/*=====================================================
representing the leds condition on the LCD
=======================================================*/
