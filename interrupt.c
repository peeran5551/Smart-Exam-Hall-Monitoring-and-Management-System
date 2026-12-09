#include <lpc21xx.h>
#include "types.h"
#include "defines.h"
#include "timer.h"
#include "interrupt_defines.h"

vu8 menu_flag = 0;
vu8 pause_flag = 0;

static vu32 last_eint0_tick = 0;
static vu32 last_eint1_tick = 0;
static vu8 eint0_armed = 0;
static vu8 eint1_armed = 0;

void eint0_isr(void) __irq
{
    EXTINT = (1U << 0);
    if (!eint0_armed || ((ms_tick - last_eint0_tick) >= DEBOUNCE_MS))
    {
        if (READBIT(IOPIN0, EINT0_PIN) == 0)
        {
            menu_flag = 1;
            last_eint0_tick = ms_tick;
            eint0_armed = 1;
        }
    }
    VICVectAddr = 0;
}

void eint1_isr(void) __irq
{
    EXTINT = (1U << 1);
    if (!eint1_armed || ((ms_tick - last_eint1_tick) >= DEBOUNCE_MS))
    {
        if (READBIT(IOPIN0, EINT1_PIN) == 0)
        {
            pause_flag = 1;
            last_eint1_tick = ms_tick;
            eint1_armed = 1;
        }
    }
    VICVectAddr = 0;
}

void enable_Eint0(void)
{
    PINSEL0 = (PINSEL0 & ~(3U << 2)) | (3U << 2);
    VICIntSelect &= ~(1U << EINT0_CH);
    VICIntEnable |= (1U << EINT0_CH);
    VICVectCntl1 = (1U << 5) | EINT0_CH;
    VICVectAddr1 = (u32)eint0_isr;

    EXTMODE  |= (1U << 0);
    EXTPOLAR &= ~(1U << 0);
    EXTINT    = (1U << 0);
}

void enable_Eint1(void)
{
    PINSEL0 = (PINSEL0 & ~(3U << 6)) | (3U << 6);
    VICIntSelect &= ~(1U << EINT1_CH);
    VICIntEnable |= (1U << EINT1_CH);
    VICVectCntl2 = (1U << 5) | EINT1_CH;
    VICVectAddr2 = (u32)eint1_isr;

    EXTMODE  |= (1U << 1);
    EXTPOLAR &= ~(1U << 1);
    EXTINT    = (1U << 1);
}
