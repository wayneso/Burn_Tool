#include "w25q128.h"
#include "rtthread.h"
#include "spi.h"

#define DUMMY_BYTE 0xFF
#define TIMEOUT 1000

extern SPI_HandleTypeDef W25Q128_SPI_HANDLE;

/* 接收完成标志位 */
volatile uint8_t spi_rx_done = 0;
volatile uint8_t spi_tx_done = 0;

static struct rt_semaphore spi_tx_sem;
static struct rt_semaphore spi_rx_sem;

void HAL_SPI_TxCpltCallback(SPI_HandleTypeDef *hspi)
{
    if (hspi == &W25Q128_SPI_HANDLE)
    {
        // rt_sem_release(&spi_tx_sem);
        spi_tx_done = 1;
    }
}

void HAL_SPI_RxCpltCallback(SPI_HandleTypeDef *hspi)
{
    if (hspi == &W25Q128_SPI_HANDLE)
    {
        // rt_sem_release(&spi_rx_sem);
        spi_rx_done = 1;
    }
}
void HAL_SPI_TxRxCpltCallback(SPI_HandleTypeDef *hspi)
{
    if (hspi == &W25Q128_SPI_HANDLE)
    {
        spi_tx_done = 1;
        spi_rx_done = 1;
        // rt_sem_release(&spi_rx_sem);
        // rt_sem_release(&spi_tx_sem);
    }
}
void W25Q128_Init(void)
{
    // rt_sem_init(&spi_tx_sem, "spi_tx", 0, RT_IPC_FLAG_FIFO);
    // rt_sem_init(&spi_rx_sem, "spi_rx", 0, RT_IPC_FLAG_FIFO);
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
    // rt_sem_take(&spi_tx_sem, RT_WAITING_FOREVER);
    // rt_sem_take(&spi_rx_sem, RT_WAITING_FOREVER);
    W25Q128_CS_HIGH();
 
    // rx_buf[0] 是返回的第一个字节，通常是命令无效，可以忽略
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

