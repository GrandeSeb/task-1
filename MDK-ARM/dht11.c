#include "dht11.h"

DHT11_Data dht11 = {0, 0, 0};

// ?????(72MHz?????)
static void DHT11_DelayUs(uint16_t us)
{
    uint16_t i;
    while (us--)
    {
        i = 10;
        while (i--);
    }
}

// ??PA2?????
static void DHT11_Pin_Out(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = GPIO_PIN_2;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;     // ????
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}

// ??PA2?????
static void DHT11_Pin_In(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = GPIO_PIN_2;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}

// ????????
static uint8_t DHT11_Start(void)
{
    uint8_t response = 0;

    DHT11_Pin_Out();
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_RESET);
    HAL_Delay(20);                       // ????18ms
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_SET);
    DHT11_DelayUs(30);                   // ??20~40us

    DHT11_Pin_In();
    DHT11_DelayUs(40);                   // ??DHT11??

    if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_2) == GPIO_PIN_RESET)
    {
        DHT11_DelayUs(80);               // ???????
        if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_2) == GPIO_PIN_SET)
        {
            response = 1;
        }
    }

    // ??DHT11????(80us???)
    while (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_2) == GPIO_PIN_SET);
    return response;
}

// ??????
static uint8_t DHT11_ReadByte(void)
{
    uint8_t i, byte = 0;

    for (i = 0; i < 8; i++)
    {
        // ?????(50us)
        while (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_2) == GPIO_PIN_RESET);

        DHT11_DelayUs(40);               // ??40us???

        byte <<= 1;
        if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_2) == GPIO_PIN_SET)
        {
            byte |= 0x01;
        }

        // ???????
        while (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_2) == GPIO_PIN_SET);
    }
    return byte;
}

// ========== ?????:??????? ==========
void DHT11_Read(void)
{
    uint8_t humi_high, humi_low, temp_high, temp_low, checksum;
    static uint32_t last_read_time = 0;

    #include "dht11.h"

DHT11_Data dht11 = {0, 0, 0};

static void DHT11_DelayUs(uint16_t us)
{
    uint16_t i;
    while (us--)
    {
        i = 10;
        while (i--);
    }
}

static void DHT11_Pin_Out(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = GPIO_PIN_2;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}

static void DHT11_Pin_In(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = GPIO_PIN_2;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}

static uint8_t DHT11_Start(void)
{
    uint8_t response = 0;
    DHT11_Pin_Out();
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_RESET);
    HAL_Delay(20);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_SET);
    DHT11_DelayUs(30);
    DHT11_Pin_In();
    DHT11_DelayUs(40);
    if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_2) == GPIO_PIN_RESET)
    {
        DHT11_DelayUs(80);
        if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_2) == GPIO_PIN_SET)
            response = 1;
    }
    while (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_2) == GPIO_PIN_SET);
    return response;
}

static uint8_t DHT11_ReadByte(void)
{
    uint8_t i, byte = 0;
    for (i = 0; i < 8; i++)
    {
        while (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_2) == GPIO_PIN_RESET);
        DHT11_DelayUs(40);
        byte <<= 1;
        if (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_2) == GPIO_PIN_SET)
            byte |= 0x01;
        while (HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_2) == GPIO_PIN_SET);
    }
    return byte;
}

void DHT11_Read(void)
{
    uint8_t humi_high, humi_low, temp_high, temp_low, checksum;
    static uint32_t last_read_time = 0;

    if (HAL_GetTick() - last_read_time < 2000)
        return;
    last_read_time = HAL_GetTick();

    if (DHT11_Start() == 0)
    {
        dht11.valid = 0;
        DHT11_Pin_Out();
        HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_SET);
        return;
    }

    humi_high = DHT11_ReadByte();
    humi_low  = DHT11_ReadByte();
    temp_high = DHT11_ReadByte();
    temp_low  = DHT11_ReadByte();
    checksum  = DHT11_ReadByte();

    DHT11_Pin_Out();
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_SET);

    if ((humi_high + humi_low + temp_high + temp_low) == checksum)
    {
        dht11.humidity    = humi_high;
        dht11.temperature = temp_high;
        dht11.valid = 1;
    }
    else
    {
        dht11.valid = 0;
    }
}