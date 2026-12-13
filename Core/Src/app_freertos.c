/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : app_freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
//#include "Font.h"
#include "SSD1306.h"
#include "Font.h"
#include "iwdg.h"
#include "adc.h"
#include "Pitie.h"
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
/* USER CODE BEGIN Variables */

/*与显示相关的全局变量*/
uint8_t PageSave=0xff;
uint8_t page=0;
int8_t main_choice=0;
int8_t page4_choice=0;
int8_t page3_choice=0;

uint32_t ADC_Value1=0,ADC_Value2=0,ADC_Value3=0;
double  Real_ADC1,Real_ADC2,Real_ADC3;
double PwrV=3.3;
uint8_t ADC1_Num = 0;	
uint16_t ADCVal[3]={0};

uint8_t Sys_OK=0;



uint8_t PD_Level = 12;






extern void SystemClock_Config(void);
/* USER CODE END Variables */
osThreadId LEDTaskHandle;
osThreadId MainTaskHandle;

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */


void SSD1306_ShowPage(uint8_t page)
{
	cls1306();
	switch(page)
	{
		case 0:
		{
			dis16x16(0,8,(uint8_t *)kaiguanmoni1);
			dis16x16(0,24,(uint8_t *)kaiguanmoni2);
			dis16x16(0,40,(uint8_t *)kaiguanmoni3);
			dis16x16(0,56,(uint8_t *)kaiguanmoni4); 
			
			dis16x16(2,8,(uint8_t *)shebeidangai1);
			dis16x16(2,24,(uint8_t *)shebeidangai2);
			dis16x16(2,40,(uint8_t *)shebeidangai3);
			dis16x16(2,56,(uint8_t *)shebeidangai4); 
			
			dis16x16(4,8,(uint8_t *)guangbozhiling1);
			dis16x16(4,24,(uint8_t *)guangbozhiling2);
			dis16x16(4,40,(uint8_t *)guangbozhiling3);
			dis16x16(4,56,(uint8_t *)guangbozhiling4); 

			
			dis8x16(6,0,(uint8_t *)zuojiantou);
			dis8x16(6,40,(uint8_t *)youjiantou);
			dis16x16_N(6,8,(uint8_t *)shuoming1);
			dis16x16_N(6,24,(uint8_t *)shuoming2);
			
			dis8x16(6,64,(uint8_t *)zuojiantou);
			dis8x16(6,104,(uint8_t *)youjiantou);
			dis16x16_N(6,72,(uint8_t *)queren1);
			dis16x16_N(6,88,(uint8_t *)queren2);
			
			dis8x16(main_choice*2,104,(uint8_t *)zuojiantou);
			break;
		}
		
		case 3:
		{
			dis16x16(0,8,(uint8_t *)kaiguanfujindeng1);
			dis16x16(0,24,(uint8_t *)kaiguanfujindeng3);
			dis16x16(0,40,(uint8_t *)kaiguanfujindeng4);
			dis16x16(0,56,(uint8_t *)kaiguanfujindeng5); 
			
			dis16x16(2,8,(uint8_t *)kaiguanfujindeng2);
			dis16x16(2,24,(uint8_t *)kaiguanfujindeng3);
			dis16x16(2,40,(uint8_t *)kaiguanfujindeng4);
			dis16x16(2,56,(uint8_t *)kaiguanfujindeng5); 
			
//			dis16x16(4,8,(uint8_t *)guangbozhiling1);
//			dis16x16(4,24,(uint8_t *)guangbozhiling2);
//			dis16x16(4,40,(uint8_t *)guangbozhiling3);
//			dis16x16(4,56,(uint8_t *)guangbozhiling4); 

			
			dis8x16(6,0,(uint8_t *)zuojiantou);
			dis8x16(6,40,(uint8_t *)youjiantou);
			dis16x16_N(6,8,(uint8_t *)fanhui1);
			dis16x16_N(6,24,(uint8_t *)fanhui2);
			
			dis8x16(6,64,(uint8_t *)zuojiantou);
			dis8x16(6,104,(uint8_t *)youjiantou);
			dis16x16_N(6,72,(uint8_t *)queren1);
			dis16x16_N(6,88,(uint8_t *)queren2);
			
			dis8x16(page3_choice*2,104,(uint8_t *)zuojiantou);
			break;
		}
		
		case 4:
		{
			/*添加开关*/
			dis16x16(0,8,(uint8_t *)tianjia1);
			dis16x16(0,24,(uint8_t *)tianjia2);
			dis16x16(0,40,(uint8_t *)kaiguanmoni1);
			dis16x16(0,56,(uint8_t *)kaiguanmoni2); 
			/*重置灯具*/
			dis16x16(2,8,(uint8_t *)chongzhi1);
			dis16x16(2,24,(uint8_t *)chongzhi2);
			dis16x16(2,40,(uint8_t *)daoXgedengjv3);
			dis16x16(2,56,(uint8_t *)daoXgedengjv4);
			/*<返回>*/
			dis8x16(6,0,(uint8_t *)zuojiantou);
			dis8x16(6,40,(uint8_t *)youjiantou);
			dis16x16_N(6,8,(uint8_t *)fanhui1);
			dis16x16_N(6,24,(uint8_t *)fanhui2);
			/*<确认>*/
			dis8x16(6,64,(uint8_t *)zuojiantou);
			dis8x16(6,104,(uint8_t *)youjiantou);
			dis16x16_N(6,72,(uint8_t *)queren1);
			dis16x16_N(6,88,(uint8_t *)queren2);
			
			dis8x16(page4_choice*2,104,(uint8_t *)zuojiantou);
			break;
		}
	}

}

