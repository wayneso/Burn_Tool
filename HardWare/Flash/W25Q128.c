#include "w25q128.h"
#include "common.h"
#include "rtthread.h"
#include "spi.h"
#include <string.h>

extern SPI_HandleTypeDef W25Q128_SPI_HANDLE;
/* 接收完成标志位 */
volatile uint8_t spi_rx_done = 0;
volatile uint8_t spi_tx_done = 0;

void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi)
{
    if (hspi == &W25Q128_SPI_HANDLE)
    {
        spi_tx_done = 1;
    }
}

void HAL_SPI_RxCpltCallback(SPI_HandleTypeDef *hspi)
{
    if (hspi == &W25Q128_SPI_HANDLE)
    {
        spi_rx_done = 1;
    }
}
void HAL_SPI_TxRxCpltCallback(SPI_HandleTypeDef *hspi)
{
    if (hspi == &W25Q128_SPI_HANDLE)
    {
        spi_tx_done = 1;
        spi_rx_done = 1;
    }
}
void W25Q128_Init(void)
{
    W25Q128_WriteEnable();
    W25Q128_CS_HIGH();
    rt_kprintf("Flash init\r\n");
    uint32_t Flash_ID = W25Q128_ReadID();
    rt_kprintf("Flash ID: 0x%06X\r\n", Flash_ID);
}

uint32_t W25Q128_ReadID(void)
{
    uint8_t tx_buf[4] = {0x9F, 0xFF, 0xFF, 0xFF}; // 命令+3字节空数据，发送时填充0xFF
    uint8_t rx_buf[4] = {0};

    W25Q128_CS_LOW();
    HAL_SPI_TransmitReceive_DMA(&W25Q128_SPI_HANDLE, tx_buf, rx_buf, 4);

    while (!spi_tx_done || !spi_rx_done)
        ;
    W25Q128_CS_HIGH();
    return (rx_buf[1] << 16) | (rx_buf[2] << 8) | rx_buf[3];
}

rt_err_t W25Q128_ReadData(uint32_t addr, uint8_t *data, uint32_t len)
{
    if (!data || len == 0)
        return RT_EINVAL;

    uint8_t cmd[4] = {0x03, (addr >> 16) & 0xFF, (addr >> 8) & 0xFF, addr & 0xFF};

    W25Q128_CS_LOW();

    spi_tx_done = 0;
    HAL_SPI_Transmit_DMA(&W25Q128_SPI_HANDLE, cmd, 4);
    while (!spi_tx_done)
        ;
    spi_tx_done = 0;

    spi_rx_done = 0;
    HAL_SPI_Receive_DMA(&W25Q128_SPI_HANDLE, data, len);
    while (!spi_rx_done)
        ;
    spi_rx_done = 0;

    W25Q128_CS_HIGH();

    return RT_EOK;
}

rt_err_t W25Q128_PageProgram(uint32_t addr, const uint8_t *data, uint32_t len)
{
    if (!data || len == 0 || len > 256)
        return RT_EINVAL;

    uint8_t cmd[4] = {0x02, (addr >> 16) & 0xFF, (addr >> 8) & 0xFF, addr & 0xFF};

    W25Q128_WriteEnable();

    W25Q128_CS_LOW();

    spi_tx_done = 0;
    HAL_SPI_Transmit_DMA(&W25Q128_SPI_HANDLE, cmd, 4);
    while (!spi_tx_done)
        ;
    spi_tx_done = 0;

    spi_tx_done = 0;
    HAL_SPI_Transmit_DMA(&W25Q128_SPI_HANDLE, (uint8_t *)data, len);
    while (!spi_tx_done)
        ;
    spi_tx_done = 0;

    W25Q128_CS_HIGH();

    W25Q128_WaitBusy();
    return RT_EOK;
}

void W25Q128_WriteEnable(void)
{
    uint8_t cmd = 0x06;

    W25Q128_CS_LOW();
    spi_tx_done = 0;
    HAL_SPI_Transmit_DMA(&W25Q128_SPI_HANDLE, &cmd, 1);
    while (!spi_tx_done)
        ;
    spi_tx_done = 0;
    W25Q128_CS_HIGH();
}

