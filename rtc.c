#include <LPC21xx.H>
#include "UART_RTC.h"
#include "typedef.h"
#include "RTC_defines.h"
#include "RTC.h"
#include "LCD.h"
#include "UART.h"
// Array to hold names of days of the week
char week[][4] = {"SUN","MON","TUE","WED","THU","FRI","SAT"};

/*
Initialize the Real-Time Clock (RTC)
This function disables the RTC, sets the prescaler values,
and then enables the RTC.
*/
void RTC_Init(void)
{
  // Disable and reset the RTC
        CCR = RTC_RESET;
#ifdef _LPC2148
  // Enable the RTC & select the clock source
        CCR = RTC_ENABLE | RTC_CLKSRC;
#else
  // Set prescaler integer and fractional parts
        PREINT = PREINT_VAL;
        PREFRAC= PREFRAC_VAL;
  // Enable the RTC
        CCR = RTC_ENABLE;
#endif
}
