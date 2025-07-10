#include "w25q128.h"

static void W25Q128_CS_LOW(void) {
    HAL_GPIO_WritePin(W25Q128_CS_GPIO_PORT, W25Q128_CS_PIN, GPIO_PIN_RESET);
}

static void W25Q128_CS_HIGH(void) {
    HAL_GPIO_WritePin(W25Q128_CS_GPIO_PORT, W25Q128_CS_PIN, GPIO_PIN_SET);
}

void W25Q128_Init(void) {
    W25Q128_CS_HIGH();
    HAL_Delay(1);
    W25Q128_WriteEnable();

    // 进入4字节地址模式（W25Q128 需要）
    uint8_t cmd = CMD_ENTER_4BYTE_ADDR_MODE;
    W25Q128_CS_LOW();
    HAL_SPI_Transmit(&W25Q128_SPI_HANDLE, &cmd, 1, HAL_MAX_DELAY);
    W25Q128_CS_HIGH();
}

uint32_t W25Q128_ReadID(void) {
    uint8_t cmd = CMD_READ_ID;
    uint8_t id[3];

    W25Q128_CS_LOW();
    HAL_SPI_Transmit(&W25Q128_SPI_HANDLE, &cmd, 1, HAL_MAX_DELAY);
    HAL_SPI_Receive(&W25Q128_SPI_HANDLE, id, 3, HAL_MAX_DELAY);
    W25Q128_CS_HIGH();

    return (id[0] << 16) | (id[1] << 8) | id[2];
}

void W25Q128_WriteEnable(void) {
    uint8_t cmd = CMD_WRITE_ENABLE;
    W25Q128_CS_LOW();
    HAL_SPI_Transmit(&W25Q128_SPI_HANDLE, &cmd, 1, HAL_MAX_DELAY);
    W25Q128_CS_HIGH();
}

uint8_t W25Q128_ReadStatusRegister1(void) {
    uint8_t cmd = CMD_READ_STATUS1;
    uint8_t status;

    W25Q128_CS_LOW();
    HAL_SPI_Transmit(&W25Q128_SPI_HANDLE, &cmd, 1, HAL_MAX_DELAY);
    HAL_SPI_Receive(&W25Q128_SPI_HANDLE, &status, 1, HAL_MAX_DELAY);
    W25Q128_CS_HIGH();

    return status;
}

void W25Q128_WaitBusy(void) {
    while (W25Q128_ReadStatusRegister1() & 0x01);
}

void W25Q128_ReadData(uint32_t addr, uint8_t *buf, uint32_t len) {
    uint8_t cmd[5];

    cmd[0] = CMD_READ_DATA;
    cmd[1] = (addr >> 24) & 0xFF;
    cmd[2] = (addr >> 16) & 0xFF;
    cmd[3] = (addr >> 8) & 0xFF;
    cmd[4] = addr & 0xFF;

    W25Q128_CS_LOW();
    HAL_SPI_Transmit(&W25Q128_SPI_HANDLE, cmd, 5, HAL_MAX_DELAY);
    HAL_SPI_Receive(&W25Q128_SPI_HANDLE, buf, len, HAL_MAX_DELAY);
    W25Q128_CS_HIGH();
}

void W25Q128_PageProgram(uint32_t addr, const uint8_t *buf, uint32_t len) {
    if (len > 256) len = 256;

    W25Q128_WriteEnable();

    uint8_t cmd[5];
    cmd[0] = CMD_PAGE_PROGRAM;
    cmd[1] = (addr >> 24) & 0xFF;
    cmd[2] = (addr >> 16) & 0xFF;
    cmd[3] = (addr >> 8) & 0xFF;
    cmd[4] = addr & 0xFF;

    W25Q128_CS_LOW();
    HAL_SPI_Transmit(&W25Q128_SPI_HANDLE, cmd, 5, HAL_MAX_DELAY);
    HAL_SPI_Transmit(&W25Q128_SPI_HANDLE, (uint8_t *)buf, len, HAL_MAX_DELAY);
    W25Q128_CS_HIGH();

    W25Q128_WaitBusy();
}

void W25Q128_SectorErase(uint32_t addr) {
    W25Q128_WriteEnable();

    uint8_t cmd[5];
    cmd[0] = CMD_SECTOR_ERASE;
    cmd[1] = (addr >> 24) & 0xFF;
    cmd[2] = (addr >> 16) & 0xFF;
    cmd[3] = (addr >> 8) & 0xFF;
    cmd[4] = addr & 0xFF;

    W25Q128_CS_LOW();
    HAL_SPI_Transmit(&W25Q128_SPI_HANDLE, cmd, 5, HAL_MAX_DELAY);
    W25Q128_CS_HIGH();

    W25Q128_WaitBusy();
}

void W25Q128_ChipErase(void) {
    W25Q128_WriteEnable();

    uint8_t cmd = CMD_CHIP_ERASE; // 0xC7

    W25Q128_CS_LOW();
    HAL_SPI_Transmit(&W25Q128_SPI_HANDLE, &cmd, 1, HAL_MAX_DELAY);
    W25Q128_CS_HIGH();

    W25Q128_WaitBusy(); // 擦除时间较长，等待完成
}
