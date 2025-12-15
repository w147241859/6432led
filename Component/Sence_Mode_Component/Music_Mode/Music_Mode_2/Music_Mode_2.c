#include "Music_Mode_2.h"
#include "sys.h"
#include "HUB_show-color.h"
#include "Mode_ChangeAndExecute.h"
#include "FFT.h"
#include "TimeAdcDma.h"
Music_Mode2_Struct MusicMode2_Structure[16];//音乐模式二管理结构体

//16根柱子的颜色
u8 MusicMode2PillorColor[16] = {
	RED, GREEN, CYAN, YELLOW, 
	MAGENTA, CYAN, RED, GREEN,
	MAGENTA, YELLOW, MAGENTA, CYAN,
	RED, GREEN, CYAN, YELLOW,
};

//设置结构体
void SetMusicMode2_Structure(u8 count,
														 u8 bigHeight,u8 bigColor,
														 u8 smallHeight,u8 smallColor);
//解算到显存
void resolvMusicMode2_Structure(u8 count, Music_Mode2_Struct MM2struct);
//局部更新显示 
void PartUpdate(u8 count,u8 size,u8 operate);
//设置柱状图目标高度
void SetTargetHeight(u8 count, u8 targetHeight);
//设置柱子的颜色


//设置16根柱子的颜色
void Set_Music_Mode2_pillorColor(){
	u8 count = 0;
	for(count=0; count<16; count++)
		SetMusicMode2_Structure(count, 15,MusicMode2PillorColor[count],5,BLUR);		
}

//音乐模式二初始化
void Music_Mode2_Init(){
	u8 count=0, count1=0;
	//每秒5次更新频谱,每次30次更新动画=每秒150次进入中断

//		TimeAdcDma_Init();//初始化TIME2 ADCch1 DMA1ch1

	//设置颜色
	ColorDeint();
	video_memoryDeint();
	Set_Music_Mode2_pillorColor();//设置柱子颜色
		//初始化目标高度
	for(count=0; count<16; count++){
		MusicMode2_Structure[count].bigPillar_heitht_target = 0x02;
		}
	                                         
	for(count=0; count<16; count++)//载入显存
	resolvMusicMode2_Structure(count, MusicMode2_Structure[count]);
	
}
//音乐模式二退出
void Music_Mode2_Exit(){


}
//音乐模式二任务
void Music_Mode2_Task(){
	static u8 TimeCount=0;
	u8 count=0;
	u8 TempTTF[16] = {0};
	TimeCount++;//每进入一次中断、事件计数器+1
	
	//每次大柱状图改变动画 - 1.静止 2.上移 3.下移
	//当大柱状图在上升过程中与小柱状图相邻、带动小柱状图上移
	for(count=0; count<16; count++){
		if(MusicMode2_Structure[count].bigPillar_height ==\
			 MusicMode2_Structure[count].bigPillar_heitht_target){//目前与目标相同

			 }
	  else if(MusicMode2_Structure[count].bigPillar_height<MusicMode2_Structure[count].bigPillar_heitht_target){//下降
				PartUpdate(count, BIG_SIZE, OPERATE_LOWER);
		}
		else if(MusicMode2_Structure[count].bigPillar_height>(MusicMode2_Structure[count].bigPillar_heitht_target)){//上升
				
			if(MusicMode2_Structure[count].bigPillar_height == (MusicMode2_Structure[count].smallPillar_height)+2){//顶到了小柱状图
				PartUpdate(count, SMALL_SIZE, OPERATE_RISE);
			}
			PartUpdate(count, BIG_SIZE, OPERATE_RISE);	
		}
		else{}
		
	}

	
	//每5次小柱状图改变动画 静止或者下移动
	if(TimeCount == 5){
		for(count=0; count<16; count++){
		//保持静止
		if(MusicMode2_Structure[count].bigPillar_height==MusicMode2_Structure[count].smallPillar_height+2){
		}
		else{
		//下降
				PartUpdate(count, SMALL_SIZE, OPERATE_LOWER);		
			}
		}
	}
	
	//每30次更新频谱
	if(TimeCount == 30){
		TimeCount = 0;
		
//---------提取FFT的16个数据0~29高度-------------		
	for(count=0; count<16; count++){
		TempTTF[count] = lBufMagArray[count*4]/3;
		if(TempTTF[count]>29) TempTTF[count] = 29;
	}
	TempTTF[0] = lBufMagArray[2]/3>29 ? 29:lBufMagArray[2]/3;
	//转换成正常显示的数据 2~30  
	// 0->31、1->30...28->3 29->2
	for(count=0; count<16; count++)
		TempTTF[count] = 31 - TempTTF[count];
//----------------------------------------------
		for(count=0; count<16; count++){
			MusicMode2_Structure[count].bigPillar_heitht_target = TempTTF[count];
		}
			TIM_Cmd(TIM2, ENABLE);
		}
	}

