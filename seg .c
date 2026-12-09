#include <lpc21xx.h>
#include "types.h"
#include "defines.h"
#include "seg_defines.h"

const u8 seg_LUT[10] =
{
    0xC0, 0xF9, 0xA4, 0xB0, 0x99,
    0x92, 0x82, 0xF8, 0x80, 0x98
};

volatile u8 seg_digit_sel = 0;
volatile u8 seg_value = 0;

void seg_Init(void)
{
    IODIR0 |= (0xFFU << CA7SEG_2_MUX);
    IODIR1 |= ((1U << DSEL1) | (1U << DSEL2));
    IOCLR1  = ((1U << DSEL1) | (1U << DSEL2));
}

void refreshSeg(void)
{
    u8 val = seg_value;
    if (val > 99)
    {
        val = 99;
    }

    if (seg_digit_sel == 0)
    {
        IOCLR1 = (1U << DSEL2);
        IOCLR0 = (0xFFU << CA7SEG_2_MUX);
        IOSET0 = ((u32)seg_LUT[val / 10] << CA7SEG_2_MUX);
        IOSET1 = (1U << DSEL1);
        seg_digit_sel = 1;
    }
    else
    {
        IOCLR1 = (1U << DSEL1);
        IOCLR0 = (0xFFU << CA7SEG_2_MUX);
        IOSET0 = ((u32)seg_LUT[val % 10] << CA7SEG_2_MUX);
        IOSET1 = (1U << DSEL2);
        seg_digit_sel = 0;
    }
}
