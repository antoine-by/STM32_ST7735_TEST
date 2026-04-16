/*
 * st7735.h
 *
 *  Created on: Apr 15, 2026
 *      Author: altai
 */

#ifndef INC_ST7735_H_
#define INC_ST7735_H_

#include "main.h"

#define ST7735_CS_PORT   GPIOA
#define ST7735_CS_PIN    GPIO_PIN_4

#define ST7735_DC_PORT   GPIOA
#define ST7735_DC_PIN    GPIO_PIN_2

#define ST7735_RES_PORT  GPIOA
#define ST7735_RES_PIN   GPIO_PIN_3

#define ST7735_WIDTH     80
#define ST7735_HEIGHT    160

#define ST7735_XSTART    24
#define ST7735_YSTART    0

#define COLOR_BLACK      0x0000
#define COLOR_BLUE       0x001F
#define COLOR_RED        0xF800
#define COLOR_GREEN      0x07E0
#define COLOR_CYAN       0x07FF
#define COLOR_MAGENTA    0xF81F
#define COLOR_YELLOW     0xFFE0
#define COLOR_WHITE      0xFFFF
//#define COLOR_TRANSPARENT 0xFFFF + 1
#define COLOR_TRANSPARENT (-1)

uint16_t RGB565(uint8_t r, uint8_t g, uint8_t b);
void ST7735_Init(void);
void ST7735_FillColor(uint16_t color);
void ST7735_DrawPixel(uint16_t x, uint16_t y, uint16_t color);
void ST7735_WritePixel(uint16_t x, uint16_t y, uint16_t color);
void ST7735_FillRectFast(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);
void ST7735_FillRectRaw(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);

#endif /* INC_ST7735_H_ */
