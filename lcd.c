//lcd.c
#include <LPC21xx.h>
#include "lcd_defines.h"
#include "defines.h"
#include "types.h"
#include "delay.h"

void Writelcd(u8 byte)
{
	//select write operation
	IOCLR0=1<<LCD_RW;
	//place any byte on data pins d0 to d7
	WRITEBYTE(IOPIN0,LCD_DATA,byte);
	//provide high to low pulse for latching
	IOSET0=1<<LCD_EN;
	delay_us(1);
	IOCLR0=1<<LCD_EN;
	delay_ms(2);
}
void Cmdlcd(u8 cmd)
{
	//select cmd register
	IOCLR0=1<<LCD_RS;
	//write any cmd to lcd
	Writelcd(cmd);
}

void Initlcd(void)
{
	//cfg lcd connection gpio output pins
	//WRITEBYTE(IODIR0,LCD_DATA,0xFF);
	//SETBIT(IODIR0,LCD_RS);
	//SETBIT(IODIR0,LCD_RW);
	//SETBIT(IODIR0,LCD_EN);
	IODIR0|=(0xFF<<LCD_DATA)|(1<<LCD_RS)|
	        (1<<LCD_RW)|(1<<LCD_EN);
	//power on delay
	delay_ms(15);
	Cmdlcd(0x30);
	delay_ms(4);
	delay_us(100);
	Cmdlcd(0x30);
	delay_us(100);
	Cmdlcd(0x30);
	Cmdlcd(MODE_8BIT_2LINE);
	Cmdlcd(DSP_ON_CUR_OFF);
	Cmdlcd(CLEAR_LCD);
	Cmdlcd(SHIFT_CUR_RIGHT);
}

void Charlcd(u8 asciiVal)
{
	//select data register
	IOSET0=1<<LCD_RS;
	//write to ddram via data register
	Writelcd(asciiVal);
}

void Strlcd(s8 *s)
{
	while(*s)
		Charlcd(*s++);
}

void U32lcd(u32 n)
{
	s32 i=0;	u8 a[10];
	if(n==0)
	{
		Charlcd('0');
	}
  else
	{
		while(n>0)
		{
			a[i++]=(n%10)+48;
			n/=10;
		}
		for(--i;i>=0;i--)
		{
			Charlcd(a[i]);
		}
	}		
}

void S32lcd(s32 n)
{
	if(n<0)
	{
		Charlcd('-');
		n=-n;
	}
	U32lcd(n);
}

void F32lcd(f32 fn,u8 nDP)
{
   u32 n,i;
	 if(fn<0.0)
	 {	 
		 Charlcd('-');
		 fn=-fn;
	 }	 
   n=fn;
   U32lcd(n);
   Charlcd('.');
	 for(i=0;i<nDP;i++)
	 {
		fn=(fn-n) * 10;
		n=fn;
    Charlcd(n+48);		 
	 }		 
}

void BuildCGRAM(u8 *p,u8 nBytes)
{
	u32 i;
	Cmdlcd(GOTO_CGRAM_START);
	IOCLR0=1<<LCD_RW;
	IOSET0=1<<LCD_RS;
	for(i=0;i<nBytes;i++)
	{
		//write to cgram via  data reg
		Writelcd(p[i]);
	}
	//return back ddram
	Cmdlcd(GOTO_LINE1_POS0);
}
