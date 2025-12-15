/**********************************
===================================
功能:
 一级缓存和颜色
 一级缓存时主显示区、不断的刷新一级显存 
 颜色是显示的颜色

包含的功能:
	***显存功能***
		清空显存
		
	***颜色功能***	
		设置一个点的颜色
		全屏指定颜色
		清空颜色
AA BB 00 22 11 08 00 10 10 04 10 10 04 10 10 08 20 20 20 20 80 11 22  
===================================
**********************************/

#ifndef _HUBSHOWCOLOR_H_
#define _HUBSHOWCOLOR_H_
#include "sys.h"

#define RED 			0x80
#define GREEN 		0x40
#define BLUR 			0x20
#define YELLOW 		0x10
#define MAGENTA 	0x08
#define CYAN      0x04
#define WHITE     0x02

#define NOCOLOR   0xFF

//设置某个点为某个颜色
void Set_Point(u8 y, u8 x, u8 color);
//清除某个点的颜色和数据
void Clear_Point(u8 y, u8 x);
//读取摸个点是否有数据
u8 Read_Point(u8 y, u8 x);


//===================颜色相关===================
extern u8 ScreenColor[32][64];
void ScreenColor_Init(u8 color);//屏幕颜色初始化为指定颜色
void ColorDeint();//清空颜色
void SetColor(u8 y, u8 x);//解析这个点的颜色 根据行数和列数对相应的颜色进行开关 -- 显存调用

void SetCharLineColor(u8 CharLine, u8 color);//设置一字符行的颜色 0~3
void SetLineColor(u8 Line, u8 color);//设置一行的颜色 0~31
u8 CheckColorIsLegal(u8 color);//判断用户输入的颜色是否合法 -- 内部判断用
//===================屏幕相关====================
extern 	u16 Luminance;//亮度设置1~250
extern  u8 showBuf[8][16];
extern const u8 showNum[10][16];
extern  u8 video_memory[32][8];
void video_memoryDeint();//清空显存
void video_memory_ALL_Init();//填充所有显存

void ClearOneLine(u8 Line);//清除某一行数据	0~31
void ClearOneCharLine(u8 CharLine);//清除某一字符行数据 0~3
#endif