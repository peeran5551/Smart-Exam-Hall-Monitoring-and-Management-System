#include <lpc21xx.h>
#include "types.h"
#include "adc_defines.h"
#include "delay.h"

void adc_Init(void)
{
    PINSEL1 |= 0x15400000;
    ADCR = PDN_BIT | ADC_CLK_DIV;
}

void Read_acd(u32 CHNO, u32 *adcDval, f32 *ear)
{
    ADCR &= ~(0xFFU << 0);
    ADCR |= CHNO | START_CONV;
    delay_us(3);
    while (!((ADDR >> DONE_BIT) & 1U));
    ADCR &= ~START_CONV;
    *adcDval = ((ADDR >> RESULT) & 0x3FFU);
    *ear = (3.3f / 1024.0f) * (*adcDval);
}
