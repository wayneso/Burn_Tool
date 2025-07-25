/*
 * @Author: WayneLouise 2546850503@qq.com
 * @Date: 2025-07-13 01:02:00
 * @LastEditors: WayneLouise 2546850503@qq.com
 * @LastEditTime: 2025-07-25 21:19:14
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
#define FLASH_START_ADDR 0x000000
Bin_Data_t Bin_Data = {0};
uint8_t checksum = 0;
uint8_t rx_buf[256] = {0};
uint8_t tx_buf[256] = {0};
static char Receive_Bin_Task_stack[TASK_STACK_SIZE_HUGE];
static struct rt_thread Receive_Bin_Task;
static void Receive_Bin_Task_entry(void *param)
{

    while (1)
    {
        if (Bin_Data.header == Bin_Data_header && Bin_Data.end == Bin_Data_end)
        {
            uint32_t addr = (Bin_Data.addr[0] << 16) | (Bin_Data.addr[1] << 8) | Bin_Data.addr[2];

            switch (Bin_Data.order)
            {
            case ERASE_CHIP_ORDER:
                if (addr == 0)
                {
                    rt_kprintf("w25q128_chip_erase running\r\n");
                    w25q128_chip_erase();
                    // W25Q128_ReadWrite_Test();
                }
                else
                {
                    if (W25Q128_Erase_From_Zero_To(addr) == RT_EOK)
                    {
                        rt_kprintf("W25Q128_BlockErase finish! Addr: 0x%06X\r\n", addr);
                        if (W25Q128_PageProgram(FLASH_START_ADDR, Bin_Data.data, 256) == RT_EOK)
                        {
                            rt_kprintf("write finish!\r\n");
                            if (W25Q128_ReadData(FLASH_START_ADDR, rx_buf, 256) == RT_EOK)
                            {
                                for (size_t i = 0; i < 10; i++)
                                {
                                    rt_kprintf("%d\r\n", rx_buf[i]);
                                }
                            }
                        }
                    }
                }

            case SENT_BIN_DATA_ORDER:
                checksum = 0;
                for (int i = 0; i < PAGE_SIZE; ++i)
                {
                    checksum ^= Bin_Data.data[i];
                }
                if (checksum != Bin_Data.checksum)
                {
                    rt_kprintf("Checksum error! expected: 0x%02X, received: 0x%02X\n", checksum, Bin_Data.checksum);
                    break;
                }

                rt_kprintf("Write addr = 0x%06X\n", addr);
                if (W25Q128_PageProgram(addr, &Bin_Data.data[PAGE_SIZE], PAGE_SIZE) == RT_EOK)
                {
                    rt_kprintf("Write success: 0x%06X -> 256 bytes\n", addr);
                    if (W25Q128_ReadData(addr, rx_buf, 256) == RT_EOK)
                    {
                        for (size_t i = 0; i < 10; i++)
                        {
                            rt_kprintf("%d\r\n", rx_buf[i]);
                        }
                    }
                }
                else
                {
                    rt_kprintf("Write failed at addr: 0x%06X\n", addr);
                }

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
