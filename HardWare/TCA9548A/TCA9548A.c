/*
 * @Author: WayneLouise 2546850503@qq.com
 * @Date: 2025-07-30 20:34:01
 * @LastEditors: WayneLouise 2546850503@qq.com
 * @LastEditTime: 2025-08-05 01:39:15
 * @FilePath: \MDK-ARMc:\Users\LouiseWayne\Desktop\RTD_BURN_TOOL\HardWare\TCA9548A\TCA9548A.c
 * @Description:
 *
 * Copyright (c) ${2025} by ${WSY}, All Rights Reserved.
 */
#include "tca9548a.h"

#include "rtthread.h"
#include "stm32f4xx_hal.h"  
extern volatile uint8_t i2c_dma_tx_done;  

rt_err_t TCA9548A_SelectChannel_DMA(I2C_HandleTypeDef *hi2c, uint8_t channel)
{
    if (channel > 7)
    {
        return RT_ERROR;  
    }

    uint8_t data = 1 << channel;  
    i2c_dma_tx_done = 0;  

    HAL_StatusTypeDef status = HAL_I2C_Master_Transmit_DMA(hi2c, TCA9548A_ADDR, &data, 1);
    if (status != HAL_OK)
    {
        return RT_ERROR;  
    }

    while (!i2c_dma_tx_done)
    {
    }

    return RT_EOK;  
}
