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
#include "dma.h"
#include "i2c.h"
#include "rtc.h"
#include "spi.h"
#include "tim.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "Font.h"
#include "SSD1306.h"
#include "Pitie.h"
#include "nrf24L01.h"
#include "SHT40.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define PCB_PWR_ON()    HAL_GPIO_WritePin(GPIOA,GPIO_PIN_13,GPIO_PIN_RESET)	//PA13
#define PCB_PWR_OFF()   HAL_GPIO_WritePin(GPIOA,GPIO_PIN_13,GPIO_PIN_SET)

#define HOT_PWR_ON()    HAL_GPIO_WritePin(GPIOA,GPIO_PIN_12,GPIO_PIN_RESET)	//PA12
#define HOT_PWR_OFF()   HAL_GPIO_WritePin(GPIOA,GPIO_PIN_12,GPIO_PIN_SET)

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/*与NRF通信相关的全局变量或缓存数组*/
uint8_t Send_Out[34]="nHello\r\n";   //要发送的内容(单次最多32个字节)
uint8_t Receive[33];
uint8_t NRF_Receive_tag=6;

/*与显示相关的全局变量*/
uint8_t page=0;
int8_t main_choice=0;
uint8_t PageSave=9;


uint8_t statue1=0,statue2=0,NRF_RT_statue=0;
float SHT40temperature, SHT40humidity;
volatile uint64_t Flash_Buffer[5]={0}; 
/*page1中用到的参数组合的结构体（与开关模拟功能有关）*/
struct
{
	uint8_t UID_Str[24];//模拟的目标UID
	uint8_t KeyNum;			//模拟的目标开关位	
	uint8_t KeySta;			//用于发送时切换发送的开关状态（让目标开/关）		
	int8_t 	SureKey;		//右上按键功能（读取/发送）	
} Page1Struct={0,0,0,0};
/*传递按键外部中断的布尔状态的结构体（所有功能均不在外部中断中实现， 外部中断只传递按键触发状态）*/
struct
{
	_Bool		KeyBack;			//左上PA0
	_Bool		KeySure;			//右上PC14
	_Bool 	KeyLeft;			//左下PC15
	_Bool 	KeyRight;			//右下PA12
} KeyStaStruct={0,0,0,0};


struct
{
	uint8_t UID_Dev1[24];
	int8_t 	SureKey;		//右上按键功能（读取/发送）
} Page2Struct={0,0,0,0,0,0,0};


