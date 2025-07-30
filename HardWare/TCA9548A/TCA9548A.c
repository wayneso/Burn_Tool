/*
 * @Author: WayneLouise 2546850503@qq.com
 * @Date: 2025-07-30 20:34:01
 * @LastEditors: WayneLouise 2546850503@qq.com
 * @LastEditTime: 2025-07-30 21:14:32
 * @FilePath: \MDK-ARMc:\Users\LouiseWayne\Desktop\RTD_BURN_TOOL\HardWare\TCA9548A\TCA9548A.c
 * @Description: 
 * 
 * Copyright (c) ${2025} by ${WSY}, All Rights Reserved. 
 */
#include "tca9548a.h"
#include "stm32f4xx_hal.h"
extern I2C_HandleTypeDef hi2c1;

// TCA9548A 默认地址（取决于 A0~A2）
#define TCA9548A_ADDR 0x70 << 1  // 注意左移1位为 HAL 库要求

/**
 * @brief 选择 TCA9548A 通道（0~7）
 * @param channel 通道号，0~7
 * @retval HAL status
 */
HAL_StatusTypeDef TCA9548A_SelectChannel(uint8_t channel)
{
    if (channel > 7) return HAL_ERROR;

    uint8_t control_byte = 1 << channel;
    return HAL_I2C_Master_Transmit(&hi2c1, TCA9548A_ADDR, &control_byte, 1, HAL_MAX_DELAY);
}

/**
 * @brief 关闭所有通道
 */
HAL_StatusTypeDef TCA9548A_DisableAllChannels(void)
{
    uint8_t control_byte = 0x00;
    return HAL_I2C_Master_Transmit(&hi2c1, TCA9548A_ADDR, &control_byte, 1, HAL_MAX_DELAY);
}
