/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "cmsis_os.h"
#include "adc.h"
#include "dma.h"
#include "i2c.h"
#include "iwdg.h"
#include "rtc.h"
#include "tim.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

//#include "SSD1306.h"
//#include "nrf24L01.h"
//#include "SHT40.h"

//#include "Pitie.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
void MX_FREERTOS_Init(void);
/* USER CODE BEGIN PFP */

//void CL_WU()
//{
//	__HAL_RCC_CLEAR_RESET_FLAGS();    						//清除唤醒标记
//	__HAL_PWR_CLEAR_FLAG(PWR_FLAG_WUF);    						//清除唤醒标记	
//  __HAL_RCC_APB2_FORCE_RESET();       							//复位所有IO口
//  __HAL_PWR_CLEAR_FLAG(PWR_FLAG_WUF1);    					//清除唤醒标记
//  __HAL_PWR_CLEAR_FLAG(PWR_FLAG_SB);								//清除STANDBY唤醒标记
//}

//void GotoSleep()
//{
//	statue1=0;
//	statue2=0;
//	NRF_LowPower_Mode();
//	PCB_PWR_OFF();
//// 使能PWR时钟
//	__HAL_RCC_PWR_CLK_ENABLE();
//	
//	CL_WU();
//	HAL_PWR_EnableWakeUpPin(PWR_WAKEUP_PIN1);
//  HAL_PWR_EnterSTANDBYMode();           						//进入待机模式
////	HAL_PWR_EnterSTOPMode(PWR_LOWPOWERREGULATOR_ON,PWR_STOPENTRY_WFI);
//}

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_DMA_Init();
  MX_I2C1_Init();
  MX_TIM3_Init();
  MX_RTC_Init();
  MX_ADC1_Init();
  MX_IWDG_Init();
  /* USER CODE BEGIN 2 */
//	char UID_Str[3]={0};
//	else sprintf(UID_Str,"%s","00");
//
//	PCB_PWR_ON();
  /* --------------------------------------进入唤醒工作分支--------------------------------------- */
  /* 引脚WakeUp分支 */
//  if((__HAL_PWR_GET_FLAG(PWR_FLAG_WUF1)==SET)||__HAL_RCC_GET_FLAG(PWR_SR2_REGLPS)==SET)
//  {
//		if(__HAL_PWR_GET_FLAG(PWR_FLAG_WUF1)==SET)
//		{
//			sprintf((char *)Send_Out,"%d%s;%s",1,UID_Str,"M01复位来自震动\r\n");
//			Send_Out[0]=strlen((const char *)Send_Out)-1;
//			NRF24L01_TxPacket(Send_Out); 
//		}
//		
//		if(__HAL_RCC_GET_FLAG(PWR_SR2_REGLPS)==SET)
//		{
//			sprintf((char *)Send_Out,"%d%s;%s",1,UID_Str,"M02复位来自上电\r\n");
//			Send_Out[0]=strlen((const char *)Send_Out)-1;
//			NRF24L01_TxPacket(Send_Out); 
//		}
//	/* 初始化TIM（蜂鸣器） */
//		HAL_TIM_PWM_Start(&htim3,TIM_CHANNEL_2);
//		__HAL_TIM_SetCompare(&htim3,TIM_CHANNEL_2,0);

//		/* 初始化1306 */
//		SSD1306_Init();
//		cls1306();
//		SSD1306_ShowBack();

//		/*打印温湿度到NRF*/
//		float Real_ADC=2.82/4096*ADC_Get*2;
//		sprintf((char *)Send_Out,"%d%s;Te%.2f;Hu%.2f;Ce%.2f;Sh%d%s",1,UID_Str,SHT40temperature,SHT40humidity,Real_ADC,1,"\r\n");
//		
//		Send_Out[0]=strlen((const char *)Send_Out)-1;
//		NRF_RT_statue=1;                                    //这个变量用于控制是否进入NRF的IRQ中断
//		statue2=0;
//		if(statue1!=32&&statue2<3)
//		{
//			statue2++;
//			statue1=NRF24L01_TxPacket(Send_Out);
//		}
//		NRF_RT_statue=0;                                    //这个变量用于控制是否进入NRF的IRQ中断
//		/*打印NRF发送状态到显示屏*/
//		SSD1306_ShowDat(6,40,statue1);

//		/*打印湿度到显示屏*/
//		SSD1306_ShowHumi();
//		HAL_Delay(1000);
////    GotoSleep();
//  }
//  /* 闹钟WakeUp分支 */
//  else if(__HAL_RTC_ALARM_GET_FLAG(&hrtc, RTC_FLAG_WUTF)==SET)
//  {  
//		
//		sprintf((char *)Send_Out,"%d%s;%s",1,UID_Str,"M03复位来自闹钟\r\n");
//    Send_Out[0]=strlen((const char *)Send_Out)-1;
//		NRF24L01_TxPacket(Send_Out);
//		__HAL_RTC_ALARM_CLEAR_FLAG(&hrtc, RTC_FLAG_WUTF);

//    /* 采集温湿度 */
//    SHT40_Read_Dat(SHT40Buff);
//    SHT40_Dat_To_Float(SHT40Buff,&SHT40temperature,&SHT40humidity);
//		float Real_ADC=2.82/4096*ADC_Get*2;
//		sprintf((char *)Send_Out,"%d%s;Te%.2f;Hu%.2f;Ce%.2f;Sh%d%s",1,UID_Str,SHT40temperature,SHT40humidity,Real_ADC,0,"\r\n");
//    Send_Out[0]=strlen((const char *)Send_Out)-1;
//    NRF_RT_statue=1;                                    //这个变量用于控制是否进入NRF的IRQ中断
//    while(statue1!=32&&statue2<=3)
//    {
//      statue2++;
//      statue1=NRF24L01_TxPacket(Send_Out);
//    }
//    NRF_RT_statue=0;                                    //这个变量用于控制是否进入NRF的IRQ中断
//    HAL_Delay(20);               //等待20ms看看有没有消息发进来
////    GotoSleep();
//  }
//	else
//  {  
//		sprintf((char *)Send_Out,"%d%s;%s",1,UID_Str,"E22未知原因的复位\r\n");
//    Send_Out[0]=strlen((const char *)Send_Out)-1;
//    NRF_RT_statue=1;                                    //这个变量用于控制是否进入NRF的IRQ中断
////    if(statue1!=32&&statue2<=5)
////    {
////      if(statue2)T3C1_Beep_Sigle(8000,200);
////      statue2++;
////      statue1=NRF24L01_TxPacket(Send_Out);
////    }
////    NRF_RT_statue=0;                                    //这个变量用于控制是否进入NRF的IRQ中断
////    HAL_Delay(20);               //等待20ms看看有没有消息发进来
////    GotoSleep();
//  }
//	
  /* -----------------------------------------程序正常工作时不会运行到这里，后面的都不会运行------------------------- */
	
	
  /* USER CODE END 2 */

  /* Call init function for freertos objects (in freertos.c) */
  MX_FREERTOS_Init();

  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */
  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
	
  while (1)
  {
//		if(NRF24L01_IRQ_PIN_READ()==0)
//		{
//			uint8_t sta=NRF24L01_RxPacket(Receive);
//			if(sta<=5)
//			{
//				Receive[32]=0;//加入字符串结束符
//				NRF_Receive_tag=sta;
//			}
//		}

		

		

    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI|RCC_OSCILLATORTYPE_LSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSIDiv = RCC_HSI_DIV1;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.LSIState = RCC_LSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM1 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */

  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM1) {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */

  /* USER CODE END Callback 1 */
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
