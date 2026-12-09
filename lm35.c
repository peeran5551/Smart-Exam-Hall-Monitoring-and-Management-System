#include "types.h"
#include "adc_defines.h"
#include "adc.h"

f32 read_Lm35Degc(void)
{
    u32 dval;
    f32 ear;
    Read_acd(CH1, &dval, &ear);
    return (ear * 100.0f);
}

f32 read_Lm35Degf(void)
{
    f32 tempc = read_Lm35Degc();
    return ((tempc * 1.8f) + 32.0f);
}

void read_Lm35NT(f32 *tdegC, f32 *tdegF)
{
    u32 dval1, dval2;
    f32 ear1, ear2;
    Read_acd(CH0, &dval1, &ear1);
    Read_acd(CH1, &dval2, &ear2);
    *tdegC = ((ear1 - ear2) * 100.0f);
    *tdegF = ((*tdegC) * 1.8f) + 32.0f;
}
