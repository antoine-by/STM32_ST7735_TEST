/*
 * gfx.c
 *
 *  Created on: Apr 15, 2026
 *      Author: Altair
 */
#include "gfx.h"
#include "font5x7.h"


//*****************************//
// ФУНКЦИЯ РИСОВАНИЯ ПИКСЕЛЕЙ  //
//*****************************//
void GFX_DrawPixel(uint16_t x, uint16_t y, uint16_t color)
{
    ST7735_WritePixel(y, x, color);
}



//****************************************//
// ФУНКЦИЯ РИСОВАНИЯ ГОРИЗОНТАЛЬНОЙ ЛИНИИ //
//****************************************//

void GFX_DrawHLine(uint16_t x, uint16_t y, uint16_t w, uint16_t color)
{
    for (uint16_t i = 0; i < w; i++)
    {
        GFX_DrawPixel(x + i, y, color);
    }
}



//****************************************//
//  ФУНКЦИЯ РИСОВАНИЯ ВЕРТИКАЛЬНОЙ ЛИНИИ  //
//****************************************//

void GFX_DrawVLine(uint16_t x, uint16_t y, uint16_t h, uint16_t color)
{
    for (uint16_t i = 0; i < h; i++)
    {
        GFX_DrawPixel(x, y + i, color);
    }
}



//**************************************************//
// ФУНКЦИЯ РИСОВАНИЯ КВАДРАТА С ЗАПОЛНЕНЫМ ЦВЕТОМ   //
//**************************************************//

// old version ps very slow

//void GFX_FillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color)
//{
//    for (uint16_t i = 0; i < w; i++)
//    {
//        for (uint16_t j = 0; j < h; j++)
//        {
//            GFX_DrawPixel(x + i, y + j, color);
//        }
//    }
//}

// NEW VERSION VERY FAST
void GFX_FillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color)
{
    ST7735_FillRectFast(y, x, w, h, color);
}


//************************************************//
//   ФУНКЦИЯ РИСОВАНИЯ РАМКИ ПОСРЕДСТВОМ ЛИНИЙ    //
//************************************************//
void GFX_DrawRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color)
{
    if (w == 0 || h == 0) return;

    GFX_DrawHLine(x, y, w, color);             // верх
    GFX_DrawHLine(x, y + h - 1, w, color);     // низ

    GFX_DrawVLine(x, y, h, color);             // лево
    GFX_DrawVLine(x + w - 1, y, h, color);     // право
}



//*********************************//
//   ФУНКЦИЯ РИСОВАНИЯ СИМВОЛОВ    //
//*********************************//
void GFX_DrawChar(uint16_t x, uint16_t y, char c, uint16_t color, int32_t bg)
{
    if (c < 32 || c > 126) return;

    const uint8_t *bitmap = Font5x7[c - 32];

    for (uint8_t col = 0; col < 5; col++)
    {
        uint8_t line = bitmap[col];

        for (uint8_t row = 0; row < 8; row++)
        {
        	if (line & (1 << row))
        	{
        	    GFX_DrawPixel(x + col, y + row, color);
        	}
        	else
        	{
        	    if (bg != COLOR_TRANSPARENT)
        	        GFX_DrawPixel(x + col, y + row, (uint16_t)bg);
        	}
        }
    }

    for (uint8_t row = 0; row < 8; row++)
    {
        if (bg != COLOR_TRANSPARENT)
            GFX_DrawPixel(x + 5, y + row, (uint16_t)bg);
    }
}



//******************************//
//   ФУНКЦИЯ РИСОВАНИЯ СТРОК    //
//******************************//
void GFX_DrawString(uint16_t x, uint16_t y, const char *str, uint16_t color, int32_t bg)
{
    while (*str)
    {
        GFX_DrawChar(x, y, *str, color, bg);
        x += 6;
        str++;
    }
}
