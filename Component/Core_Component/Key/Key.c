#include "key.h"
#include "sys.h"
#include "usart.h"
#include "Mode_ChangeAndExecute.h"
#include "HUB_show-color.h"
//初始化按键中断 
/*
	key1 -> PC13
	key2 -> PC14
	key3 -> PC15
*/
void Key_Init(){
		GPIO_InitTypeDef GPIO_InitStructure;//GPIO
		EXTI_InitTypeDef EXTI_InitStructure;//中断线
		NVIC_InitTypeDef NVIC_InitStructure;//内核中断
		TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;//定时器	
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);
//GPIO为上拉输入
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU;
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_14|GPIO_Pin_13|GPIO_Pin_15;
	GPIO_Init(GPIOC, &GPIO_InitStructure);
//下降沿产生中断
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_AFIO, ENABLE);
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOC, GPIO_PinSource13);//中断线映射关系
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOC, GPIO_PinSource14);//中断线映射关系
	GPIO_EXTILineConfig(GPIO_PortSourceGPIOC, GPIO_PinSource15);//中断线映射关系
	
	EXTI_InitStructure.EXTI_Line = EXTI_Line14;
	EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
	EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Falling;
	EXTI_InitStructure.EXTI_LineCmd = ENABLE;
	EXTI_Init(&EXTI_InitStructure);
	EXTI_InitStructure.EXTI_Line = EXTI_Line13;
	EXTI_Init(&EXTI_InitStructure);
	EXTI_InitStructure.EXTI_Line = EXTI_Line15;
	EXTI_Init(&EXTI_InitStructure);
	
	NVIC_InitStructure.NVIC_IRQChannel = EXTI15_10_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;
	NVIC_Init(&NVIC_InitStructure);
	
//定时器1初始化
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_TIM1, ENABLE);
	TIM_TimeBaseStructure.TIM_Period = 1999;//20ms
	TIM_TimeBaseStructure.TIM_CounterMode= TIM_CounterMode_Up;
	TIM_TimeBaseStructure.TIM_Prescaler = 7199;//时钟分频 100us一个计时
	TIM_TimeBaseStructure.TIM_ClockDivision= TIM_CKD_DIV1;;
	TIM_TimeBaseInit(TIM1, &TIM_TimeBaseStructure);	
	
	TIM_ITConfig(TIM1,TIM_IT_Update,ENABLE); 	//使能指定的TIM1中断,允许更新中断	

	//中断优先级NVIC设置
	NVIC_InitStructure.NVIC_IRQChannel = TIM1_UP_IRQn;  //TIM1中断
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;  //先占优先级0级
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;  //从优先级3级
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE; //IRQ通道被使能
	NVIC_Init(&NVIC_InitStructure);  //初始化NVIC寄存器	
}
void Key1_Task();
void Key2_Task();
void Key3_Task();
//中断处理函数
void EXTI15_10_IRQHandler(){
	static u8 count=0;
	NVIC_InitTypeDef NVIC_InitStructure;
	
	if(EXTI_GetITStatus(EXTI_Line13)){//检测中断线-PC13
		printf("%d :EXTI_Line13 interrupt...\r\n", ++count);
		Key1_Task();
	}
	if(EXTI_GetITStatus(EXTI_Line14)){//检测中断线-PC14
		printf("%d :EXTI_Line14 interrupt...\r\n", ++count);
		Key2_Task();
	}
	if(EXTI_GetITStatus(EXTI_Line15)){//检测中断线-PC15
		printf("%d :EXTI_Line15 interrupt...\r\n", ++count);
		Key3_Task();
	}
	//清除标记位
	EXTI_ClearITPendingBit(EXTI_Line13);
	EXTI_ClearITPendingBit(EXTI_Line14);
	EXTI_ClearITPendingBit(EXTI_Line15);
	//关闭中断
	NVIC_InitStructure.NVIC_IRQChannel = EXTI15_10_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = DISABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;
	NVIC_Init(&NVIC_InitStructure);
	//打开定时器4		200ms后再打开中断
	TIM_Cmd(TIM1, ENABLE); 
}
void TIM1_UP_IRQHandler(void){   //TIM1中断
	NVIC_InitTypeDef NVIC_InitStructure;
	
	if (TIM_GetITStatus(TIM1, TIM_IT_Update) != RESET)  //检查TIM3更新中断发生与否
	{
		//清除中断标记位
	EXTI_ClearITPendingBit(EXTI_Line13);
	EXTI_ClearITPendingBit(EXTI_Line14);
	EXTI_ClearITPendingBit(EXTI_Line15);		
		//打开中断、关闭定时器4
	NVIC_InitStructure.NVIC_IRQChannel = EXTI15_10_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 2;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 2;
	NVIC_Init(&NVIC_InitStructure);		
	TIM_Cmd(TIM1, DISABLE); 	
			
	TIM_ClearITPendingBit(TIM1, TIM_IT_Update);  //清除TIMx更新中断标志 
	}
}
//PC13
void Key1_Task(){
	Change_Sence();
}
//PC14
void Key2_Task(){
  Change_Mode();
}
//PC15
void Key3_Task(){
				Luminance =	Luminance + 20;
		if(Luminance >= 250)
				Luminance = 1;
}
