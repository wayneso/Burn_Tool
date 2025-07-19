/*
 * @Author: WayneLouise 2546850503@qq.com
 * @Date: 2025-07-13 01:02:08
 * @LastEditors: WayneLouise 2546850503@qq.com
 * @LastEditTime: 2025-07-18 01:34:28
 * @FilePath: \RTD_BURN_TOOL\Core\Inc\task.h
 * @Description: 
 * 
 * Copyright (c) 2025 by ${git_name_email}, All Rights Reserved. 
 */
#ifndef __TASK_H__
#define __TASK_H__

#include <rtthread.h>

#ifdef __cplusplus
extern "C" {
#endif
/* 任务时间片定义 */
#define THREAD_TIMESLICE          10

/* 任务优先级定义 */
#define TASK_PRIORITY_HIGHEST     0
#define TASK_PRIORITY_NORMAL      10
#define TASK_PRIORITY_LOWEST      31

/* 任务栈大小定义 */
#define TASK_STACK_SIZE_SMALL     256
#define TASK_STACK_SIZE_NORMAL    512
#define TASK_STACK_SIZE_LARGE     1024
#define TASK_STACK_SIZE_HUGE      2048



void Task_Init(void);




#ifdef __cplusplus
}
#endif

#endif /* __TASK_H__ */
