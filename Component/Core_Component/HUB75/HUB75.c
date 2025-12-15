#include "HUB75.h"
#include "delay.h"
#include "Mode_ChangeAndExecute.h"
#include "HUB_show-color.h"

void SetAddress(u8 addr);//设置地址
void Close(){
	R1=R2=G1=G2=B1=B2=0;
}
//将二级时钟显存载入一级显存
void TwoVideoToOneVideo(){
	u8 count = 0, count1=0;
	u8 addr = 8; 

	//二级显存移到一级显存
			for(count=0; count<8; count++){
				for(count1=0; count1<16; count1++){
					video_memory[count1+addr][count] = showBuf[count][count1];
				}
			}
	//一级显存移位

			for(count=0; count<16; count++){
				//第五个
				video_memory[count+addr][5] |= video_memory[count+addr][6]>>3;
				video_memory[count+addr][6] = video_memory[count+addr][6]<<5;
				//第六个
				video_memory[count+addr][6] |= video_memory[count+addr][7]>>3;
				video_memory[count+addr][7] = video_memory[count+addr][7]<<5;
				//第二个
				video_memory[count+addr][2] |= video_memory[count+addr][1]<<3;
				video_memory[count+addr][1] = video_memory[count+addr][1]>>5;
				//第一个
				video_memory[count+addr][1] |= video_memory[count+addr][0]<<3;
				video_memory[count+addr][0] = video_memory[count+addr][0]>>5;
			}	
}
/*
	2022 3 25
*/
//IO口初始化
void HUB75_Init(){

	u8 count1=0;
	/*
			clock -> PA4
			EN 		-> PA5
			LAT 	-> PA6
	
			A-> PA7
			B->	PB0
			C->	PB1
			D->	PA11
	
			r1-> PA12
			b1-> PB12
			c1-> PB13
	
			r2-> PB14
			b2-> PB15
			c2-> PA8
	*/
 
 GPIO_InitTypeDef  GPIO_InitStructure;
 	
 RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_GPIOB|RCC_APB2Periph_AFIO, ENABLE);	 //使能PA,PC端口时钟
	
	GPIO_PinRemapConfig(GPIO_Remap_SWJ_JTAGDisable, ENABLE);
	
 GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4|GPIO_Pin_5|GPIO_Pin_6|GPIO_Pin_7|GPIO_Pin_8|GPIO_Pin_11|GPIO_Pin_12;
 GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP; 		 //推挽输出
 GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;		 //IO口速度为50MHz
 GPIO_Init(GPIOA, &GPIO_InitStructure);					 //根据设定参数初始化GPIOB.5

 GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0|GPIO_Pin_1|GPIO_Pin_12|GPIO_Pin_13|GPIO_Pin_14|GPIO_Pin_15;
 GPIO_Init(GPIOB, &GPIO_InitStructure);	  				 //推挽输出 ，IO口速度为50MHz

	LAT = 0;//关闭锁存
	
	 //----------将初始化时间载入二级显存显存------------
			for(count1=0; count1<16; count1++){
				showBuf[0][count1] = showNum[Time_buf[0]][count1];
				showBuf[1][count1] = showNum[Time_buf[1]][count1];
				showBuf[3][count1] = showNum[Time_buf[2]][count1];
				showBuf[4][count1] = showNum[Time_buf[3]][count1];
				showBuf[6][count1] = showNum[Time_buf[4]][count1];
				showBuf[7][count1] = showNum[Time_buf[5]][count1];
			}
			//将二级显存载入一级显存
			TwoVideoToOneVideo();	

}

