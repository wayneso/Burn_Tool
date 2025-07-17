#include "w25q128.h"
#include "rtthread.h"

/* Private functions */
static rt_err_t W25Q128_WaitForWriteComplete(void);
static rt_err_t W25Q128_WriteEnable(void);
static rt_err_t W25Q128_WriteDisable(void);

/* CS控制 */
static void W25Q128_CS_LOW(void)
{
    HAL_GPIO_WritePin(W25Q128_CS_GPIO_PORT, W25Q128_CS_PIN, GPIO_PIN_RESET);
}

static void W25Q128_CS_HIGH(void)
{
    HAL_GPIO_WritePin(W25Q128_CS_GPIO_PORT, W25Q128_CS_PIN, GPIO_PIN_SET);
}

/* 写使能/禁止 */
static rt_err_t W25Q128_WriteEnable(void)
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

static rt_err_t W25Q128_WriteDisable(void)
{
    uint8_t cmd = CMD_WRITE_DISABLE;
    W25Q128_CS_LOW();
    if (HAL_SPI_Transmit(&W25Q128_SPI_HANDLE, &cmd, 1, HAL_MAX_DELAY) != HAL_OK)
    {
        W25Q128_CS_HIGH();
        return RT_ERROR;
    }
    W25Q128_CS_HIGH();
    return RT_EOK;
}

/* 等待写入完成 */
static rt_err_t W25Q128_WaitForWriteComplete(void)
{
    uint8_t cmd = CMD_READ_STATUS_REG1;
    uint8_t status = 0;

    do
    {
        W25Q128_CS_LOW();
        if (HAL_SPI_Transmit(&W25Q128_SPI_HANDLE, &cmd, 1, HAL_MAX_DELAY) != HAL_OK)
        {
            W25Q128_CS_HIGH();
            return RT_ERROR;
        }

        if (HAL_SPI_Receive(&W25Q128_SPI_HANDLE, &status, 1, HAL_MAX_DELAY) != HAL_OK)
        {
            W25Q128_CS_HIGH();
            return RT_ERROR;
        }
        W25Q128_CS_HIGH();
        rt_thread_mdelay(1);
        
    } while (status & STATUS_REG1_BUSY);

    return RT_EOK;
}

/* 初始化 */
rt_err_t W25Q128_Init(void)
{
    W25Q128_CS_HIGH();

    // 进入4字节地址模式
    uint8_t cmd = CMD_ENTER_4BYTE_ADDR_MODE;
    W25Q128_CS_LOW();
    if (HAL_SPI_Transmit(&W25Q128_SPI_HANDLE, &cmd, 1, HAL_MAX_DELAY) != HAL_OK)
    {
        W25Q128_CS_HIGH();
        return RT_ERROR;
    }
    W25Q128_CS_HIGH();

    // 清除写保护位
    if (W25Q128_WriteStatusReg(1, 0x00) != RT_EOK)
    {
        rt_kprintf("写状态寄存器失败\n");
        return RT_ERROR;
    }
    return RT_EOK;
}

