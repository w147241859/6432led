#ifndef _GAMEMODE1_H_
#define _GAMEMODE1_H_
#include "sys.h"
/*
设计思路:
	将每个运动图案放在一个结构体中
	后台扫描对运动方块的操作 - 左移 右移 加速下降
	后台任务 - 当前运动方块是否触底（底部或者有无方块在下方） 没有下降一格
					有出现新方块

屏幕边缘范围  x:0~31 y:0~63

//一个图案是由4个大方块组成-一格大方块是由4个小点组成
//每个大方块的坐标用左上角坐标表示
**          
**  类型一    初始坐标: (15,0)(16,0)(15,1)(16,1)     

**** 类型二  初始坐标: (14,0)(15,0)(16,0)(17,0)
 
*
*** 类型三			初始坐标: (14,0)(14,1)(15,1)(16,1)

  *
*** 类型四			初始坐标: (16,0)(14,1)(15,1)(16,1)
 
 **
**  类型五			初始坐标:	(15,0)(16,0)(14,1)(15,1)

**
 **  类型六     初始坐标: (14,0)(15,1)(15,1)(16,1)
    
*/
#define TYPE_1 1
#define TYPE_2 2
#define TYPE_3 3
#define TYPE_4 4
#define TYPE_5 5
#define TYPE_6 6


//====================
typedef struct One_Site{
	u8 x;
	u8 y;
}One_Site, *P_One_Site;


typedef struct SPORT_DIAMONDS{//一个图案-有四个大格子 一个大格子用左上角的
	u8 Type;	//图案类型 - 6种
	One_Site Site_1;
	One_Site Site_2;
	One_Site Site_3;
	One_Site Site_4

}Sport_Diamonds, *P_Sport_Diamonds;


//自检模式一初始化
void Game_Mode1_Init();

//自检模式一任务事件
void Game_Mode1_Task();

//自检模式一退出
void Game_Mode1_Exit();





#endif
