//ldr.c
#include "header_files.h"
#include "ADC_defines.h"
#include "header.h"

/*============================================================================
GLOBEL varibles are declard somehere i am assessing them using extern keyword
==============================================================================*/
extern s32 start_hour,end_hour,start_min,end_min,alarm;

/*====================================================================================================
1.in this function we are getting the analong input from the adc pin and value from the adc pheripheral
2.taking the voltage of the LDR resistor which is connected for reading the ldr resistance
3.used fixd resistor value and fixed throshld value to compare the LIGHT intensity
=======================================================================================================*/

void Read_adc_time_lights(f32 eAR)            //taking the voltage of the resistance voltage from the analog input
{
 u32 LDR_RES;
 if(check_boundary())
 {
     if(eAR>=3.3F)
       LDR_RES=(f32)TH_RES+1.0F;
     else                                 //taking the one variable to callate the resistance of the LDR
       LDR_RES=FIXED_RES*(eAR/(3.3F-eAR));          //caluclating the LDR resistance using the voltage divider formula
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
