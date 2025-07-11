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
#include "gpio.h"
#include "spi.h"
#include "usart.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "common.h"
#include "rtthread.h"
// #include "lcd_init.h"
// #include "lcd.h"
#include "w25q128.h"
#include "lcd.h"
#include "lcd_init.h"
#include "pic.h"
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
void Device_Init(void);

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

void W25Q128_ChipErase_Verify_Test(void)
{
    uint8_t write_buf[16] = {0xDE, 0xAD, 0xBE, 0xEF, 0x11, 0x22, 0x33, 0x44,
                             0x55, 0x66, 0x77, 0x88, 0x99, 0xAA, 0xBB, 0xCC};
    uint8_t read_buf[16] = {0};

    rt_kprintf("\n=== Flash Chip Erase Test ===\n");

    // Step 1: Program test data to address 0x000000
    if (W25Q128_PageProgram(0x00000000, write_buf, sizeof(write_buf)) != RT_EOK)
    {
        rt_kprintf("Page program failed.\n");
        return;
    }

    // Step 2: Read back to confirm program
    if (W25Q128_ReadData(0x00000000, read_buf, sizeof(read_buf)) != RT_EOK)
    {
        rt_kprintf("Read after program failed.\n");
        return;
    }

    rt_kprintf("Data before chip erase:\n");
    for (int i = 0; i < 16; i++)
        rt_kprintf("%02X ", read_buf[i]);
    rt_kprintf("\n");

    // Step 3: Erase entire chip
    rt_kprintf("Performing chip erase...\n");
    if (W25Q128_ChipErase() != RT_EOK)
    {
        rt_kprintf("Chip erase failed or timed out.\n");
        return;
    }

    // Step 4: Read back to confirm erase
    if (W25Q128_ReadData(0x00000000, read_buf, sizeof(read_buf)) != RT_EOK)
    {
        rt_kprintf("Read after erase failed.\n");
        return;
    }

    rt_kprintf("Data after chip erase:\n");
    for (int i = 0; i < 16; i++)
        rt_kprintf("%02X ", read_buf[i]);
    rt_kprintf("\n");

    // Step 5: Check if all bytes are 0xFF
    rt_bool_t erased_ok = RT_TRUE;
    for (int i = 0; i < 16; i++)
    {
        if (read_buf[i] != 0xFF)
        {
            erased_ok = RT_FALSE;
            break;
        }
    }

    if (erased_ok)
        rt_kprintf("Chip erase verification passed: all bytes are 0xFF.\n");
    else
        rt_kprintf("Chip erase verification FAILED: data not fully erased.\n");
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

    /* USER CODE BEGIN Init */
    Device_Init();
    /* USER CODE END Init */

    /* Configure the system clock */

    /* USER CODE BEGIN SysInit */

    /* USER CODE END SysInit */

    /* Initialize all configured peripherals */

    /* USER CODE BEGIN 2 */
    // LCD_Init(); // Initialize the LCD
    //  LCD_Clear(WHITE); // Clear the LCD with white color
    /* USER CODE END 2 */

    /* Infinite loop */
    /* USER CODE BEGIN WHILE */
    while (1)
    {
        /* USER CODE END WHILE */
        // W25Q128_ChipErase_Verify_Test();
			    uint16_t colors[] = {RED, GREEN, BLUE, YELLOW, CYAN, MAGENTA, WHITE, BLACK};
    uint8_t i = 0;

    //while (1)
    //{
     //   LCD_Fill(0, 0, LCD_W, LCD_H, colors[i]); // ??????
      //  i = (i + 1) % (sizeof(colors) / sizeof(colors[0])); // ??????
     //   rt_thread_mdelay(500); // ?????? 500ms
    //}
		
		LCD_ShowPicture(0,0,160,128,gImage_HINEEN);
        rt_thread_mdelay(1000);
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

void Device_Init(void)
{
    MX_GPIO_Init();
    MX_SPI1_Init();
    Flash_Init();
		LCD_Init();
		
}
