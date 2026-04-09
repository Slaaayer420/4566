/**
 * @file    dht11.h
 * @brief   Driver DHT11 — temperature et humidite (protocole 1-fil)
 *          Broche : PC11 (DHT11_GPIO_Port / DHT11_GPIO_Pin)
 *          Alimentation : 3.3V ou 5V
 *          Delais precis via DWT (activer dans main.c avant FreeRTOS)
 */
#ifndef DHT11_H
#define DHT11_H

#include "stm32f4xx_hal.h"
#include <stdint.h>

typedef enum {
    DHT11_OK       = 0,
    DHT11_TIMEOUT  = 1,
    DHT11_CHECKSUM = 2
} DHT11_Status_t;

typedef struct {
    float temp_c;
    float humidity;
} DHT11_Data_t;

DHT11_Status_t DHT11_Read(DHT11_Data_t *data);

#endif
