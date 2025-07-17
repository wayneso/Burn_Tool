/*
 * @Author: WayneLouise 2546850503@qq.com
 * @Date: 2025-07-13 01:02:00
 * @LastEditors: WayneLouise 2546850503@qq.com
 * @LastEditTime: 2025-07-17 21:09:46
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
#include <rtthread.h>
#include "test.h"

/* 定义任务栈空间 */
ALIGN(RT_ALIGN_SIZE)
static char thread_stack[TASK_STACK_SIZE_LARGE];
static struct rt_thread thread;
static void thread_entry(void *param)
{
    while (1)
    {
        rt_kprintf("task runing\r\n");
        w25q128_perf_test();
        rt_thread_mdelay(1000);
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

MSH_CMD_EXPORT(task_sample, task sample);


void Task_Init(void)
{

    task_sample();
}
