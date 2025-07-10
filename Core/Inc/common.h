#ifndef __COMMON_H
#define __COMMON_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f4xx_hal.h"
#include <stdint.h>
#include <stdbool.h>

/* 精简数据类型 */
typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;

/* 位操作宏 */
#define BIT(n)        (1U << (n))
//#define SET_BIT(reg, bit)  ((reg) |= BIT(bit))
#define CLR_BIT(reg, bit)  ((reg) &= ~BIT(bit))

/* 调试输出 */
#ifdef DEBUG
#include <stdio.h>
#define LOG(fmt, ...) printf("[LCD] " fmt, ##__VA_ARGS__)
#else
#define LOG(...)
#endif

/* 延时函数声明 */
void delay_ms(u32 ms);
void delay_us(u32 us);

#ifdef __cplusplus
}
#endif

#endif /* __COMMON_H */
