#ifndef __OLED_H
#define __OLED_H

#include "main.h"

void OLED_Init(void);
void OLED_Fill(uint8_t fill_Data);
void OLED_ShowStr(uint8_t x, uint8_t y, const char *str);
void OLED_ShowChar(uint8_t x, uint8_t y, char ch);
void OLED_ClearLine(uint8_t y);
void OLED_ShowAllData(float temp, float volt1, float volt2, uint8_t alarm);

#endif