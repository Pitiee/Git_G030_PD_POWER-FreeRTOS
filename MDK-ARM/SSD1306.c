#include "SSD1306.h"



/****************************
				SPI模式
接线
GND-GND
VCC-3.3V
D0-PB3(SPI1_SCK)
D1-PB3(SPI1_MOSI)
RES-PD2(GPIO_OUT)
DC-PB4(GPIO_OUT)
CS-PA15(SPI1_NSS)
****************************/
/*
void DatTo1306(uint8_t byte)
{
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_4,GPIO_PIN_SET);
	HAL_SPI_Transmit(&hspi1, &byte, 1, 0xffff);
}

void ComTo1306(uint8_t byte)
{
	HAL_GPIO_WritePin(GPIOB,GPIO_PIN_4,GPIO_PIN_RESET);
	HAL_SPI_Transmit(&hspi1, &byte, 1, 0xffff);
}
*/



/****************************
				I2C模式
GND-GND
VCC-3.3V
SCK-PB6(I2C1_SCL)
SDA-PB7(I2C1_SDA)

****************************/
void DatTo1306(uint8_t byte)
{
	uint8_t data[2] = {0X40,byte};
	HAL_I2C_Master_Transmit(&hi2c1,0X78,data,2,1000);
}
void ComTo1306(uint8_t byte)
{
	uint8_t data[2] = {0X00,byte};
	HAL_I2C_Master_Transmit(&hi2c1,0X78,data,2,1000);
}

void DatTo1306_N(uint8_t byte)
{
	uint8_t data[2] = {0X40,~byte};
	HAL_I2C_Master_Transmit(&hi2c1,0X78,data,2,1000);
}

/****************************
				1306初始化（SPI）
****************************/

void SSD1306_Init()
{
  //------------复位----------------//
//	HAL_GPIO_WritePin(GPIOD,GPIO_PIN_2,GPIO_PIN_SET);
//  HAL_Delay(5);      
//	HAL_GPIO_WritePin(GPIOD,GPIO_PIN_2,GPIO_PIN_RESET);
//  HAL_Delay(5);    
//  HAL_GPIO_WritePin(GPIOD,GPIO_PIN_2,GPIO_PIN_SET);
//  HAL_Delay(20); 
	//------------配置----------------//
//	ComTo1306(0xae);//关显示
	ComTo1306(0xa1);//反转左右
	ComTo1306(0xc8);//反转上下
//	ComTo1306(0xa4);//GDDRAM读显示
//	ComTo1306(0xa6);//0灭1亮
		
//	ComTo1306(0x40);//列偏移0
//	ComTo1306(0xd3);//行偏移设定
//	ComTo1306(0x00);//行偏移0
	
	ComTo1306(0x81);//对比度设定
	ComTo1306(0xcf);//对比度
	
	ComTo1306(0xa8);//复用率设定
	ComTo1306(0x3f);//复用率

	ComTo1306(0x20);//寻址模式设定  
	ComTo1306(0x02);//页寻址模式

	ComTo1306(0x8d);//电荷泵设定
	ComTo1306(0x14);//电荷泵
	
	ComTo1306(0xd5);//分频与fosc设定
	ComTo1306(0x80);//不分频，八级fosc
//	ComTo1306(0xd9);//预充电周期设定
//	ComTo1306(0xf1);//预充电周期
	ComTo1306(0xda);//COM硬件配置设定
	ComTo1306(0x12);//COM硬件配置
//	ComTo1306(0xdb);//VcomH输出高电平等级设定
//	ComTo1306(0x40);//VcomH输出高电平等级

	ComTo1306(0xaf);//开显示
}


/****************************
			重复写入测试
****************************/
void test()
{
	uint8_t i, j;

	for(i=0; i<8; i++)
	{
		ComTo1306(0xB0+i); 
		ComTo1306(0x10); 
		ComTo1306(0x00);							   
		for(j=0; j<128; j++)
		{
			DatTo1306(0xaa);
//			DatTo1306(0x0f);
//			DatTo1306(0x0f);
//			DatTo1306(0x0f);			
		}
	}
}

