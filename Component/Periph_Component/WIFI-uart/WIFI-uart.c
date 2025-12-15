#include "WIFI-uart.h"
#include "sys.h"
#include "HUB_show-color.h"
#include "delay.h"


//除自定义数据外一共8字节
 u8 WIFI_Receive_Data[WIFI_RECEIVE_DATA_COUNT];//接收缓冲区
 u8 Wifi_data_count;//接收到的数量

extern const u8 WIFILogo[][8];
/*
数据包格式:
 帧头:
   0xAA 0xBB  二字节
 内容:	四部分
		一: 数据内容长度     二字节
		二: 数据类型： 			一字节 
					0x00 配置模式
			============================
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
void WIFI_UART_Init(){
  //GPIO端口设置
  GPIO_InitTypeDef GPIO_InitStructure;
	USART_InitTypeDef USART_InitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;
	 
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1|RCC_APB2Periph_GPIOA, ENABLE);	//使能USART1，GPIOA时钟
  
	//USART1_TX   GPIOA.9
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9; //PA.9
  GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;	//复用推挽输出
  GPIO_Init(GPIOA, &GPIO_InitStructure);//初始化GPIOA.9
   
  //USART1_RX	  GPIOA.10初始化
  GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10;//PA10
  GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IN_FLOATING;//浮空输入
  GPIO_Init(GPIOA, &GPIO_InitStructure);//初始化GPIOA.10  

  //Usart1 NVIC 配置
  NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority=3 ;//抢占优先级3
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;		//子优先级3
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			//IRQ通道使能
	NVIC_Init(&NVIC_InitStructure);	//根据指定的参数初始化VIC寄存器
  
   //USART 初始化设置

	USART_InitStructure.USART_BaudRate = 115200;//串口波特率
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;//字长为8位数据格式
	USART_InitStructure.USART_StopBits = USART_StopBits_1;//一个停止位
	USART_InitStructure.USART_Parity = USART_Parity_No;//无奇偶校验位
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None;//无硬件数据流控制
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;	//收发模式

  USART_Init(USART1, &USART_InitStructure); //初始化串口1
  USART_ITConfig(USART1, USART_IT_RXNE, ENABLE);//开启串口接受中断
  USART_Cmd(USART1, ENABLE);                    //使能串口1 

}

//验证WIFI是否连接 -- 向串口发送个数据等待是否有回应
u8 WIFI_is_Connect(){

}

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
u8 WIFI_IS_Receive_Data(){
	u16 Data_length = 0;//数据长度	
	u8 Check_bit = 0;
	u8 count = 0;
	
	if(!Wifi_data_count)
		return 0;
	
	for(count=0; count<Wifi_data_count; count++){
		USART_SendData(USART1, WIFI_Receive_Data[count]);
		delay_ms(1);
	}
	//检测帧头
	if(WIFI_Receive_Data[0] != 0xAA || WIFI_Receive_Data[1] != 0xBB)
		return 0;
	//检测数据长度
	Data_length = WIFI_Receive_Data[3];
	//检测校验位
	Check_bit = WIFI_Receive_Data[Wifi_data_count-3];
	//检测帧尾
	if(WIFI_Receive_Data[Wifi_data_count-2]!=0x11 || WIFI_Receive_Data[Wifi_data_count-1]!=0x22)
		return 0;
	return 1;
}

//解析WIFI数据包类型
/*
	
*/
void Deal_Wifi_Data();

//清空接收缓冲区
void DeWIFIData(){
	u8 count = 0;
	for(count=0; count<WIFI_RECEIVE_DATA_COUNT; count++)
		WIFI_Receive_Data[count] = 0x00;
	Wifi_data_count=0;
}
//展示logo  
//位置: 前七行倒数第二个字节
//1-联网    0-断网
void WIFI_Logo(u8 flag){
	u8 count_crc1=0, count_crc2=0;
	//清除之前的颜色和数据
	for(count_crc1=0; count_crc1<8; count_crc1++)//清空数据
		video_memory[count_crc1][6] = 0x00;
	for(count_crc1=0; count_crc1<8;count_crc1++)//清空颜色
		for(count_crc2=48; count_crc2<55; count_crc2++)
			ScreenColor[count_crc1][count_crc2] = 0x00;	
	
	if(!flag){//联网logo
	for(count_crc1=0; count_crc1<8; count_crc1++)//载入数据
		video_memory[count_crc1][6] = WIFILogo[0][count_crc1];
	for(count_crc1=0; count_crc1<8;count_crc1++)//加载颜色
		for(count_crc2=48; count_crc2<56; count_crc2++)
			ScreenColor[count_crc1][count_crc2] = RED;	
	}
	else{
	for(count_crc1=0; count_crc1<8; count_crc1++)//载入数据
		video_memory[count_crc1][6] = WIFILogo[1][count_crc1];
	for(count_crc1=0; count_crc1<8;count_crc1++)//加载颜色
		for(count_crc2=48; count_crc2<56; count_crc2++)
			ScreenColor[count_crc1][count_crc2] = BLUR;	
	}

}

//===================接收数据======================

void USART1_IRQHandler(void)                	//串口1中断服务程序
{
	if(USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)  //接收中断(接收到的数据必须是0x0d 0x0a结尾)
		{	
   		 WIFI_Receive_Data[Wifi_data_count++] = USART_ReceiveData(USART1);

     } 
} 
const u8 WIFILogo[][8] = {
	
{0x01,0x3E,0x46,0x99,0x34,0x38,0x58,0x00},/*"WIFI断开标识",0*/
{0x00,0x3C,0x42,0x99,0x24,0x18,0x18,0x00},/*WIFI链接标识0*/

};
