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

#define PAGE_SIZE 256

#pragma pack(push, 1)  // 关闭字节对齐

typedef struct {
    uint8_t header;              // 帧头 0x11
    uint8_t order;               //命令
    uint8_t addr[3];             // 写入地址，高位在前
    uint8_t data[PAGE_SIZE];     // 要写入的256字节数据
    uint8_t checksum;            // XOR校验值（仅 data 部分）
    uint8_t end;                 // 帧尾 0x21
} Bin_Data_t;
#pragma pack(pop)

#define Bin_Data_t_SIZE sizeof(Bin_Data_t)
static Bin_Data_t Bin_Data;     // 串口接收数据缓冲

enum {
    ERASE_CHIP_ORDER,
    SENT_BIN_DATA_ORDER,
};

#define Bin_Data_header             0x11
#define Bin_Data_end                0x21

static volatile uint8_t frame_ready = 0;  // 标志：收到一帧数据


uint32_t Calculate_Checksum(const uint8_t *data, size_t len);

#ifdef __cplusplus
}
#endif

#endif /* __COMMON_H */
