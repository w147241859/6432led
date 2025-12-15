#ifndef _MCAE_H_
#define _MCAE_H_
#include "sys.h"




/****************行为树*****************/
	//单个任务格式
	typedef struct TASK_FORMAT{
		u8 Task_Time_Count;			 //时间片计数器限制
		void (*Task_Init)();		 //任务初始化
		void (*Task)();					 //任务
		void (*Task_Exit)();		 //任务退出结算
		
	}Task_Format, *P_Task_Format;


extern u8 Time_buf[6];//当前时间 



//=====================任务驱动器====================
//任务驱动器初始化
/*
  	一个定时器作为时间片基准
*/
void Task_Drive_Init();


//任务执行器 
/*
		任务调度器 根据当前模式选择要执行的任务
*/
void Task_Execute();

//==========任务场景切换===========
//设置当前场景和任务
void Set_Sence_And_Task(u8 Sence, u8 Task);
//场景模式初始化 -- 开机时使用
void SenceAndTask_Deinit();
/*	通过按键一切换场景	*/
void Change_Sence();
/*	通过按键二切换当前场景下的模式	*/
void Change_Mode();
#endif


