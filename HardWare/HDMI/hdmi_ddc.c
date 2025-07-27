#include "hdmi.h"
#include "common.h"
#include "rtthread.h"
#include "i2c.h"
#include "hdmi_ddc.h"
#include "stm32f4xx_hal.h"

extern I2C_HandleTypeDef hi2c1;  // I2C1句柄

#define DDC_I2C_ADDR  0x50  // 从设备地址，根据对方设置决定

HAL_StatusTypeDef HDMI_DDC_Write(uint8_t reg, uint8_t* data, uint16_t size)
{
    return HAL_I2C_Mem_Write(&hi2c1, DDC_I2C_ADDR << 1, reg, I2C_MEMADD_SIZE_8BIT, data, size, HAL_MAX_DELAY);
}

HAL_StatusTypeDef HDMI_DDC_Read(uint8_t reg, uint8_t* buffer, uint16_t size)
{
    return HAL_I2C_Mem_Read(&hi2c1, DDC_I2C_ADDR << 1, reg, I2C_MEMADD_SIZE_8BIT, buffer, size, HAL_MAX_DELAY);
}
