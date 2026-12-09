#include <lpc21xx.h>
#include "types.h"
#include "rtc_defines.h"
#include "lcd.h"

s8 week[][4] = {"SUN", "MON", "TUE", "WED", "THU", "FRI", "SAT"};
extern vu32 hour, min, sec, dom, mon, year, day;

void rtc_Init(void)
{
    CCR = RESET_RTC;
#if (CPU == LPC2129)
    PREINT  = PREINT_VAL;
    PREFRAC = PREFRAC_VAL;
    CCR     = ENABLE_RTC;
#elif (CPU == LPC2148)
    CCR     = RTC_CLK_SRC;
#endif
}

void setRtcTime(vu8 h, vu8 m, vu8 s)
{
    HOUR = h;
    MIN  = m;
    SEC  = s;
}

void setRtcDate(u8 d, u8 m, u32 y)
{
    DOM   = d;
    MONTH = m;
    YEAR  = y;
}

void setRtcDay(s32 d)
{
    DOW = d;
}

void getRtcTime(vu32 *h, vu32 *m, vu32 *s)
{
    *h = HOUR;
    *m = MIN;
    *s = SEC;
}

void getRtcDate(vu32 *d, vu32 *m, vu32 *y)
{
    *d = DOM;
    *m = MONTH;
    *y = YEAR;
}

void getRtcDay(s8 *d)
{
    *d = (s8)DOW;
}

void dispRtcTime(u8 lcdAdd)
{
    cmdLcd(lcdAdd);
    charLcd((hour / 10) + '0');
    charLcd((hour % 10) + '0');
    charLcd(':');
    charLcd((min / 10) + '0');
    charLcd((min % 10) + '0');
    charLcd(':');
    charLcd((sec / 10) + '0');
    charLcd((sec % 10) + '0');
}

void dispRtcDate(u8 lcdAdd)
{
    cmdLcd(lcdAdd);
    charLcd((dom / 10) + '0');
    charLcd((dom % 10) + '0');
    charLcd('/');
    charLcd((mon / 10) + '0');
    charLcd((mon % 10) + '0');
    charLcd('/');
    if (year < 1000) charLcd('0');
    if (year < 100)  charLcd('0');
    if (year < 10)   charLcd('0');
    U32Lcd(year);
}

void dispRtcDow(u8 lcdAdd)
{
    cmdLcd(lcdAdd);
    strLcd("- ");
    strLcd(week[day % 7]);
}
