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
//void GFX_FillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);
void GFX_DrawRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);
void GFX_DrawHLine(uint16_t x, uint16_t y, uint16_t w, uint16_t color);
void GFX_DrawVLine(uint16_t x, uint16_t y, uint16_t h, uint16_t color);
void GFX_DrawChar(uint16_t x, uint16_t y, char c, uint16_t color, int32_t bg);
void GFX_DrawString(uint16_t x, uint16_t y, const char *str, uint16_t color, int32_t bg);
void GFX_DrawChargeIndicator(uint16_t x, uint16_t y, uint8_t charging);
void GFX_DrawBattery(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint8_t percent, uint16_t frameColor, uint16_t fillColor,uint16_t bgColor);
void GFX_FillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);
#endif /* INC_GFX_H_ */
