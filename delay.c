/* Busy-wait delays depend on clock and compiler optimization; verify timing on the target. */
#include "types.h"
void delay_us(u32 dlyUS)
{
	dlyUS*=12;
	while(dlyUS--);
	//~5 clock cycles
	//12*5=60 clock cycles
}
void delay_ms(u32 dlyMS)
{
	dlyMS*=12000;
	while(dlyMS--);
	//12000*5=60000 clock cycles
}
//Design a function for 1sec
void delay_s(u32 dlyS)
{
	dlyS*=12000000;
	while(dlyS--);
	//12000000*5=60000000 clock cycles
}
