#ifndef INTERRUPT_H
#define INTERRUPT_H

#include "types.h"

extern vu8 menu_flag;
extern vu8 pause_flag;

void enable_Eint0(void);
void enable_Eint1(void);

#endif
