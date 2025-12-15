#include "croll_ch.h"
#include "sys.h"
#include "ASCII_68_Show.h"
#include "HUB_show-color.h"

//清空一级滚动显存
void DeInitOnceVideo(){
	u8 count=0, count1=0;
	for(count=0; count<7; count++)
		for(count1=0; count1<8; count1++)
				video_memory[count+24][count1] = 0x00;
}
//u8 video_memory[32][8]
/*
功能;对显存指定的一行移动一位
line：指定一行
direct:移动的方向
supple:移位后的空缺填充位置
*/
void MoveCh(u8 line, u8 direct, u8 supple){
	u8 count=0;
	if(direct == RIGHT){//右移
		
	for(count=7; count>0; count--){//对第1~7字节移位操作
		video_memory[line][count]>>=1;
		video_memory[line][count] |= video_memory[line][count-1]&0x01 ? 0x80:0x00;
	}
	//对0字节移位操作
		video_memory[line][0]>>=1;
		video_memory[line][0] |= supple==ONE ? 0x80:0x00;
	}
	else if(direct == LEFT){//左移
	//对0~6字节移位操作
		for(count=0; count<7; count++){
		video_memory[line][count]<<=1;
		video_memory[line][count] |= video_memory[line][count+1]&0x80 ? 0x01:0x00;		
		}
	//对7字节操作
		video_memory[line][7]<<=1;
		video_memory[line][7] |= supple==ONE ? 0x01:0x00;
	}
	else{}
}
/*
	在MoveCh(u8, u8, u8)的基础上循环移位
*/
void MoveCyclic(u8 line, u8 direct){//显存循环播放
	if(direct == RIGHT)
		MoveCh(line, direct, (video_memory[line][7]<<7==0x80)? ONE:ZERO);
	else
		MoveCh(line, direct, (video_memory[line][0]>>7==0x01)? ONE:ZERO);
}
/**************************************
	在内存中建立虚拟显存27*7字节、
	在内存中移位后载入到显存。
**************************************/
u8 Second_Croll_Video[7][27];//虚拟显存
//将滚动的二级显存初始化-清空
void DeInitSecondCrollVideo(){
	u8 count=0,count1=0;
	for(count=0; count<7; count++){
		for(count1=0; count1<27; count1++)
			Second_Croll_Video[count][count1]=0x00;
	}
}

/*
	往虚拟显存中写字符 ,只在屏幕的最下面滚动不用指定行数
	x ：0~184
*/
void Write_Virtual_Video(u8 x,u8 ch){
	u8 count=0;
	u8 start_byte = x/8;//第几个字节   
	u8 start_Bit  = x%8;//第几位     0~3是在一个字节显示  4~7是在两个字节显示
	u8 ch_temp_one=0, ch_temp_two=0;
	if(x>215)return;
	
	if(start_Bit<4){//在一个字节中显示
		for(count=0; count<7; count++){
			ch_temp_one = ASCII_5_7[ch][count]>>start_Bit;
			Second_Croll_Video[count][start_byte] |= ch_temp_one;
		}
	}
	else{//在两个字节中显示
		for(count=0; count<7; count++){
			ch_temp_one = ASCII_5_7[ch][count]>>start_Bit;
			ch_temp_two = ASCII_5_7[ch][count]<<(8-start_Bit);
			Second_Croll_Video[count][start_byte] |= ch_temp_one;
			Second_Croll_Video[count][start_byte+1] |= ch_temp_two;
		}			
	}
}
//将二级显存移位并载入一级显存显示

void SecondVideo_CrollAndInsert_OnceVideo(u8 direct){
//移位
	u8 count=0, line=0, Temp_Ch_One=0, Temp_Ch_23=0;
 for(line=0; line<7; line++){//一共七行
	if(direct == RIGHT){//右移
		Temp_Ch_23 = Second_Croll_Video[line][23];
	for(count=26; count>0; count--){//对第26~1字节移位操作
		Second_Croll_Video[line][count] >>= 1;
		Second_Croll_Video[line][count]  |= Second_Croll_Video[line][count-1]&0x01 ? 0x80:0x00;
			}
	//对0字节移位操作
		Second_Croll_Video[line][0] >>= 1;
		Second_Croll_Video[line][0] |= Temp_Ch_23<<7;
		}
	else if(direct == LEFT){//左移
		Temp_Ch_One = Second_Croll_Video[line][0];
	//对0~26字节移位操作
		for(count=0; count<26; count++){
		Second_Croll_Video[line][count] <<= 1;
		Second_Croll_Video[line][count] |= Second_Croll_Video[line][count+1]&0x80 ? 0x01:0x00;		
		}
	//对26字节操作
		Second_Croll_Video[line][26]<<=1;
		Second_Croll_Video[line][26] |= Temp_Ch_One>>7;
		}
	else{}	
	}
//清空一级显存
DeInitOnceVideo();
//将二级显存载入一级显存
for(line=0; line<7; line++){
	for(count=0;count<8; count++)
		video_memory[line+24][count]=Second_Croll_Video[line][count];
	}
}

//-----------滚动部分颜色设置---------
void Croll_All_Color_Set(u8 color){
	u8 count=0, count1=0;
		for(count=0;count<7; count++)
			for(count1=0; count1<64; count1++)
			ScreenColor[count+24][count1] = color;
}