/* ID读取 */
rt_err_t W25Q128_ReadID(uint32_t *id_out)
{
    if (!id_out)
        return RT_EINVAL;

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

/* 带重试的ID检查 */
rt_err_t Get_And_Check_Flash_ID(uint32_t *id_out, uint8_t max_retry)
{
    if (!id_out)
        return RT_EINVAL;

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

/* 读取状态寄存器 */
rt_err_t W25Q128_ReadStatusReg(uint8_t reg_num, uint8_t *status)
{
    if (!status || reg_num > 3)
        return RT_EINVAL;

    uint8_t cmd;
    switch (reg_num)
    {
    case 1:
        cmd = CMD_READ_STATUS_REG1;
        break;
    case 2:
        cmd = CMD_READ_STATUS_REG2;
        break;
    case 3:
        cmd = CMD_READ_STATUS_REG3;
        break;
    default:
        return RT_EINVAL;
    }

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

/* 写入状态寄存器 */
rt_err_t W25Q128_WriteStatusReg(uint8_t reg_num, uint8_t status)
{
    if (reg_num > 3)
        return RT_EINVAL;

    uint8_t cmd;
    switch (reg_num)
    {
    case 1:
        cmd = CMD_WRITE_STATUS_REG1;
        break;
    case 2:
        cmd = CMD_WRITE_STATUS_REG2;
        break;
    case 3:
        cmd = CMD_WRITE_STATUS_REG3;
        break;
    default:
        return RT_EINVAL;
    }

    if (W25Q128_WriteEnable() != RT_EOK)
        return RT_ERROR;

    uint8_t buf[2] = {cmd, status};
    W25Q128_CS_LOW();
    if (HAL_SPI_Transmit(&W25Q128_SPI_HANDLE, buf, 2, HAL_MAX_DELAY) != HAL_OK)
    {
        W25Q128_CS_HIGH();
        return RT_ERROR;
    }
    W25Q128_CS_HIGH();

    return W25Q128_WaitForWriteComplete();
}

/* 读取数据 */
rt_err_t W25Q128_ReadData(uint32_t addr, uint8_t *data, uint32_t len)
{
    if (!data || len == 0)
        return RT_EINVAL;

    uint8_t cmd[5] = {CMD_READ_DATA, (uint8_t)(addr >> 24), (uint8_t)(addr >> 16), (uint8_t)(addr >> 8),
                      (uint8_t)(addr)};

    W25Q128_CS_LOW();
    if (HAL_SPI_Transmit(&W25Q128_SPI_HANDLE, cmd, 5, HAL_MAX_DELAY) != HAL_OK)
    {
        W25Q128_CS_HIGH();
        return RT_ERROR;
    }

    if (HAL_SPI_Receive(&W25Q128_SPI_HANDLE, data, len, HAL_MAX_DELAY) != HAL_OK)
    {
        W25Q128_CS_HIGH();
        return RT_ERROR;
    }
    W25Q128_CS_HIGH();

    return RT_EOK;
}

/* 页编程 */
rt_err_t W25Q128_PageProgram(uint32_t addr, const uint8_t *data, uint16_t len)
{
    if (!data || len == 0 || len > 256)
        return RT_EINVAL;

    if (addr % 256 + len > 256)
        return RT_EINVAL; // 不能跨页写入

    if (W25Q128_WriteEnable() != RT_EOK)
        return RT_ERROR;

    uint8_t cmd[5] = {CMD_PAGE_PROGRAM, (uint8_t)(addr >> 24), (uint8_t)(addr >> 16), (uint8_t)(addr >> 8),
                      (uint8_t)(addr)};

    W25Q128_CS_LOW();
    if (HAL_SPI_Transmit(&W25Q128_SPI_HANDLE, cmd, 5, HAL_MAX_DELAY) != HAL_OK)
    {
        W25Q128_CS_HIGH();
        return RT_ERROR;
    }

    if (HAL_SPI_Transmit(&W25Q128_SPI_HANDLE, (uint8_t *)data, len, HAL_MAX_DELAY) != HAL_OK)
    {
        W25Q128_CS_HIGH();
        return RT_ERROR;
    }
    W25Q128_CS_HIGH();

    return W25Q128_WaitForWriteComplete();
}

/* 扇区擦除 */
rt_err_t W25Q128_SectorErase(uint32_t addr)
{
    if (addr % 4096 != 0)
        return RT_EINVAL;

    if (W25Q128_WriteEnable() != RT_EOK)
        return RT_ERROR;

    uint8_t cmd[5] = {CMD_SECTOR_ERASE, (uint8_t)(addr >> 24), (uint8_t)(addr >> 16), (uint8_t)(addr >> 8),
                      (uint8_t)(addr)};

    W25Q128_CS_LOW();
    if (HAL_SPI_Transmit(&W25Q128_SPI_HANDLE, cmd, 5, HAL_MAX_DELAY) != HAL_OK)
    {
        W25Q128_CS_HIGH();
        return RT_ERROR;
    }
    W25Q128_CS_HIGH();

    return W25Q128_WaitForWriteComplete();
}

/* 块擦除 */
rt_err_t W25Q128_BlockErase(uint32_t addr)
{
    if (addr % 65536 != 0)
        return RT_EINVAL;

    if (W25Q128_WriteEnable() != RT_EOK)
        return RT_ERROR;

    uint8_t cmd[5] = {CMD_BLOCK_ERASE, (uint8_t)(addr >> 24), (uint8_t)(addr >> 16), (uint8_t)(addr >> 8),
                      (uint8_t)(addr)};

    W25Q128_CS_LOW();
    if (HAL_SPI_Transmit(&W25Q128_SPI_HANDLE, cmd, 5, HAL_MAX_DELAY) != HAL_OK)
    {
        W25Q128_CS_HIGH();
        return RT_ERROR;
    }
    W25Q128_CS_HIGH();

    return W25Q128_WaitForWriteComplete();
}

/* 芯片擦除 */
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
    return W25Q128_WaitForWriteComplete();
}

/* 初始化函数 */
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