/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
uint8_t Main_NRF24L01_TxPacket(uint8_t *txbuf,uint8_t channel)
{
	while(NRF24L01_Read_Reg(CD))//等待信道腾空
	{
		memset(Receive,0x00,32);
		uint8_t sta=NRF24L01_RxPacket(Receive);
		if(sta<=5)
		{
			Receive[32]=0;//加入字符串结束符
			NRF_Receive_tag=sta;
		}
		NRF24L01_CE_LOW();
		HAL_Delay(1);
		NRF24L01_CE_HIGH();
	}	
	return NRF24L01_TxPacket(txbuf,channel);
}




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
			
			dis16x16(4,8,(uint8_t *)shebeidangai1);
			dis16x16(4,24,(uint8_t *)shebeidangai2);
			dis16x16(4,40,(uint8_t *)shebeidangai3);
			dis16x16(4,56,(uint8_t *)shebeidangai4); 

			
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
		case 1:
		{
		  dis16x16(0,0,(uint8_t *)shibiema1);
			dis16x16(0,16,(uint8_t *)shibiema2);
			dis16x16(0,32,(uint8_t *)shibiema3);
			dis8x16(0,48,(uint8_t *)maohao); 

			
			dis16x16(2,0,(uint8_t *)kaiguanwei1);
			dis16x16(2,16,(uint8_t *)kaiguanwei2);
			dis16x16(2,32,(uint8_t *)kaiguanwei3); 
			dis8x16(2,48,(uint8_t *)maohao);

			dis8x16(6,0,(uint8_t *)zuojiantou);
			dis8x16(6,40,(uint8_t *)youjiantou);
			dis16x16_N(6,8,(uint8_t *)fanhui1);
			dis16x16_N(6,24,(uint8_t *)fanhui2);
			
			dis8x16(6,64,(uint8_t *)zuojiantou);
			dis8x16(6,104,(uint8_t *)youjiantou);
		//	dis16x16_N(6,72,(uint8_t *)duqu1);
		//  dis16x16_N(6,88,(uint8_t *)duqu2);
			
			
			
			disnum(0,64,Page1Struct.UID_Str[16]-0x30);
			disnum(0,72,Page1Struct.UID_Str[17]-0x30);
			disnum(0,80,Page1Struct.UID_Str[18]-0x30);
			disnum(0,88,Page1Struct.UID_Str[19]-0x30);
			disnum(0,96,Page1Struct.UID_Str[20]-0x30);
			disnum(0,104,Page1Struct.UID_Str[21]-0x30);
			disnum(2,64,Page1Struct.KeyNum);
			if(Page1Struct.UID_Str[16]==0||Page1Struct.UID_Str[16]==0xff)Page1Struct.SureKey=0;
			else Page1Struct.SureKey=1;
			break;
		}
		case 2:
		{
		  dis16x16(0,0,(uint8_t *)daoXgedengjv3);
			dis16x16(0,16,(uint8_t *)daoXgedengjv4);
			dis16x16(0,32,(uint8_t *)shibiema3);
			dis8x16(0,48,(uint8_t *)maohao); 

//			dis16x16(2,0,(uint8_t *)shibiema1);
//			dis16x16(2,16,(uint8_t *)shibiema2);
//			dis16x16(2,32,(uint8_t *)daoXgedengjv1);
//			disnum(2,48,0);
//			dis16x16(2,56,(uint8_t *)daoXgedengjv2);
//			dis16x16(2,72,(uint8_t *)daoXgedengjv3);
//			dis16x16(2,88,(uint8_t *)daoXgedengjv4);
			
			dis8x16(6,0,(uint8_t *)zuojiantou);
			dis8x16(6,40,(uint8_t *)youjiantou);
			dis16x16_N(6,8,(uint8_t *)fanhui1);
			dis16x16_N(6,24,(uint8_t *)fanhui2);
			
			dis8x16(6,64,(uint8_t *)zuojiantou);
			dis8x16(6,104,(uint8_t *)youjiantou);
			
			memset(Page2Struct.UID_Dev1,0x00,24);
			disnum(0,64,Page2Struct.UID_Dev1[16]);
			disnum(0,72,Page2Struct.UID_Dev1[17]);
			disnum(0,80,Page2Struct.UID_Dev1[18]);
			disnum(0,88,Page2Struct.UID_Dev1[19]);
			disnum(0,96,Page2Struct.UID_Dev1[20]);
			disnum(0,104,Page2Struct.UID_Dev1[21]);
			Page2Struct.SureKey=0;
		
		
		
			break;
		}
	
		
		
		
		case 9:
		{
			disD_Code((uint8_t *)D_Code);
			break;			
		}
	}

}

void SSD1306_ShowDat(uint8_t a,uint8_t j,uint8_t statue)
{
  disnum(a,j,statue/10);
  disnum(a,j+8,statue%10);
}

