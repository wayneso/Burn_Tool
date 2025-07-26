/*
 * @Author: WayneLouise 2546850503@qq.com
 * @Date: 2025-07-13 01:02:00
 * @LastEditors: WayneLouise 2546850503@qq.com
 * @LastEditTime: 2025-07-27 02:14:17
 * @FilePath: \RTD_BURN_TOOL\Core\Src\task.c
 * @Description:
 *
 * Copyright (c) 2025 by ${git_name_email}, All Rights Reserved.
 */
/*
 * @Author: WayneLouise 2546850503@qq.com
 * @Date: 2025-07-13 01:02:00
 * @LastEditors: WayneLouise 2546850503@qq.com
 * @LastEditTime: 2025-07-26 13:06:41
 * @FilePath: \RTD_BURN_TOOL\Core\Src\task.c
 * @Description:
 *
 * Copyright (c) 2025 by ${git_name_email}, All Rights Reserved.
 */
/*
 * @Author: WayneLouise 2546850503@qq.com
 * @Date: 2025-07-13 01:02:00
 * @LastEditors: WayneLouise 2546850503@qq.com
 * @LastEditTime: 2025-07-24 00:11:08
 * @FilePath: \RTD_BURN_TOOL\Core\Src\task.c
 * @Description:
 *
 * Copyright (c) 2025 by ${git_name_email}, All Rights Reserved.
 */
/*
 * @Author: WayneLouise 2546850503@qq.com
 * @Date: 2025-07-13 01:02:00
 * @LastEditors: WayneLouise 2546850503@qq.com
 * @LastEditTime: 2025-07-17 20:56:07
 * @FilePath: \RTD_BURN_TOOL\Core\Src\task.c
 * @Description:
 *
 * Copyright (c) 2025 by ${git_name_email}, All Rights Reserved.
 */
#include "task.h"
#include "W25Q128.h"
#include "common.h"
#include "test.h"
#include <rtthread.h>
#include <string.h>
#include "lcd.h"
/* 定义任务栈空间 */
ALIGN(RT_ALIGN_SIZE)
static char thread_stack[TASK_STACK_SIZE_LARGE];
static struct rt_thread thread;
static void thread_entry(void *param)
{
    while (1)
    {
        rt_kprintf("task runing\r\n");
        // w25q128_perf_test();
        rt_thread_mdelay(10000);
    }
}
/* 线程示例 */
int task_sample(void)
{
    rt_thread_init(&thread, "thread", thread_entry, RT_NULL, &thread_stack[0], sizeof(thread_stack),
                   TASK_PRIORITY_NORMAL - 1, THREAD_TIMESLICE);
    rt_thread_startup(&thread);

    return 0;
}

extern UART_HandleTypeDef huart1;
Bin_Data_t Bin_Data = {0};
uint32_t checksum = 0;
uint8_t rx_buf[256] = {0};
const uint8_t Finish_Message[4] = {0x20, 0x01, 0x07, 0x20};
static char Receive_Bin_Task_stack[4096];
static struct rt_thread Receive_Bin_Task;
static void Receive_Bin_Task_entry(void *param)
{

    while (1)
    {
        if (Bin_Data.header == Bin_Data_header && Bin_Data.end == Bin_Data_end)
        {
            uint32_t addr = (Bin_Data.addr[0] << 16) | (Bin_Data.addr[1] << 8) | Bin_Data.addr[2];
            uint32_t checksum_rece = (Bin_Data.checksum[0] << 24) | (Bin_Data.checksum[1] << 16) |
                                     (Bin_Data.checksum[2] << 8) | Bin_Data.checksum[3];

            switch (Bin_Data.order)
            {
            case ERASE_CHIP_ORDER:
                if (addr == 0)
                {
                    rt_kprintf("未加载bin文件\r\n");
                }
                else
                {
                    if (W25Q128_Erase_From_Zero_To(addr) == RT_EOK)
                    {
                        rt_kprintf("Flash Erase finish! Addr: 0x%06X\r\n", addr);
                    }
                }
                break;

            case SENT_BIN_DATA_ORDER:
                checksum = 0;
                checksum = Calculate_Checksum(Bin_Data.data, PAGE_SIZE);
                if (checksum != checksum_rece)
                {
                    rt_kprintf("Checksum error! expected: 0x%08X, received: 0x%08X\n", checksum, checksum_rece);
                    break;
                }
                else
                {
                    rt_kprintf("Checksum expected: 0x%08X, received: 0x%08X\n", checksum, checksum_rece);
                }
                bool all_success = true;
                for (size_t i = 0; i < PAGE_SIZE / 256; i++)
                {
                    uint32_t page_addr = addr + i * 256;

                    if (W25Q128_PageProgram(page_addr, &Bin_Data.data[i * 256], 256) == RT_EOK)
                    {
                        // rt_kprintf("write addr: 0x%06X\r\n", page_addr);

                        if (W25Q128_ReadData(page_addr, rx_buf, 256) != RT_EOK)
                        {
                            all_success = false;
                            break;
                        }
                    }
                    else
                    {
                        rt_kprintf("Write failed at addr: 0x%06X\n", page_addr);
                        all_success = false;
                        break;
                    }
                }

                if (all_success)
                {
                    HAL_UART_Transmit(&huart1, Finish_Message, 4, 50);
                    // rt_kprintf("已写入 \r\n");
                }

                break;
            case FINISH_ORDER:
                uint32_t flash_bin_checksum = 0;
                uint8_t Flash_Bin_Rx_buf[1024];
                uint32_t total_len = addr; // addr 是最终地址，不是块数量
                uint32_t offset = 0;

                while (offset < total_len)
                {
                    uint32_t read_len = ((total_len - offset) >= 1024) ? 1024 : (total_len - offset);
                    uint32_t read_addr = FLASH_START_ADDR + offset;

                    if (W25Q128_ReadData(read_addr, Flash_Bin_Rx_buf, read_len) == RT_EOK)
                    {
                        for (uint32_t i = 0; i < read_len; i++)
                        {
                            flash_bin_checksum += Flash_Bin_Rx_buf[i];
                        }
                    }
                    else
                    {
                        rt_kprintf("读取 Flash 地址 0x%08X 失败！\n", read_addr);
                        break;
                    }

                    offset += read_len;
                }

                rt_kprintf("Flash 校验和: 0x%08X\n", flash_bin_checksum);
                LCD_ShowHexNum(45, 40, flash_bin_checksum, 8, RED, WHITE, 16);
                break;
            default:
                break;
            }
            memset(&Bin_Data, 0, Bin_Data_t_SIZE);
        }
        rt_thread_mdelay(1); // 防止任务跑满CPU
    }
}

int Receive_Bin_Task_Init(void)
{
    rt_thread_init(&Receive_Bin_Task, "Receive_Bin_Task", Receive_Bin_Task_entry, RT_NULL, &Receive_Bin_Task_stack[0],
                   sizeof(Receive_Bin_Task_stack), TASK_PRIORITY_NORMAL - 1, THREAD_TIMESLICE);
    rt_thread_startup(&Receive_Bin_Task);

    return 0;
}

MSH_CMD_EXPORT(task_sample, task sample);

void Task_Init(void)
{
    // task_sample();
    Receive_Bin_Task_Init();
}
