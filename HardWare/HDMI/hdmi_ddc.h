#ifndef _HDMI_DDC_H
#define _HDMI_DDC_H

#include "common.h"
#include "rtthread.h"

#define HARD_WARE_MODE       0
#define SOFE_MODE            1

#define I2C_MODE_DEF    SOFE_MODE

#define Slaver_Addr 0x94
#define I2C_Write_Order 0x6F
#define I2C_Read_Order 0x60

#if (I2C_MODE_DEF   ==  SOFE_MODE)
void HDMI_DDC_Init(void);
void I2C_Start(void);
void I2C_Stop(void);
uint8_t I2C_WaitAck(void);
void I2C_Ack(void);
void I2C_NAck(void);

void I2C_SendByte(uint8_t txd);
uint8_t I2C_ReceiveByte(uint8_t ack);
uint8_t I2C_CheckDevice(uint8_t addr);

#elif (I2C_MODE_DEF   ==  HARD_WARE_MODE)
rt_err_t HDMI_DDC_Write(I2C_HandleTypeDef *hi2c, uint16_t device_addr, uint8_t *data, uint16_t data_len);
rt_err_t HDMI_DDC_Read(I2C_HandleTypeDef *hi2c, uint16_t device_addr, uint8_t *data, uint16_t data_len);
#endif

#endif
