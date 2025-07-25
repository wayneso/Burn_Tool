/*
 * @Author: WayneLouise 2546850503@qq.com
 * @Date: 2025-07-17 21:07:26
 * @LastEditors: WayneLouise 2546850503@qq.com
 * @LastEditTime: 2025-07-25 18:19:02
 * @FilePath: \RTD_BURN_TOOL\Core\Src\test.c
 * @Description:
 *
 * Copyright (c) 2025 by ${git_name_email}, All Rights Reserved.
 */
#include "test.h"
#include "W25Q128.h"
#include "common.h"
#include <rtthread.h>
#include <string.h> // for memcmp

#include "w25q128.h"

#define TEST_ADDR  0x000000  // 读写起始地址
#define TEST_LEN   256       // 读写长度

void W25Q128_ReadWrite_Test(void)
{
    uint8_t write_buf[TEST_LEN];
    uint8_t read_buf[TEST_LEN];

    // 填充写缓冲区数据（示例写入连续数字）
    for (int i = 0; i < TEST_LEN; i++)
    {
        write_buf[i] = i + 20;
    }

    // 擦除对应块，保证可以写
    W25Q128_BlockErase(TEST_ADDR);

    // 写数据到 Flash
    if (W25Q128_PageProgram(TEST_ADDR, write_buf, TEST_LEN) == RT_EOK)
    {
        rt_kprintf("写入成功\r\n");
    }
    else
    {
        rt_kprintf("写入失败\r\n");
        return;
    }

    // 读数据回读缓冲区
    if (W25Q128_ReadData(TEST_ADDR, read_buf, TEST_LEN) == RT_EOK)
    {
        rt_kprintf("读取成功，前十个数据:\r\n");
        for (int i = 0; i < 10; i++)
        {
            rt_kprintf("%02X ", read_buf[i]);
        }
        rt_kprintf("\r\n");
    }
    else
    {
        rt_kprintf("读取失败\r\n");
    }
}

void w25q128_chip_erase(void)
{
    uint32_t start_tick = rt_tick_get();
    if (W25Q128_ChipErase() != RT_EOK)
    {
        rt_kprintf("Chip erase failed!\n");
        return;
    }
    uint32_t use_tick = rt_tick_get() - start_tick;
    float use_sec = use_tick * 1.0f / RT_TICK_PER_SECOND;
    int sec = (int)use_sec;
    int ms = (int)((use_sec - sec) * 1000);
    rt_kprintf("Chip erase finished, use time: %d.%03d s\n", sec, ms);
}
#if 0
#define TEST_SECTOR_ADDR 0x000000 // 测试地址起点
#define TEST_DATA_SIZE 256        // 每次写入/读取数据字节数（建议为页大小）
static uint8_t write_data[TEST_DATA_SIZE];
static uint8_t read_data[TEST_DATA_SIZE];

void w25q128_perf_test(void)
{
    // 初始化写入数据（填充固定内容）
    for (int i = 0; i < TEST_DATA_SIZE; i++)
    {
        write_data[i] = i;
    }

    // 1. 擦除测试区域（10 个扇区，每扇区 4KB）
    rt_kprintf("Erasing sectors...\n");
    for (int i = 0; i < 10; i++)
    {
        uint32_t addr = TEST_SECTOR_ADDR + i * 4096;
        if (W25Q128_SectorErase(addr) != RT_EOK)
        {
            rt_kprintf("Sector erase failed at 0x%06X\n", addr);
            return;
        }
        rt_thread_mdelay(50); // 擦除完成等待
    }

    // 2. 写入性能测试（写入10页）
    rt_kprintf("Testing write performance...\n");
    uint32_t start = rt_tick_get();
    for (int i = 0; i < 10; i++)
    {
        uint32_t addr = TEST_SECTOR_ADDR + i * TEST_DATA_SIZE;
        if (W25Q128_PageProgram(addr, write_data, TEST_DATA_SIZE) != RT_EOK)
        {
            rt_kprintf("Write failed at 0x%06X\n", addr);
            return;
        }
    }
    uint32_t elapsed = rt_tick_get() - start;
    float write_speed = (10.0f * TEST_DATA_SIZE) / (elapsed * RT_TICK_PER_SECOND / 1024.0f);
    int write_speed_int = (int)(write_speed * 100); // 保留两位小数
    rt_kprintf("Write speed: %d.%02d KB/s\n", write_speed_int / 100, write_speed_int % 100);

    // 3. 读取性能测试（读10页，重复10次，总共100次）
    rt_kprintf("Testing read performance...\n");
    start = rt_tick_get();
    for (int i = 0; i < 100; i++)
    {
        uint32_t addr = TEST_SECTOR_ADDR + (i % 10) * TEST_DATA_SIZE;
        if (W25Q128_ReadData(addr, read_data, TEST_DATA_SIZE) != RT_EOK)
        {
            rt_kprintf("Read failed at 0x%06X\n", addr);
            return;
        }
    }
    elapsed = rt_tick_get() - start;
    float read_speed = (100.0f * TEST_DATA_SIZE) / (elapsed * RT_TICK_PER_SECOND / 1024.0f);
    int read_speed_int = (int)(read_speed * 100); // 保留两位小数
    rt_kprintf("Read speed: %d.%02d KB/s\n", read_speed_int / 100, read_speed_int % 100);
}


#endif
