/*
 * @Author: WayneLouise 2546850503@qq.com
 * @Date: 2025-07-27 16:31:34
 * @LastEditors: WayneLouise 2546850503@qq.com
 * @LastEditTime: 2025-08-29 00:59:37
 * @FilePath: \RTD_BURN_TOOL\HardWare\HDMI\hdmi_ddc.c
 * @Description:
 *
 * Copyright (c) ${2025} by ${WSY}, All Rights Reserved.
 */
/*
 * @Author: WayneLouise 2546850503@qq.com
 * @Date: 2025-07-27 16:31:34
 * @LastEditors: WayneLouise 2546850503@qq.com
 * @LastEditTime: 2025-08-05 01:33:59
 * @FilePath: \MDK-ARMc:\Users\LouiseWayne\Desktop\RTD_BURN_TOOL\HardWare\HDMI\hdmi_ddc.c
 * @Description:
 *
 * Copyright (c) 2025 by ${git_name_email}, All Rights Reserved.
 */
#include "hdmi_ddc.h"
#include "common.h"
#include "hdmi_ddc.h"
#include "i2c.h"
#include "rtthread.h"
#include "stm32f4xx_hal.h"

extern I2C_HandleTypeDef hi2c1; 
extern volatile uint8_t i2c_dma_tx_done;
extern volatile uint8_t i2c_dma_rx_done;
#if (I2C_MODE_DEF   ==  SOFE_MODE)
// 定义 SDA / SCL 引脚
#define I2C_SCL_GPIO_PORT   GPIOB
#define I2C_SCL_PIN         GPIO_PIN_6

#define I2C_SDA_GPIO_PORT   GPIOB
#define I2C_SDA_PIN         GPIO_PIN_7

// 宏定义控制 SDA/SCL
#define IIC_SCL_H()         HAL_GPIO_WritePin(I2C_SCL_GPIO_PORT, I2C_SCL_PIN, GPIO_PIN_SET)
#define IIC_SCL_L()         HAL_GPIO_WritePin(I2C_SCL_GPIO_PORT, I2C_SCL_PIN, GPIO_PIN_RESET)

#define IIC_SDA_H()         HAL_GPIO_WritePin(I2C_SDA_GPIO_PORT, I2C_SDA_PIN, GPIO_PIN_SET)
#define IIC_SDA_L()         HAL_GPIO_WritePin(I2C_SDA_GPIO_PORT, I2C_SDA_PIN, GPIO_PIN_RESET)

#define IIC_SDA_READ()      HAL_GPIO_ReadPin(I2C_SDA_GPIO_PORT, I2C_SDA_PIN)

// 全局变量
static uint32_t SystemCoreClock = 84000000; // F401典型主频84MHz

// 初始化 DWT (针对Cortex-M4)
void DWT_Init(void)
{
    // 使能DWT单元
    if (!(CoreDebug->DEMCR & CoreDebug_DEMCR_TRCENA_Msk)) {
        CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    }
    
    // 重置周期计数器
    DWT->CYCCNT = 0;
    
    // 使能周期计数器
    DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
}

// 微秒延时函数（针对F401优化）
static inline void delay_us(uint32_t us)
{
    uint32_t start = DWT->CYCCNT;
    // 计算需要的时钟周期数
    uint32_t ticks = us * (SystemCoreClock / 1000000);
    
    // 处理计数器溢出
    if (ticks > 0xFFFFFFFE) {
        ticks = 0xFFFFFFFE;
    }
    
    while ((DWT->CYCCNT - start) < ticks) {
        // 空循环等待
    }
}

// I2C延时（标准100kHz）
static inline void I2C_Delay(void)
{
    delay_us(5); // 100kHz I2C时钟
}

// 设置SDA为输出（开漏模式，符合I2C标准）
static inline void SDA_OUT(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = I2C_SDA_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(I2C_SDA_GPIO_PORT, &GPIO_InitStruct);
}

// 设置SDA为输入（带上拉，提高抗干扰能力）
static inline void SDA_IN(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = I2C_SDA_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;  // 添加内部上拉
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(I2C_SDA_GPIO_PORT, &GPIO_InitStruct);
}