//=====================================
//---------------MusicMode2_Structure---------------------
//设置结构体
void SetMusicMode2_Structure(u8 count,
														 u8 bigHeight,u8 bigColor,
														 u8 smallHeight,u8 smallColor){
	MusicMode2_Structure[count].bigPillar_height=bigHeight;
	MusicMode2_Structure[count].smallPillar_height=	smallHeight;
  MusicMode2_Structure[count].bigPillar_color=bigColor;
	MusicMode2_Structure[count].smallPillar_color=smallColor;
}
//解算到显存
void resolvMusicMode2_Structure(u8 count, Music_Mode2_Struct MM2struct){
	u8 count1=0,count2=0;
	//解算到显存
	for(count1=MM2struct.bigPillar_height; count1<32; count1++)//大柱子
		video_memory[count1][count/2] |= count%2==0? 0xE0 : 0x0E;
	//小柱子
		video_memory[MM2struct.smallPillar_height][count/2] |= count%2==0? 0xE0 : 0x0E;
		video_memory[MM2struct.smallPillar_height+1][count/2] |= count%2==0? 0xE0 : 0x0E;
	
	//解算颜色
	for(count1=MM2struct.bigPillar_height; count1<32; count1++){//大柱子
		for(count2=0; count2<3; count2++)
			ScreenColor[count1][count*4+count2] = MM2struct.bigPillar_color;
	}
	for(count2=0; count2<3; count2++){//小柱子
		ScreenColor[MM2struct.smallPillar_height][count*4+count2] = MM2struct.smallPillar_color;
		ScreenColor[MM2struct.smallPillar_height+1][count*4+count2] = MM2struct.smallPillar_color;
	}
}
//--------------------------局部更新显存-----------------------------
/*
	count 第几个柱子
	size  大柱子、小柱子
	operate 增高、降低
	*更改显存和控制结构体
*/
void PartUpdate(u8 count,u8 size,u8 operate){
	u8 count1=0;
	if(size == BIG_SIZE){//大柱子
		if(operate == OPERATE_RISE){//升大柱子
		 (MusicMode2_Structure[count].bigPillar_height)--;
			//改变显存
			video_memory[MusicMode2_Structure[count].bigPillar_height][count/2] |= count%2==0? 0xE0 : 0x0E;
			//改变颜色
			for(count1=0; count1<3; count1++)
				ScreenColor[MusicMode2_Structure[count].bigPillar_height][count*4+count1]=MusicMode2_Structure[count].bigPillar_color; 
		}
		else if(operate == OPERATE_LOWER){//降大柱子
			//改变显存

			video_memory[MusicMode2_Structure[count].bigPillar_height][count/2] &= count%2==0? 0x0F : 0xF0;

			//改变颜色
			for(count1=0; count1<3; count1++)
			ScreenColor[MusicMode2_Structure[count].bigPillar_height][count*4+count1]=0xFF; 
		 (MusicMode2_Structure[count].bigPillar_height)++;
		}
		else{}
	}
	else if(size == SMALL_SIZE){//小柱子
		if(operate == OPERATE_RISE){//升小柱子
			
		(MusicMode2_Structure[count].smallPillar_height)--;
		//改变显存
		video_memory[MusicMode2_Structure[count].smallPillar_height][count/2] |= count%2==0? 0xE0 : 0x0E;//开启新的
		video_memory[MusicMode2_Structure[count].smallPillar_height+2][count/2] &= count%2==0? 0x0F : 0xF0;//关闭旧的
		//改变颜色
			for(count1=0; count1<3; count1++){
				ScreenColor[MusicMode2_Structure[count].smallPillar_height][count*4+count1]=MusicMode2_Structure[count].smallPillar_color; 
				ScreenColor[MusicMode2_Structure[count].smallPillar_height+2][count*4+count1]=0xFF; 
			}
		}
		else if(operate == OPERATE_LOWER){//降小柱子
		//改变显存
			video_memory[MusicMode2_Structure[count].smallPillar_height][count/2] &= count%2==0? 0x0F : 0xF0;//关闭旧的
			video_memory[MusicMode2_Structure[count].smallPillar_height+2][count/2] |= count%2==0? 0xE0 : 0x0E;//开启新的
		//改变颜色
		for(count1=0; count1<3; count1++){
			ScreenColor[MusicMode2_Structure[count].smallPillar_height][count*4+count1]= 0xFF;
			ScreenColor[MusicMode2_Structure[count].smallPillar_height+2][count*4+count1]=MusicMode2_Structure[count].smallPillar_color;
			}		
			(MusicMode2_Structure[count].smallPillar_height)++;
	}
		else{}
			
	}	
	else{}
}
//--------------------------------------------------------
//----------------设置柱状图目标高度---------------------
void SetTargetHeight(u8 count, u8 targetHeight){
///////////	u8 count1=0;
	MusicMode2_Structure[count].bigPillar_heitht_target = targetHeight;
}
//------------------------------------------------------
