/*
 * @Author: WayneLouise 2546850503@qq.com
 * @Date: 2025-07-10 18:20:54
 * @LastEditors: WayneLouise 2546850503@qq.com
 * @LastEditTime: 2025-07-10 18:59:43
 * @FilePath: \RTD_BURN_TOOL\HardWare\LCD\lcd_init.h
 * @Description: 
 * 
 * Copyright (c) 2025 by ${git_name_email}, All Rights Reserved. 
 */
#ifndef __LCD_INIT_H
#define __LCD_INIT_H

#include "stm32f4xx_hal.h"
#include "common.h"

// ?????? (0/1=??, 2/3=??)
#define USE_HORIZONTAL 1

// ?????
#if (USE_HORIZONTAL == 0 || USE_HORIZONTAL == 1)
#define LCD_WIDTH  128
#define LCD_HEIGHT 160
#else
#define LCD_WIDTH  160
#define LCD_HEIGHT 128
#endif

// ??????
#define RGB565(r,g,b) (((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3))

// GPIO???? (??HAL???)
typedef struct {
    GPIO_TypeDef *port;
    uint16_t     pin;
} LCD_PinDef;

extern LCD_PinDef LCD_PINS[];

// ???????
#define LCD_CS_Clr()   LCD_PINS[0].port->BSRR = (LCD_PINS[0].pin << 16)
#define LCD_CS_Set()   LCD_PINS[0].port->BSRR = LCD_PINS[0].pin
#define LCD_DC_Clr()   LCD_PINS[1].port->BSRR = (LCD_PINS[1].pin << 16)
#define LCD_DC_Set()   LCD_PINS[1].port->BSRR = LCD_PINS[1].pin
#define LCD_RES_Clr()   LCD_PINS[2].port->BSRR = (LCD_PINS[0].pin << 16)
#define LCD_RES_Set()   LCD_PINS[2].port->BSRR = LCD_PINS[0].pin
#define LCD_MOSI_Clr()   LCD_PINS[3].port->BSRR = (LCD_PINS[1].pin << 16)
#define LCD_MOSI_Set()   LCD_PINS[3].port->BSRR = LCD_PINS[1].pin
#define LCD_SCLK_Clr()   LCD_PINS[4].port->BSRR = (LCD_PINS[1].pin << 16)
#define LCD_SCLK_Set()   LCD_PINS[4].port->BSRR = LCD_PINS[1].pin
#define LCD_BLK_Clr()   LCD_PINS[5].port->BSRR = (LCD_PINS[1].pin << 16)
#define LCD_BLK_Set()   LCD_PINS[5].port->BSRR = LCD_PINS[1].pin
// ...????????

// ????
void LCD_GPIO_Init(void);
void LCD_Write_Bus(uint8_t dat);
void LCD_WR_DATA8(uint8_t dat);
void LCD_WR_DATA(uint16_t dat);
void LCD_WR_REG(uint8_t dat);
void LCD_Address_Set(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2);
void LCD_Init(void);
void LCD_DrawPixel(uint16_t x, uint16_t y, uint16_t color);

#endif /* __LCD_INIT_H */