void CL_WU()
{
	__HAL_RCC_CLEAR_RESET_FLAGS();    						//清除唤醒标记
	__HAL_PWR_CLEAR_FLAG(PWR_FLAG_WUF);    						//清除唤醒标记	
  __HAL_RCC_APB2_FORCE_RESET();       							//复位所有IO口
  __HAL_PWR_CLEAR_FLAG(PWR_FLAG_WUF1);    					//清除唤醒标记
  __HAL_PWR_CLEAR_FLAG(PWR_FLAG_SB);								//清除STANDBY唤醒标记
}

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
  MX_SPI1_Init();
  MX_TIM3_Init();
  MX_RTC_Init();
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
	
	
	
		HAL_GPIO_WritePin(GPIOA,GPIO_PIN_7,GPIO_PIN_RESET);
		HAL_Delay(5);
		SSD1306_Init();
		cls1306();
		NRF24L01_RX_Mode();
		page=0;
  /* USER CODE END 2 */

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
/***********************************页面切换刷新***********************************/
		if(PageSave!=page)
		{
			PageSave=page;
			SSD1306_ShowPage(page);
		}
		
/***********************************NRF信息处理***********************************/
		if(NRF_Receive_tag<=5)
    {
			switch (NRF_Receive_tag)
			{
				case 0:
				{
					
					break;
				}
				case 1:
				{
					if(Page1Struct.SureKey==0&&page==1)
					{
						/*拆包和数据处理*/
						if(Receive[23]=='K')
						{
							uint8_t Key_Str[8]={0};
							char *p = strchr((char *)Receive,'K');
							memcpy(Key_Str,p+1,6);
							Key_Str[0]=Key_Str[0]-0x30;
							Key_Str[1]=Key_Str[1]-0x30;
							Key_Str[2]=Key_Str[2]-0x30;
							Key_Str[3]=Key_Str[3]-0x30;
							Key_Str[4]=Key_Str[4]-0x30;
							Key_Str[5]=Key_Str[5]-0x30;
							memset(Page1Struct.UID_Str,0x00,24);
							memcpy(Page1Struct.UID_Str,(char *)Receive+1,22);
							/*数据处理和缓存*/
							if((Key_Str[3]+Key_Str[4]+Key_Str[5]==12))
							{
								/*确定对应的开关位*/
								if(Key_Str[3]==2)Page1Struct.KeyNum=1;
								if(Key_Str[4]==2)Page1Struct.KeyNum=2;
								if(Key_Str[5]==2)Page1Struct.KeyNum=3;
							}
							disnum(0,64,Page1Struct.UID_Str[16]-0x30);
							disnum(0,72,Page1Struct.UID_Str[17]-0x30);
							disnum(0,80,Page1Struct.UID_Str[18]-0x30);
							disnum(0,88,Page1Struct.UID_Str[19]-0x30);
							disnum(0,96,Page1Struct.UID_Str[20]-0x30);
							disnum(0,104,Page1Struct.UID_Str[21]-0x30);
							disnum(2,64,Page1Struct.KeyNum);
							Page1Struct.SureKey=1;
						}
					}
					break;
				}
				case 2:
				{
					break;
				}
				case 3:
				{
					if(Page2Struct.SureKey==0&&page==2)
					{
						/*拆包和数据处理*/
						if(Receive[1]=='U'&&Receive[24]=='E')
						{
							HAL_Delay(2);
							memcpy(Page2Struct.UID_Dev1,(char *)Receive+2,22);
							memset(Receive,0x00,24);
							
							HAL_Delay(100);
							
							memset(Send_Out,0x00,34);
							sprintf((char *)Send_Out,"%d%sS3\r\n",1,Page2Struct.UID_Dev1);
							Send_Out[0]=strlen((const char *)Send_Out)-1;
							Main_NRF24L01_TxPacket(Send_Out,1);
							HAL_Delay(10);
							Main_NRF24L01_TxPacket(Send_Out,1);
							
								
							sprintf((char *)Send_Out,"%dGE%s\r\n",1,Page2Struct.UID_Dev1);
							Send_Out[0]=strlen((const char *)Send_Out)-1;
							Main_NRF24L01_TxPacket(Send_Out,3);
							
							HAL_GPIO_TogglePin(GPIOB,GPIO_PIN_0);
							/*数据处理和缓存*/
							disnum(0,64,Page2Struct.UID_Dev1[16]-0x30);
							disnum(0,72,Page2Struct.UID_Dev1[17]-0x30);
							disnum(0,80,Page2Struct.UID_Dev1[18]-0x30);
							disnum(0,88,Page2Struct.UID_Dev1[19]-0x30);
							disnum(0,96,Page2Struct.UID_Dev1[20]-0x30);
							disnum(0,104,Page2Struct.UID_Dev1[21]-0x30);
							Page2Struct.SureKey=1;

						}
					}
					break;
				}
			}
			memset(Receive, 0, 32);
			NRF_Receive_tag=6;
    }
		
