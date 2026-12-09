#ifndef KPM_H
#define KPM_H

#include "types.h"

void kpm_Init(void);
u32 keyScan(void);
u32 keyInput(u8 nodigit, u8 *cancle);
u32 passInput(u8 nodigit, u8 *cancle);
u32 menu_sel(void);

#endif
