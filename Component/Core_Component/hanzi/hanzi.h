#ifndef _HANZI_H_
#define _HANZI_H_
#include "sys.h"
#include "ds1302.h"
#include "stdlib.h"
#include "FFT.h"
#include "usart.h"
#include "ASCII_68_Show.h"
#include "TimeAdcDma.h"
#include "croll_ch.h"
#include "string.h"


/*
功能:	往chinese二级显存中写5个汉字
	参数:
			5个汉字的字符编码序列号
*/
void WriteTwoChineseScreen(u8 one, u8 two, u8 three, u8 four, u8 five);
/*
功能:	把二级显存的汉字写入一级显存
参数:
			line:第几行开始显示 0~16
			count:移位的值
*/
void ChineseTwoScrenn_To_OneScreen(u8 line);

// 移1位
void MoveOneBitChineseTwoScreen();
//滚动汉字初始化
void CrollChineseInit();
//循环滚动汉字
void CrollCirChinese(u8 num);
//移动汉字的颜色
void CrollColorChinese();

#endif