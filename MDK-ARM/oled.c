#include "oled.h"
#include "main.h"
#include <stdio.h>
#include <string.h>

#define OLED_ADDR 0x78

// ====== ???? I2C(PB6=SCL, PB7=SDA)======
#define OLED_SCL_H()  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_SET)
#define OLED_SCL_L()  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_RESET)
#define OLED_SDA_H()  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, GPIO_PIN_SET)
#define OLED_SDA_L()  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, GPIO_PIN_RESET)

static void OLED_I2C_Delay(void)
{
    uint16_t i = 10;
    while (i--);
}

static void OLED_I2C_Start(void)
{
    OLED_SDA_H();
    OLED_SCL_H();
    OLED_I2C_Delay();
    OLED_SDA_L();
    OLED_I2C_Delay();
    OLED_SCL_L();
}

static void OLED_I2C_Stop(void)
{
    OLED_SDA_L();
    OLED_SCL_H();
    OLED_I2C_Delay();
    OLED_SDA_H();
    OLED_I2C_Delay();
}

static void OLED_I2C_WriteByte(uint8_t dat)
{
    uint8_t i;
    for (i = 0; i < 8; i++)
    {
        if (dat & 0x80)
            OLED_SDA_H();
        else
            OLED_SDA_L();
        dat <<= 1;
        OLED_I2C_Delay();
        OLED_SCL_H();
        OLED_I2C_Delay();
        OLED_SCL_L();
    }
    OLED_SDA_H();
    OLED_I2C_Delay();
    OLED_SCL_H();
    OLED_I2C_Delay();
    OLED_SCL_L();
}

void OLED_WriteCmd(uint8_t cmd)
{
    OLED_I2C_Start();
    OLED_I2C_WriteByte(OLED_ADDR);
    OLED_I2C_WriteByte(0x00);
    OLED_I2C_WriteByte(cmd);
    OLED_I2C_Stop();
}

void OLED_WriteData(uint8_t dat)
{
    OLED_I2C_Start();
    OLED_I2C_WriteByte(OLED_ADDR);
    OLED_I2C_WriteByte(0x40);
    OLED_I2C_WriteByte(dat);
    OLED_I2C_Stop();
}

void OLED_Fill(uint8_t fill_Data)
{
    uint8_t i, j;
    for (i = 0; i < 8; i++)
    {
        OLED_WriteCmd(0xb0 + i);
        OLED_WriteCmd(0x00);
        OLED_WriteCmd(0x10);
        for (j = 0; j < 128; j++)
        {
            OLED_WriteData(fill_Data);
        }
    }
}

void OLED_Init(void)
{
    HAL_Delay(100);
    OLED_WriteCmd(0xAE);
    OLED_WriteCmd(0x00);
    OLED_WriteCmd(0x10);
    OLED_WriteCmd(0x40);
    OLED_WriteCmd(0xB0);
    OLED_WriteCmd(0x81);
    OLED_WriteCmd(0xFF);
    OLED_WriteCmd(0xA1);
    OLED_WriteCmd(0xA6);
    OLED_WriteCmd(0xA8);
    OLED_WriteCmd(0x3F);
    OLED_WriteCmd(0xC8);
    OLED_WriteCmd(0xD3);
    OLED_WriteCmd(0x00);
    OLED_WriteCmd(0xD5);
    OLED_WriteCmd(0x80);
    OLED_WriteCmd(0xD9);
    OLED_WriteCmd(0xF1);
    OLED_WriteCmd(0xDA);
    OLED_WriteCmd(0x12);
    OLED_WriteCmd(0xDB);
    OLED_WriteCmd(0x40);
    OLED_WriteCmd(0x8D);
    OLED_WriteCmd(0x14);
    OLED_WriteCmd(0xAF);
    OLED_Fill(0x00);
}

void OLED_ShowStr(uint8_t x, uint8_t y, const char *str)
{
    while (*str != '\0')
    {
        if (x > 127) { x = 0; y += 2; }
        OLED_WriteCmd(0xb0 + y);
        OLED_WriteCmd(((x & 0xf0) >> 4) | 0x10);
        OLED_WriteCmd(x & 0x0f);
        for (uint8_t i = 0; i < 6; i++)
            OLED_WriteData(0x00);
        x += 6;
        str++;
    }
}

void OLED_ShowChar(uint8_t x, uint8_t y, char ch)
{
    char str[2] = {ch, '\0'};
    OLED_ShowStr(x, y, str);
}

void OLED_ClearLine(uint8_t y)
{
    OLED_WriteCmd(0xb0 + y);
    OLED_WriteCmd(0x00);
    OLED_WriteCmd(0x10);
    for (uint8_t i = 0; i < 128; i++)
        OLED_WriteData(0x00);
}

void OLED_ShowAllData(float temp, float volt1, float volt2, uint8_t alarm)
{
    char line[22];

    sprintf(line, "Temp: %.1fC", temp);
    OLED_ShowStr(0, 0, line);

    sprintf(line, "V1: %.2fV", volt1);
    OLED_ShowStr(0, 2, line);

    sprintf(line, "V2: %.2fV", volt2);
    OLED_ShowStr(0, 4, line);

    if (alarm == 1)
        OLED_ShowStr(0, 6, "ERROR1 OVER TEMP");
    else if (alarm == 2)
        OLED_ShowStr(0, 6, "ERROR2 LOW VOLT");
    else
        OLED_ShowStr(0, 6, "SAFE NORMAL");
}