void SSD1306_ShowDat(uint8_t a,uint8_t j,uint8_t statue)
{
  disnum(a,j,statue/10);
  disnum(a,j+8,statue%10);
}


void stop_do()
{
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_7,GPIO_PIN_SET);
	HAL_SuspendTick();
	SysTick->CTRL &= ~SysTick_CTRL_TICKINT_Msk;
	HAL_NVIC_DisableIRQ(EXTI4_15_IRQn);
	HAL_PWR_EnterSTOPMode(PWR_LOWPOWERREGULATOR_ON,PWR_STOPENTRY_WFI);
	
	SystemClock_Config();
	HAL_NVIC_EnableIRQ(EXTI4_15_IRQn);
	HAL_GPIO_WritePin(GPIOA,GPIO_PIN_7,GPIO_PIN_RESET);
	HAL_Delay(5);
	SSD1306_Init();
	SSD1306_ShowPage(page);

	HAL_ResumeTick();
	SysTick->CTRL  |= SysTick_CTRL_TICKINT_Msk;
//	HAL_NVIC_SystemReset();
}



void ADC_Get(void)
{
	HAL_ADCEx_Calibration_GetValue(&hadc1);
	HAL_ADC_Start_DMA(&hadc1,(uint32_t *)ADCVal,3);
	HAL_ADC_PollForConversion(&hadc1, 100);   //等待转换完成，时间为100ms
}
/* USER CODE END FunctionPrototypes */

void StartLEDTask(void const * argument);
void StartMainTask(void const * argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* definition and creation of LEDTask */
  osThreadDef(LEDTask, StartLEDTask, osPriorityBelowNormal, 0, 128);
  LEDTaskHandle = osThreadCreate(osThread(LEDTask), NULL);

  /* definition and creation of MainTask */
  osThreadDef(MainTask, StartMainTask, osPriorityAboveNormal, 0, 128);
  MainTaskHandle = osThreadCreate(osThread(MainTask), NULL);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

}

/* USER CODE BEGIN Header_StartLEDTask */
/**
  * @brief  Function implementing the LEDTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartLEDTask */
void StartLEDTask(void const * argument)
{
  /* USER CODE BEGIN StartLEDTask */
	while(!Sys_OK){osDelay(10);}
  /* Infinite loop */
  for(;;)
  {
	
  }
  /* USER CODE END StartLEDTask */
}

