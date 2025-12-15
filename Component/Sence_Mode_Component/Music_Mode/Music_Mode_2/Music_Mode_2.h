#ifndef _MUSICMODE2_H_
#define _MUSICMODE2_H_
#include "sys.h"


//-------------------------
#define BIG_SIZE 		1
#define SMALL_SIZE 	0
#define OPERATE_RISE	1
#define OPERATE_LOWER 0


typedef struct musicmode2struct{
	u8 bigPillar_height;		//大柱子高度
	u8 bigPillar_color; 		//大柱子颜色
	u8 smallPillar_height;	//小柱子高度
	u8 smallPillar_color;		//小柱子颜色 
	u8 bigPillar_heitht_target;//目标柱状图高度
}Music_Mode2_Struct;


//==================

//音乐模式二初始化
void Music_Mode2_Init();

//音乐模式二任务
void Music_Mode2_Task();

//音乐模式二退出
void Music_Mode2_Exit();
#endif