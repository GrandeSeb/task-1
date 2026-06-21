#ifndef __DHT11_H
#define __DHT11_H

#include "main.h"

typedef struct
{
    uint8_t temperature;
    uint8_t humidity;
    uint8_t valid;
} DHT11_Data;

extern DHT11_Data dht11;

void DHT11_Read(void);

#endif