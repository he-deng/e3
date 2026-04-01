#ifndef _EL9800HW_H_
#define _EL9800HW_H_

#include <stdint.h>
#include "ecat_def.h" // 引用协议栈的类型定义

#define ESC_RD                      0x02 /**< \brief Indicates a read access to ESC or EEPROM*/
#define ESC_WR                      0x04 /**< \brief Indicates a write access to ESC or EEPROM.*/
#define ESC_WAIT        0xFF
#define ECAT_TIMER_INC_P_MS         200  /**< \brief 625 ticks per ms*/


#define HW_EscReadWord(WordValue, Address)       HW_EscRead((MEM_ADDR*)&(WordValue),(UINT32)Address,2)   /**< \brief 16Bit ESC read access*/
#define HW_EscReadDWord(DWordValue, Address)     HW_EscRead((MEM_ADDR*)&(DWordValue),(UINT32)Address,4)  /**< \brief 32Bit ESC read access*/
#define HW_EscReadByte(ByteValue, Address)       HW_EscRead((MEM_ADDR*)&(ByteValue),(UINT32)Address,1)
#define HW_EscReadMbxMem(pData,Address,Len)      HW_EscRead((MEM_ADDR*)(pData),(UINT32)Address,Len)       /**< \brief The mailbox data is stored in the local uC memory therefore the default read function is used.*/
#define HW_EscReadWordIsr(WordValue, Address)    HW_EscRead((MEM_ADDR*)&WordValue,(UINT32)Address,2) /**< \brief Interrupt specific 16Bit ESC read access*/
#define HW_EscReadDWordIsr(DWordValue, Address)  HW_EscRead((MEM_ADDR*)&DWordValue,(UINT32)Address,4) /**< \brief Interrupt specific 32Bit ESC read access*/
#define HW_EscWriteWord(WordValue, Address)      HW_EscWrite((MEM_ADDR*)&WordValue,(UINT32)Address,2) 
#define HW_EscWriteDWord(DWordValue, Address)    HW_EscWrite((MEM_ADDR*)&DWordValue,(UINT32)Address,4) 
#define HW_EscWriteByte(ByteValue, Address)      HW_EscWrite((MEM_ADDR*)&ByteValue,(UINT32)Address,1)   /**< \brief 8Bit ESC write access*/
#define HW_EscWriteMbxMem(pData,Address,Len)     HW_EscWrite((MEM_ADDR*)pData,(UINT32)Address,Len)     /**< \brief The mailbox data is stored in the local uC memory therefore the default write function is used.*/
#define HW_EscWriteWordIsr(WordValue, Address)   HW_EscWrite((MEM_ADDR*)&WordValue,(UINT32)Address,2) /**< \brief Interrupt specific 16Bit ESC write access*/
#define HW_EscWriteDWordIsr(DWordValue, Address) HW_EscWrite((MEM_ADDR*)&DWordValue,(UINT32)Address,4) /**< \brief Interrupt specific 32Bit ESC write access*/


// 声明外部调用的硬件初始化和读写函数
void HW_Init(void);
void HW_EscRead(MEM_ADDR *pData, uint16_t Address, uint16_t Len);
void HW_EscWrite(MEM_ADDR *pData, uint16_t Address, uint16_t Len);
void HW_EscReadIsr(MEM_ADDR *pData, uint16_t Address, uint16_t Len);
void HW_EscWriteIsr(MEM_ADDR *pData, uint16_t Address, uint16_t Len);

// 提供给协议栈使用的定时器 Tick 获取函数 (毫秒级)
uint16_t HW_GetTimer(void);
void HW_ClearTimer(void);

uint16_t HW_GetALEventRegister(void);
uint16_t HW_GetALEventRegister_Isr(void);

#endif /* _EL9800HW_H_ */