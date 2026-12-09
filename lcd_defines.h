#ifndef LCD_DEFINES_H
#define LCD_DEFINES_H

/* Verify RS, EN, and data start bit against your hardware schematic */
#define RS                  4       /* P0.4 */
#define EN                  5       /* P0.5 */
#define data                8       /* P0.8 - P0.15 */

#define CLEAR_LCD           0x01
#define RET_HOME            0x02
#define SHIFT_CUR_RIGHT     0x06
#define MOV_CUR_LEFT        0x10
#define DSP_ON_CUR_OFF      0x0C
#define DSP_ON_CUR_ON       0x0E
#define MODE_8BIT_1LINE     0x30
#define MODE_8BIT_2LINE     0x38

#define GOTO_LINE1_POS0     0x80
#define GOTO_LINE2_POS0     0xC0
#define GOTO_LINE3_POS0     0x94
#define GOTO_LINE4_POS0     0xD4
#define GOTO_CGRAM_START    0x40

#endif
