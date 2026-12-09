#ifndef LCD_H
#define LCD_H

#include "types.h"

void lcd_Init(void);
void cmdLcd(u8 opcode);
void charLcd(u8 ascii);
void strLcd(s8 *str);
void U32Lcd(u32 num);
void S32Lcd(s32 num);
void F32Lcd(f32 fnum, u32 ndp);

#endif
