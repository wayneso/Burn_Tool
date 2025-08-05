#ifndef _HDMI_DDC_H
#define _HDMI_DDC_H

#include "common.h"
#include "rtthread.h"

#define Slaver_Addr 0x94
#define I2C_Write_Order 0x6F
#define I2C_Read_Order 0x60

rt_err_t HDMI_DDC_Write(I2C_HandleTypeDef *hi2c, uint16_t device_addr, uint8_t *data, uint16_t data_len);
rt_err_t HDMI_DDC_Read(I2C_HandleTypeDef *hi2c, uint16_t device_addr, uint8_t *data, uint16_t data_len);

#endif
