/*
 * ui.c
 *
 *  Created on: Apr 18, 2026
 *      Author: altai
 */

#include "ui.h"
#include <stdio.h>

// цвет по проценту
uint16_t GFX_GetBatteryColor(uint8_t percent)
{
    if (percent <= 20) return COLOR_RED;
    if (percent <= 60) return COLOR_YELLOW;
    return COLOR_GREEN;
}

// один блок батареи
void UI_DrawBatteryBlock(uint16_t x, uint16_t y,
                         const char *label,
                         uint8_t percent,
                         uint8_t charging)
{
    char buf[8];

    // название
    GFX_DrawString(x + 10, y - 10, label, COLOR_WHITE, COLOR_TRANSPARENT);

    // батарея
    GFX_DrawBattery(x, y, 50, 18,
                    percent,
                    COLOR_WHITE,
                    GFX_GetBatteryColor(percent),
                    COLOR_BLACK);

    // процент
    sprintf(buf, "%d%%", percent);
    GFX_DrawString(x + 12, y + 22, buf, COLOR_WHITE, COLOR_TRANSPARENT);

    // зарядка
    GFX_DrawChargeIndicator(x, y + 40, charging);
    GFX_DrawString(x + 8, y + 38, "CHG", COLOR_WHITE, COLOR_TRANSPARENT);
}

// главный экран
void UI_DrawMain(uint8_t bat48, uint8_t bat12,
                 uint8_t chg48, uint8_t chg12)
{
    ST7735_FillColor(COLOR_BLACK);

    UI_DrawBatteryBlock(10, 15, "48V", bat48, chg48);
    UI_DrawBatteryBlock(95, 15, "12V", bat12, chg12);
}


//рамки и заголовки
void UI_DrawStatic(void)
{
    ST7735_FillColor(COLOR_BLACK);

    GFX_DrawString(20, 5,  "48V", COLOR_WHITE, COLOR_TRANSPARENT);
    GFX_DrawString(105, 5, "12V", COLOR_WHITE, COLOR_TRANSPARENT);

    GFX_DrawRect(10, 15, 50, 18, COLOR_WHITE);
    GFX_FillRect(60, 15 + 18/4, 2, 18/2, COLOR_WHITE);   // носик 48V

    GFX_DrawRect(95, 15, 50, 18, COLOR_WHITE);
    GFX_FillRect(145, 15 + 18/4, 2, 18/2, COLOR_WHITE);  // носик 12V

    GFX_DrawString(18, 55, "CHG", COLOR_WHITE, COLOR_TRANSPARENT);
    GFX_DrawString(103, 55, "CHG", COLOR_WHITE, COLOR_TRANSPARENT);
}

uint16_t UI_GetBatteryColor(uint8_t percent)
{
    if (percent <= 20) return COLOR_RED;
    if (percent <= 60) return COLOR_YELLOW;
    return COLOR_GREEN;
}

void UI_UpdateBatteryFill(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint8_t percent)
{
    if (percent > 100) percent = 100;

    uint16_t innerW = w - 2;
    uint16_t fillW  = (innerW * percent) / 100;

    // очистить внутренность
    GFX_FillRect(x + 1, y + 1, w - 2, h - 2, COLOR_BLACK);

    // нарисовать новую заливку
    if (fillW > 0)
    {
        GFX_FillRect(x + 1, y + 1, fillW, h - 2, UI_GetBatteryColor(percent));
    }
}


void UI_UpdatePercent(uint16_t x, uint16_t y, uint8_t percent)
{
    char buf[8];

    // очистить область под текст
    GFX_FillRect(x, y, 30, 8, COLOR_BLACK);

    sprintf(buf, "%d%%", percent);
    GFX_DrawString(x, y, buf, COLOR_WHITE, COLOR_TRANSPARENT);
}

void UI_UpdateChargeIndicator(uint16_t x, uint16_t y, uint8_t charging)
{
    // очистить область кружка
    GFX_FillRect(x, y, 5, 5, COLOR_BLACK);

    GFX_DrawChargeIndicator(x, y, charging);
}
