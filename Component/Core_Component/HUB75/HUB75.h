/*
	HUB75底层驱动
	配置IO  选址   显示

提供功能:
初始化						 	:HUB75_Init();
显示显存的内容和颜色:
				HUB75_Show();
		参数:1~250 参数越大亮度越大 参数越小亮度越小
*/

#ifndef _HUB75_H_
#define _HUB75_H_
#include "sys.h"


#define clock		PAout(4)
#define EN		PAout(5)
#define LAT  PAout(6)


#define A_Address		PAout(7)
#define B_Address		PBout(0)
#define C_Address   PBout(1)
#define D_Address		PAout(11)

#define R1 PAout(12)
#define G1 PBout(12)
#define B1 PBout(13)

#define R2 PBout(14)
#define G2 PBout(15)
#define B2 PAout(8)



//IO口初始化
void HUB75_Init();

/*
功能:显示--刷新一次主显存
参数:每一行的延时---会影响亮度
		参数越小亮度越小 5-500
*/
void HUB75_Show(u16 delay_us);

//------------关闭某一行（进入任务前关闭最后一行显示防止频闪）-----------
void CloseOneLine(u8 line);

#endif