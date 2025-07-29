/*
 * @Author: error: error: git config user.name & please set dead value or install git && error: git config user.email &
 * please set dead value or install git & please set dead value or install git
 * @Date: 2025-07-11 16:22:36
 * @LastEditors: WayneLouise 2546850503@qq.com
 * @LastEditTime: 2025-07-29 21:43:04
 * @FilePath: \RTD_BURN_TOOL\HardWare\LCD\lcd_init.h
 * @Description:
 *
 * Copyright (c) 2025 by ${git_name_email}, All Rights Reserved.
 */
#ifndef __LCD_INIT_H
#define __LCD_INIT_H

#include "common.h"
#include "stm32f4xx_hal.h"
#include <stdint.h> // 使用标准类型定义

#define USE_HORIZONTAL 3 // 0/1:竖屏, 2/3:横屏

#if USE_HORIZONTAL == 0 || USE_HORIZONTAL == 1
#define LCD_W 128 // 宽度
#define LCD_H 160 // 高度
#else
#define LCD_W 160
#define LCD_H 128
#endif

//----------------- LCD端口定义 ----------------
#define LCD_SCLK_GPIO_PIN GPIO_PIN_12
#define LCD_MOSI_GPIO_PIN GPIO_PIN_13
#define LCD_RES_GPIO_PIN GPIO_PIN_14
#define LCD_DC_GPIO_PIN GPIO_PIN_15
#define LCD_CS_GPIO_PIN GPIO_PIN_11
#define LCD_BLK_GPIO_PIN GPIO_PIN_12

#define LCD_SCLK_GPIO GPIOB
#define LCD_MOSI_GPIO GPIOB
#define LCD_RES_GPIO GPIOB
#define LCD_DC_GPIO GPIOB
#define LCD_CS_GPIO GPIOA
#define LCD_BLK_GPIO GPIOA


#define LCD_SCLK_Clr() HAL_GPIO_WritePin(LCD_SCLK_GPIO, LCD_SCLK_GPIO_PIN, GPIO_PIN_RESET)
#define LCD_SCLK_Set() HAL_GPIO_WritePin(LCD_SCLK_GPIO, LCD_SCLK_GPIO_PIN, GPIO_PIN_SET)

#define LCD_MOSI_Clr() HAL_GPIO_WritePin(LCD_MOSI_GPIO, LCD_MOSI_GPIO_PIN, GPIO_PIN_RESET)
#define LCD_MOSI_Set() HAL_GPIO_WritePin(LCD_MOSI_GPIO, LCD_MOSI_GPIO_PIN, GPIO_PIN_SET)

#define LCD_RES_Clr() HAL_GPIO_WritePin(LCD_RES_GPIO, LCD_RES_GPIO_PIN, GPIO_PIN_RESET)
#define LCD_RES_Set() HAL_GPIO_WritePin(LCD_RES_GPIO, LCD_RES_GPIO_PIN, GPIO_PIN_SET)

#define LCD_DC_Clr() HAL_GPIO_WritePin(LCD_DC_GPIO, LCD_DC_GPIO_PIN, GPIO_PIN_RESET)
#define LCD_DC_Set() HAL_GPIO_WritePin(LCD_DC_GPIO, LCD_DC_GPIO_PIN, GPIO_PIN_SET)

#define LCD_CS_Clr() HAL_GPIO_WritePin(LCD_CS_GPIO, LCD_CS_GPIO_PIN, GPIO_PIN_RESET)
#define LCD_CS_Set() HAL_GPIO_WritePin(LCD_CS_GPIO, LCD_CS_GPIO_PIN, GPIO_PIN_SET)

#define LCD_BLK_Clr() HAL_GPIO_WritePin(LCD_BLK_GPIO, LCD_BLK_GPIO_PIN, GPIO_PIN_RESET)
#define LCD_BLK_Set() HAL_GPIO_WritePin(LCD_BLK_GPIO, LCD_BLK_GPIO_PIN, GPIO_PIN_SET)

// 函数声明
void LCD_GPIO_Init(void);
void LCD_Writ_Bus(uint8_t dat);
void LCD_WR_DATA8(uint8_t dat);
void LCD_WR_DATA(uint16_t dat);
void LCD_WR_REG(uint8_t dat);
void LCD_Address_Set(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2);
void LCD_Init(void);

#endif