// I2C总线初始化
void HDMI_DDC_Init(void)
{
    // 初始化GPIO
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    
    // SCL引脚配置
    GPIO_InitStruct.Pin = I2C_SCL_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_OD;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(I2C_SCL_GPIO_PORT, &GPIO_InitStruct);
    
    // SDA引脚初始化为输入
    SDA_IN();
    
    // 初始化DWT
    DWT_Init();
    
    // 总线空闲状态
    IIC_SCL_H();
    IIC_SDA_H();
    delay_us(10);
}

// I2C起始信号
void I2C_Start(void)
{
    SDA_OUT();
    IIC_SDA_H();
    IIC_SCL_H();
    I2C_Delay();
    IIC_SDA_L();
    I2C_Delay();
    IIC_SCL_L();
    I2C_Delay();
}

// I2C停止信号
void I2C_Stop(void)
{
    SDA_OUT();
    IIC_SCL_L();
    IIC_SDA_L();
    I2C_Delay();
    IIC_SCL_H();
    I2C_Delay();
    IIC_SDA_H();
    I2C_Delay();
}

// 等待应答
uint8_t I2C_WaitAck(void)
{
    uint16_t errTime = 0;
    
    SDA_IN();
    IIC_SCL_H();
    I2C_Delay();
    
    // 等待SDA被拉低（应答）
    while (IIC_SDA_READ()) {
        if (++errTime > 500) { // 适当增加超时时间
            I2C_Stop();
            return 1; // 超时错误
        }
        delay_us(2);
    }
    
    IIC_SCL_L();
    return 0; // 成功收到应答
}

// 发送应答
void I2C_Ack(void)
{
    IIC_SCL_L();
    SDA_OUT();
    IIC_SDA_L();
    I2C_Delay();
    IIC_SCL_H();
    I2C_Delay();
    IIC_SCL_L();
}

// 发送非应答
void I2C_NAck(void)
{
    IIC_SCL_L();
    SDA_OUT();
    IIC_SDA_H();
    I2C_Delay();
    IIC_SCL_H();
    I2C_Delay();
    IIC_SCL_L();
}

// 发送一个字节
void I2C_SendByte(uint8_t txd)
{
    SDA_OUT();
    IIC_SCL_L();
    
    for (uint8_t i = 0; i < 8; i++) {
        // 发送最高位
        (txd & 0x80) ? IIC_SDA_H() : IIC_SDA_L();
        txd <<= 1;
        
        I2C_Delay();
        IIC_SCL_H();
        I2C_Delay();
        IIC_SCL_L();
        I2C_Delay();
    }
}

// 接收一个字节
uint8_t I2C_ReceiveByte(uint8_t ack)
{
    uint8_t receive = 0;
    
    SDA_IN();
    IIC_SCL_L();
    
    for (uint8_t i = 0; i < 8; i++) {
        I2C_Delay();
        IIC_SCL_H();
        I2C_Delay();
        
        receive <<= 1;
        if (IIC_SDA_READ()) {
            receive |= 0x01;
        }
        
        IIC_SCL_L();
    }
    
    // 发送应答/非应答
    if (ack) {
        I2C_Ack();
    } else {
        I2C_NAck();
    }
    
    return receive;
}

// 检查设备是否存在
uint8_t I2C_CheckDevice(uint8_t addr)
{
    uint8_t status;
    
    I2C_Start();
    I2C_SendByte(addr << 1); // 写地址
    status = I2C_WaitAck();
    I2C_Stop();
    
    return status;
}



#elif (I2C_MODE_DEF   ==  HARD_WARE_MODE)
rt_err_t HDMI_DDC_Write(I2C_HandleTypeDef *hi2c, uint16_t device_addr, uint8_t *data, uint16_t data_len)
{
    i2c_dma_tx_done = 0;

    HAL_StatusTypeDef status = HAL_I2C_Master_Transmit_DMA(hi2c, device_addr, data, data_len);
    if (status != HAL_OK)
    {
        return RT_ERROR;
    }

    while (i2c_dma_tx_done == 0)
    {
    }

    return RT_EOK;
}

rt_err_t HDMI_DDC_Read(I2C_HandleTypeDef *hi2c, uint16_t device_addr, uint8_t *data, uint16_t data_len)
{
    i2c_dma_rx_done = 0;

    HAL_StatusTypeDef status = HAL_I2C_Master_Receive_DMA(hi2c, device_addr, data, data_len);
    if (status != HAL_OK)
    {
        return RT_ERROR;
    }
    while (i2c_dma_rx_done == 0)
    {
    }

    return RT_EOK;
}
#endif

