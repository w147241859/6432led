#include "Battery.h"
#include "HUB_show-color.h"

extern const u8 Battery_show[][8];
void Show_Battery_In_Scree(u8 Battery_count, u8 color);

//获取当前电量	- 通过ADC获取五次电压值后返回3位整数电压值
u16 Get_Now_Battery();

//初始化电池检测模组--ADC
void Battery_Init(){
	ADC_InitTypeDef ADC_InitStructure; 
	GPIO_InitTypeDef GPIO_InitStructure;

	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA |RCC_APB2Periph_ADC1	, ENABLE );	  //使能ADC1通道时钟
 

	RCC_ADCCLKConfig(RCC_PCLK2_Div6);   //设置ADC分频因子6 72M/6=12,ADC最大时间不能超过14M

	//PA1 作为模拟通道输入引脚                         
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_1;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;		//模拟输入引脚
	GPIO_Init(GPIOA, &GPIO_InitStructure);	

	ADC_DeInit(ADC1);  //复位ADC1,将外设 ADC1 的全部寄存器重设为缺省值

	ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;	//ADC工作模式:ADC1和ADC2工作在独立模式
	ADC_InitStructure.ADC_ScanConvMode = DISABLE;	//模数转换工作在单通道模式
	ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;	//模数转换工作在单次转换模式
	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_None;	//转换由软件而不是外部触发启动
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;	//ADC数据右对齐
	ADC_InitStructure.ADC_NbrOfChannel = 1;	//顺序进行规则转换的ADC通道的数目
	ADC_Init(ADC1, &ADC_InitStructure);	//根据ADC_InitStruct中指定的参数初始化外设ADCx的寄存器   

  
	ADC_Cmd(ADC1, ENABLE);	//使能指定的ADC1
	
	ADC_ResetCalibration(ADC1);	//使能复位校准  
	 
	while(ADC_GetResetCalibrationStatus(ADC1));	//等待复位校准结束
	
	ADC_StartCalibration(ADC1);	 //开启AD校准
 
	while(ADC_GetCalibrationStatus(ADC1));	 //等待校准结束
 
//	ADC_SoftwareStartConvCmd(ADC1, ENABLE);		//使能指定的ADC1的软件转换启动功能
	
}
//获得ADC值
//ch:通道值 PA1
u16 Get_Adc()   
{
  	//设置指定ADC的规则组通道，一个序列，采样时间
	ADC_RegularChannelConfig(ADC1, 1, 1, ADC_SampleTime_239Cycles5 );	//ADC1,ADC通道,采样时间为239.5周期	  			    
  
	ADC_SoftwareStartConvCmd(ADC1, ENABLE);		//使能指定的ADC1的软件转换启动功能	
	 
	while(!ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC ));//等待转换结束

	return ADC_GetConversionValue(ADC1);	//返回最近一次ADC1规则组的转换结果
}
/*
	获取当前电量
	返回电量的值0~100
*/
u16 Get_Now_Battery(){
//连续采集5次电压 输出整数 3.65 -> 365
		u8 count = 0;
	u16 sum = 0;
	for(count=0; count<5; count++)
		sum += (float)Get_Adc()*(3.3/4095) * 200;
	return sum/5;
}

//显示当前电量
//参数：0-5 空电-充电  （四格电量显示）
void Show_Now_Battery(u8 Now_Battary){
	switch(Now_Battary){
		case 0 : Show_Battery_In_Scree(0,RED);
			break;
		case 1 : Show_Battery_In_Scree(1,MAGENTA);
			break;
		case 2 : Show_Battery_In_Scree(2,YELLOW);
			break;
		case 3 : Show_Battery_In_Scree(3,GREEN);
			break;
		case 4:	 Show_Battery_In_Scree(4,BLUR);
			break;
		case 5:  Show_Battery_In_Scree(5,BLUR);
			break;
		default:	break;
	}
}
//显示当前电量
void Show_Power(){
	u16 Power = Get_Now_Battery();
	u8 Power_count = 0;
	if(Power >= POWER_4){
		Power_count = 4;
	}
	else if(Power >= POWER_3){
		Power_count = 3;	
	}
	else if(Power >= POWER_2){
		Power_count = 2;	
	}
	else if(Power >= POWER_1){
		Power_count = 1;	
	}
	else if(Power >= POWER_0){
		Power_count = 0;	
	}
	else{}
		Show_Now_Battery(Power_count);

}
//在一级显存屏幕中显示数据 
//步骤：清空原来的颜色和数据  显示新的颜色和数据
//参数：电量多少0-5 空电-充电 颜色
//位置 ：前七行的最后一个字节
void Show_Battery_In_Scree(u8 Battery_count, u8 color){
	u8 count_crc1=0, count_crc2=0;
	//清空之前的
	for(count_crc1=0; count_crc1<8; count_crc1++)//清空数据
		video_memory[count_crc1][7] = 0x00;
	for(count_crc1=0; count_crc1<8;count_crc1++)//清空颜色
		for(count_crc2=56; count_crc2<64; count_crc2++)
			ScreenColor[count_crc1][count_crc2] = 0x00;
	//载入新的
	for(count_crc1=0; count_crc1<8; count_crc1++)//载入数据
		video_memory[count_crc1][7] = Battery_show[Battery_count][count_crc1];
	for(count_crc1=0; count_crc1<8;count_crc1++)//加载颜色
		for(count_crc2=56; count_crc2<64; count_crc2++)
			ScreenColor[count_crc1][count_crc2] = color;	
}

const u8 Battery_show[][8] = {
//{0x01,0x3E,0x46,0x99,0x34,0x38,0x58,0x00},/*"WIFI断开标识",0*/
//{0x00,0x3C,0x42,0x99,0x24,0x18,0x18,0x00},/*WIFI链接标识0*/
{0x18,0x3C,0x24,0x24,0x24,0x24,0x3C,0x00},/*"电池空标识",0*/
{0x18,0x3C,0x24,0x24,0x24,0x3C,0x3C,0x00},/*"一格电标识",1*/
{0x18,0x3C,0x24,0x24,0x3C,0x3C,0x3C,0x00},/*"两格电标识",2*/
{0x18,0x3C,0x24,0x3C,0x3C,0x3C,0x3C,0x00},/*"三个电标识",3*/
{0x18,0x3C,0x3C,0x3C,0x3C,0x3C,0x3C,0x00},/*"满电标识",4*/
{0x28,0x28,0x7C,0x7C,0x10,0x08,0x04,0x04},/*"充电线标识",5*/
};
