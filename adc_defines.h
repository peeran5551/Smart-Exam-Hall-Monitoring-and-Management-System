#ifndef ADC_DEFINES_H
#define ADC_DEFINES_H

#define CH0             (1U << 0)
#define CH1             (1U << 1)
#define CH2             (1U << 2)
#define CH3             (1U << 3)

#define CLK_DIV         3
#define ADC_CLK_DIV     (CLK_DIV << 8)
#define PDN_BIT         (1U << 21)
#define START_CONV      (1U << 24)

#define RESULT          6
#define DONE_BIT        31

#endif
