#ifndef   __SSD1306_H__
#define   __SSD1306_H__
 
#include "i2c.h"


//extern const uint8_t dianhao[],maohao[],wen[],shi[],du[],zhuang[],tai[],shu[],jv[],dian[],ya[];

//extern const uint8_t shibiema1[],shibiema2[],shibiema3[];
//extern const uint8_t kaiguanwei1[],kaiguanwei2[],kaiguanwei3[];

//extern const uint8_t queren1[],queren2[];
//extern const uint8_t duqu1[],duqu2[];
//extern const uint8_t fanhui1[],fanhui2[];
//extern const uint8_t fasong1[],fasong2[];
//extern const uint8_t chongzhi1[],chongzhi2[];
//extern const uint8_t shuoming1[],shuoming2[];

//extern const uint8_t sousuo1[],sousuo2[];
//extern const uint8_t jianshi1[],jianshi2[];
//extern const uint8_t qiehuan1[],qiehuan2[];
//extern const uint8_t caozuo1[],caozuo2[];

//extern const uint8_t kaiguanmoni1[],kaiguanmoni2[],kaiguanmoni3[],kaiguanmoni4[];
//extern const uint8_t shebeidangai1[],shebeidangai2[],shebeidangai3[],shebeidangai4[];

//extern const uint8_t Fill[];

//extern const uint8_t zuojiantou[];
//extern const uint8_t youjiantou[];

//extern const uint8_t daoXgedengjv1[],daoXgedengjv2[],daoXgedengjv3[],daoXgedengjv4[];

extern const uint8_t NUM[];

//extern const uint8_t D_Code[];

void DatTo1306(uint8_t byte);
void ComTo1306(uint8_t byte);
void SSD1306_Init(void);
void cls1306(void);
void cls1306_SingleSheet(uint8_t Sheet);
void dis32x8(uint8_t i,uint8_t j,uint8_t b,uint8_t *diss);
void dis32x32(uint8_t a,uint8_t j,uint8_t *diss);
void dis16x8(uint8_t i,uint8_t j,uint8_t b, uint8_t *diss);
void dis16x16(uint8_t a,uint8_t j,uint8_t *diss);
void dis8x8(uint8_t i,uint8_t j,uint8_t b,uint8_t *diss);
void dis8x16(uint8_t a,uint8_t j,uint8_t *diss);
void disnum(uint8_t a,uint8_t j,uint8_t d);			//在第i行，第j列，显示数字d
void test(void);
void disD_Code(uint8_t *diss);

void dis16x16_N(uint8_t a,uint8_t j,uint8_t *diss);
void dis8x16_N(uint8_t a,uint8_t j,uint8_t *diss);


#endif
