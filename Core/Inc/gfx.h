/*
 * gfx.h
 *
 *  Created on: Apr 15, 2026
 *      Author: altai
 */

#ifndef INC_GFX_H_
#define INC_GFX_H_

#include "st7735.h"

void GFX_DrawPixel(uint16_t x, uint16_t y, uint16_t color);
void GFX_FillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);
void GFX_DrawRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);
void GFX_DrawHLine(uint16_t x, uint16_t y, uint16_t w, uint16_t color);
void GFX_DrawVLine(uint16_t x, uint16_t y, uint16_t h, uint16_t color);
void GFX_DrawChar(uint16_t x, uint16_t y, char c, uint16_t color, int32_t bg);
void GFX_DrawString(uint16_t x, uint16_t y, const char *str, uint16_t color, int32_t bg);

#endif /* INC_GFX_H_ */
