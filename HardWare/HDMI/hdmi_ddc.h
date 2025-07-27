#ifndef __HDMI_DDC_H
#define __HDMI_DDC_H

#include "common.h"

#define Slaver_Addr 0x94
#define I2C_Write_Order 0x6F
#define I2C_Read_Order 0x60

HAL_StatusTypeDef HDMI_DDC_Write(uint8_t reg, uint8_t *data, uint16_t size);
HAL_StatusTypeDef HDMI_DDC_Read(uint8_t reg, uint8_t *buffer, uint16_t size);

#endif
