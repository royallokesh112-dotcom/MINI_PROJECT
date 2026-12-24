#include <lpc21xx.h>
#include "types.h"
#include "defines.h"
#include "kpm_defines.h"
#include "LCD.h"
#include "LCD_DEFINES.h"
#include "delay.h"

extern u32 external_int;

//u8 kpmlut [4][4]={{0,1,2,3},{4,5,6,7},{8,9,10,11},{12,13,14,15}};
//u8 kpmlut [4][4]={{'7','8','9','/'},{'4','5','6','x'},{'1','2','3','-'},{'c','0','=','+'}};
u8 kpmlut [4][4]={{'1','2','3','A'},{'4','5','6','B'}, {'7','8','9','C'},{'*','0','#','D'}};
//u8 kpmlut [4][4]={{'1','2','3','4'},{'5','6','7','8'},{'9','0','*','#'},{'A','B','C','D'}};

void Initkpm (void)
{
        IODIR1 |= 1<<ROW0;
        IODIR1 |= 1<<ROW1;
        IODIR1 |= 1<<ROW2;
        IODIR1 |= 1<<ROW3;
}

u8 colscan (void)
{
        u8 t;
        t=READBIT(IOPIN1,COL0)&
          READBIT(IOPIN1,COL1)&
          READBIT(IOPIN1,COL2)&
          READBIT(IOPIN1,COL3);
        return t;
}
u8 rowcheck (void)
{
	u8 r;
	r=0xff;
	//ROW0
	IOCLR1 = 1<<ROW0;
	IOSET1 = 1<<ROW1;
	IOSET1 = 1<<ROW2;
	IOSET1 = 1<<ROW3;
	if(colscan()==0)
		{
			r=0;
			goto last;
		}
		//ROW1
    IOSET1 = 1<<ROW0;
		IOCLR1 = 1<<ROW1;
		IOSET1 = 1<<ROW2;
		IOSET1 = 1<<ROW3;
		if(colscan()==0)
			{
        r=1;
        goto last;
			}    
		//ROW3^M
		IOSET1 = 1<<ROW0;
		IOSET1 = 1<<ROW1;
    IOCLR1 = 1<<ROW2;
		IOSET1 = 1<<ROW3;
    if(colscan()==0) 
			{
				r=2;
        goto last;
			}
			//ROW3
    IOSET1 = 1<<ROW0;
		IOSET1 = 1<<ROW1;
    IOSET1 = 1<<ROW2;
    IOCLR1 = 1<<ROW3;
    if(colscan()==0)
			{
        r=3;
        goto last;
      }
last:
        IOCLR1 = 1<<ROW0;
        IOCLR1 = 1<<ROW1;
        IOCLR1 = 1<<ROW2;
        IOCLR1 = 1<<ROW3;
        return r;
}
u8 colcheck (void)
{
        u8 c;
        if(READBIT(IOPIN1,COL0)==0)
        c=0;
        else if(READBIT(IOPIN1,COL1)==0)
        c=1;
        else if(READBIT(IOPIN1,COL2)==0)
        c=2;
        else if(READBIT(IOPIN1,COL3)==0)
        c=3;
        return c;
}
u8 keyscan (void)
{
        u8 r,c,keyV;
        //wait for any press
        while(colscan());
        //if any key pressed
        //identity row in which key was pressed
        r= rowcheck();
        //identify col in which key was pressed
        c=colcheck();
        //extract key value from lut
        keyV=kpmlut[r][c];
        return keyV;
}
u32 ReadNum (void)
{
	u32 keyV,sum=0;
	while(1)
		{
			keyV=keyscan();
			delay_ms(300);
			if((keyV>='0') && (keyV<='9'))
				{
					sum=(sum*10)+(keyV-'0');
					 Cmdlcd(GOTO_LINE2_POS0);
                 Strlcd("                ");
				 				 Cmdlcd(GOTO_LINE2_POS0);
					U32lcd(sum);
					while((colscan()==0));
				}
				else if(keyV=='B')
				{
					sum=sum/10;
				 Cmdlcd(GOTO_LINE2_POS0);
                 Strlcd("                ");
				 				 Cmdlcd(GOTO_LINE2_POS0);

								if(sum)
								{
								U32lcd(sum);
								}

				}
        else
					{
						if(keyV=='*')
							{
								Cmdlcd(CLEAR_LCD);
							}
							while(colscan()==0);
							break;
					}
		}
		return sum;
}

void ReadNum2(u32 *num,u8 *lastkey)
{
	while(1)
		{
			*lastkey=keyscan();
			if((*lastkey>='0') && (*lastkey<='9'))
				{
					*num=(*num*10)+(*lastkey-'0');
					Cmdlcd(GOTO_LINE2_POS0);
					U32lcd(*num);
					while(colscan()==0);
				}
				else
					{
						if(*lastkey=='c')
							{
								Cmdlcd(CLEAR_LCD);
							}
							while(colscan()==0);
							break;
					}
		}
}
