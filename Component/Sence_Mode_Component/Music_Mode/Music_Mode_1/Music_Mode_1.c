#include "Music_Mode_1.h"
#include "sys.h"
#include "HUB_show-color.h"
#include "Mode_ChangeAndExecute.h"
#include "TimeAdcDma.h"
#include "FFT.h"
u8  show_pillar[64] = {0};//64个柱子

void Show_Pillar();//展示柱子
void AnalyPillar(u8 count, u8 height);//解析柱子
//初始化音乐模式1
/*

*/
void Music_Mode1_Init(){

//			TIM3_Int_Init(799,7199);//每80ms进入一次任务调度
			TimeAdcDma_Init();//初始化TIME2 ADCch1 DMA1ch1
			ScreenColor_Init(BLUR);
	
}

//音乐模式1任务
/*

*/
void Music_Mode1_Task(){

	u8 count=0;
			//显示FFT
		for(count=0; count<64; count++)
			show_pillar[count] = lBufMagArray[count*2]/3;
			show_pillar[0] = lBufMagArray[1]/3;
			Show_Pillar();
		//开启定时器2驱动ADC
			TIM_Cmd(TIM2, ENABLE);

}
void Show_Pillar(){//展示柱子
	u8 count1 = 0, count2=0;
	//清空显存
	for(count1=0; count1<32; count1++){
		for(count2=0; count2<8; count2++)
			video_memory[count1][count2] = 0;
	}

	//将每个柱子解析到显存上
	for(count1=0; count1<64; count1++){
		AnalyPillar(count1, show_pillar[count1]);
	}
}

//从左往右第几个柱子count 高度height
void AnalyPillar(u8 count, u8 height){
	u8 byte=count/8,Bit=count%8;//柱子在第几个字节，在第几位
		u8 count1=0, count2=0;
	if(height>32)	height=32;
//	height0->31行  height31->满格到0行

	for(count1=0; count1<height; count1++){//从第31行开始填充
		video_memory[31-count1][byte] |= 0x01<<(7-Bit);
	}
}
//音乐模式1退出
void Music_Mode1_Exit(){

}