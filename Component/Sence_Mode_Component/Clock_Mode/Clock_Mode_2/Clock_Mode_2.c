#include "Clock_Mode_2.h"
#include "HUB_show-color.h"
#include "hanzi.h"
#include "Clock_Mode_1.h"

void updateLitterTime();

void Clock_2_Init(){//时钟模式二初始化
	 video_memoryDeint();//清空显存
	 ColorDeint();//清空颜色

	ScreenColor_Init(BLUR);//初始化颜色
	UpdateDate();//载入日期

	CrollChineseInit();//滚动初始化	
}	
	
void ClockMode_2_Task(){//时钟模式2任务
static u8 count = 0;
	//检测时间变化-时间改变:改变时间
	updateLitterTime();
	//检测和更新日期
				if(date_pre != TimeData.day){//更新日期
					UpdateDate();
				}
				if(1){
				CrollCirChinese(76);//最后一个字的索引
			//	CrollColorChinese();
					count=0;
				}	
}

void ClockMode_2_Exit(){//退出时钟模式二

}

//=======================================
//更新小字符的日期
void updateLitterTime(){
	u8 count=0;
		if(DS1302_GetTime()){//检测时间、把新时间存入缓冲区
		  Time_now[5] = TimeData.second%10;
		  Time_now[4] = TimeData.second/10;	
		  Time_now[3] = TimeData.minute%10;
		  Time_now[2] = TimeData.minute/10;
		  Time_now[1] = TimeData.hour%10;
		  Time_now[0] = TimeData.hour/10;
			//---------------------------
			ClearOneCharLine(1);
		
			Show_6_8( 0*6,1,Time_now[0]+'0'-' ');
			Show_6_8( 1*6,1,Time_now[1]+'0'-' ');
			Show_6_8( 2*6,1,':'-' ');
			          
			Show_6_8( 3*6,1,Time_now[2]+'0'-' ');
			Show_6_8( 4*6,1,Time_now[3]+'0'-' ');
			Show_6_8( 5*6,1,':'-' ');
			          
			Show_6_8( 6*6,1,Time_now[4]+'0'-' ');
			Show_6_8( 7*6,1,Time_now[5]+'0'-' ');

		}
	}
