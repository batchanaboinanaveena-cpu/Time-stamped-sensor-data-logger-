#include<lpc21xx.h>
#include"typedef.h"
#include"delay.h"
#include"ADC_MACRO.h"
#include"LM35.h"
#include"UART.h"
#include"UART_RTC.h"
#include"LCD.h"
u8 keypad(void);
void EDITMODE(void);
void displayinfo(void);
void displayalert(void);
extern s32 set;
extern s32 hour,min,sec,date,month,year,day;
extern s32 temp;
int main()
{       set=45;
        initUART();     //initilization  UART

        RTC_Init();     //initilization RTC
        SetRTCTimeInfo(12,10,00);//SET RTC TIME (HOUR,MINUTE,SEC)
        SetRTCDateInfo(30,12,2025);//SET RTC DATE(DAY,MONTH,YEAR)
        SetRTCDay(4);//SET DAY

         int_ADC(CH1);//ADC initilization channel 1 (p0.28)
        //int_ADC(CH2);//ADC initilization channel 2 (p0.29)

        initLCD();//LCD initilization
        IODIR0 |=3<<5;

        while (1)
        {
                                GetRTCTimeInfo(&hour,&min,&sec);
                                GetRTCDateInfo(&date,&month,&year);
                                if(set<temp)
                {
                        IOSET0=1<<5;
                        IOSET0=1<<6;
                        while(set<temp)
                        {
                                                        displayalert();
                                                }
                                                IOCLR0=1<<5;
                                                IOCLR0=1<<6;
                }
                if(((IOPIN1>>26)&1)==0)
                {

                       while(((IOPIN1>>26)&1)==0);
                            delay_ms(10);
                            EDITMODE();

                }
                                displayinfo();
        }
}
