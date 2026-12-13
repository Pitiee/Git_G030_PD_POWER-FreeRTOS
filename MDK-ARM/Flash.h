#ifndef _FLASH_H_
#define _FLASH_H_
#include "main.h"
#include "stm32g0xx_hal_flash_ex.h" 

 
 
//#define STM_SECTOR_SIZE	    2048    //2K字节

 
#define STM32_FLASH_BASE            0x08000000 		//STM32 FLASH的起始地址
//#define FLASH_USER_START_ADDR   15  //写Flash的地址，这里从第62页开始
//#define FLASH_USER_END_ADDR     16 //写Flash的地址，这里以第63页结束

//开始28672 = 7000，结束77FF
#define FLASH_USER_START_ADDR 0x08007000           /* 第13页 Start @ of user Flash area */
#define FLASH_USER_END_ADDR   0x080077FF         /* 第13页 End @ of user Flash area */

 
void Flash_Erase(void); 
void Flash_Write(uint64_t *pBuffer,uint32_t NumToWrite);
void Flash_Read(uint64_t *pBuffer,uint32_t NumToRead);
 
 
#endif

