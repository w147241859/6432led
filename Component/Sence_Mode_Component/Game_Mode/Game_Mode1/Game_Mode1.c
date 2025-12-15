#include "Game_Mode1.h"
#include "HUB_show-color.h"

void GM1_SetPoint(u8 x, u8 y, u8 color);//设置点
u8 GM1_Read_Point(u8 x, u8 y);//读一个点是否有数据
void GM1_Clear_Point(u8 x, u8 y);//清除一个点

u8 Sport_Diamonds_IS_Can_Down(P_Sport_Diamonds SPort_Diamonds);//图案能否继续向下
u8 Sport_Diamonds_IS_Can_Left(P_Sport_Diamonds SPort_Diamonds);//图案能否继续左
u8 Sport_Diamonds_IS_Can_Right(P_Sport_Diamonds SPort_Diamonds);//图案能否继续右

void Sport_Diamonds_Init(u8 type);//初始化
void Current_Sport_Diamonds_To_Scree();//将当前图案解算到显示器上
void Clean_Current_Sport_Diamonds_To_Scree();//把当前图案从显示器上抹去
void Current_Sport_Diamonds_Down_One();//当前图案往下解算一格
//==================储存数据==================
Sport_Diamonds Current_Sport_Diamonds;//当前运动的方块
u8 height = 30;//积累图像的高度
//===========================================
//自检模式一初始化
void Game_Mode1_Init(){
	u8 count = 0;
  ColorDeint();//清空颜色
	video_memoryDeint();//清空显存
	for(count=1; count<63; count++)
		GM1_SetPoint(1,count, BLUR);
	for(count=1; count<31; count++)
		GM1_SetPoint(count, 1, BLUR);
	
	for(count=1; count<63; count++)
		GM1_SetPoint(30,count, BLUR);
	for(count=1; count<31; count++)
		GM1_SetPoint(count, 62, BLUR);
	
	Sport_Diamonds_Init(TYPE_1);
Current_Sport_Diamonds_To_Scree();
}

//自检模式一任务事件
void Game_Mode1_Task(){
	static u8 type = 1;
	//判断能否下移
	if(height > 10){
	if(Sport_Diamonds_IS_Can_Down(&Current_Sport_Diamonds)){
			Current_Sport_Diamonds_Down_One();
		}
	else{
		height = Current_Sport_Diamonds.Site_1.y;
		Sport_Diamonds_Init(++type);
	}
	if(type == 6)
		type = 0;
	}
}

//自检模式一退出
void Game_Mode1_Exit(){

}
//==============内部函数============

// 写坐标 设置某个坐标的颜色 
//	x:0~31  y:0~63
void GM1_SetPoint(u8 x, u8 y, u8 color){
	//判断参数是否合法
	if(x>31 || y>63 || !CheckColorIsLegal(color))	return;
	Set_Point( x, 63-y , color);
}
//读一个点是否有数据
u8 GM1_Read_Point(u8 x, u8 y){
	if(x>31 || y>63)	return 0;
	return Read_Point(x, 63-y);
}
void GM1_Clear_Point(u8 x, u8 y){
	u8 Byte=y/8, bit=y%8;
		if(x>31 || y>63)	return ;
		//设置点
			video_memory[x][7-Byte] &= ~(0x80>>(7-bit));		
	//设置颜色
			ScreenColor[x][63-y] = NOCOLOR;
}
//消除一个点的数据和颜色