/****************************
			清空屏幕（全部熄灭）
****************************/
void cls1306()
{
	uint8_t i, j;

	for(i=0; i<8; i++)
	{
		ComTo1306(0xB0+i); 
		ComTo1306(0x10); 
		ComTo1306(0x00);							   
		for(j=0; j<128; j++)
		{
			DatTo1306(0x00);
	
		}
	}
}

void cls1306_SingleSheet(uint8_t Sheet)
{
	uint8_t  j;

	ComTo1306(0xB0+Sheet); 
	ComTo1306(0x10); 
	ComTo1306(0x00);							   
	for(j=0; j<128; j++)
	{
		DatTo1306(0x00);

	}
}
/****************************
			二维码显示64*64
****************************/
void dis64x8(uint8_t i,uint8_t j,uint16_t b,uint8_t *diss)
{
	uint16_t k;
	ComTo1306(0xB0+i); 							//展示一页，即32x8部分（也就是数组中的三十二个元素）
	ComTo1306(0x10+(j/16)); 				//从j列开始
	ComTo1306(0x00+(j%16));							   
	for(k=b; k<b+64; k++)						//k和b用于传递数组中的三十二个一组的元素（先在一页展示前三十二个元素，再在第二页展示第二组三十二个元素，再在第三页页展示第三组三十二个元素）
		DatTo1306(*(diss+k));
}
void disD_Code(uint8_t *diss)
{
	dis64x8(0,32,0,diss);
	dis64x8(1,32,64,diss);
	dis64x8(2,32,128,diss);
	dis64x8(3,32,192,diss);
	dis64x8(4,32,256,diss);
	dis64x8(5,32,320,diss);
	dis64x8(6,32,384,diss);
	dis64x8(7,32,448,diss);
}

/****************************
				32x32点阵显示
****************************/
void dis32x8(uint8_t i,uint8_t j,uint8_t b,uint8_t *diss)
{
	uint8_t k;
	ComTo1306(0xB0+i); 							//展示一页，即32x8部分（也就是数组中的三十二个元素）
	ComTo1306(0x10+(j/16)); 				//从j列开始
	ComTo1306(0x00+(j%16));							   
	for(k=b; k<b+32; k++)						//k和b用于传递数组中的三十二个一组的元素（先在一页展示前三十二个元素，再在第二页展示第二组三十二个元素，再在第三页页展示第三组三十二个元素）
		DatTo1306(*(diss+k));
}
void dis32x32(uint8_t a,uint8_t j,uint8_t *diss)
{
	dis32x8(a,j,0,diss);
	dis32x8(a+1,j,32,diss);
	dis32x8(a+2,j,64,diss);
	dis32x8(a+3,j,96,diss);
}

/****************************
				16x16点阵显示
****************************/
void dis16x8(uint8_t i,uint8_t j,uint8_t b, uint8_t *diss)
{
	uint8_t k;
	ComTo1306(0xB0+i); 							//展示一页，即16x8部分（也就是数组中的十六个元素）
	ComTo1306(0x10+(j/16)); 				//从j列开始
	ComTo1306(0x00+(j%16));							   
	for(k=b; k<b+16; k++)						//k和b用于传递数组中的十六个一组的元素（先在一页展示前十六个元素，再在下一页展示后十六个元素）
		DatTo1306(*(diss+k));
}
void dis16x16(uint8_t a,uint8_t j,uint8_t *diss)			//用于显示汉字
{
	dis16x8(a,j,0,diss);
	dis16x8(a+1,j,16,diss);
}

