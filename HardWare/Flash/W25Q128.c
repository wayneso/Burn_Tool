#include "w25q128.h"
#include "rtthread.h"

static void W25Q128_CS_LOW(void)
{
    HAL_GPIO_WritePin(W25Q128_CS_GPIO_PORT, W25Q128_CS_PIN, GPIO_PIN_RESET);
}

static void W25Q128_CS_HIGH(void)
{
    HAL_GPIO_WritePin(W25Q128_CS_GPIO_PORT, W25Q128_CS_PIN, GPIO_PIN_SET);
}

rt_err_t W25Q128_WriteEnable(void)
{
    uint8_t cmd = CMD_WRITE_ENABLE;
    W25Q128_CS_LOW();
    if (HAL_SPI_Transmit(&W25Q128_SPI_HANDLE, &cmd, 1, HAL_MAX_DELAY) != HAL_OK)
    {
        W25Q128_CS_HIGH();
        return RT_ERROR;
    }
    W25Q128_CS_HIGH();
    return RT_EOK;
}

rt_err_t W25Q128_ReadStatusRegister1(uint8_t *status)
{
    if (!status)
        return RT_ERROR;

    uint8_t cmd = CMD_READ_STATUS1;
    W25Q128_CS_LOW();
    if (HAL_SPI_Transmit(&W25Q128_SPI_HANDLE, &cmd, 1, HAL_MAX_DELAY) != HAL_OK)
    {
        W25Q128_CS_HIGH();
        return RT_ERROR;
    }
    if (HAL_SPI_Receive(&W25Q128_SPI_HANDLE, status, 1, HAL_MAX_DELAY) != HAL_OK)
    {
        W25Q128_CS_HIGH();
        return RT_ERROR;
    }
    W25Q128_CS_HIGH();
    return RT_EOK;
}

rt_err_t W25Q128_WaitBusy(uint32_t timeout_ms)
{
    uint32_t tick_start = rt_tick_get();
    uint8_t status = 0;
    
    while (1) {
        if (W25Q128_ReadStatusRegister1(&status) != RT_EOK)
            return RT_ERROR;

        if (!(status & 0x01)) // 检查BUSY位（W25Q128的Bit0为忙标志）
            return RT_EOK;

        // 使用RT-Thread提供的安全时间比较函数
        if (rt_tick_get() - tick_start > rt_tick_from_millisecond(timeout_ms))
            return RT_ETIMEOUT;

        rt_thread_mdelay(1); // 主动释放CPU，避免忙等待
    }
}


rt_err_t W25Q128_Init(void)
{
    W25Q128_CS_HIGH();
    if (W25Q128_WriteEnable() != RT_EOK)
        return RT_ERROR;

    uint8_t cmd = CMD_ENTER_4BYTE_ADDR_MODE;
    W25Q128_CS_LOW();
    if (HAL_SPI_Transmit(&W25Q128_SPI_HANDLE, &cmd, 1, HAL_MAX_DELAY) != HAL_OK)
    {
        W25Q128_CS_HIGH();
        return RT_ERROR;
    }
    W25Q128_CS_HIGH();
    return RT_EOK;
}

rt_err_t W25Q128_ReadID(uint32_t *id_out)
{
    if (!id_out)
        return RT_ERROR;

    uint8_t cmd = CMD_READ_ID;
    uint8_t id[3] = {0};

    W25Q128_CS_LOW();
    if (HAL_SPI_Transmit(&W25Q128_SPI_HANDLE, &cmd, 1, HAL_MAX_DELAY) != HAL_OK)
    {
        W25Q128_CS_HIGH();
        return RT_ERROR;
    }

    if (HAL_SPI_Receive(&W25Q128_SPI_HANDLE, id, 3, HAL_MAX_DELAY) != HAL_OK)
    {
        W25Q128_CS_HIGH();
        return RT_ERROR;
    }

    W25Q128_CS_HIGH();
    *id_out = (id[0] << 16) | (id[1] << 8) | id[2];
    return RT_EOK;
}

