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

/*与ADC相关的全局变量*/
uint32_t ADC_Value1=0,ADC_Value2=0,ADC_Value3=0,ADC_Value4=0;
double  Real_ADC1,Real_ADC2,Real_ADC3,Real_ADC4;
double PwrV=3.3;
uint8_t ADC1_Num = 0;	
uint16_t ADCVal[4]={0};
float Vref120 = 1.20; 


volatile uint8_t ShowCore_V = 0;	
uint8_t Sys_OK=0;

uint8_t PD_Level = 12;

extern void SystemClock_Config(void);
/* USER CODE END Variables */
osThreadId LEDTaskHandle;
osThreadId MainTaskHandle;
osThreadId ShowTaskHandle;

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */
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
void StartShowTask(void const * argument);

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

  /* definition and creation of ShowTask */
  osThreadDef(ShowTask, StartShowTask, osPriorityIdle, 0, 128);
  ShowTaskHandle = osThreadCreate(osThread(ShowTask), NULL);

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
		osDelay(10);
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
	HAL_GPIO_WritePin(GPIOC,GPIO_PIN_14,GPIO_PIN_RESET);
	uint16_t vrefint_cal = *VREFINT_CAL_ADDR;
	Vref120 =(3.0f/4095.0f)*vrefint_cal;
	Sys_OK=1;
  /* Infinite loop */
  for(;;)
  {
		if(ADC1_Num==0)
		{
			ADC_Get();
		}
		osDelay(10);
  }
  /* USER CODE END StartMainTask */
}

/* USER CODE BEGIN Header_StartShowTask */
/**
* @brief Function implementing the ShowTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartShowTask */
void StartShowTask(void const * argument)
{
  /* USER CODE BEGIN StartShowTask */
	while(!Sys_OK){osDelay(10);}
	osDelay(100);
	SSD1306_Init();
	cls1306();
  /* Infinite loop */
  for(;;)
  {
		if(ADC1_Num==12)
		{
			ADC1_Num=0;
			uint16_t iaa;
			if(ShowCore_V)
			{
				disnum(0,8,(uint8_t)(PwrV/10));
				disnum(0,16,(uint8_t)PwrV%10);
				dis8x16(0,24,(uint8_t *)dianhao);
				disnum(0,32,(uint16_t)(PwrV*10)%10);
				iaa= PwrV*100;
				disnum(0,40,iaa%10);
				disnum(0,52,'V');
				
				disnum(0,8+64,(uint8_t)(Vref120/10));
				disnum(0,16+64,(uint8_t)Vref120%10);
				dis8x16(0,24+64,(uint8_t *)dianhao);
				disnum(0,32+64,(uint16_t)(Vref120*10)%10);
				disnum(0,40+64,(uint16_t)(Vref120*100)%10);
				disnum(0,52+64,'V');
			}
			else
			{
				cls1306_SingleSheet(0);
				cls1306_SingleSheet(1);
			}
			disnum(2,8,(uint8_t)(Real_ADC3/10));
			disnum(2,16,(uint8_t)Real_ADC3%10);
			dis8x16(2,24,(uint8_t *)dianhao);
			disnum(2,32,(uint16_t)(Real_ADC3*10)%10);
			disnum(2,40,(uint16_t)(Real_ADC3*100)%10);
			disnum(2,52,'V');
			
			disnum(2,8+64,(uint8_t)(Real_ADC1/10));
			disnum(2,16+64,(uint8_t)Real_ADC1%10);
			dis8x16(2,24+64,(uint8_t *)dianhao);
			disnum(2,32+64,(uint16_t)(Real_ADC1*10)%10);
			iaa= Real_ADC1*100;
			disnum(2,40+64,iaa%10);
			disnum(2,52+64,'A');
			
			
			disnum(6,8+24,(uint8_t)(Real_ADC2/10));
			disnum(6,16+24,(uint8_t)Real_ADC2%10);
			dis8x16(6,24+24,(uint8_t *)dianhao);
			disnum(6,32+24,(uint16_t)(Real_ADC2*10)%10);
			disnum(6,40+24,(uint16_t)(Real_ADC2*100)%10);
			disnum(6,52+24,'V');
		}
		if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_1))
		{			disnum(6,8,'N');
			disnum(6,16,'C');
		}
		else
		{
			disnum(6,8,'P');
			disnum(6,16,'D');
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
  /* USER CODE END StartShowTask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */
void HAL_GPIO_EXTI_Falling_Callback(uint16_t GPIO_Pin)
{
	if(GPIO_Pin==GPIO_PIN_5)
  {
    uint32_t i=100*1000;
		while(i--){};
    if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_5)==GPIO_PIN_RESET)
    {
			HAL_GPIO_TogglePin(GPIOC,GPIO_PIN_14);
    }
  }
	if(GPIO_Pin==GPIO_PIN_4)
  {
    uint32_t i=100*1000;
		while(i--){};
    if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_4)==GPIO_PIN_RESET)
    {
			i=1*1000*1000;
			while((i>0)&&(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_4)==GPIO_PIN_RESET)){i--;}
			if(i<=1000)
			{
				ShowCore_V=ShowCore_V?0:1;
			}
			else
			{
				HAL_GPIO_TogglePin(GPIOA,GPIO_PIN_3);
			}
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
		ADC_Value4+=ADCVal[3];
		HAL_ADC_Start_DMA(&hadc1,(uint32_t *)ADCVal,4);
	}
	else if(ADC1_Num==11)
	{
		ADC1_Num=12;
		ADC_Value1 = ADC_Value1/10;
		ADC_Value2 = ADC_Value2/10;
		ADC_Value3 = ADC_Value3/10;
		ADC_Value4 = ADC_Value4/10;
		/********************供电电压********************/
		PwrV = Vref120*4095.0f/(float)ADC_Value4;			///3.3V供电电压换算
		
		/********************输出电流********************/
		Real_ADC1=(ADC_Value1*PwrV/4096)/2;						///输出电流换算
		if(Real_ADC1>0.02)Real_ADC1-=0.02;						///减掉校准误差
		
		/********************诱骗电压********************/
		Real_ADC2=(ADC_Value2*PwrV/4096)/3*13;				///诱骗电压换算	
		Real_ADC2+=(Real_ADC2-5)*0.03;								///校准曲线
		/********************输出电压********************/
		Real_ADC3=(ADC_Value3*PwrV/4096)/3*13;				///输出电压换算	
		float V_doide = 0.3;													//计算二极管压降
		V_doide+=Real_ADC1*0.4;
		if(Real_ADC3>0.23)Real_ADC3-=V_doide;					///减掉二极管压降
		Real_ADC3+=(Real_ADC3-3)*0.03;								///校准曲线
		
		ADC_Value1 = ADC_Value2  = ADC_Value3  = ADC_Value4 =0;
	}
}


/* USER CODE END Application */

