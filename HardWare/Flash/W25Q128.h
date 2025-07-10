/*
 * @Author: error: error: git config user.name & please set dead value or install git && error: git config user.email & please set dead value or install git & please set dead value or install git
 * @Date: 2025-07-10 16:36:54
 * @LastEditors: WayneLouise 2546850503@qq.com
 * @LastEditTime: 2025-07-10 22:54:51
 * @FilePath: \RTD_BURN_TOOL\HardWare\Flash\W25Q128.h
 * @Description: 
 * 
 * Copyright (c) 2025 by ${git_name_email}, All Rights Reserved. 
 */
#ifndef __W25Q128_H__
#define __W25Q128_H__

#include "stm32f4xx_hal.h"
#include "rtthread.h"
// 根据实际情况修改
#define W25Q128_CS_GPIO_PORT   GPIOA
#define W25Q128_CS_PIN         GPIO_PIN_4
#define W25Q128_SPI_HANDLE     hspi1

extern SPI_HandleTypeDef W25Q128_SPI_HANDLE;

// JEDEC ID：Manufacturer, Memory Type, Capacity
#define W25Q128_JEDEC_ID  0xEF4018

// 常用命令
#define CMD_WRITE_ENABLE    0x06
#define CMD_WRITE_DISABLE   0x04
#define CMD_READ_ID         0x9F
#define CMD_READ_DATA       0x03
#define CMD_PAGE_PROGRAM    0x02
#define CMD_SECTOR_ERASE    0x20
#define CMD_CHIP_ERASE      0xC7//0x60//0xC7
#define CMD_READ_STATUS1    0x05
#define CMD_ENTER_4BYTE_ADDR_MODE 0xB7

// Flash 参数
#define W25Q128_PAGE_SIZE   256
#define W25Q128_SECTOR_SIZE 4096

// === 接口函数声明 ===
rt_err_t W25Q128_Init(void);
rt_err_t W25Q128_WriteEnable(void);
rt_err_t W25Q128_ReadStatusRegister1(uint8_t *status);
rt_err_t W25Q128_WaitBusy(uint32_t timeout_ms);
rt_err_t W25Q128_ReadID(uint32_t *id_out);
rt_err_t W25Q128_ReadData(uint32_t addr, uint8_t *buf, uint32_t len);
rt_err_t W25Q128_PageProgram(uint32_t addr, const uint8_t *buf, uint32_t len);
rt_err_t W25Q128_SectorErase(uint32_t addr);
rt_err_t W25Q128_ChipErase(void);
rt_err_t Get_And_Check_Flash_ID(uint32_t *id_out, uint8_t max_retry);

void Flash_Init(void);

#endif
