#include "max30102.h"

static HAL_StatusTypeDef write_reg(I2C_HandleTypeDef *hi2c, uint8_t reg, uint8_t val) {
    uint8_t buf[2] = {reg, val};
    return HAL_I2C_Master_Transmit(hi2c, MAX30102_I2C_ADDR, buf, 2, 100);
}

static HAL_StatusTypeDef read_reg(I2C_HandleTypeDef *hi2c, uint8_t reg, uint8_t *val) {
    HAL_StatusTypeDef ret;
    ret = HAL_I2C_Master_Transmit(hi2c, MAX30102_I2C_ADDR, &reg, 1, 100);
    if (ret != HAL_OK) return ret;
    return HAL_I2C_Master_Receive(hi2c, MAX30102_I2C_ADDR, val, 1, 100);
}

uint8_t MAX30102_IsPresent(I2C_HandleTypeDef *hi2c) {
    uint8_t id = 0;
    if (read_reg(hi2c, MAX30102_REG_PART_ID, &id) != HAL_OK) return 0;
    return (id == 0x15) ? 1 : 0;
}

HAL_StatusTypeDef MAX30102_Init(I2C_HandleTypeDef *hi2c) {
    HAL_StatusTypeDef ret;
    ret = write_reg(hi2c, MAX30102_REG_MODE_CONFIG, 0x40);
    if (ret != HAL_OK) return ret;
    HAL_Delay(100);
    write_reg(hi2c, MAX30102_REG_FIFO_WR_PTR, 0x00);
    write_reg(hi2c, MAX30102_REG_OVF_COUNTER, 0x00);
    write_reg(hi2c, MAX30102_REG_FIFO_RD_PTR, 0x00);
    ret = write_reg(hi2c, MAX30102_REG_FIFO_CONFIG, 0x4F); if (ret != HAL_OK) return ret;
    ret = write_reg(hi2c, MAX30102_REG_MODE_CONFIG, 0x03); if (ret != HAL_OK) return ret;
    ret = write_reg(hi2c, MAX30102_REG_SPO2_CONFIG, 0x27); if (ret != HAL_OK) return ret;
    ret = write_reg(hi2c, MAX30102_REG_LED1_PA,     0x1F); if (ret != HAL_OK) return ret;
    ret = write_reg(hi2c, MAX30102_REG_LED2_PA,     0x1F); if (ret != HAL_OK) return ret;
    ret = write_reg(hi2c, MAX30102_REG_INT_ENABLE1, 0x80);
    return ret;
}

HAL_StatusTypeDef MAX30102_ReadFIFO(I2C_HandleTypeDef *hi2c, uint32_t *red, uint32_t *ir) {
    uint8_t buf[6] = {0};
    uint8_t reg = MAX30102_REG_FIFO_DATA;
    HAL_StatusTypeDef ret;
    ret = HAL_I2C_Master_Transmit(hi2c, MAX30102_I2C_ADDR, &reg, 1, 100);
    if (ret != HAL_OK) return ret;
    ret = HAL_I2C_Master_Receive(hi2c, MAX30102_I2C_ADDR, buf, 6, 100);
    if (ret != HAL_OK) return ret;
    *red = ((uint32_t)(buf[0] & 0x03) << 16) | ((uint32_t)buf[1] << 8) | buf[2];
    *ir  = ((uint32_t)(buf[3] & 0x03) << 16) | ((uint32_t)buf[4] << 8) | buf[5];
    return HAL_OK;
}