//每个新出现的方块初始化	只初始化类型 - 根据类型确定位置位置确定
void Sport_Diamonds_Init(u8 type){
	
		Current_Sport_Diamonds.Type = type;
 if(type == TYPE_1){	
	//根据类型产生初始坐标
		Current_Sport_Diamonds.Site_1.x = 12;
		Current_Sport_Diamonds.Site_1.y = 2;
	
		Current_Sport_Diamonds.Site_2.x = 14;
		Current_Sport_Diamonds.Site_2.y = 2;

		Current_Sport_Diamonds.Site_3.x = 12;
		Current_Sport_Diamonds.Site_3.y = 4;
	
		Current_Sport_Diamonds.Site_4.x = 14;
		Current_Sport_Diamonds.Site_4.y = 4;	
 }
 else if(type ==TYPE_2){
 		Current_Sport_Diamonds.Site_1.x = 12;
		Current_Sport_Diamonds.Site_1.y = 2;
	
		Current_Sport_Diamonds.Site_2.x = 14;
		Current_Sport_Diamonds.Site_2.y = 2;

		Current_Sport_Diamonds.Site_3.x = 16;
		Current_Sport_Diamonds.Site_3.y = 2;
	
		Current_Sport_Diamonds.Site_4.x = 18;
		Current_Sport_Diamonds.Site_4.y = 2;
 }
 else if(type ==TYPE_3){
 		Current_Sport_Diamonds.Site_1.x = 12;
		Current_Sport_Diamonds.Site_1.y = 2;
	
		Current_Sport_Diamonds.Site_2.x = 12;
		Current_Sport_Diamonds.Site_2.y = 4;

		Current_Sport_Diamonds.Site_3.x = 14;
		Current_Sport_Diamonds.Site_3.y = 4;
	
		Current_Sport_Diamonds.Site_4.x = 16;
		Current_Sport_Diamonds.Site_4.y = 4;
 }
 else if(type ==TYPE_4){
 		Current_Sport_Diamonds.Site_1.x = 16;
		Current_Sport_Diamonds.Site_1.y = 2;
	
		Current_Sport_Diamonds.Site_2.x = 12;
		Current_Sport_Diamonds.Site_2.y = 4;

		Current_Sport_Diamonds.Site_3.x = 14;
		Current_Sport_Diamonds.Site_3.y = 4;
	
		Current_Sport_Diamonds.Site_4.x = 16;
		Current_Sport_Diamonds.Site_4.y = 4;
 }
 else if(type ==TYPE_5){
 		Current_Sport_Diamonds.Site_1.x = 14;
		Current_Sport_Diamonds.Site_1.y = 2;
	
		Current_Sport_Diamonds.Site_2.x = 16;
		Current_Sport_Diamonds.Site_2.y = 2;

		Current_Sport_Diamonds.Site_3.x = 12;
		Current_Sport_Diamonds.Site_3.y = 4;
	
		Current_Sport_Diamonds.Site_4.x = 14;
		Current_Sport_Diamonds.Site_4.y = 4;
 }
 else if(type ==TYPE_6){
 		Current_Sport_Diamonds.Site_1.x = 12;
		Current_Sport_Diamonds.Site_1.y = 2;
	
		Current_Sport_Diamonds.Site_2.x = 14;
		Current_Sport_Diamonds.Site_2.y = 2;

		Current_Sport_Diamonds.Site_3.x = 14;
		Current_Sport_Diamonds.Site_3.y = 4;
	
		Current_Sport_Diamonds.Site_4.x = 16;
		Current_Sport_Diamonds.Site_4.y = 4;
 }
 else{}
 
}
//把一个大点的左上角坐标解算成一个大方块
void Resolve_Point_To_Screen(u8 x, u8 y){
	u8 color  = 0;
	switch(Current_Sport_Diamonds.Type){
		case TYPE_1: color = YELLOW;
			break;
		case TYPE_2: color = GREEN;
			break;
		case TYPE_3: color = BLUR;
			break;
		case TYPE_4: color = YELLOW;
			break;
		case TYPE_5: color = MAGENTA;
			break;
		case TYPE_6: color = CYAN;
			break;
		default: break;
	}
	GM1_SetPoint(x, y, color);
	GM1_SetPoint(x+1, y, color);
	GM1_SetPoint(x, y+1, color);
	GM1_SetPoint(x+1, y+1, color);
}

