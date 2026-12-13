#include "Flash.h"
#include <stdio.h>
 
static FLASH_EraseInitTypeDef EraseInitStruct;
uint32_t PAGEError = 0;



/**
 * @brief       获取 地址Addr 在 Flash中式第几页。根据每页大小2k 
 * @param       Addr    开头地址
 * @retval      FLASH页数
 */
static uint32_t GetPage(uint32_t Addr)
{
    uint32_t page = 0;
    page = (Addr-FLASH_BASE) / FLASH_PAGE_SIZE;
    return page;
}






 /**********************************************************************************
  * 函数功能: 页擦除
  * 输入参数: 无
  * 返 回 值: 无
  * 说    明：无 
  */
void Flash_Erase(void)
{  	

		uint32_t FirstPage;

		FirstPage = GetPage(FLASH_USER_START_ADDR);
	
    EraseInitStruct.TypeErase   = FLASH_TYPEERASE_PAGES;
    EraseInitStruct.Page = FirstPage;
    EraseInitStruct.NbPages  = 1;
    if (HAL_FLASHEx_Erase(&EraseInitStruct, &PAGEError) != HAL_OK)  
	 {
		 HAL_FLASH_Lock();  
//		 printf(" Error...1\r\n");
     Error_Handler( );
	 }
}




 /**********************************************************************************
  * 函数功能: 数据写入
  * 输入参数: 写入数据缓存数组指针、写入数据数
  * 返 回 值: 无
  * 说    明：无 
  */    
void Flash_Write(uint64_t *pBuffer,uint32_t  NumToWrite)
{
    uint16_t  i=0;
    uint32_t Address = FLASH_USER_START_ADDR;
    HAL_FLASH_Unlock();	    //解锁
    Flash_Erase( );         //先擦除
                            //再写入
//    printf(" 擦除完成，准备写入......\r\n");
    while ( (Address < FLASH_USER_END_ADDR) && (i<NumToWrite)  )    
    {
      if (HAL_FLASH_Program(FLASH_TYPEPROGRAM_DOUBLEWORD, Address, pBuffer[i]) == HAL_OK)
      {
          Address = Address + 8;  //地址后移8个字节
          i++;
      }
      else
      {  
//        printf(" Error...2\r\n"); 
        Error_Handler( );            
      }
    }
    HAL_FLASH_Lock();   //上锁
}
 
 /**********************************************************************************
  * 函数功能: 数据读取
  * 输入参数: 读取数据缓存数组指针、读出数据数
  * 返 回 值: 无
  * 说    明：无
  */
void Flash_Read(uint64_t  *pBuffer,uint32_t  NumToRead)
{
    uint16_t  i=0;
    uint32_t Address = FLASH_USER_START_ADDR;
    
    while ( (Address < FLASH_USER_END_ADDR) && (i<NumToRead)  )
  {
    pBuffer[i++]= *(__IO uint32_t *)(Address);  
    Address = Address + 8;   //地址后移8个字节
  }
  
}
 