/***********************************页面主体事务处理***********************************/
		switch(page)
		{
			case 0:			/*第零页（主菜单页）的内容*/
			{
				if(KeyStaStruct.KeyLeft||KeyStaStruct.KeyRight)
				{
					dis16x16_N(main_choice*2,104,(uint8_t *)Fill);
					if(KeyStaStruct.KeyLeft)
					{
						KeyStaStruct.KeyLeft=0;
						main_choice-=1;
					}
					if(KeyStaStruct.KeyRight)
					{
						KeyStaStruct.KeyRight=0;
						main_choice+=1;
					}
					if(main_choice<0)main_choice=2;
					if(main_choice>2)main_choice=0;
					dis8x16(main_choice*2,104,(uint8_t *)zuojiantou);
				}
				if(KeyStaStruct.KeySure)
				{
					KeyStaStruct.KeySure=0;
					page=main_choice+1;
				}
				if(KeyStaStruct.KeyBack)
				{
					KeyStaStruct.KeyBack=0;
					page=9;
				}
				break;
			}
			case 1:			/*第一页（开关模拟页）的内容*/
			{
				if(KeyStaStruct.KeyLeft)Page1Struct.SureKey++;
				if(KeyStaStruct.KeyRight)Page1Struct.SureKey--;
				KeyStaStruct.KeyRight=KeyStaStruct.KeyLeft=0;
				if(Page1Struct.SureKey>2)Page1Struct.SureKey=0;
				else if(Page1Struct.SureKey<0)Page1Struct.SureKey=2;
				switch(Page1Struct.SureKey)
				{
					case 0:/*第一页读取分支*/
					{
						dis16x16_N(6,72,(uint8_t *)duqu1);
						dis16x16_N(6,88,(uint8_t *)duqu2);
						if(KeyStaStruct.KeySure==1)
						{
							KeyStaStruct.KeySure=0;
						}
						break;
					}
					case 1:/*第一页发送分支*/
					{
						dis16x16_N(6,72,(uint8_t *)fasong1);
						dis16x16_N(6,88,(uint8_t *)fasong2);
						if(KeyStaStruct.KeySure==1)
						{
							KeyStaStruct.KeySure=0;
							uint8_t	KeyStatue[7]={0x32,0x32,0x32,0x35,0x35,0x35,0x00};
							KeyStatue[Page1Struct.KeyNum-1]=Page1Struct.KeySta=Page1Struct.KeySta==0x31?0x30:0x31;
							KeyStatue[Page1Struct.KeyNum+2]=0x32;
							memset(Send_Out,0x00,34);
							sprintf((char *)Send_Out,"%d%sK%s\r\n",1,Page1Struct.UID_Str,KeyStatue);
							Send_Out[0]=strlen((const char *)Send_Out)-1;
							uint8_t i =Main_NRF24L01_TxPacket(Send_Out,1);
							HAL_GPIO_TogglePin(GPIOB,GPIO_PIN_0);
							SSD1306_ShowDat(4,0,i);
						}
						break;
					}
					case 2:/*第一页重置分支*/
					{
						dis16x16_N(6,72,(uint8_t *)chongzhi1);
						dis16x16_N(6,88,(uint8_t *)chongzhi2);
						if(KeyStaStruct.KeySure==1)
						{
							KeyStaStruct.KeySure=0;
							uint8_t	KeyStatue[7]={0x32,0x32,0x32,0x35,0x35,0x35,0x00};
							KeyStatue[Page1Struct.KeyNum-1]=Page1Struct.KeySta=Page1Struct.KeySta==0x31?0x30:0x31;
							KeyStatue[Page1Struct.KeyNum+2]=0x32;
							memset(Send_Out,0x00,34);
							sprintf((char *)Send_Out,"%d%sR%s\r\n",1,Page1Struct.UID_Str,KeyStatue);
							Send_Out[0]=strlen((const char *)Send_Out)-1;
							uint8_t i =Main_NRF24L01_TxPacket(Send_Out,1);
							HAL_GPIO_TogglePin(GPIOB,GPIO_PIN_0);
							SSD1306_ShowDat(4,0,i);
						}
						break;
					}
				}

				if(KeyStaStruct.KeyBack==1)
				{
					KeyStaStruct.KeyBack=0;
					page=0;
				}
//				disnum(4,0,NRF24L01_IRQ_PIN_READ());
				break;
			}
			case 2:			/*第二页（通断器单选页）的内容*/
			{
				if(KeyStaStruct.KeyLeft)
				{
					if(Page2Struct.SureKey==0);
					else Page2Struct.SureKey++;
				}
				if(KeyStaStruct.KeyRight)
				{
					if(Page2Struct.SureKey==1)Page2Struct.SureKey=3;
					else Page2Struct.SureKey--;
				}
				KeyStaStruct.KeyRight=KeyStaStruct.KeyLeft=0;
				if(Page2Struct.SureKey>3)Page2Struct.SureKey=1;

				switch(Page2Struct.SureKey)
				{
					case 0:/*第二页搜索分支*/
					{
						dis16x16_N(6,72,(uint8_t *)sousuo1);
						dis16x16_N(6,88,(uint8_t *)sousuo2);
						if(KeyStaStruct.KeySure==1)
						{
							KeyStaStruct.KeySure=0;
							memset(Page2Struct.UID_Dev1,0x00,24);
							disnum(0,64,Page2Struct.UID_Dev1[16]);
							disnum(0,72,Page2Struct.UID_Dev1[17]);
							disnum(0,80,Page2Struct.UID_Dev1[18]);
							disnum(0,88,Page2Struct.UID_Dev1[19]);
							disnum(0,96,Page2Struct.UID_Dev1[20]);
							disnum(0,104,Page2Struct.UID_Dev1[21]);
	
							memset(Send_Out,0x00,34);
							sprintf((char *)Send_Out,"%dGETA\r\n",1);
							Send_Out[0]=strlen((const char *)Send_Out)-1;
							uint8_t i =Main_NRF24L01_TxPacket(Send_Out,3);
							HAL_GPIO_TogglePin(GPIOB,GPIO_PIN_0);
							SSD1306_ShowDat(4,0,i);
						}
						break;
					}
					case 1:/*第一页排除分支*/
					{		
						dis16x16_N(6,72,(uint8_t *)paichu1);
						dis16x16_N(6,88,(uint8_t *)paichu2);
						if(KeyStaStruct.KeySure==1)
						{
							KeyStaStruct.KeySure=0;

							memset(Send_Out,0x00,34);
							sprintf((char *)Send_Out,"%d%sS4\r\n",1,Page2Struct.UID_Dev1);
							Send_Out[0]=strlen((const char *)Send_Out)-1;
							Main_NRF24L01_TxPacket(Send_Out,1);
							HAL_Delay(10);
							Main_NRF24L01_TxPacket(Send_Out,1);
							Page2Struct.SureKey=0;
							memset(Page2Struct.UID_Dev1,0x00,24);
							disnum(0,64,Page2Struct.UID_Dev1[16]);
							disnum(0,72,Page2Struct.UID_Dev1[17]);
							disnum(0,80,Page2Struct.UID_Dev1[18]);
							disnum(0,88,Page2Struct.UID_Dev1[19]);
							disnum(0,96,Page2Struct.UID_Dev1[20]);
							disnum(0,104,Page2Struct.UID_Dev1[21]);
						}
						break;
					}
					case 2:/*第二页检视分支*/
					{
						dis16x16_N(6,72,(uint8_t *)jianshi1);
						dis16x16_N(6,88,(uint8_t *)jianshi2);
						if(KeyStaStruct.KeySure==1)
						{
							KeyStaStruct.KeySure=0;
							
							memset(Send_Out,0x00,34);
							sprintf((char *)Send_Out,"%d%sS3\r\n",1,Page2Struct.UID_Dev1);
							Send_Out[0]=strlen((const char *)Send_Out)-1;
							Main_NRF24L01_TxPacket(Send_Out,1);
							HAL_Delay(10);
							Main_NRF24L01_TxPacket(Send_Out,1);
							
							HAL_GPIO_TogglePin(GPIOB,GPIO_PIN_0);
						}
						break;
					}
					case 3:/*第三页操作分支*/
					{
						dis16x16_N(6,72,(uint8_t *)caozuo1);
						dis16x16_N(6,88,(uint8_t *)caozuo2);
						if(KeyStaStruct.KeySure==1)
						{
							KeyStaStruct.KeySure=0;
						}
						break;
					}
				}
				if(KeyStaStruct.KeyBack==1)
				{
					KeyStaStruct.KeyBack=0;
					page=0;
				}
				break;
			}
			case 3:
			{
				if(KeyStaStruct.KeySure==1)
				{
					KeyStaStruct.KeySure=0;
				}
				if(KeyStaStruct.KeyBack==1)
				{
					KeyStaStruct.KeyBack=0;
					page=0;
				}
				break;
			}
			
			
			
			case 9:		/*二维码展示页面的内容*/
			{
				if(KeyStaStruct.KeySure==1)
				{
					KeyStaStruct.KeySure=0;
					page=0;
				}
				if(KeyStaStruct.KeyBack==1)
				{
					KeyStaStruct.KeyBack=0;
					page=0;
				}
				KeyStaStruct.KeyRight=KeyStaStruct.KeyLeft=0;
				break;
			}
		
		}
		HAL_GPIO_TogglePin(GPIOA,GPIO_PIN_11);
		HAL_Delay(1);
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
void HAL_GPIO_EXTI_Falling_Callback(uint16_t GPIO_Pin)
{
	if(GPIO_Pin==GPIO_PIN_12)
  {
    uint32_t i=100*1000;
		while(i--);
    if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_12)==GPIO_PIN_RESET)
    {
			KeyStaStruct.KeyRight=1;
    }
  }
	if(GPIO_Pin==GPIO_PIN_15)
  {
    uint32_t i=100*1000;
		while(i--);
    if(HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_15)==GPIO_PIN_RESET)
    {
			KeyStaStruct.KeyLeft=1;
    }
	}
	if(GPIO_Pin==GPIO_PIN_0)
  {
    uint32_t i=100*1000;
		while(i--);
    if(HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_0)==GPIO_PIN_RESET)
    {
			KeyStaStruct.KeyBack=1;
    }
	}
	if(GPIO_Pin==GPIO_PIN_14)
  {
    uint32_t i=100*1000;
		while(i--);
    if(HAL_GPIO_ReadPin(GPIOC,GPIO_PIN_14)==GPIO_PIN_RESET)
    {
			KeyStaStruct.KeySure=1;
    }
	}
	
	
	
	
	
	if(GPIO_Pin==GPIO_PIN_5)
  {
		memset(Receive,0x00,32);
		uint8_t sta=NRF24L01_RxPacket(Receive);
		if(sta<=5)
		{
			Receive[32]=0;//加入字符串结束符
			NRF_Receive_tag=sta;
		}
	}
}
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
