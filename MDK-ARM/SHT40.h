#ifndef   __SHT40_H__
#define   __SHT40_H__
 
#include "i2c.h"
//#include "cmsis_os.h"
// Sensor Commands
typedef enum {
		SHT4X_CMD_MEASURE_HPM = 0xFD,   //measure T & RH with high precision (high repeatability)
		SHT4X_CMD_MEASURE_MPM = 0xF6,   //measure T & RH with medium precision (medium repeatability)
		SHT4X_CMD_MEASURE_LPM = 0xE0,   //measure T & RH with lowest precision (low repeatability)
		SHT4X_CMD_READ_SERIAL = 0x89,   //read serial number
		SHT4X_CMD_SOFT_RESET  = 0x94,   //soft reset
		SHT4X_CMD_200W_1S = 0x39,       //activate heater with 200mW for 1s, including a high precision measurement just before deactivation
		SHT4X_CMD_200W_01S = 0x32,      //activate heater with 200mW for 0.1s including a high precision measurement just before deactivation
	  SHT4X_CMD_110W_1S = 0x2F,       //activate heater with 110mW for 1s including a high precision measurement just before deactivation
		SHT4X_CMD_110W_01S = 0x24,      //activate heater with 110mW for 0.1s including a high precision measurement just before deactivation
		SHT4X_CMD_20W_1S = 0x1E,        //activate heater with 20mW for 1s including a high precision measurement just before deactivation
		SHT4X_CMD_20W_01S = 0x15,       //activate heater with 20mW for 0.1s including a high precision measurement just before deactivation
}SHT40Command; 
 
 
 
 
uint8_t SHT40_CheckCrc8(uint8_t* const message, uint8_t initial_value);
	
 
uint8_t SHT40_Init(void);
void SHT40_reset(void);
uint8_t SHT40_Read_Dat(uint8_t* dat);
uint8_t SHT40_Dat_To_Float(uint8_t* const dat, float* temperature, float* humidity);
 
#endif
