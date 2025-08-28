/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2025 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "dma.h"
#include "gpio.h"
#include "i2c.h"
#include "spi.h"
#include "usart.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "common.h"
#include "rtthread.h"
#include "task.h"

#include "TCA9548A.h"
#include "hdmi_ddc.h"
#include "lcd.h"
#include "lcd_init.h"
#include "w25q128.h"

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
void System_Init(void);

// 定义 I2C1 和 I2C2 相关变量
extern I2C_HandleTypeDef hi2c1; // 主机 I2C1
extern I2C_HandleTypeDef hi2c2; // 从机 I2C2

extern volatile uint8_t i2c_dma_tx_done;
extern volatile uint8_t i2c_dma_rx_done;

// I2C发送字符串测试函数
// device_addr: 目标设备地址(7位)
// 返回值: 0-成功, 其他-错误代码
uint8_t I2C_Test_SendString(uint8_t device_addr)
{
    uint8_t status = 0;
    uint8_t tx_data[] = "Hello from I2C1 to I2C2!";
    uint8_t len = sizeof(tx_data) - 1; // 去掉末尾的'\0'

    // 启动传输
    I2C_Start();

    // 发送设备地址(写模式)
    I2C_SendByte((device_addr << 1) | 0x00);
    status = I2C_WaitAck();
    if (status != 0)
    {
        I2C_Stop();
        return 1; // 设备无应答
    }

    // 发送字符串数据
    for (uint8_t i = 0; i < len; i++)
    {
        I2C_SendByte(tx_data[i]);
        status = I2C_WaitAck();
        if (status != 0)
        {
            I2C_Stop();
            return 2; // 数据发送失败
        }
    }

    // 停止传输
    I2C_Stop();

    return 0; // 成功
}

// 使用示例
void test_i2c_string_transfer(void)
{
    uint8_t result;

    // 向地址为0x50的设备发送字符串
    result = I2C_Test_SendString(0x50);

    if (result == 0)
    {
        rt_kprintf("String sent successfully!\r\n");
    }
    else
    {
        rt_kprintf("Send failed with error code: %d\r\n", result);
    }
}
// 简化版时序测试函数
void I2C_Test_SimpleTiming(void)
{
    uint8_t tx_data[] = "Hello from I2C1 to I2C2!";
    
    rt_kprintf("Simple I2C timing test - outputting data pattern\r\n");
    
    // 完整的I2C传输序列
    I2C_Start();                    // 起始信号
    I2C_SendByte(0xA0);             // 设备地址（写模式）
    for (uint8_t i = 0; tx_data[i] != '\0'; i++) {
        I2C_SendByte(tx_data[i]);   // 发送数据字节
    }
    I2C_Stop();                     // 停止信号
    
    rt_kprintf("Timing test pattern output completed\r\n");
}
/* USER CODE END 0 */

/**
 * @brief  The application entry point.
 * @retval int
 */
int main(void)
{

    /* USER CODE BEGIN 1 */

    /* USER CODE END 1 */

    /* MCU Configuration--------------------------------------------------------*/

    /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
    // HAL_Init();

    /* USER CODE BEGIN Init */
    /* USER CODE END Init */

    /* Configure the system clock */
    // SystemClock_Config();

    /* USER CODE BEGIN SysInit */
    System_Init();

    /* USER CODE END SysInit */

    /* Initialize all configured peripherals */
    // MX_GPIO_Init();
    // MX_DMA_Init();
    // MX_SPI1_Init();
    // MX_USART1_UART_Init();
    // MX_I2C1_Init();
    // MX_I2C2_Init();
    /* USER CODE BEGIN 2 */

    /* USER CODE END 2 */

    /* Infinite loop */
    /* USER CODE BEGIN WHILE */
    while (1)
    {
        I2C_Test_SimpleTiming();
        rt_thread_mdelay(1000);
        /* USER CODE END WHILE */

        /* USER CODE BEGIN 3 */
    }
    /* USER CODE END 3 */
}

/**
 * @brief System Clock Configuration
 * @retval None
 */
void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

    /** Configure the main internal regulator output voltage
     */
    __HAL_RCC_PWR_CLK_ENABLE();
    __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE2);

    /** Initializes the RCC Oscillators according to the specified parameters
     * in the RCC_OscInitTypeDef structure.
     */
    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState = RCC_HSE_ON;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    RCC_OscInitStruct.PLL.PLLM = 25;
    RCC_OscInitStruct.PLL.PLLN = 336;
    RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
    RCC_OscInitStruct.PLL.PLLQ = 4;
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }

    /** Initializes the CPU, AHB and APB buses clocks
     */
    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
    {
        Error_Handler();
    }
}

/* USER CODE BEGIN 4 */
void System_Init(void)
{
    rt_kprintf("System init\r\n");
    MX_GPIO_Init();
    MX_DMA_Init();
    MX_SPI1_Init();
    W25Q128_Init();
    LCD_Init();
    HDMI_DDC_Init();
    // MX_I2C1_Init();
    // MX_I2C2_Init();
    Task_Init();
}
/* USER CODE END 4 */

/**
 * @brief  This function is executed in case of error occurrence.
 * @retval None
 */
void Error_Handler(void)
{
    /* USER CODE BEGIN Error_Handler_Debug */
    /* User can add his own implementation to report the HAL error return state */
    __disable_irq();
    while (1)
    {
    }
    /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
 * @brief  Reports the name of the source file and the source line number
 *         where the assert_param error has occurred.
 * @param  file: pointer to the source file name
 * @param  line: assert_param error line source number
 * @retval None
 */
void assert_failed(uint8_t *file, uint32_t line)
{
    /* USER CODE BEGIN 6 */
    /* User can add his own implementation to report the file name and line number,
       ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
    /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
