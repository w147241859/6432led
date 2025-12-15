#ifndef _BATTERY_H_
#define _BATTERY_H_
#include "sys.h"

//分为5阶电量 0->4 空到满
#define POWER_0  365 
#define POWER_1  370 
#define POWER_2  380 //以上二格电
#define POWER_3  385 //以上三格电
#define POWER_4  400 //以上满电

//初始化电池检测模组--ADC---PA1
void Battery_Init();


//显示当前电量
//void Show_Now_Battery(u8 Now_Battery);

//获得ADC值
//ch:通道值 PA1
//u16 Get_Adc();//获取ADC


//显示当前电量
void Show_Power();




#endif