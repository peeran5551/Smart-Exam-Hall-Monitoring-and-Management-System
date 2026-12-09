#ifndef RTC_DEFINES_H
#define RTC_DEFINES_H

#define LPC2129         1
#define LPC2148         2
#define CPU             LPC2148

#define FOSC            12000000
#define CCLK            (5 * FOSC)
#define PCLK            (CCLK / 4)

#define PREINT_VAL      ((int)((PCLK / 32768) - 1))
#define PREFRAC_VAL     (PCLK - ((PREINT_VAL + 1) * 32768))

#define RESET_RTC       (1U << 1)
#define ENABLE_RTC      (1U << 0)
#define RTC_CLK_SRC     ((1U << 4) | (1U << 0))

#endif
