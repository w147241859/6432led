#include "Debug_Mode_3.h"
#include "HUB_show-color.h"

void Debug_3_Init(){//时钟模式二初始化
	 video_memoryDeint();//清空显存
	 ColorDeint();//清空颜色
//	Luminance = 1;
	
	ScreenColor_Init(WHITE);
	video_memory_ALL_Init();
}

void Debug_3_Task(){//时钟模式2任务
	static u8 count=0;
	
	switch(count){
		case 0:	ScreenColor_Init(RED);
				break;
		case 1:	ScreenColor_Init(GREEN);
				 break;
		case 2:	ScreenColor_Init(BLUR);
					break;
		case 3:	ScreenColor_Init(YELLOW);
					break;
		case 4:	ScreenColor_Init(MAGENTA);
					break;
		case 5:	ScreenColor_Init(CYAN);
				break;
		case 6:	ScreenColor_Init(WHITE);
				break;
		default: break;
	}
	
	if(++count == 7)
			count = 0;
}

void Debug_3_Exit(){//退出时钟模式二

}
