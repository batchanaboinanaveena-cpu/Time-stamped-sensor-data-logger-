//t ADC.c
#include"typedef.h"
#include"delay.h"
#include"ADC_MACRO.h"
#include<lpc21xx.h>
//void init_ADC(void)
//{
//      PINSEL1&=~(255<<22);
//      PINSEL1|=AIN1_PIN_0_28;
//
//      ADCR|=(1<<PDN_BITS)|(CLKDIV<<CLK_DIV_BITS);
//}
void READ_ADC(u32 chno,f32 *ear ,u32 *adcdval)
{
        ADCR&=0XFFFFFF00;

        ADCR|=((1<<ADC_CONV_START_BIT)|(1<<chno));
        delay_ms(3);
        while(((ADDR>>DONE_BIT)&1)==0);
        *adcdval=((ADDR>>D_D_B)&1023);
        *ear=*adcdval*(3.3/1024);
}