/* USER CODE BEGIN Header_StartMainTask */
/**
* @brief Function implementing the MainTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartMainTask */
void StartMainTask(void const * argument)
{
  /* USER CODE BEGIN StartMainTask */
	osDelay(50);
	SSD1306_Init();
	cls1306();
  /* Infinite loop */
  for(;;)
  {
//		SSD1306_Init();
//		cls1306();
		ADC_Get();
		
		disnum(0,8,(uint8_t)(PwrV/10));
		disnum(0,16,(uint8_t)PwrV%10);
		dis8x16(0,24,(uint8_t *)dianhao);
		disnum(0,32,(uint16_t)(PwrV*10)%10);
		uint16_t iaa= PwrV*100;
		disnum(0,40,iaa%10);
		disnum(0,52,'V');
		
		Real_ADC2=Real_ADC2-0.2;
		disnum(0,8+64,(uint8_t)(Real_ADC2/10));
		disnum(0,16+64,(uint8_t)Real_ADC2%10);
		dis8x16(0,24+64,(uint8_t *)dianhao);
		disnum(0,32+64,(uint16_t)(Real_ADC2*10)%10);
		disnum(0,40+64,(uint16_t)(Real_ADC2*100)%10);
		disnum(0,52+64,'V');
		
//		Real_ADC3=Real_ADC3-0.2+0.02*Real_ADC3;
		Real_ADC3=Real_ADC3-0.4;
		disnum(2,8,(uint8_t)(Real_ADC3/10));
		disnum(2,16,(uint8_t)Real_ADC3%10);
		dis8x16(2,24,(uint8_t *)dianhao);
		disnum(2,32,(uint16_t)(Real_ADC3*10)%10);
		disnum(2,40,(uint16_t)(Real_ADC3*100)%10);
		disnum(2,52,'V');
		
		Real_ADC1=Real_ADC1/2;
		disnum(2,8+64,(uint8_t)(Real_ADC1/10));
		disnum(2,16+64,(uint8_t)Real_ADC1%10);
		dis8x16(2,24+64,(uint8_t *)dianhao);
		disnum(2,32+64,(uint16_t)(Real_ADC1*10)%10);
		iaa= Real_ADC1*100;
		disnum(2,40+64,iaa%10);
		disnum(2,52+64,'A');
		
		
		if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_1))
		{
			disnum(6,16,'N');
			disnum(6,24,'C');
		}
		else
		{
			disnum(6,16,'P');
			disnum(6,24,'D');
		}

		disnum(6,32+64,'O');
		if(HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_14))
		{
			disnum(6,40+64,'N');
			dis8x16_N(6,48+64,(uint8_t *)Fill);
		}
		else
		{
			disnum(6,40+64,'F');
			disnum(6,48+64,'F');
		}
		HAL_IWDG_Refresh(&hiwdg);
		osDelay(10);
  }
  /* USER CODE END StartMainTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
void HAL_GPIO_EXTI_Falling_Callback(uint16_t GPIO_Pin)
{
	if(GPIO_Pin==GPIO_PIN_5)
  {
    uint32_t i=300*1000;
		while(i--);
    if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_5)==GPIO_PIN_RESET)
    {
			HAL_GPIO_TogglePin(GPIOC,GPIO_PIN_14);
    }
  }
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef* hadc)		//DMA采集完成中断服务函数
{
	HAL_ADC_Stop_DMA(&hadc1);//关闭DMA的ADC采集
	ADC1_Num++;
	if(ADC1_Num<=10)
	{
		ADC_Value1+=ADCVal[0];
		ADC_Value2+=ADCVal[1];
		ADC_Value3+=ADCVal[2];
		HAL_ADC_Start_DMA(&hadc1,(uint32_t *)ADCVal,3);
	}
	else if(ADC1_Num==11)
	{
		ADC1_Num=0;
		ADC_Value1 = ADC_Value1/10;
		ADC_Value2 = ADC_Value2/10;
		ADC_Value3 = ADC_Value3/10;

//		if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_1)==GPIO_PIN_RESET)
//		{
//			if((HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_2)==GPIO_PIN_RESET)&&(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_3)==GPIO_PIN_RESET))
//			{
//				PwrV=(9*0.2308*4096)/ADC_Value2;				//PwrV=(12/13*3*4096)/ADC_Value2;
//			}
//			else if((HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_2)==GPIO_PIN_RESET)&&(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_3)==GPIO_PIN_SET))
//			{
//				PwrV=(12*0.2308*4096)/ADC_Value2;				//PwrV=(12/13*3*4096)/ADC_Value2;
//			}
//			else if((HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_2)==GPIO_PIN_SET)&&(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_3)==GPIO_PIN_SET))
//			{
//				PwrV=(15*0.2308*4096)/ADC_Value2;				//PwrV=(12/13*3*4096)/ADC_Value2;
//			}
//			else if((HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_2)==GPIO_PIN_SET)&&(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_3)==GPIO_PIN_RESET))
//			{
//				PwrV=(20*0.2308*4096)/ADC_Value2;				//PwrV=(12/13*3*4096)/ADC_Value2;
//			}
//		}
		
		Real_ADC1=(ADC_Value1*PwrV/4096);
		Real_ADC2=(ADC_Value2*PwrV/4096)/3*13;
		Real_ADC3=(ADC_Value3*PwrV/4096)/3*13;
		ADC_Value1 = ADC_Value2  = ADC_Value3  =0;
	}
}


/* USER CODE END Application */

