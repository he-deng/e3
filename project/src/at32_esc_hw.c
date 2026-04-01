#include "at32f435_437.h"               // Device header
#include "at32_esc_hw.h"
#include "wk_spi.h"
#include "wk_tmr.h"
#include "wk_gpio.h"
#include "ecat_def.h"


/* 协议栈需要的 1ms Tick 变量 */
volatile uint16_t HW_EcatTimer = 0; 

// 硬件初始化
void HW_Init(void)
{
    // 调用您已经在工程里写好的外设初始化
    // 注意: 这些函数通常在 main() 里统一调用，如果这里写了，main里就不需要重复调用
    // wk_spi_init();
    // wk_tmr_init();
    // wk_exint_init(); 
}

// 通用的 ESC 寄存器读取函数 (SPI 模式)
void HW_EscRead(MEM_ADDR *pData, uint16_t Address, uint16_t Len)
{
    uint16_t i;
    uint8_t *pBuf = (uint8_t *)pData;

    // 1. 拉低片选，开始通信 (请确保您的 wk_spi.h 中有片选控制的宏)
    // 例如: gpio_bits_reset(GPIOA, GPIO_PINS_4); 
    ESC_CS_LOW(); 
    
    // 2. 发送寄存器地址 (高位在前, 低位在后)
    spi_read_write_byte((uint8_t)(Address >> 8));
    spi_read_write_byte((uint8_t)(Address & 0xFF));
    
    // 3. 发送读命令
    spi_read_write_byte(ESC_RD);
    
    // 4. 发送 Dummy byte / Wait State (视从站芯片手册而定，ET1100/AX58100通常需要)
    spi_read_write_byte(ESC_WAIT);

    // 5. 循环读取数据
    for (i = 0; i < Len; i++) {
        pBuf[i] = spi_read_write_byte(0x00);
    }
    
    // 6. 拉高片选，结束通信
    ESC_CS_HIGH();
}

// 中断中的 ESC 寄存器读取 (有些单片机在中断和主循环里会使用不同的 SPI 操作，如果没有区别可以直接调用 HW_EscRead)
void HW_EscReadIsr(MEM_ADDR *pData, uint16_t Address, uint16_t Len)
{
    HW_EscRead(pData, Address, Len);
}

// 通用的 ESC 寄存器写入函数 (SPI 模式)
void HW_EscWrite(MEM_ADDR *pData, uint16_t Address, uint16_t Len)
{
    uint16_t i;
    uint8_t *pBuf = (uint8_t *)pData;

    // 1. 拉低片选
    ESC_CS_LOW();
    
    // 2. 发送寄存器地址
    spi_read_write_byte((uint8_t)(Address >> 8));
    spi_read_write_byte((uint8_t)(Address & 0xFF));
    
    // 3. 发送写命令
    spi_read_write_byte(ESC_WR);
    
    // 4. 循环写入数据
    for (i = 0; i < Len; i++) {
        spi_read_write_byte(pBuf[i]);
    }
    
    // 5. 拉高片选
    ESC_CS_HIGH();
}

// 中断中的 ESC 寄存器写入
void HW_EscWriteIsr(MEM_ADDR *pData, uint16_t Address, uint16_t Len)
{
    HW_EscWrite(pData, Address, Len);
}

// 获取协议栈定时器
uint16_t HW_GetTimer(void)
{
    return HW_EcatTimer;
}

// 清零协议栈定时器
void HW_ClearTimer(void)
{
    HW_EcatTimer = 0;
}

uint16_t HW_GetALEventRegister(void)
{
    uint16_t alEvent = 0;
    // 读取 ESC 的 0x0220 地址，长度为 2 字节 (16 bit)
    HW_EscRead((MEM_ADDR *)&alEvent, 0x0220, 2);
    return alEvent;
}

uint16_t HW_GetALEventRegister_Isr(void)
{
    uint16_t alEvent = 0;
    // 中断中的专用读取
    HW_EscReadIsr((MEM_ADDR *)&alEvent, 0x0220, 2);
    return alEvent;
}