/*
 * ui.h
 *
 *  Created on: Apr 18, 2026
 *      Author: altai
 */

#ifndef __UI_H
#define __UI_H

#include "gfx.h"

void UI_DrawStatic(void);
void UI_UpdateBatteryFill(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint8_t percent);
void UI_UpdatePercent(uint16_t x, uint16_t y, uint8_t percent);
void UI_UpdateChargeIndicator(uint16_t x, uint16_t y, uint8_t charging);
uint16_t UI_GetBatteryColor(uint8_t percent);

void UI_DrawMain(uint8_t bat48, uint8_t bat12,
                 uint8_t chg48, uint8_t chg12);

#endif
