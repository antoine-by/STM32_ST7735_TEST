/*
 * st7735.c
 *
 *  Created on: Apr 15, 2026
 *      Author: altai
 */
#include "main.h"
#include "st7735.h"

extern SPI_HandleTypeDef hspi1;

uint16_t RGB565(uint8_t r, uint8_t g, uint8_t b)
{
    return (uint16_t)(((r & 0xF8) << 8) |
                      ((g & 0xFC) << 3) |
                      (b >> 3));
}

static void ST7735_Select(void)
{
  HAL_GPIO_WritePin(ST7735_CS_PORT, ST7735_CS_PIN, GPIO_PIN_RESET);
}

void ST7735_Unselect(void)
{
  HAL_GPIO_WritePin(ST7735_CS_PORT, ST7735_CS_PIN, GPIO_PIN_SET);
}

void ST7735_DC_Command(void)
{
  HAL_GPIO_WritePin(ST7735_DC_PORT, ST7735_DC_PIN, GPIO_PIN_RESET);
}

void ST7735_DC_Data(void)
{
  HAL_GPIO_WritePin(ST7735_DC_PORT, ST7735_DC_PIN, GPIO_PIN_SET);
}

static void ST7735_Reset(void)
{
  HAL_GPIO_WritePin(ST7735_RES_PORT, ST7735_RES_PIN, GPIO_PIN_SET);
  HAL_Delay(10);
  HAL_GPIO_WritePin(ST7735_RES_PORT, ST7735_RES_PIN, GPIO_PIN_RESET);
  HAL_Delay(50);
  HAL_GPIO_WritePin(ST7735_RES_PORT, ST7735_RES_PIN, GPIO_PIN_SET);
  HAL_Delay(150);
}

void ST7735_WriteCommand(uint8_t cmd)
{
  ST7735_Select();
  ST7735_DC_Command();
  HAL_SPI_Transmit(&hspi1, &cmd, 1, HAL_MAX_DELAY);
  ST7735_Unselect();
}

void ST7735_WriteData(const uint8_t *buff, size_t buff_size)
{
  ST7735_Select();
  ST7735_DC_Data();
  HAL_SPI_Transmit(&hspi1, (uint8_t*)buff, buff_size, HAL_MAX_DELAY);
  ST7735_Unselect();
}

void ST7735_SetAddressWindow(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1)
{
  uint8_t data[4];

  x0 += ST7735_XSTART;
  x1 += ST7735_XSTART;
  y0 += ST7735_YSTART;
  y1 += ST7735_YSTART;

  ST7735_WriteCommand(0x2A);
  data[0] = 0x00;
  data[1] = x0;
  data[2] = 0x00;
  data[3] = x1;
  ST7735_WriteData(data, 4);

  ST7735_WriteCommand(0x2B);
  data[0] = 0x00;
  data[1] = y0;
  data[2] = 0x00;
  data[3] = y1;
  ST7735_WriteData(data, 4);

  ST7735_WriteCommand(0x2C);
}

void ST7735_Init(void)
{
  static const uint8_t frmctr1[] = {0x05, 0x3A, 0x3A};
  static const uint8_t frmctr2[] = {0x05, 0x3A, 0x3A};
  static const uint8_t frmctr3[] = {0x05, 0x3A, 0x3A, 0x05, 0x3A, 0x3A};
  static const uint8_t invctr[]  = {0x03};
  static const uint8_t pwctr1[]  = {0x62, 0x02, 0x04};
  static const uint8_t pwctr2[]  = {0xC0};
  static const uint8_t pwctr3[]  = {0x0D, 0x00};
  static const uint8_t pwctr4[]  = {0x8D, 0x6A};
  static const uint8_t pwctr5[]  = {0x8D, 0xEE};
  static const uint8_t vmctr1[]  = {0x0E};
  static const uint8_t colmod[]  = {0x05};
  static const uint8_t madctl[]  = {0x48};
  static const uint8_t gmctrp1[] = {0x10, 0x0E, 0x02, 0x03, 0x0E, 0x07, 0x02, 0x07, 0x0A, 0x12, 0x27, 0x37, 0x00, 0x0D, 0x0E, 0x10};
  static const uint8_t gmctrn1[] = {0x10, 0x0E, 0x03, 0x03, 0x0F, 0x06, 0x02, 0x08, 0x0A, 0x13, 0x26, 0x36, 0x00, 0x0D, 0x0E, 0x10};

  ST7735_Reset();

  ST7735_WriteCommand(0x01);
  HAL_Delay(150);

  ST7735_WriteCommand(0x11);
  HAL_Delay(150);

  ST7735_WriteCommand(0xB1);
  ST7735_WriteData(frmctr1, sizeof(frmctr1));

  ST7735_WriteCommand(0xB2);
  ST7735_WriteData(frmctr2, sizeof(frmctr2));

  ST7735_WriteCommand(0xB3);
  ST7735_WriteData(frmctr3, sizeof(frmctr3));

  ST7735_WriteCommand(0xB4);
  ST7735_WriteData(invctr, sizeof(invctr));

  ST7735_WriteCommand(0xC0);
  ST7735_WriteData(pwctr1, sizeof(pwctr1));

  ST7735_WriteCommand(0xC1);
  ST7735_WriteData(pwctr2, sizeof(pwctr2));

  ST7735_WriteCommand(0xC2);
  ST7735_WriteData(pwctr3, sizeof(pwctr3));

  ST7735_WriteCommand(0xC3);
  ST7735_WriteData(pwctr4, sizeof(pwctr4));

  ST7735_WriteCommand(0xC4);
  ST7735_WriteData(pwctr5, sizeof(pwctr5));

  ST7735_WriteCommand(0xC5);
  ST7735_WriteData(vmctr1, sizeof(vmctr1));

  ST7735_WriteCommand(0x3A);
  ST7735_WriteData(colmod, sizeof(colmod));

  ST7735_WriteCommand(0x36);
  ST7735_WriteData(madctl, sizeof(madctl));

  ST7735_WriteCommand(0xE0);
  ST7735_WriteData(gmctrp1, sizeof(gmctrp1));

  ST7735_WriteCommand(0xE1);
  ST7735_WriteData(gmctrn1, sizeof(gmctrn1));

  ST7735_WriteCommand(0x20);
  HAL_Delay(10);

  ST7735_WriteCommand(0x13);
  HAL_Delay(10);

  ST7735_WriteCommand(0x29);
  HAL_Delay(100);
}

