/******************************
	任务驱动的核心命脉
	进行前后端的切换 和 任务的切换
	时间片和任务的添加、选择、执行
******************************/

#include "stdio.h"
#include "Mode_ChangeAndExecute.h"
#include "Clock_Mode_1.h"
#include "Clock_Mode_2.h"
#include "Music_Mode_1.h"
#include "Music_Mode_2.h"
#include "Debug_Mode_One.h"
#include "Debug_Mode_Two.h"
#include "Debug_Mode_3.h"
#include "Game_Mode1.h"

//当前场景和任务
struct CURRENT_TASK_ING{
	u8 Current_Sence;		//第几个场景
	u8 Current_TaskIng;	//第几个任务
	P_Task_Format Current_Struct;	//当前任务结构体
}Current_Task_ing;


//-- 一个任务16字节
//=====================各个场景任务 ===========================

volatile Task_Format Sence_0[] = {//场景0
	{
		5, Clock_1_Init, ClockMode_1_Task, ClockMode_1_Exit
	},
	{
		4, Clock_2_Init, ClockMode_2_Task, ClockMode_2_Exit
	},
};
volatile Task_Format Sence_1[] = {//场景1
	{
		5, Music_Mode1_Init, Music_Mode1_Task, Music_Mode1_Exit
	},
	{
		1, Music_Mode2_Init, Music_Mode2_Task, Music_Mode2_Exit
	}
};
volatile Task_Format Sence_3[] = {//场景3
	{
		1, Debug_Mode1_Init, Debug_Mode1_Task, Debug_Mode1_Exit
	},
	
	{
		1,Debug_Mode2_Init, Debug_Mode2_Task, Debug_Mode2_Exit	
	},
	{
		255,Debug_3_Init, Debug_3_Task, Debug_3_Exit	
	},
};
volatile Task_Format Sence_4[] = {//场景四
	{
		3, Game_Mode1_Init, Game_Mode1_Task, Game_Mode1_Exit
	},
};

//==================================================
//==================================================
volatile Task_Format Sence_End[] = {	
	{
		1, Music_Mode2_Init, Music_Mode2_Task, Music_Mode2_Exit
	}	
};
//=======================场景列表=====================
//  --  一个场景4个字节
P_Task_Format Sence_List[] = {
	     Sence_0, Sence_1, Sence_3,Sence_4, Sence_End
};

//	场景数量 : sizeof(Sence_List)/4 - 1
//	第n个场景的模式数量	((u8)Sence_List[n+1]-(u8)Sence_List[n])/16 


//场景模式初始化 -- 开机时使用
void SenceAndTask_Deinit(){
	//载入场景模式
		Current_Task_ing.Current_Sence = 0;
		Current_Task_ing.Current_TaskIng = 0;
		Current_Task_ing.Current_Struct = &Sence_List[0][0];	
	//初始化模式
		Current_Task_ing.Current_Struct->Task_Init();
}
	
/***************************************
由于当前场景和任务 切换到 下一个场景和任务
****************************************/
void Set_Sence_And_Task(u8 Sence, u8 Task){
	//判断要设定的场景和任务是否合法
	if(Sence>sizeof(Sence_List)/4-2 || Task>((u32)Sence_List[(Current_Task_ing.Current_Sence)+1]-(u32)Sence_List[Current_Task_ing.Current_Sence])/16-1)
//			return ;
	//结束当前任务
	Current_Task_ing.Current_Struct->Task_Exit();
	//刷新当前任务管理器
	Current_Task_ing.Current_Sence = Sence;
	Current_Task_ing.Current_TaskIng = Task;
	Current_Task_ing.Current_Struct = &Sence_List[Sence][Task];
	//初始化当前任务
	Current_Task_ing.Current_Struct->Task_Init();
}

void TIM3_Int_Init(u16 arr,u16 psc);

//	场景数量 : sizeof(Sence_List)/4 - 1
//	第n个场景的模式数量	((u8)Sence_List[n+1]-(u8)Sence_List[n])/16 

