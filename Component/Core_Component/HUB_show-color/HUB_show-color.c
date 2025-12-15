#include "sys.h"
#include "HUB_show-color.h"
#include "HUB75.h"


/*
数组名: video_memory
  大小: 256Byte
  功能: 一级缓存、主线程不断的刷新-当前显示的内容都在里面
*/
//显存 
u8 video_memory[32][8] = {0};//一级显存-总屏幕显存
/*
数组名: ScreenColor
  大小: 2K
  功能: 显示的颜色
*/
u8 ScreenColor[32][64] = {0};//屏幕颜色


//*********************************************************
//========================颜色相关=========================
//*********************************************************

/*
	 屏幕颜色初始化-全部指定颜色
*/
void ScreenColor_Init(u8 color){
	u8 count=0, count1=0;
	for(count=0; count<32; count++){
		for(count1=0; count1<64; count1++){
			ScreenColor[count][count1] = color;
		}
	}
}

/*
	清空所有颜色
*/
void ColorDeint(){
	u8 count=0, count1=0;
		for(count=0; count<32; count++){
		for(count1=0; count1<64; count1++){
			ScreenColor[count][count1] = 0xFF;
		}
	}
}

u8 CheckColorIsLegal(u8 color){//判断用户输入的颜色是否合法 -- 内部判断用
		switch(color){
			case RED:
				return 1;
			case GREEN:
				return 1;
			case BLUR:
				return 1;
			case YELLOW:
				return 1;
			case MAGENTA:
				return 1;
			case CYAN:
				return 1;
			case WHITE:
				return 1;
			default: break;
		}
		return 0;
}	
//设置一行的颜色
void SetLineColor(u8 Line, u8 Color){//设置一行的颜色 0~31
	u8 count;
	//判断参数是否合法
	if(Line>63 || !CheckColorIsLegal(Color))	return ;
	for(count=0; count<64; count++)
		ScreenColor[Line][count] = Color;
}	
	
void SetCharLineColor(u8 CharLine, u8 Color){//设置一字符行的颜色 0~3
	u8 count = 0;
	//判断参数是否合法
	if(CharLine>3 || !CheckColorIsLegal(Color))	return ;	
	for(count=0; count<8; count++)
		SetLineColor(CharLine*8+count, Color);
}	
/*
	设置这个点的颜色 根据行数和列数对相应的颜色进行开关 
*/
void SetColor(u8 y, u8 x){
	u8 ColorTemp = ScreenColor[y][x];
	 G1 = B1 = R1 = R2 = G2 = B2 = 0;
	if(y<16){//上面16行
		switch(ColorTemp){
	
		case RED :	 R1=1;   
						break;
		case GREEN:  G1 = 1; 
						break;
		case BLUR:   B1 = 1;
						break;
		case YELLOW: R1 = G1 = 1;  
						break;
		case MAGENTA:R1 = B1 = 1;   
						break;
		case CYAN:   G1 = B1 = 1;
						break;
		case WHITE:  G1 = B1 = R1 = 1;
						break;
		default :    G1 = B1 = R1 = 0;
						break;
		}
	}
	else{//下面16行 
		switch(ColorTemp){
	
		case RED :	 R2=1;   
						break;
		case GREEN:  G2 = 1; 
						break;
		case BLUR:   B2 = 1;
						break;
		case YELLOW: R2 = G2 = 1;  
						break;
		case MAGENTA:R2 = B2 = 1;   
						break;
		case CYAN:   G2 = B2 = 1;
						break;
		case WHITE:  G2 = B2 = R2 = 1;
						break;
		default :    G2 = B2 = R2 = 0;
						break;
		}
	}	
}
//=====================显存相关=============================
	u16 Luminance = 200;//亮度
//清空显存
void video_memoryDeint(){
	u8 count=0, count1=0;
	for(count=0; count<32; count++){
		for(count1=0; count1<8; count1++)
			video_memory[count][count1] = 0x00;
	}
}

//填充所有显存
void video_memory_ALL_Init(){
	u8 count=0, count1=0;
	for(count=0; count<32; count++){
		for(count1=0; count1<8; count1++)
			video_memory[count][count1] = 0xFF;
	}
}
void ClearOneLine(u8 Line){//清除某一行数据	0~31
	u8 count=0;
	//判断参数合法
	if(Line>31) return ;
	for(count=0; count<8; count++)
		video_memory[Line][count] = 0x00;
}
void ClearOneCharLine(u8 CharLine){//清除某一字符行数据 0~3
	u8 count = 0, count1=0;
	//判断参数合法
	if(CharLine > 3) return ;
	for(count1=0; count1<8; count1++){//一行8个字节
		for(count=0; count<8; count++)//一个字符行8行
			video_memory[CharLine*8+count][count1] = 0x00;
	}
}	
//=============设置某个点为某个颜色============

void Set_Point(u8 y, u8 x, u8 color){
	//设置点
				video_memory[y][x/8] |= 0x80>>x%8;		
	//设置颜色
				ScreenColor[y][x] = color;
}
//============清除某个点的颜色和数据=========
void Clear_Point(u8 y, u8 x){
		//设置点
			video_memory[y][x/8] &= ~(0x80>>x%8);		
	//设置颜色
			ScreenColor[y][x] = NOCOLOR;
}
//=================读取一个点是否有数据===============
//读取摸个点是否有数据
u8 Read_Point(u8 y, u8 x){
	if(video_memory[y][x/8] & 0x80>>x%8)
		return 1;
	else
		return 0;
}



