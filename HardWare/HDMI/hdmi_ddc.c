/*
 * @Author: WayneLouise 2546850503@qq.com
 * @Date: 2025-07-27 16:31:34
 * @LastEditors: WayneLouise 2546850503@qq.com
 * @LastEditTime: 2025-07-29 20:45:56
 * @FilePath: \RTD_BURN_TOOL\HardWare\HDMI\hdmi_ddc.c
 * @Description: 
 * 
 * Copyright (c) 2025 by ${git_name_email}, All Rights Reserved. 
 */
#include "hdmi_ddc.h"
#include "common.h"
#include "rtthread.h"
#include "i2c.h"
#include "hdmi_ddc.h"
#include "stm32f4xx_hal.h"

extern I2C_HandleTypeDef hi2c1;  // I2C1句柄


HAL_StatusTypeDef HDMI_DDC_Write(uint8_t reg, uint8_t* data, uint16_t size)
{
    return HAL_I2C_Mem_Write(&hi2c1, Slaver_Addr << 1, reg, I2C_MEMADD_SIZE_8BIT, data, size, HAL_MAX_DELAY);
}

HAL_StatusTypeDef HDMI_DDC_Read(uint8_t reg, uint8_t* buffer, uint16_t size)
{
    return HAL_I2C_Mem_Read(&hi2c1, Slaver_Addr << 1, reg, I2C_MEMADD_SIZE_8BIT, buffer, size, HAL_MAX_DELAY);
}
