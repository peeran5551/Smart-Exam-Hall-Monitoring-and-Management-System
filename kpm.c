#include <lpc21xx.h>
#include "types.h"
#include "kpm_defines.h"
#include "lcd_defines.h"
#include "lcd.h"
#include "delay.h"

u8 KpmLUT[4][4] =
{
    {'1', '2', '3', 'A'},
    {'4', '5', '6', 'B'},
    {'7', '8', '9', 'C'},
    {'c', '0', '=', 'D'}
};

void kpm_Init(void)
{
    IODIR1 = (IODIR1 | (0x0FU << ROW0)) & ~(0x0FU << COL0);
    IOCLR1 = (0x0FU << ROW0);
}

u32 Colscan(void)
{
    return (((IOPIN1 >> COL0) & 0x0FU) < 0x0FU) ? 0 : 1;
}

u32 RowCheck(void)
{
    u32 rno;
    for (rno = 0; rno < 4; rno++)
    {
        IOSET1 = (0x0FU << ROW0);
        IOCLR1 = (1U << (ROW0 + rno));
        if (Colscan() == 0)
        {
            break;
        }
    }
    IOCLR1 = (0x0FU << ROW0);
    return (rno < 4) ? rno : 0;
}

u32 ColCheck(void)
{
    u32 cno;
    for (cno = 0; cno < 4; cno++)
    {
        if (((IOPIN1 >> (COL0 + cno)) & 1U) == 0)
        {
            break;
        }
    }
    return (cno < 4) ? cno : 0;
}

u32 keyScan(void)
{
    u32 rno, cno, key;
    while (Colscan());
    delay_ms(20);
    rno = RowCheck();
    cno = ColCheck();
    key = KpmLUT[rno][cno];
    while (!Colscan());
    delay_ms(20);
    return key;
}

u32 keyInput(u8 nodigit, u8 *cancle)
{
    u32 value = 0;
    u8 cnt = 0;
    u32 key;
    *cancle = 0;

    while (1)
    {
        key = keyScan();
        if (key == 'c')
        {
            *cancle = 1;
            return 0;
        }
        else if (key == 'D')
        {
            if (cnt > 0)
            {
                cnt--;
                value /= 10;
                cmdLcd(MOV_CUR_LEFT);
                charLcd(' ');
                cmdLcd(MOV_CUR_LEFT);
            }
        }
        else if (key == '=')
        {
            if (cnt == nodigit)
            {
                break;
            }
        }
        else if (key >= '0' && key <= '9')
        {
            if (cnt < nodigit)
            {
                value = (value * 10) + (key - '0');
                cnt++;
                charLcd((u8)key);
            }
        }
    }
    return value;
}

u32 passInput(u8 nodigit, u8 *cancle)
{
    u32 value = 0;
    u8 cnt = 0;
    u32 key;
    *cancle = 0;

    while (1)
    {
        key = keyScan();
        if (key == 'c')
        {
            *cancle = 1;
            return 0;
        }
        else if (key == 'D')
        {
            if (cnt > 0)
            {
                cnt--;
                value /= 10;
                cmdLcd(MOV_CUR_LEFT);
                charLcd(' ');
                cmdLcd(MOV_CUR_LEFT);
            }
        }
        else if (key == '=')
        {
            if (cnt == nodigit)
            {
                break;
            }
        }
        else if (key >= '0' && key <= '9')
        {
            if (cnt < nodigit)
            {
                value = (value * 10) + (key - '0');
                cnt++;
                charLcd('*');
            }
        }
    }
    return value;
}

u32 menu_sel(void)
{
    u32 key;
    do
    {
        key = keyScan();
    } while (key < '0' || key > '9');

    return key - '0';
}
