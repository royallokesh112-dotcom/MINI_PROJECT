/* External interrupt setup and keypad-driven time, schedule and date menu. */
#include "header_files.h"
#include "header.h"

volatile u32 external_int=0,flag=0;
extern s32 op,start_hour,end_hour,start_min,end_min;
s32 temp;

#define PIN_EXT_FUNC         0X15400300
#define EXT0_CHAN_NO         17
#define EXT0_INT_CLR         0X08
#define EXT0_MODE_EDG_SEN    0X08
#define EXT0_RISE_EDG_SEN    0X08

/* Latch the event, clear the source, and acknowledge the VIC. */
void external_ISR(void)__irq
{
        external_int=1;
        EXTINT=EXT0_INT_CLR;
        VICVectAddr=0;
}

void set_external_interrup(void)
{
		// Verify the PINSEL1 mask against the board's pin assignments.
        PINSEL1 &=~(3<<(((20-16)*2)));
        PINSEL1 |=PIN_EXT_FUNC;
        EXTINT   =EXT0_INT_CLR;
		//configure EINT0 as edge sensitive
        EXTMODE  =EXT0_MODE_EDG_SEN;

        VICIntSelect &=~(1<<EXT0_CHAN_NO);
        VICIntEnable|=1<<EXT0_CHAN_NO;
        VICVectCntl3=0X20|EXT0_CHAN_NO;
        VICVectAddr3=(unsigned int)external_ISR;
}
/* Run the foreground LCD/keypad menu after an interrupt event. */
void external_int_occur(void)
{
    flag=1;
	Cmdlcd(CLEAR_LCD);
	Cmdlcd(GOTO_LINE1_POS0);
	Strlcd("1.TIME");
	Cmdlcd(GOTO_LINE2_POS0);
	Strlcd("2.SET");
	Cmdlcd(GOTO_LINE1_POS0+9);
	Strlcd("3.DATE");
	Cmdlcd(GOTO_LINE2_POS0+9);
	Strlcd("4.EXIT");
	op=ReadNum();
	Cmdlcd(CLEAR_LCD);
	U32lcd(op);
	delay_ms(100);
	switch(op)
		{
		case 1:
 			{
Hour:    Cmdlcd(CLEAR_LCD);
				Cmdlcd(GOTO_LINE1_POS0);
				Strlcd("SET HOUR");
				temp=ReadNum();
				if(temp<0||temp>23)
					{
						Cmdlcd(CLEAR_LCD);
						Strlcd("INVALID HOUR");
						delay_s(1);
						goto Hour;
					}
					HOUR=temp;
Min:     Cmdlcd(CLEAR_LCD);
					Strlcd("SET MIN");
					MIN=ReadNum();
					if(temp<0||temp>59)
						{
							Cmdlcd(CLEAR_LCD);
							Strlcd("INVALID MIN");
							delay_ms(1000);
							goto Min;
						}
						MIN=temp;
Sec:      Cmdlcd(CLEAR_LCD);
						Strlcd("SET SEC");
						SEC=ReadNum();
						if(temp<0||temp>59)
							{
								Cmdlcd(CLEAR_LCD);
								Strlcd("INVALID SEC");
								delay_ms(1000);
								goto Sec;
							}
							SEC=temp;
			}
			break;
			 case 2:
				 {
					 flag=1;
Hour_on:   Cmdlcd(CLEAR_LCD);
					 Strlcd("HOURS LIGHT ON");
					 start_hour=ReadNum();
					 if(temp<0||temp>23)
						 {
							 Cmdlcd(CLEAR_LCD);
							 Strlcd("INVALID TIME");
							 delay_s(1);
							 goto Hour_on;
						 }
						 start_hour=temp;
Min_on:    Cmdlcd(CLEAR_LCD);
						 Cmdlcd(GOTO_LINE1_POS0);
						 Strlcd("MINS LIGHT ON");
						 start_min=ReadNum();
						 if(temp<0||temp>59)
							 {
								 Cmdlcd(CLEAR_LCD);
								 Strlcd("INVALID MIN");
								 delay_ms(1000);
								 goto Min_on;
							 }
							 start_min=temp;
Hour_end:     Cmdlcd(CLEAR_LCD);
							 Cmdlcd(GOTO_LINE1_POS0);
							 Strlcd("HOURS LIGHT OF");
							 end_hour=ReadNum();
							 if(temp<0||temp>23)
								 {
									 Cmdlcd(CLEAR_LCD);
									 Strlcd("INVALID TIME");
									 delay_ms(100);
									 goto Hour_end;
								 }
								 start_hour=temp;
Min_off:       Cmdlcd(CLEAR_LCD);
                                 Cmdlcd(GOTO_LINE1_POS0);
								 Strlcd("MIN LIGHT OFF");
								 end_min=ReadNum();
								 if(temp<0||temp>59)
									 {
										 Cmdlcd(CLEAR_LCD);
								  
										 Strlcd("INVALID MIN");
										 delay_ms(1000);
										 goto Min_off;
									 }
									 start_min=temp;

				 }
				 break;
				 case 3:
				 {
DATE:			 Cmdlcd(CLEAR_LCD);
               	  	    Cmdlcd(GOTO_LINE1_POS0);
						Strlcd("SET DATE");
						DOM=ReadNum();
						if(DOM<1||DOM>31)
						{
						Cmdlcd(CLEAR_LCD);
						Strlcd("INVALID DATE");
						delay_ms(100);
						goto DATE;
						}
Month:                  
 Cmdlcd(CLEAR_LCD);
                        Cmdlcd(GOTO_LINE1_POS0);
						Strlcd("SET MONTH");
						MONTH=ReadNum();
						if(MONTH<1||MONTH>12)
						{
						Cmdlcd(CLEAR_LCD);
						Strlcd("INVALID MONTH");
						delay_ms(100);
						goto Month;
						}
Year:			  Cmdlcd(CLEAR_LCD);
                        Cmdlcd(GOTO_LINE1_POS0);
						Strlcd("SET YEAR");
						YEAR=ReadNum();
						if(YEAR<2000||YEAR>2099)
						{
						Cmdlcd(CLEAR_LCD);
						Strlcd("INVALID YEAR");
						delay_ms(100);
						goto Year;
						}
DAY: 			  Cmdlcd(CLEAR_LCD);
                         Cmdlcd(GOTO_LINE1_POS0);
						 Strlcd("SET DAY");
						 DOW=ReadNum();
						 if(DOW>6)
						 {
						 Cmdlcd(CLEAR_LCD);
						 Strlcd("INVALID DAY");
						 delay_ms(100);
						 goto DAY;
						 }
				}
			 break;
			 case 4:
			 {
			 Cmdlcd(CLEAR_LCD);
			 Cmdlcd(GOTO_LINE1_POS0);
			 Strlcd("EXITING MENU..");
			 delay_ms(100);
			 Cmdlcd(CLEAR_LCD);
			 external_int=0;
			 flag=0;
			 return;
			 } 
		}
		Cmdlcd(CLEAR_LCD);
}
