#include<lpc21xx.h>
#include"LCD.h"
#include"typedef.h"
#include"delay.h"
#include"ADC_MACRO.h"
#define LED 0XFF
u8 keypad(void);
#define R0 16
#define R1 17
#define R2 18
#define R3 19
#define C0 20
#define C1 21
#define C2 22
#define C3 23

u8 LUT[][4]={0,1,2,3,
             4,5,6,7,
                         8,9,10,11,
                         12,13,14,15};
u8 colstate(void)
{
        if(((IOPIN1>>20)&0X0F)!=0X0F)
        {
                return 1;
        }
        else
        {
                return 0;
        }
}

u8 keypad()
{
                         u32 Row=0,col=0;
                         IODIR0|=((LED<<0));
                         IODIR1|=(1<<R0)|(1<<R1)|(1<<R2)|(1<<R3);
                         while(1)
                         {
                                IOCLR1=((1<<R0)|(1<<R1)|(1<<R2)|(1<<R3));
                                while(((IOPIN1>>C0)&0X0F)==0X0F);
                                delay_ms(100);
                                IOCLR1=(1<<R0);
                                IOSET1=(1<<R1)|(1<<R2)|(1<<R3);
                                if(((IOPIN1>>C0)&0X0F)!=0X0F)
                                {
                                        Row=0;
                                        goto colcheck;
                                }
                                IOCLR1=(1<<R1);
                                IOSET1=(1<<R0)|(1<<R2)|(1<<R3);
                                if(((IOPIN1>>C0)&0X0F)!=0X0F)
                                {
                                        Row=1;
                                        goto colcheck;
                                }
                                IOCLR1=(1<<R2);
                                IOSET1=(1<<R0)|(1<<R1)|(1<<R3);
                                if(((IOPIN1>>C0)&0X0F)!=0X0F)
                                {
                                        Row=2;
                                        goto colcheck;
                                }
                                IOCLR1=(1<<R3);
                                IOSET1=(1<<R0)|(1<<R1)|(1<<R2);
                                if(((IOPIN1>>C0)&0X0F)!=0X0F)
                                {
                                        Row=3;
                                        goto colcheck;
                                }

                                colcheck:
                                if((((IOPIN1>>C0)&1)==0))
                                {
                                        col=0;
                                }
                                else if((((IOPIN1>>C1)&1)==0))
                                {
                                        col=1;
                                }
                                else if((((IOPIN1>>C2)&1)==0))
                                {
                                        col=2;
                                }
                                else if((((IOPIN1>>C3)&1)==0))
                                {
                                        col=3;
                                }

                                while(((IOPIN1>>20)&0X0F)!=0X0F);

                                return LUT[Row][col];

                                //WRITENIBBLE(IOPIN0,0,LUT[Row][col]);
                        }
}
