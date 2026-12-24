//main.c
#include "header_files.h"
#include "header.h"

#define ADC_FUNC         0X15400000
#define ADC_ChanNo       1
#define EXT_PIN          1

extern volatile u32 external_int;
s32 op,start_hour=19,end_hour=6,start_min=0,end_min=30;
/* Initialize the peripherals, then service events and light control. */
int main(void)
{
	u16 dVAL; f32 eAR;
	IODIR1 |=0XF<<STREET_LIGHTS;
	Initlcd();
	delay_ms(100);
	Initkpm();
	Init_ADC();
	set_external_interrup();
	RTC_IntSet();
	Strlcd("ADAPTIVE STREET");
	Cmdlcd(GOTO_LINE2_POS0);
	Strlcd("LIGHT CONTROL....");
	delay_s(2);
	Cmdlcd(CLEAR_LCD);
	while(1)
    {
	    /* Process a pending external interrupt event. */
		if(external_int == 1)
	    {
	        external_int_occur();
	        set_alarm();
	        external_int = 0;
	    }
		/* Within the configured boundary, sample the ADC and update lights. */
	    if(check_boundary())
	    {
	        Read_ADC(ADC_ChanNo, &dVAL, &eAR);
	        Read_adc_time_lights(eAR);
	    }
	    else
	    {
	        IOCLR1 = 0xF << STREET_LIGHTS;
	    }
	
	    display_time();
    }
}
	
