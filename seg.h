#ifndef SEG_H
#define SEG_H

#include "types.h"

extern volatile u8 seg_value;

void seg_Init(void);
void refreshSeg(void);

#endif
