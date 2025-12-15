#ifndef _CLOCKMODE_1_H_
#define _CLOCKMODE_1_H_
#include "sys.h"

/*
 配置时钟模式一的信息

提供功能：
		时钟模式一初始化
		时钟模式一任务

		配置时钟颜色
		配置日期颜色
		配置滚动英文字幕颜色
		
		改变显示日期
		改变显示时钟状态
		改变显示滚动字幕
*/
extern const  u8 show_0_1[6][16];//0
extern const  u8 show_1_2[6][16];//1
extern const  u8 show_2_3[6][16];//2
extern const  u8 show_3_4[6][16];//3
extern const  u8 show_4_5[6][16];//4
extern const  u8 show_5_6[6][16];//5
extern const  u8 show_6_7[6][16];//6
extern const  u8 show_7_8[6][16];//7
extern const  u8 show_8_9[6][16];//8
extern const  u8 show_9_0[6][16];//9

extern const  u8 show_2_0[6][16];//10
extern const  u8 show_5_0[6][16];//11
extern const  u8 show_3_0[6][16];//12

extern u8 Time_now[6];
//上一时刻的日期、当新时刻的日期与上一时刻的日期不同更新日期
extern u8 date_pre;

void Clock_1_Init();//时钟模式一初始化
void ClockMode_1_Task();//时钟模式1任务
void ClockMode_1_Exit();//退出时钟模式一

void Clock_MODE1_Colock_init();//时钟颜色初始化
void Clock_MODE1_Colock_set(u8 color1,u8 color2,//时钟颜色设置
														u8 color3,
														u8 color4, u8 color5,
														u8 color6, 
														u8 color7, u8 color8);
//配置日期颜色
void Set_MODE1_Data_Color(u8 Datacolor);
//配置滚动英文字幕颜色

//更新日期
void UpdateDate();//更新日期

#endif