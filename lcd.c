#include<lpc21xx.h>
#include"LCD.h"
#include"typedef.h"
#include"delay.h"
#include"macros.h"
#define RS 16
#define  RW  18
#define EN 17
#define LCD 0XFF
void initLCD(void)
{
        IODIR0|=((LCD<<8)|(1<<RS)|(1<<RW)|(1<<EN));
        delay_ms(20);
        cmdLCD(0x30);
        delay_ms(10);
        cmdLCD(0x30);
        delay_ms(1);
        cmdLCD(0x30);
        delay_ms(1);
        cmdLCD(0x38);
        delay_ms(1);
        cmdLCD(0x10);
        cmdLCD(0x01);
        cmdLCD(0x06);
        cmdLCD(0x0f);
}
void cmdLCD(u8 d)
{
        IOCLR0=1<<RS;
		     display(d);
}
void CharLCD(u8 d)
{
        IOSET0=1<<RS;
        display(d);
}
void display(u8 d)
{
        IOCLR0=1<<RW;
        WRITEBYTE(IOPIN0,8,d);
        IOSET0=1<<EN;
        delay_ms(1);
        IOCLR0=1<<EN;
    delay_ms(5);
}
void strLCD(u8 *p)
{
        while(*p!='\0')
        {
                CharLCD(*p++);
        }
}
void IntLCD(s32 val)
{
        u8 a[10];
        s8 i=0;
        if(val==0)
        {
                CharLCD('0');
        }
        else
        {
                if(val<0)
                {
                        val=-val;
                        CharLCD('-');
                }
                for(;val>0;val/=10)
                {
                        a[i++]=val%10+48;
                }
                for(--i;i>=0;i--)
                {
                        CharLCD(a[i]);
                }
        }
}
void floatLCD(f32 fnum)
{
        u32 num,i;
        if(fnum<0)
        {
                fnum=-fnum;
                CharLCD('-');
        }
        num=fnum;
    IntLCD(num);
        CharLCD('.');
        for(i=0;i<6;i++)
        {
                fnum=(fnum-num)*10;
                num=fnum;
                CharLCD(num+48);
        }
}
