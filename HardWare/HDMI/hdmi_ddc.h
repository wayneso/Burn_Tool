#ifndef __HDMI_DDC_H
#define __HDMI_DDC_H

#include "common.h"

#define DDC_I2C_ADDR  0x50  // 从设备地址，根据对方设置决定

HAL_StatusTypeDef HDMI_DDC_Write(uint8_t reg, uint8_t* data, uint16_t size);
HAL_StatusTypeDef HDMI_DDC_Read(uint8_t reg, uint8_t* buffer, uint16_t size);
































#endif
