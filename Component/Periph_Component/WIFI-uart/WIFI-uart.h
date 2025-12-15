#ifndef _WIFIUART_H_
#define _WIFIUART_H_
#include "sys.h"

//除自定义数据外一共8字节
#define WIFI_RECEIVE_DATA_COUNT 40
extern u8 WIFI_Receive_Data[WIFI_RECEIVE_DATA_COUNT];//接收缓冲区
extern u8 Wifi_data_count;//接收到的数量

/*
数据包格式:
 帧头:
   0xAA 0xBB
 内容:	四部分
		一: 数据内容长度     二字节
		二: 数据类型：
					0x10 模式一 小模式一
					0x11 模式一 小模式二
					0x12 模式一 小模式三
					.....
					0x33 模式三 小模式三
		三数据内容:
					自定义解析
		四校验:
			一、二、三内容
		
 帧尾:
   0x11 0x22

*/

//初始化WIFI -- 初始化uartIO口
void WIFI_UART_Init();

//验证WIFI是否连接 -- 向串口发送个数据等待是否有回应
u8 WIFI_is_Connect();

//检测WIFI是否接收到数据
//检测接收区是否接收到数据
//检测接收到的数据类型
/*
	返回值:
			0 : 无数据/数据不合法
			0x11 : 模式一 小模式一
			....
			0x33 : 模式三 小模式三
*/
u8 WIFI_IS_Receive_Data();

//解析WIFI数据包类型
/*
	
*/
void Deal_Wifi_Data();

//清空接收缓冲区
void DeWIFIData();

//展示logo
//1-联网    0-断网
void WIFI_Logo(u8 flag);

#endif 