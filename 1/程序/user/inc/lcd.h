#ifndef __LCD_H
#define __LCD_H

#include "sys.h"

#define WHITE 0xFFFF
#define BLUE 0x001F
#define RED 0xF800
#define GREEN 0x07E0

extern u32 POINT_COLOR;
extern u32 BACK_COLOR;

void LCD_Init(void);
void LCD_Clear(u16 color);
void LCD_DrawRectangle(u16 x1, u16 y1, u16 x2, u16 y2);
void LCD_Fast_DrawPoint(u16 x, u16 y, u16 color);
void LCD_ShowString(u16 x, u16 y, u16 width, u16 height, u8 size, u8 *p);
void piclib_fill_color(u16 x, u16 y, u16 width, u16 height, u16 color);

#endif
