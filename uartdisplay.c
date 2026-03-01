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
s32 temp;

void uartdisplayinfo()
{
                                UARTTXstr("[INFO] TEMP:");
                temp=(int)(READ_LM35('C'));
                UARTTXu32(temp);
                UARTTXchar(176);
                UARTTXstr("C @ ");


                UARTRTCTime(hour,min,sec);
                UARTTXchar(' ');

                UARTRTCDate(date,month,year);
                UARTTXstr("\n\r");

}