void W25Q128_WaitBusy(void)
{
    uint8_t cmd = 0x05;
    uint8_t status = 0;

    do
    {
        W25Q128_CS_LOW();

        spi_tx_done = 0;
        HAL_SPI_Transmit_DMA(&W25Q128_SPI_HANDLE, &cmd, 1);
        while (!spi_tx_done)
        {
            rt_thread_mdelay(1);
        }
        spi_tx_done = 0;

        spi_rx_done = 0;
        HAL_SPI_Receive_DMA(&W25Q128_SPI_HANDLE, &status, 1);
        while (!spi_rx_done)
        {
            rt_thread_mdelay(1);
        }
        spi_rx_done = 0;

        W25Q128_CS_HIGH();
        rt_thread_mdelay(1);
    } while (status & 0x01);
}

rt_err_t W25Q128_BlockErase(uint32_t addr)
{
    uint8_t cmd[4] = {0xD8, (addr >> 16) & 0xFF, (addr >> 8) & 0xFF, addr & 0xFF};

    W25Q128_WriteEnable();

    W25Q128_CS_LOW();
    spi_tx_done = 0;
    HAL_SPI_Transmit_DMA(&W25Q128_SPI_HANDLE, cmd, 4);
    while (!spi_tx_done)
        ;
    spi_tx_done = 0;
    W25Q128_CS_HIGH();

    W25Q128_WaitBusy();
    return RT_EOK;
}

rt_err_t W25Q128_ChipErase(void)
{
    uint8_t cmd = 0xC7; // Chip Erase 指令

    W25Q128_WriteEnable(); // 启用写使能

    W25Q128_CS_LOW();

    spi_tx_done = 0;
    HAL_SPI_Transmit_DMA(&W25Q128_SPI_HANDLE, &cmd, 1);
    while (!spi_tx_done)
        ; // 阻塞等待发送完成
    spi_tx_done = 0;

    W25Q128_CS_HIGH();

    // 等待芯片擦除完成（芯片擦除时间较长，最长可达10秒）
    W25Q128_WaitBusy();

    return RT_EOK;
}
rt_err_t W25Q128_Erase_From_Zero_To(uint32_t addr)
{
    // 按 64KB 对齐
    uint32_t block_size = 64 * 1024;
    uint32_t current_addr = 0;

    // 向上对齐，确保擦除掉addr之前所有区域
    uint32_t end_addr = (addr + block_size - 1) & ~(block_size - 1);

    while (current_addr < end_addr)
    {
        rt_kprintf("Erasing block at 0x%06X...\n", current_addr);
        rt_err_t ret = W25Q128_BlockErase(current_addr);
        if (ret != RT_EOK)
        {
            rt_kprintf("Erase failed at 0x%06X\n", current_addr);
            return ret;
        }
        current_addr += block_size;
    }

    return RT_EOK;
}
static bool is_ff_block(uint32_t addr, uint32_t len)
{
    uint8_t buf[256]; // 也可以是1024，视情况
    uint32_t offset = 0;

    while (offset < len)
    {
        uint32_t read_len = ((len - offset) >= sizeof(buf)) ? sizeof(buf) : (len - offset);
        if (W25Q128_ReadData(addr + offset, buf, read_len) != RT_EOK)
        {
            rt_kprintf("读取 Flash 失败: 0x%06X\n", addr + offset);
            return false;
        }

        for (uint32_t i = 0; i < read_len; i++)
        {
            if (buf[i] != 0xFF)
                return false; // 发现非0xFF，说明后面还有数据
        }

        offset += read_len;
    }

    return true; // 全部是0xFF
}

uint32_t Detect_Flash_Bin_Length(void)
{
    if (is_ff_block(0x00000, 4 * 1024))
    {
        rt_kprintf("未检测到有效 bin 数据。\r\n");
        return 0;
    }
    else if (is_ff_block(0x40000, 4 * 1024))
    {
        rt_kprintf("检测到 Flash 中存在 256KB bin 文件。\r\n");
        return 256 * 1024;
    }
    else if (is_ff_block(0xF0000, 4 * 1024))
    {
        rt_kprintf("检测到 Flash 中存在 960KB bin 文件。\r\n");
        return 960 * 1024;
    }
    else
    {
        rt_kprintf("未检测到有效 bin 数据。\r\n");
        return 0;
    }
}

uint32_t Calculate_Flash_Bin_Checksum(uint32_t addr)
{
    uint32_t flash_bin_checksum = 0;
    uint8_t Flash_Bin_Rx_buf[1024];
    uint32_t total_len = addr;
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
            rt_kprintf(" 读取 Flash 地址 0x%08X 失败！\r\n", read_addr);
            break;
        }

        offset += read_len;
    }

    rt_kprintf("Flash 校验和: 0x%08X\r\n", flash_bin_checksum);
    return flash_bin_checksum;
}
