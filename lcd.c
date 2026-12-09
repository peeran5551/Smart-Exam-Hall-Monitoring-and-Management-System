#include <lpc21xx.h>
#include "types.h"
#include "lcd_defines.h"
#include "defines.h"
#include "delay.h"

void writeLcd(u8 byte)
{
    IOCLR0 = (0xFFU << data);
    IOSET0 = ((u32)byte << data);

    IOCLR0 = (1U << EN);
    IOSET0 = (1U << EN);
    delay_us(1);
    IOCLR0 = (1U << EN);
    delay_us(50);
}

void cmdLcd(u8 opcode)
{
    IOCLR0 = (1U << RS);
    writeLcd(opcode);
    if (opcode == CLEAR_LCD || opcode == RET_HOME)
    {
        delay_ms(2);
    }
}

void lcd_Init(void)
{
    IODIR0 |= ((1U << RS) | (1U << EN) | (0xFFU << data));
    delay_ms(15);
    cmdLcd(MODE_8BIT_1LINE);
    delay_ms(5);
    cmdLcd(MODE_8BIT_1LINE);
    delay_us(150);
    cmdLcd(MODE_8BIT_1LINE);
    cmdLcd(MODE_8BIT_2LINE);
    cmdLcd(DSP_ON_CUR_OFF);
    cmdLcd(CLEAR_LCD);
    cmdLcd(SHIFT_CUR_RIGHT);
}

void charLcd(u8 ascii)
{
    IOSET0 = (1U << RS);
    writeLcd(ascii);
}

void strLcd(s8 *str)
{
    while (*str)
    {
        charLcd(*str++);
    }
}

void U32Lcd(u32 num)
{
    u8 a[10];
    s32 i = 0;
    if (num == 0)
    {
        charLcd('0');
    }
    else
    {
        while (num > 0)
        {
            a[i++] = (num % 10) + '0';
            num /= 10;
        }
        for (--i; i >= 0; i--)
        {
            charLcd(a[i]);
        }
    }
}

void S32Lcd(s32 num)
{
    if (num < 0)
    {
        charLcd('-');
        num = -num;
    }
    U32Lcd((u32)num);
}

void F32Lcd(f32 fnum, u32 ndp)
{
    u32 num, i;
    if (fnum < 0.0f)
    {
        charLcd('-');
        fnum = -fnum;
    }
    num = (u32)fnum;
    U32Lcd(num);
    charLcd('.');
    for (i = 0; i < ndp; i++)
    {
        fnum = (fnum - num) * 10.0f;
        num = (u32)fnum;
        charLcd(num + '0');
    }
}