rt_err_t W25Q128_ReadData(uint32_t addr, uint8_t *buf, uint32_t len)
{
    if (!buf || len == 0)
        return RT_ERROR;

    uint8_t cmd[5] = {CMD_READ_DATA, (addr >> 24) & 0xFF, (addr >> 16) & 0xFF, (addr >> 8) & 0xFF, addr & 0xFF};

    W25Q128_CS_LOW();
    if (HAL_SPI_Transmit(&W25Q128_SPI_HANDLE, cmd, 5, HAL_MAX_DELAY) != HAL_OK)
    {
        W25Q128_CS_HIGH();
        return RT_ERROR;
    }

    if (HAL_SPI_Receive(&W25Q128_SPI_HANDLE, buf, len, HAL_MAX_DELAY) != HAL_OK)
    {
        W25Q128_CS_HIGH();
        return RT_ERROR;
    }

    W25Q128_CS_HIGH();
    return RT_EOK;
}

rt_err_t W25Q128_PageProgram(uint32_t addr, const uint8_t *buf, uint32_t len)
{
    if (!buf || len == 0)
        return RT_ERROR;

    if (len > 256)
        len = 256;

    if (W25Q128_WriteEnable() != RT_EOK)
        return RT_ERROR;

    uint8_t cmd[5] = {CMD_PAGE_PROGRAM, (addr >> 24) & 0xFF, (addr >> 16) & 0xFF, (addr >> 8) & 0xFF, addr & 0xFF};

    W25Q128_CS_LOW();
    if (HAL_SPI_Transmit(&W25Q128_SPI_HANDLE, cmd, 5, HAL_MAX_DELAY) != HAL_OK)
    {
        W25Q128_CS_HIGH();
        return RT_ERROR;
    }

    if (HAL_SPI_Transmit(&W25Q128_SPI_HANDLE, (uint8_t *)buf, len, HAL_MAX_DELAY) != HAL_OK)
    {
        W25Q128_CS_HIGH();
        return RT_ERROR;
    }
    W25Q128_CS_HIGH();

    return W25Q128_WaitBusy(500);
}

rt_err_t W25Q128_SectorErase(uint32_t addr)
{
    if (W25Q128_WriteEnable() != RT_EOK)
        return RT_ERROR;

    uint8_t cmd[5] = {CMD_SECTOR_ERASE, (addr >> 24) & 0xFF, (addr >> 16) & 0xFF, (addr >> 8) & 0xFF, addr & 0xFF};

    W25Q128_CS_LOW();
    if (HAL_SPI_Transmit(&W25Q128_SPI_HANDLE, cmd, 5, HAL_MAX_DELAY) != HAL_OK)
    {
        W25Q128_CS_HIGH();
        return RT_ERROR;
    }
    W25Q128_CS_HIGH();

    return W25Q128_WaitBusy(2000);
}

rt_err_t W25Q128_ChipErase(void)
{
    if (W25Q128_WriteEnable() != RT_EOK)
        return RT_ERROR;

    uint8_t cmd = CMD_CHIP_ERASE;

    W25Q128_CS_LOW();
    if (HAL_SPI_Transmit(&W25Q128_SPI_HANDLE, &cmd, 1, HAL_MAX_DELAY) != HAL_OK)
    {
        W25Q128_CS_HIGH();
        return RT_ERROR;
    }
    W25Q128_CS_HIGH();

    return W25Q128_WaitBusy(10000); // 全片擦除较慢
}

rt_err_t Get_And_Check_Flash_ID(uint32_t *id_out, uint8_t max_retry)
{
    if (!id_out)
        return RT_ERROR;

    uint32_t id = 0xFFFFFF;
    for (uint8_t i = 0; i < max_retry; i++)
    {
        if (W25Q128_ReadID(&id) != RT_EOK)
        {
            rt_thread_mdelay(5);
            continue;
        }

        if (id == W25Q128_JEDEC_ID)
        {
            *id_out = id;
            return RT_EOK;
        }
    }

    return RT_ERROR;
}

void Flash_Init(void)
{
    if (W25Q128_Init() != RT_EOK)
    {
        rt_kprintf("Flash Init Fail\n");
        return;
    }
    rt_kprintf("Flash Init Completed\n");
    uint32_t flash_id = 0;
    rt_kprintf("Reading Flash ID \n");

    if (Get_And_Check_Flash_ID(&flash_id, 5) == RT_EOK)
    {
        rt_kprintf("Flash ID:0x%06X \n", flash_id);
    }
    else
    {
        rt_kprintf("Check Flash ID False\n");
    }
}
