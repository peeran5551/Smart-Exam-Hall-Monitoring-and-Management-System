#include <lpc21xx.h>
#include "types.h"
#include "seg.h"

volatile u32 ms_tick = 0;

void timer0_isr(void) __irq
{
    ms_tick++;
    if ((ms_tick % 5) == 0)
    {
        refreshSeg();
    }
    T0IR = 1;
    VICVectAddr = 0;
}

void timer_Init(void)
{
    T0PR  = 14999;      /* 1 ms tick at 15 MHz PCLK */
    T0MR0 = 1;
    T0MCR = 0x03;       /* Interrupt and reset on MR0 */
    T0TCR = 1;          /* Start Timer0 */

    VICVectAddr0 = (u32)timer0_isr;
    VICVectCntl0 = 0x20 | 4;
    VICIntEnable |= (1U << 4);
}
