/* RTC display, alarm, and schedule boundary helpers. */
#include "header_files.h"
#include "header.h"
extern s32 start_hour,end_hour,start_min,end_min;
extern volatile u32 flag;

static char days[][4]={"SUN","MON","TUE","WED","THU","FRI","SAT"};

volatile s32 alarm=0;

void display_time()
{
        Cmdlcd(GOTO_LINE1_POS0);
        Charlcd((HOUR/10)+'0');
        Charlcd((HOUR%10)+'0');
        Charlcd(':');
        Charlcd((MIN/10)+'0');
        Charlcd((MIN%10)+'0');
        Charlcd(':');
        Charlcd((SEC/10)+'0');
        Charlcd((SEC%10)+'0');
        Cmdlcd(GOTO_LINE1_POS0+9);
        Strlcd((char*)days[DOW]);
        Cmdlcd(GOTO_LINE2_POS0);
        Charlcd((DOM/10)+'0');
        Charlcd((DOM%10)+'0');
        Charlcd('/');
        Charlcd((MONTH/10)+'0');
        Charlcd((MONTH%10)+'0');
        Charlcd('/');
		U32lcd((YEAR%100));
		delay_s(1);
}
/* Active interval is [start, end); crossing midnight wraps, equal endpoints disable it. */
u32 check_boundary(void)
{
    u32 current, start, end;

    current = HOUR * 60 + MIN;
    start = start_hour * 60 + start_min;
    end = end_hour * 60 + end_min;

    if(start < end)
    {
        return (current >= start &&
                current < end);
    }
    else if(start > end)
    {
        return (current >= start ||
                current < end);
    }

    return 0;
}
void RTC_ISR(void)__irq
{
   if(ILR&0X02)
		 {
			 ILR=0X02;
			 set_alarm();
		 
		/*	 if(alarm==0)
				 {
//					 IOSET1 = 0XF<<STREET_LIGHTS;
					 ALHOUR = end_hour;
					 ALMIN = end_min;
					 alarm=1;
				 }
				 else
					 {
						 IOCLR1 = 0XF<<STREET_LIGHTS;
						 ALHOUR = start_hour;
						 ALMIN = start_min;
                         alarm = 0;
					 }	*/
         }
		 VICVectAddr=0;
}
void RTC_IntSet(void)
{

//	CCR = 0X03;
//	CCR = 0X00;
//	PREINT = PREINT_VAL;
//	PREFRAC = PREFRAC_VAL;
	
//	init_time_set();
    AMR=0xFF;
	CCR=0X11;
	init_alarm(HOUR);
	
	ILR = 0X03;
	CIIR = 0X00;
	
	VICIntEnable=1<<13;
	VICIntSelect&=~(1<<13);
	VICVectCntl0=0x20|13;
	VICVectAddr0=(unsigned long)RTC_ISR;
	//CCR = 0X01;
	AMR = 0XF9;
}

void set_alarm(void)
{
    AMR = 0xFF;

    if(check_boundary())
    {
        ALHOUR = end_hour;
        ALMIN = end_min;
        alarm = 1;
    }
    else
    {
        ALHOUR = start_hour;
        ALMIN = start_min;
        alarm = 0;

        IOCLR1 = 0xF << STREET_LIGHTS;
    }

    ILR = 0x02;

    if(start_hour != end_hour ||
       start_min != end_min)
    {
        AMR = 0xF9;
    }

    flag = 0;

   /*if(flag==1)
   {
		 if((HOUR>end_hour && HOUR<start_hour))
			 {
				 ALHOUR=start_hour;
				 ALMIN=start_min;
				 alarm=0;
			 }
			 else if((HOUR>=19 && MIN>start_min) || (HOUR<=end_hour && MIN<end_min)
			         || (HOUR>start_hour && HOUR>end_hour) || 
					 (HOUR<start_hour && HOUR<end_hour))
			{
			    ALHOUR= end_hour;
			    ALMIN = end_min;
				alarm=1;
			}
				 flag=0;
	 }*/
}

void init_alarm(unsigned int hour)
{
    (void)hour;
	set_alarm();

    /*s32 current, start, end;

    current = hour * 60 + MIN;
    start = start_hour * 60 + start_min;
    end = end_hour * 60 + end_min;

    if(((start < end) &&
        (current >= start && current < end)) ||
       ((start > end) &&
        (current >= start || current < end)))
    {
        ALHOUR = end_hour;
        ALMIN = end_min;
        alarm = 1;
    }
    else
    {
        ALHOUR = start_hour;
        ALMIN = start_min;
        alarm = 0;
    }
	if(HOUR>6 && HOUR<19)
		{
			ALHOUR=19;
			alarm=0;
		}
		else
			{
				ALHOUR=6;
				alarm=1;
			} */
}

void init_time_set(void)
{
  /*HOUR  = 18;
  MIN   = 59;
  SEC   = 50;
  YEAR  = 2026;
  MONTH = 11;
  DOM   = 4;  */
}
