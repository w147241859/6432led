#ifndef _CROLL_H_
#define _CROLL_H_
#include "sys.h"

#define RIGHT 0
#define LEFT  1
#define ZERO  0
#define ONE		1
/*
	滚动字幕 直接操纵显存 移动整个一行
	line:第几行
	dir: right移动一格 left左移一格 
	supple 移动后的位置补充 zero:0 one:1
*/
void MoveCh(u8 line, u8 direct, u8 supple);
void MoveCyclic(u8 line, u8 direct);//循环滚动


/*
虚拟二级显存操作
*/
//往二级显存写数据
void Write_Virtual_Video(u8 x,u8 ch);
void DeInitSecondCrollVideo();//清空二级显存
void SecondVideo_CrollAndInsert_OnceVideo(u8 direct);//移位方向

//颜色设置
void Croll_All_Color_Set(u8 color);

#endif//
