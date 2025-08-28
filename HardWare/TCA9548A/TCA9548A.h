/*
 * @Author: WayneLouise 2546850503@qq.com
 * @Date: 2025-07-30 20:33:51
 * @LastEditors: WayneLouise 2546850503@qq.com
 * @LastEditTime: 2025-08-05 19:48:19
 * @FilePath: \RTD_BURN_TOOL\HardWare\TCA9548A\TCA9548A.h
 * @Description: 
 * 
 * Copyright (c) ${2025} by ${WSY}, All Rights Reserved. 
 */
#ifndef __TCA9548A_H
#define __TCA9548A_H

#include "rtthread.h"
#include "stm32f4xx_hal.h"  
#define TCA9548A_ADDR     0x70 
rt_err_t TCA9548A_SelectChannel(I2C_HandleTypeDef *hi2c, uint8_t channel);

rt_err_t TCA9548A_SelectChannel_DMA(I2C_HandleTypeDef *hi2c, uint8_t channel);

// 外部标志声明
extern volatile uint8_t tca9548a_dma_tx_done;

#endif
