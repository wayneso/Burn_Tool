#include "lcd_init.h"

// ?????
LCD_PinDef LCD_PINS[] = {
    {GPIOB, GPIO_PIN_8},   // CS
    {GPIOB, GPIO_PIN_7},   // DC
    {GPIOB, GPIO_PIN_6},   // RES
    {GPIOB, GPIO_PIN_5},   // MOSI
    {GPIOB, GPIO_PIN_4},   // SCLK
    {GPIOB, GPIO_PIN_9}    // BLK
};

// ???GPIO???
void LCD_GPIO_Init(void) {
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    
    __HAL_RCC_GPIOB_CLK_ENABLE();
    
    // ????LCD??
    for(int i=0; i<sizeof(LCD_PINS)/sizeof(LCD_PinDef); i++) {
        GPIO_InitStruct.Pin = LCD_PINS[i].pin;
        GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
        GPIO_InitStruct.Pull = GPIO_NOPULL;
        GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
        HAL_GPIO_Init(LCD_PINS[i].port, &GPIO_InitStruct);
    }
    
    // ??????
    LCD_CS_Set();
    LCD_DC_Set();
    LCD_BLK_Set();
}

__inline void LCD_Write_Bus(uint8_t dat) {
    LCD_CS_Clr();
    uint8_t mask = 0x80;
    do {
        LCD_SCLK_Clr();
        if(dat & mask) LCD_MOSI_Set();
        else LCD_MOSI_Clr();
        LCD_SCLK_Set();
    } while(mask >>= 1);
    LCD_CS_Set();
}



// ???????
void LCD_Init(void) {
    LCD_GPIO_Init();
    
    // ????
    LCD_RES_Clr();
    HAL_Delay(100);
    LCD_RES_Set();
    HAL_Delay(100);
    
    // ????
    LCD_BLK_Set();
    HAL_Delay(100);
    
    // ???????
    const uint8_t init_cmds[] = {
        0x11, 0,   // Sleep out
        0xB1, 3, 0x05, 0x3C, 0x3C,  // Frame rate
        // ...???????
        0x29, 0     // Display on
    };
    
    // ?????????
    for(int i=0; i<sizeof(init_cmds);) {
        uint8_t cmd = init_cmds[i++];
        uint8_t len = init_cmds[i++];
        
        LCD_WR_REG(cmd);
        while(len--) {
            LCD_WR_DATA8(init_cmds[i++]);
        }
        
        if(cmd == 0x11 || cmd == 0x29) {
            HAL_Delay(120);
        }
    }
}
