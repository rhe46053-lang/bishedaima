#include "lcd.h"

u32 POINT_COLOR = RED;
u32 BACK_COLOR = WHITE;

void LCD_Init(void)
{
}

void LCD_Clear(u16 color)
{
    (void)color;
}

void LCD_DrawRectangle(u16 x1, u16 y1, u16 x2, u16 y2)
{
    (void)x1;
    (void)y1;
    (void)x2;
    (void)y2;
}

void LCD_Fast_DrawPoint(u16 x, u16 y, u16 color)
{
    (void)x;
    (void)y;
    (void)color;
}

void LCD_ShowString(u16 x, u16 y, u16 width, u16 height, u8 size, u8 *p)
{
    (void)x;
    (void)y;
    (void)width;
    (void)height;
    (void)size;
    (void)p;
}

void piclib_fill_color(u16 x, u16 y, u16 width, u16 height, u16 color)
{
    (void)x;
    (void)y;
    (void)width;
    (void)height;
    (void)color;
}
