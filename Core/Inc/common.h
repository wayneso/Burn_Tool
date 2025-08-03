/*
 * @Author: WayneLouise 2546850503@qq.com
 * @Date: 2025-07-10 18:20:53
 * @LastEditors: WayneLouise 2546850503@qq.com
 * @LastEditTime: 2025-08-03 15:22:50
 * @FilePath: \MDK-ARMc:\Users\LouiseWayne\Desktop\RTD_BURN_TOOL\Core\Inc\common.h
 * @Description: 
 * 
 * Copyright (c) 2025 by ${git_name_email}, All Rights Reserved. 
 */
#ifndef __COMMON_H
#define __COMMON_H

#ifdef __cplusplus
extern "C"
{
#endif

#include "stm32f4xx_hal.h"
#include <stdbool.h>
#include <stdint.h>

 /* 精简数据类型 */
 typedef uint8_t u8;
 typedef uint16_t u16;
 typedef uint32_t u32;

/* 位操作宏 */
#define BIT(n) (1U << (n))
// #define SET_BIT(reg, bit)  ((reg) |= BIT(bit))
#define CLR_BIT(reg, bit) ((reg) &= ~BIT(bit))

/* 调试输出 */
#ifdef DEBUG
#include <stdio.h>
#define LOG(fmt, ...) printf("[LCD] " fmt, ##__VA_ARGS__)
#else
#define LOG(...)
#endif

#define PAGE_SIZE   4096//8192//4096
#define FLASH_START_ADDR 0x000000

#pragma pack(push, 1)  // 开始1字节对齐
typedef struct {
    uint8_t header;              // 帧头 0x11
    uint8_t order;               // 命令
    uint8_t addr[3];             // 写入地址，高位在前
    uint8_t data[PAGE_SIZE];     
    uint8_t checksum[4];           // checksum校验值（仅 data 部分）
    uint8_t end;                 // 帧尾 0x21
} Bin_Data_t;
#pragma pack(pop)  // 恢复默认对齐

#define Bin_Data_t_SIZE sizeof(Bin_Data_t)

enum {
    ERASE_CHIP_ORDER,
    SENT_BIN_DATA_ORDER,
    FINISH_ORDER
};

#define Bin_Data_header             0x11
#define Bin_Data_end                0x21


uint32_t Calculate_Checksum(const uint8_t *data, size_t len);

#ifdef __cplusplus
}
#endif

#endif /* __COMMON_H */