//切换场景
/*	通过按键一切换场景	*/
void Change_Sence(){
	
	printf("Sence SUM:%d Current Sence:%d \r\n Sence-Mode-Sum:%d Current Mode:%d\r\n--------------\r\n",sizeof(Sence_List)/4-2,
		Current_Task_ing.Current_Sence,
	((u32)Sence_List[(Current_Task_ing.Current_Sence)+1]-(u32)Sence_List[Current_Task_ing.Current_Sence])/16,
	Current_Task_ing.Current_TaskIng);
	
	
	//检测当前场景是否时最后一个
	if(Current_Task_ing.Current_Sence == sizeof(Sence_List)/4-2){
		Set_Sence_And_Task(0,0);
	}else{//切换下一个场景
		Set_Sence_And_Task(++Current_Task_ing.Current_Sence,0);
	}
//	printf("Now Task:%x\r\n", (u32)Current_Task_ing.Current_Struct->Task);
}
//切换模式
/*	通过按键二切换当前场景下的模式	*/
void Change_Mode(){
//	printf("Pre Task:%x\r\n", (u32)Current_Task_ing.Current_Struct->Task);
	//检测是否时当前场景下的最后一个模式
	if(Current_Task_ing.Current_TaskIng == ((u32)Sence_List[(Current_Task_ing.Current_Sence)+1]-(u32)Sence_List[Current_Task_ing.Current_Sence])/16 - 1){
		Set_Sence_And_Task(Current_Task_ing.Current_Sence,0);
	}else{//切换下一个模式
			Set_Sence_And_Task(Current_Task_ing.Current_Sence, ++Current_Task_ing.Current_TaskIng);
	}
//	printf("Now Task:%x\r\n", (u32)Current_Task_ing.Current_Struct->Task);
}
	
//任务驱动器初始化
void Task_Drive_Init(){
		TIM3_Int_Init(99,7199);//每10ms进行一次任务调度  -  每秒进入100次
}

u8 TIME3_Count = 0;
//----------------定时器计数-------------
void TIM3_IRQHandler(void)   //TIM3中断
{

	if (TIM_GetITStatus(TIM3, TIM_IT_Update) != RESET)  //检查TIM3更新中断发生与否
	{

			TIME3_Count++;
			
			
				TIM_ClearITPendingBit(TIM3, TIM_IT_Update);  //清除TIMx更新中断标志 
	}
}

//任务执行器 
void Task_Execute(){
				if(TIME3_Count>=Current_Task_ing.Current_Struct->Task_Time_Count){//当前任务时间片
					//进入后台前关闭最后一行 防止频闪
					CloseOneLine(31);
					Current_Task_ing.Current_Struct->Task();//当前任务后台
					TIME3_Count = 0;
			}
}


//任务切换器
void Task_Change(){

}
//================内部代码=================
/*
	总任务调度器  使用定时器三 
*/
//通用定时器3中断初始化
//这里时钟选择为APB1的2倍，而APB1为36M
//arr：自动重装值。
//psc：时钟预分频数
//这里使用的是定时器3!
//---------------------------定时器初始化------------------------------
void TIM3_Int_Init(u16 arr,u16 psc)
{
  TIM_TimeBaseInitTypeDef  TIM_TimeBaseStructure;
	NVIC_InitTypeDef NVIC_InitStructure;

	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM3, ENABLE); //时钟使能
	
	//定时器TIM3初始化
	TIM_TimeBaseStructure.TIM_Period = arr; //设置在下一个更新事件装入活动的自动重装载寄存器周期的值	
	TIM_TimeBaseStructure.TIM_Prescaler = psc; //设置用来作为TIMx时钟频率除数的预分频值
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1; //设置时钟分割:TDTS = Tck_tim
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;  //TIM向上计数模式
	TIM_TimeBaseInit(TIM3, &TIM_TimeBaseStructure); //根据指定的参数初始化TIMx的时间基数单位
	
	TIM_ITConfig(TIM3,TIM_IT_Update,ENABLE); 	//使能指定的TIM3中断,允许更新中断

	//中断优先级NVIC设置
	NVIC_InitStructure.NVIC_IRQChannel = TIM3_IRQn;  //TIM3中断
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;  //先占优先级0级
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;  //从优先级3级
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; //IRQ通道被使能
	NVIC_Init(&NVIC_InitStructure);  //初始化NVIC寄存器

	TIM_Cmd(TIM3, ENABLE);  //使能TIMx					 
}

	