void ST7735_FillColor(uint16_t color)
{
  uint8_t hi = (uint8_t)(color >> 8);
  uint8_t lo = (uint8_t)(color & 0xFF);
  uint8_t line[ST7735_WIDTH * 2];

  for (uint16_t x = 0; x < ST7735_WIDTH; x++)
  {
    line[2 * x]     = hi;
    line[2 * x + 1] = lo;
  }

  ST7735_SetAddressWindow(0, 0, ST7735_WIDTH - 1, ST7735_HEIGHT - 1);

  ST7735_Select();
  ST7735_DC_Data();

  for (uint16_t y = 0; y < ST7735_HEIGHT; y++)
  {
    HAL_SPI_Transmit(&hspi1, line, sizeof(line), HAL_MAX_DELAY);
  }

  ST7735_Unselect();
}

void ST7735_WritePixel(uint16_t x, uint16_t y, uint16_t color)
{
    if (x >= ST7735_WIDTH || y >= ST7735_HEIGHT)
        return;

    uint8_t data[2];
    data[0] = (uint8_t)(color >> 8);
    data[1] = (uint8_t)(color & 0xFF);

    ST7735_SetAddressWindow(x, y, x, y);

    ST7735_Select();
    ST7735_DC_Data();
    HAL_SPI_Transmit(&hspi1, data, 2, HAL_MAX_DELAY);
    ST7735_Unselect();
}



//********************************//
//   ФУНКЦИЯ БЫСТРОГО РИСОВАНИЯ   //
//********************************//
void ST7735_FillRect(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color)
{
    if (x >= ST7735_WIDTH || y >= ST7735_HEIGHT) return;
    if (w == 0 || h == 0) return;

    if (x + w > ST7735_WIDTH)  w = ST7735_WIDTH - x;
    if (y + h > ST7735_HEIGHT) h = ST7735_HEIGHT - y;

    uint8_t hi = (uint8_t)(color >> 8);
    uint8_t lo = (uint8_t)(color & 0xFF);

    uint8_t line[ST7735_WIDTH * 2];

    for (uint16_t i = 0; i < w; i++)
    {
        line[2 * i]     = hi;
        line[2 * i + 1] = lo;
    }

    ST7735_SetAddressWindow(x, y, x + w - 1, y + h - 1);

    ST7735_Select();
    ST7735_DC_Data();

    for (uint16_t j = 0; j < h; j++)
    {
        HAL_SPI_Transmit(&hspi1, line, w * 2, HAL_MAX_DELAY);
    }

    ST7735_Unselect();
}


//********************************//
//   ФУНКЦИЯ БЫСТРОГО РИСОВАНИЯ V2  //
//********************************//
void ST7735_FillRectRaw(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color)
{
    if (x >= ST7735_WIDTH || y >= ST7735_HEIGHT) return;
    if (w == 0 || h == 0) return;

    if (x + w > ST7735_WIDTH)  w = ST7735_WIDTH  - x;
    if (y + h > ST7735_HEIGHT) h = ST7735_HEIGHT - y;

    uint8_t hi = (uint8_t)(color >> 8);
    uint8_t lo = (uint8_t)(color & 0xFF);

    uint8_t line[ST7735_WIDTH * 2];

    for (uint16_t i = 0; i < w; i++)
    {
        line[2 * i]     = hi;
        line[2 * i + 1] = lo;
    }

    ST7735_SetAddressWindow(x, y, x + w - 1, y + h - 1);

    ST7735_Select();
    ST7735_DC_Data();

    for (uint16_t j = 0; j < h; j++)
    {
        HAL_SPI_Transmit(&hspi1, line, w * 2, HAL_MAX_DELAY);
    }

    ST7735_Unselect();
}
