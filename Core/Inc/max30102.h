#ifndef MAX30102_H
#define MAX30102_H
#include "stm32f4xx_hal.h"
#include <stdint.h>

#define MAX30102_I2C_ADDR    (0x57 << 1)
#define MAX30102_REG_FIFO_WR_PTR  0x04
#define MAX30102_REG_OVF_COUNTER  0x05
#define MAX30102_REG_FIFO_RD_PTR  0x06
#define MAX30102_REG_FIFO_DATA    0x07
#define MAX30102_REG_FIFO_CONFIG  0x08
#define MAX30102_REG_MODE_CONFIG  0x09
#define MAX30102_REG_SPO2_CONFIG  0x0A
#define MAX30102_REG_LED1_PA      0x0C
#define MAX30102_REG_LED2_PA      0x0D
#define MAX30102_REG_INT_ENABLE1  0x02
#define MAX30102_REG_PART_ID      0xFF

uint8_t           MAX30102_IsPresent(I2C_HandleTypeDef *hi2c);
HAL_StatusTypeDef MAX30102_Init(I2C_HandleTypeDef *hi2c);
HAL_StatusTypeDef MAX30102_ReadFIFO(I2C_HandleTypeDef *hi2c, uint32_t *red, uint32_t *ir);
#endif
