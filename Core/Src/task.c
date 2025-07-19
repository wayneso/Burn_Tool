/*
 * @Author: WayneLouise 2546850503@qq.com
 * @Date: 2025-07-13 01:02:00
 * @LastEditors: WayneLouise 2546850503@qq.com
 * @LastEditTime: 2025-07-20 04:17:06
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

#define PACKET_SIZE 263
#define FLASH_START_ADDR 0x000000
uint8_t rx_buf[PACKET_SIZE];

static char Receive_Bin_Task_stack[TASK_STACK_SIZE_HUGE];
static struct rt_thread Receive_Bin_Task;
static void Receive_Bin_Task_entry(void *param)
{
    uint8_t checksum = 0;
    while (1)
    {
        // rt_kprintf("Receive_Bin_Task runing\r\n");
        if (HAL_UART_Receive(&huart1, rx_buf, PACKET_SIZE, 500) == HAL_OK)
        {
            if (rx_buf[0] == Bin_Data_header && rx_buf[262] == Bin_Data_end)
            {
                switch (rx_buf[1])
                {
                case ERASE_CHIP_ORDER:
                    /* code */
                    rt_kprintf("erase chip order runing\r\n");
                    // if (W25Q128_ChipErase() == RT_EOK)
                    //     rt_kprintf("erase chip finish\n");
                    // else
                    //     rt_kprintf("erase chip fail\n");
                    // w25q128_perf_test();
                    w25q128_chip_erase();
                    break;
                case SENT_BIN_DATA_ORDER:
                    // 校验 checksum（从 header[0] 到 data[255] 之间，共 261 字节）

                    for (int i = 0; i < 261; ++i)
                    {
                        checksum ^= rx_buf[i];
                    }

                    if (checksum != rx_buf[261])
                    {
                        rt_kprintf("Checksum error! expected: 0x%02X, received: 0x%02X\n", checksum, rx_buf[261]);
                        break;
                    }

                    // 提取 3 字节地址（小端）
                    uint32_t addr = (rx_buf[4] << 16) | (rx_buf[3] << 8) | rx_buf[2];
                    rt_kprintf("Write addr = 0x%06X\n", addr);

                    // 写入 Flash（页写函数每次最多写入 256 字节）
                    if (W25Q128_PageProgram(addr, &rx_buf[5], 256) == RT_EOK)
                    {
                        rt_kprintf("Write success: 0x%06X -> 256 bytes\n", addr);
                    }
                    else
                    {
                        rt_kprintf("Write failed at addr: 0x%06X\n", addr);
                    }

                    break;
                default:
                    break;
                }
            }

            // frame_ready = 0; // 清除标志

            // 校验帧头尾
            // if (Bin_Data.header == 0x11 && Bin_Data.end == 0x21)
            // {
            //     // 地址
            //     uint32_t address = ((uint32_t)Bin_Data.addr[0] << 16) |
            //                        ((uint32_t)Bin_Data.addr[1] << 8) |
            //                        ((uint32_t)Bin_Data.addr[2]);

            //     // 计算校验
            //     uint8_t sum = 0;
            //     for (int i = 0; i < 256; i++)
            //         sum ^= Bin_Data.data[i];

            //     if (sum == Bin_Data.checksum)
            //     {
            //         // 写入 Flash
            //         W25Q128_PageProgram(address, Bin_Data.data, 256);
            //         uint8_t ack = 0x07;
            //         HAL_UART_Transmit(&huart1, &ack, 1, 100);
            //     }
            //     else
            //     {
            //         uint8_t nack = 0x20;
            //         HAL_UART_Transmit(&huart1, &nack, 1, 100);
            //     }
            // }
            // else
            // {
            //      uint8_t nack = 0x5A;
            //     HAL_UART_Transmit(&huart1, &nack, 1, 100);
            // }

            // 启动下一帧接收
            // HAL_UART_Receive_IT(&huart1, (uint8_t *)&Bin_Data, Bin_Data_t_SIZE);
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
