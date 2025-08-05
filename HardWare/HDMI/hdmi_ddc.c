/*
 * @Author: WayneLouise 2546850503@qq.com
 * @Date: 2025-07-27 16:31:34
 * @LastEditors: WayneLouise 2546850503@qq.com
 * @LastEditTime: 2025-08-05 01:40:57
 * @FilePath: \MDK-ARMc:\Users\LouiseWayne\Desktop\RTD_BURN_TOOL\HardWare\HDMI\hdmi_ddc.c
 * @Description:
 *
 * Copyright (c) ${2025} by ${WSY}, All Rights Reserved.
 */
/*
 * @Author: WayneLouise 2546850503@qq.com
 * @Date: 2025-07-27 16:31:34
 * @LastEditors: WayneLouise 2546850503@qq.com
 * @LastEditTime: 2025-08-05 01:33:59
 * @FilePath: \MDK-ARMc:\Users\LouiseWayne\Desktop\RTD_BURN_TOOL\HardWare\HDMI\hdmi_ddc.c
 * @Description:
 *
 * Copyright (c) 2025 by ${git_name_email}, All Rights Reserved.
 */
#include "hdmi_ddc.h"
#include "common.h"
#include "hdmi_ddc.h"
#include "i2c.h"
#include "rtthread.h"
#include "stm32f4xx_hal.h"

extern I2C_HandleTypeDef hi2c1; 
extern volatile uint8_t i2c_dma_tx_done;
extern volatile uint8_t i2c_dma_rx_done;
rt_err_t HDMI_DDC_Write(I2C_HandleTypeDef *hi2c, uint16_t device_addr, uint8_t *data, uint16_t data_len)
{
    i2c_dma_tx_done = 0;

    HAL_StatusTypeDef status = HAL_I2C_Master_Transmit_DMA(hi2c, device_addr, data, data_len);
    if (status != HAL_OK)
    {
        return RT_ERROR;
    }

    while (i2c_dma_tx_done == 0)
    {
    }

    return RT_EOK;
}

rt_err_t HDMI_DDC_Read(I2C_HandleTypeDef *hi2c, uint16_t device_addr, uint8_t *data, uint16_t data_len)
{
    i2c_dma_rx_done = 0;

    HAL_StatusTypeDef status = HAL_I2C_Master_Receive_DMA(hi2c, device_addr, data, data_len);
    if (status != HAL_OK)
    {
        return RT_ERROR;
    }
    while (i2c_dma_rx_done == 0)
    {
    }

    return RT_EOK;
}
