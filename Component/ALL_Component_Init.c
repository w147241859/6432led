#include "ALL_Component_Init.h"
#include "sys.h"
#include "delay.h"
#include "usart.h"

#include "HUB75.h"
#include "HUB_show-color.h"
#include "Key.h"
#include "Mode_ChangeAndExecute.h"
#include "ASCII_68_Show.h"
#include "TimeAdcDma.h"

#include "ds1302.h"
#include "WIFI-uart.h"

//所有组件初始化
void ALL_Component_Init(){
	
	delay_init();	    //延时函数初始化	 
	HUB75_Init();		  	//初始化与LED连接的硬件接口
	DS1302_Init();
	WIFI_UART_Init();
//DS1302_WriteTime();
//DS1302_GetTime();
	Key_Init();
	Task_Drive_Init();//任务驱动器初始化	 

	SenceAndTask_Deinit();//当前任务初始化

}