/****************************
				16x16点阵反色显示
****************************/
void dis16x8_N(uint8_t i,uint8_t j,uint8_t b, uint8_t *diss)
{
	uint8_t k;
	ComTo1306(0xB0+i); 							//展示一页，即16x8部分（也就是数组中的十六个元素）
	ComTo1306(0x10+(j/16)); 				//从j列开始
	ComTo1306(0x00+(j%16));							   
	for(k=b; k<b+16; k++)						//k和b用于传递数组中的十六个一组的元素（先在一页展示前十六个元素，再在下一页展示后十六个元素）
	DatTo1306_N(*(diss+k));
}
void dis16x16_N(uint8_t a,uint8_t j,uint8_t *diss)			//用于显示汉字
{
	dis16x8_N(a,j,0,diss);
	dis16x8_N(a+1,j,16,diss);
}
/****************************
				8x16点阵显示
****************************/
void dis8x8(uint8_t i,uint8_t j,uint8_t b,uint8_t *diss)
{
	uint8_t k;
	ComTo1306(0xB0+i); 							//展示一页，即8x8部分（也就是数组中的八个元素）
	ComTo1306(0x10+(j/16)); 				//从j列开始
	ComTo1306(0x00+(j%16));	   
	for(k=b; k<b+8; k++)						//k和b用于传递数组中的八个一组的元素（先在一页展示前八个元素，再在下一页展示后八个元素）
		DatTo1306(*(diss+k));
}
void dis8x16(uint8_t a,uint8_t j,uint8_t *diss)					//用于显示数字、字母、符号
{
	dis8x8(a,j,0,diss);
	dis8x8(a+1,j,8,diss);
}
/****************************
				8x16反色点阵显示
****************************/
void dis8x8_N(uint8_t i,uint8_t j,uint8_t b,uint8_t *diss)
{
	uint8_t k;
	ComTo1306(0xB0+i); 							//展示一页，即8x8部分（也就是数组中的八个元素）
	ComTo1306(0x10+(j/16)); 				//从j列开始
	ComTo1306(0x00+(j%16));	   
	for(k=b; k<b+8; k++)						//k和b用于传递数组中的八个一组的元素（先在一页展示前八个元素，再在下一页展示后八个元素）
		DatTo1306_N(*(diss+k));
}
void dis8x16_N(uint8_t a,uint8_t j,uint8_t *diss)					//用于显示数字、字母、符号
{
	dis8x8_N(a,j,0,diss);
	dis8x8_N(a+1,j,8,diss);
}


/****************************
				数字字库
****************************/
void disnum(uint8_t a,uint8_t j,uint8_t d)			//在第i行，第j列，显示数字d
{
	if(d>10)
	{
		if(0x2f<d&&d<0x3a)d-=0x30;

		else if(0x40<d&&d<0x5b)d=d-0x41+10+26;				//大写字母
		else if(0x60<d&&d<0x7b)d=d-0x61+10;						//小写字母
	
	}
	dis8x16(a,j,(uint8_t *)NUM+16*d);
//	switch(d)
//	{
//    case 0:
//			dis8x16(a,j,(uint8_t *)NUM);
//			break;
//		case 1:
//			dis8x16(a,j,(uint8_t *)NUM+16);
//			break;
//		case 2:
//			dis8x16(a,j,(uint8_t *)NUM+32);
//			break;
//		case 3:
//			dis8x16(a,j,(uint8_t *)NUM+48);
//			break;
//		case 4:
//			dis8x16(a,j,(uint8_t *)NUM+64);
//			break;
//		case 5:
//			dis8x16(a,j,(uint8_t *)NUM+80);
//			break;
//		case 6:
//			dis8x16(a,j,(uint8_t *)NUM+96);
//			break;
//		case 7:
//			dis8x16(a,j,(uint8_t *)NUM+112);
//			break;
//		case 8:
//			dis8x16(a,j,(uint8_t *)NUM+128);
//			break;
//		case 9:
//			dis8x16(a,j,(uint8_t *)NUM+144);
//			break;
//	}
}







