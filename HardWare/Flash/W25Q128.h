/*
 * @Author: WayneLouise 2546850503@qq.com
 * @Date: 2025-07-10 18:20:54
 * @LastEditors: WayneLouise 2546850503@qq.com
 * @LastEditTime: 2025-07-27 01:44:48
 * @FilePath: \RTD_BURN_TOOL\HardWare\Flash\W25Q128.h
 * @Description: 
 * 
 * Copyright (c) 2025 by ${git_name_email}, All Rights Reserved. 
 */
#ifndef __W25Q128_H
#define __W25Q128_H

#include "stdint.h"
#include "rtthread.h"
#include "stm32f4xx_hal.h"

#define W25Q128_SPI_HANDLE hspi1

/* GPIO CS 口定义 */
#define W25Q128_CS_GPIO_PORT     GPIOA
#define W25Q128_CS_PIN           GPIO_PIN_4

/* W25Q128 指令定义 */
#define CMD_WRITE_ENABLE         0x06
#define CMD_READ_STATUS_REG1     0x05
#define CMD_PAGE_PROGRAM         0x02
#define CMD_READ_DATA            0x03
#define CMD_BLOCK_ERASE          0xD8
#define CMD_CHIP_ERASE           0xC7
#define CMD_READ_ID              0x9F

/* 控制 CS 宏 */
#define W25Q128_CS_LOW()         HAL_GPIO_WritePin(W25Q128_CS_GPIO_PORT, W25Q128_CS_PIN, GPIO_PIN_RESET)
#define W25Q128_CS_HIGH()        HAL_GPIO_WritePin(W25Q128_CS_GPIO_PORT, W25Q128_CS_PIN, GPIO_PIN_SET)

/* W25Q128 API 函数声明 */
void W25Q128_Init(void);
uint32_t W25Q128_ReadID(void);

rt_err_t W25Q128_ReadData(uint32_t addr, uint8_t *data, uint32_t len);
rt_err_t W25Q128_PageProgram(uint32_t addr, const uint8_t *data, uint32_t len);
rt_err_t W25Q128_BlockErase(uint32_t addr);
rt_err_t W25Q128_ChipErase(void);
rt_err_t W25Q128_Erase_From_Zero_To(uint32_t addr);

void W25Q128_WriteEnable(void);
void W25Q128_WaitBusy(void);

uint32_t Detect_Flash_Bin_Length(void);
uint32_t Calculate_Flash_Bin_Checksum(uint32_t addr);
#endif /* __W25Q128_H */
