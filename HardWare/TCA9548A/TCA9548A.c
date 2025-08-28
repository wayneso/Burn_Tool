/*
 * @Author: WayneLouise 2546850503@qq.com
 * @Date: 2025-07-30 20:34:01
 * @LastEditors: WayneLouise 2546850503@qq.com
 * @LastEditTime: 2025-08-05 19:46:24
 * @FilePath: \RTD_BURN_TOOL\HardWare\TCA9548A\TCA9548A.c
 * @Description:
 *
 * Copyright (c) ${2025} by ${WSY}, All Rights Reserved.
 */
#include "tca9548a.h"

#include "rtthread.h"
#include "stm32f4xx_hal.h"
extern volatile uint8_t i2c_dma_tx_done;

// TCA9548A 选择通道的函数
rt_err_t TCA9548A_SelectChannel(I2C_HandleTypeDef *hi2c, uint8_t channel)
{
    // 检查通道是否有效，TCA9548A 有 8 个通道（0-7）
    if (channel > 7)
    {
        return RT_ERROR;
    }

    // 设置要选择的通道
    uint8_t data = 1 << channel;  // 选择相应通道的掩码

    // 使用普通的 I2C 传输向 TCA9548A 发送选择的通道
    HAL_StatusTypeDef status = HAL_I2C_Master_Transmit(hi2c, TCA9548A_ADDR << 1, &data, 1, HAL_MAX_DELAY);
    if (status != HAL_OK)
    {
        rt_kprintf("TCA9548A: Failed to select channel %d\r\n", channel);
        return RT_ERROR;
    }

    // 成功选择通道
    rt_kprintf("TCA9548A: Channel %d selected\r\n", channel);
    return RT_EOK;
}
