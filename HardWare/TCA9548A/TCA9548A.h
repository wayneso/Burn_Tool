/*
 * @Author: WayneLouise 2546850503@qq.com
 * @Date: 2025-07-30 20:33:51
 * @LastEditors: WayneLouise 2546850503@qq.com
 * @LastEditTime: 2025-07-30 20:51:08
 * @FilePath: \MDK-ARMc:\Users\LouiseWayne\Desktop\RTD_BURN_TOOL\HardWare\TCA9548A\tca9548a.h
 * @Description: 
 * 
 * Copyright (c) ${2025} by ${WSY}, All Rights Reserved. 
 */
#ifndef __TCA9548A_H
#define __TCA9548A_H

#include "stm32f4xx_hal.h"

HAL_StatusTypeDef TCA9548A_SelectChannel(uint8_t channel);
HAL_StatusTypeDef TCA9548A_DisableAllChannels(void);

#endif
