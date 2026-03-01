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
extern s32 set;
void displayinfo(void);
void displayalert(void);
void uartdisplayinfo(void);
extern s32 hour,min,sec,date,month,year,day;
extern s32 temp;
static u8 last=60;
void displayinfo()
{

        if(min!=last)
        {
                last=min;
                uartdisplayinfo();
        }

                DisplayRTCTime(hour,min,sec);

                DisplayRTCDate(date,month,year);

                GetRTCDay(&day);
                DisplayRTCDay(day);

                cmdLCD(0X89);
                strLCD("T:");
                IntLCD(temp);
                CharLCD(223);
                CharLCD('C');
                                delay_s(1);

}
void displayalert()
{

                                UARTTXstr("[ALERT] TEMP:");
                                temp=(int)(READ_LM35('C'));
                            UARTTXu32(temp);
                                UARTTXchar(176);
                                UARTTXstr("C @ ");

                                GetRTCTimeInfo(&hour,&min,&sec);
                                UARTRTCTime(hour,min,sec);
                                UARTTXchar(' ');
                                GetRTCDateInfo(&date,&month,&year);
                                UARTRTCDate(date,month,year);
                                temp=(int)(READ_LM35('C'));
                                UARTTXstr("-OVER TEMP");
                                UARTTXstr("\r\n");
                                delay_s(1);
                                if(((IOPIN1>>26)&1)==0)
                                {
                                   while(((IOPIN1>>26)&1)==0);
                                          delay_ms(10);
                                   EDITMODE();
                                 }
}