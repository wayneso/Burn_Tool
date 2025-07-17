/*
 * @Author: error: error: git config user.name & please set dead value or install git && error: git config user.email &
 * please set dead value or install git & please set dead value or install git
 * @Date: 2025-07-10 16:36:54
 * @LastEditors: WayneLouise 2546850503@qq.com
 * @LastEditTime: 2025-07-14 22:40:07
 * @FilePath: \RTD_BURN_TOOL\HardWare\Flash\W25Q128.h
 * @Description: W25Q128 Flash驱动头文件
 *
 * Copyright (c) 2025 by ${git_name_email}, All Rights Reserved.
 */
#ifndef __W25Q128_H__
#define __W25Q128_H__

#include "rtthread.h"
#include "stm32f4xx_hal.h"

// 根据实际情况修改
#define W25Q128_CS_GPIO_PORT GPIOA
#define W25Q128_CS_PIN GPIO_PIN_4
#define W25Q128_SPI_HANDLE hspi1

extern SPI_HandleTypeDef W25Q128_SPI_HANDLE;

// JEDEC ID：Manufacturer, Memory Type, Capacity
#define W25Q128_JEDEC_ID 0xEF4018

// 常用命令
#define CMD_WRITE_ENABLE         0x06
#define CMD_WRITE_DISABLE        0x04
#define CMD_READ_ID              0x9F
#define CMD_READ_DATA            0x03
#define CMD_PAGE_PROGRAM         0x02
#define CMD_SECTOR_ERASE         0x20
#define CMD_BLOCK_ERASE          0xD8
#define CMD_CHIP_ERASE           0xC7 // 0x60//0xC7
#define CMD_READ_STATUS_REG1     0x05
#define CMD_READ_STATUS_REG2     0x35
#define CMD_READ_STATUS_REG3     0x15
#define CMD_WRITE_STATUS_REG1    0x01
#define CMD_WRITE_STATUS_REG2    0x31
#define CMD_WRITE_STATUS_REG3    0x11
#define CMD_ENTER_4BYTE_ADDR_MODE 0xB7

// 状态寄存器位定义
#define STATUS_REG1_BUSY         0x01  // 忙标志位
#define STATUS_REG1_WEL          0x02  // 写使能锁存
#define STATUS_REG1_BP0          0x04  // 块保护位0
#define STATUS_REG1_BP1          0x08  // 块保护位1
#define STATUS_REG1_BP2          0x10  // 块保护位2
#define STATUS_REG1_TB           0x20  // 顶部/底部保护位
#define STATUS_REG1_SEC          0x40  // 扇区/块保护位
#define STATUS_REG1_SRP          0x80  // 状态寄存器保护

#define STATUS_REG2_SRL          0x01  // 状态寄存器锁存
#define STATUS_REG2_QE           0x02  // 四线使能
#define STATUS_REG2_LB1          0x20  // 安全寄存器锁定位1
#define STATUS_REG2_LB2          0x40  // 安全寄存器锁定位2
#define STATUS_REG2_LB3          0x80  // 安全寄存器锁定位3

// Flash 参数
#define W25Q128_PAGE_SIZE        256     // 页大小(字节)
#define W25Q128_SECTOR_SIZE      4096    // 扇区大小(字节)
#define W25Q128_BLOCK_SIZE       65536   // 块大小(字节)
#define W25Q128_FLASH_SIZE       16777216 // 总容量(16MB, 字节)

// === 接口函数声明 ===
/* 初始化函数 */
rt_err_t W25Q128_Init(void);
void Flash_Init(void);

/* 基本操作 */
rt_err_t W25Q128_WriteEnable(void);
rt_err_t W25Q128_WriteDisable(void);
rt_err_t W25Q128_WaitForWriteComplete(void);

/* ID操作 */
rt_err_t W25Q128_ReadID(uint32_t *id_out);
rt_err_t Get_And_Check_Flash_ID(uint32_t *id_out, uint8_t max_retry);

/* 状态寄存器操作 */
rt_err_t W25Q128_ReadStatusReg(uint8_t reg_num, uint8_t *status);
rt_err_t W25Q128_WriteStatusReg(uint8_t reg_num, uint8_t status);

/* 数据操作 */
rt_err_t W25Q128_ReadData(uint32_t addr, uint8_t *data, uint32_t len);
rt_err_t W25Q128_PageProgram(uint32_t addr, const uint8_t *data, uint16_t len);

/* 擦除操作 */
rt_err_t W25Q128_SectorErase(uint32_t addr);
rt_err_t W25Q128_BlockErase(uint32_t addr);
rt_err_t W25Q128_ChipErase(void);

#endif /* __W25Q128_H__ */