/*
功能:显示--刷新一次主显存
参数:每一行的延时---会影响亮度
		参数越小亮度越小 1-250
*/
void HUB75_Show(u16 My_delay_us){
	
	u8 count=0, count1=0, count2=0,temp_buf=0;
	 u8 show_rgb = 0;
	
	//检测延时是否合法
	if(My_delay_us<0 || My_delay_us>250)
			return ;
	
		for(count=0; count<16; count++){//上16行
			
		LAT = 0;		//关闭锁存
		EN  = 1;			//关闭显示器	
	  clock = 0;			
		SetAddress(count);

	for(count2=0; count2<8; count2++){//每一行八个字节
		temp_buf = video_memory[count][count2];
	
		for(count1 = 0; count1<8; count1++){//每个字节八位
			if((temp_buf<<count1) & 0x80){
				//解析这个点的颜色
				SetColor(count, count2*8 + count1);
			}
			else{
				Close();
			}
			
			clock = 1;
			clock = 0;
	
			}
		}
		LAT = 1;
		LAT = 0;//载入锁存
		EN = 0;//显	
			
		delay_us(My_delay_us);
		}
//下16行

		for(count=0; count<16; count++){
			
		LAT = 0;		//关闭锁存
		EN = 1;			//关闭显示器	
	  clock = 0;			
		SetAddress(count);
			
	for(count2=0; count2<8; count2++){
		temp_buf = video_memory[count+16][count2];
	
		for(count1 = 0; count1<8; count1++){
			if((temp_buf<<count1) & 0x80){
				SetColor(count+16, count2*8 + count1);
			}
			else{
				Close();
			}
			clock = 1;
			clock = 0;
			}
		}
		LAT = 1;
		LAT = 0;//载入锁存
		EN = 0;//显
		
		delay_us(My_delay_us);
		}			
}
//------------关闭某一行（进入任务前关闭最后一行显示防止频闪）-----------
void CloseOneLine(u8 line){
		u8 count = 0;
		SetAddress(line);
		LAT = 0;		//关闭锁存
		EN  = 1;			//关闭显示器	
	  clock = 0;			
			
	 for(count = 0; count<64; count++){
	 		Close();
			clock = 1;
			clock = 0;	 
	 }
			
		LAT = 1;
		LAT = 0;//载入锁存
		EN = 0;//显		

}
 //------改变地址------
 void SetAddress(u8 addr){
 
	switch(addr){
		case 0:
			 A_Address =0;
       B_Address =0;
       C_Address =0;
		   D_Address =0;
			break;
		case 1:
			 A_Address =1;
       B_Address =0;
       C_Address =0;
		   D_Address =0;
			break;
		case 2:
			 A_Address =0;
       B_Address =1;
       C_Address =0;
		   D_Address =0;
			break;
		case 3:
			 A_Address =1;
       B_Address =1;
       C_Address =0;
		   D_Address =0;
			break;
		case 4:
			 A_Address =0;
       B_Address =0;
       C_Address =1;
		   D_Address =0;
			break;
		case 5:
			 A_Address =1;
       B_Address =0;
       C_Address =1;
		   D_Address =0;
			break;
		case 6:
			 A_Address =0;
       B_Address =1;
       C_Address =1;
		   D_Address =0;
			break;
		case 7:
			 A_Address =1;
       B_Address =1;
       C_Address =1;
		   D_Address =0;
			break;
		case 8:
			 A_Address =0;
       B_Address =0;
       C_Address =0;
		   D_Address =1;
			break;
		case 9:
		 	 A_Address =1;
       B_Address =0;
       C_Address =0;
		   D_Address =1;
			break;
		case 10:
			 A_Address =0;
       B_Address =1;
       C_Address =0;
		   D_Address =1;
			break;
		case 11:
			 A_Address =1;
       B_Address =1;
       C_Address =0;
		   D_Address =1;
			break;
		case 12:
			 A_Address =0;
       B_Address =0;
       C_Address =1;
		   D_Address =1;
			break;
		case 13:
			 A_Address =1;
       B_Address =0;
       C_Address =1;
		   D_Address =1;
			break;
		case 14:
			 A_Address =0;
       B_Address =1;
       C_Address =1;
		   D_Address =1;
			break;
		case 15:
			 A_Address =1;
       B_Address =1;
       C_Address =1;
		   D_Address =1;
			break;
		
		default:
			break;
	
	}
 }