//将当前图案解算到显示器上
void Current_Sport_Diamonds_To_Scree(){
	Resolve_Point_To_Screen(Current_Sport_Diamonds.Site_1.x,Current_Sport_Diamonds.Site_1.y);
	Resolve_Point_To_Screen(Current_Sport_Diamonds.Site_2.x,Current_Sport_Diamonds.Site_2.y);
	Resolve_Point_To_Screen(Current_Sport_Diamonds.Site_3.x,Current_Sport_Diamonds.Site_3.y);
	Resolve_Point_To_Screen(Current_Sport_Diamonds.Site_4.x,Current_Sport_Diamonds.Site_4.y);
}
//消除一个大方块
void Clear_One_Box(u8 x, u8 y){
	GM1_Clear_Point(x, y);
	GM1_Clear_Point(x+1, y);
	GM1_Clear_Point(x, y+1);
	GM1_Clear_Point(x+1, y+1);
}
//把当前图案从显示器上抹去
void Clean_Current_Sport_Diamonds_To_Scree(){
	Clear_One_Box(Current_Sport_Diamonds.Site_1.x,Current_Sport_Diamonds.Site_1.y);
	Clear_One_Box(Current_Sport_Diamonds.Site_2.x,Current_Sport_Diamonds.Site_2.y);
	Clear_One_Box(Current_Sport_Diamonds.Site_3.x,Current_Sport_Diamonds.Site_3.y);
	Clear_One_Box(Current_Sport_Diamonds.Site_4.x,Current_Sport_Diamonds.Site_4.y);
}
//当前图案往下解算一格
void Current_Sport_Diamonds_Down_One(){
	//消除之前的图案
	Clean_Current_Sport_Diamonds_To_Scree();
	//下移
	Current_Sport_Diamonds.Site_1.y += 1;
	Current_Sport_Diamonds.Site_2.y += 1;
	Current_Sport_Diamonds.Site_3.y += 1;
	Current_Sport_Diamonds.Site_4.y += 1;
	
	//图像放在显示器上
	Current_Sport_Diamonds_To_Scree();
	
}

//============图案移动判断-判断传参的图像是否与边界或下面的方块重叠===========
#define UP 		1
#define LEFT 	2
#define RIGHT 3
void Search_Border(P_Sport_Diamonds SPort_Diamonds,u8 BorderType, u8* x, u8* y);//寻找一个图像的边界 

u8 Sport_Diamonds_IS_Can_Down(P_Sport_Diamonds SPort_Diamonds){//图案能否继续向下
 u8 Down_y = 0;//当前图案最下方的点坐标
 u8 Down_x = 0;
	//四次判断找到图像最下方的坐标
	Search_Border(SPort_Diamonds, UP, &Down_x, &Down_y);
	//读取最下方 下一格的点
	if(GM1_Read_Point(Down_x+1, Down_y+1)){//下方有点
		return 0;
	}
	else{//下方没点
		return 1;
	}
	
}	
u8 Sport_Diamonds_IS_Can_Left(P_Sport_Diamonds SPort_Diamonds){//图案能否继续左
	
	
}	
u8 Sport_Diamonds_IS_Can_Right(P_Sport_Diamonds SPort_Diamonds){//图案能否继续右

	
}
//=====================寻找一个图像的边界坐标==================
void Search_Border(P_Sport_Diamonds SPort_Diamonds,u8 BorderType, u8* x, u8* y){
	u8 x_temp = SPort_Diamonds->Site_1.x, y_temp = SPort_Diamonds->Site_1.y;//第一个大方块的标志坐标
	if(BorderType == UP){//寻找下边界
		//与第二个y坐标比较
		if(SPort_Diamonds->Site_2.y > y_temp){
			y_temp = SPort_Diamonds->Site_2.y;
			x_temp = SPort_Diamonds->Site_2.x;
		}
		//与第三个y坐标比较
		if(SPort_Diamonds->Site_3.y > y_temp){
			y_temp = SPort_Diamonds->Site_3.y;
			x_temp = SPort_Diamonds->Site_3.x;
		}		
		//与第四个y坐标比较
		if(SPort_Diamonds->Site_4.y > y_temp){
			y_temp = SPort_Diamonds->Site_4.y;
			x_temp = SPort_Diamonds->Site_4.x;
		}
		//赋值 - 退出
		*x = x_temp;
		*y = y_temp+1;
		return ;
	}
	else if(BorderType == LEFT){//寻找左边界
	
	}
	else if(BorderType == RIGHT){//寻找右边界
	
	}
	else{}
	 

}