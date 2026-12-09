#ifndef ADC_H
#define ADC_H

#include "types.h"

void adc_Init(void);
void Read_acd(u32 CHNO, u32 *adcDval, f32 *ear);

#endif
