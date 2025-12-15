#include "TimeAdcDma.h"
#include "sys.h"
#include "FFT.h"
#include "stm32_dsp.h"
#include "table_fft.h"

//初始化定时器 ADC DMA
void TimeAdcDma_Init(){
	//初始化定时器2 CH2-PWM
	TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;//定时器
	TIM_OCInitTypeDef TIM_OCInitStructure;//PWM
	ADC_InitTypeDef ADC_InitStructure; //ADC
	GPIO_InitTypeDef GPIO_InitStructure;//ADC-GPIO
	DMA_InitTypeDef DMA_InitStructure;//DMA
	NVIC_InitTypeDef NVIC_InitStructure;//DMA中断	
	
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_TIM2, ENABLE);
	
	TIM_TimeBaseStructure.TIM_Period = 99;//设置一次比较周期
	TIM_TimeBaseStructure.TIM_CounterMode= TIM_CounterMode_Up;
	TIM_TimeBaseStructure.TIM_Prescaler = 30;//时钟分频
	TIM_TimeBaseStructure.TIM_ClockDivision= 0x00;;
	
	TIM_TimeBaseInit(TIM2, &TIM_TimeBaseStructure);
	
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
	TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
	TIM_OCInitStructure.TIM_Pulse=50;
	TIM_OCInitStructure.TIM_OCPolarity =TIM_OCPolarity_Low;
	
	TIM_OC2Init(TIM2, &TIM_OCInitStructure);
		
	
	//初始化ADC1



	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOA|RCC_APB2Periph_ADC1	, ENABLE );	  //使能ADC1通道时钟
	RCC_ADCCLKConfig(RCC_PCLK2_Div6);   //设置ADC分频因子6 72M/6=12,ADC最大时间不能超过14M

	//PA0 作为模拟通道输入引脚                         
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_0;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AIN;		//模拟输入引脚
	GPIO_Init(GPIOA, &GPIO_InitStructure);	
	
	ADC_DeInit(ADC1);  //复位ADC1,将外设 ADC1 的全部寄存器重设为缺省值

	ADC_InitStructure.ADC_Mode = ADC_Mode_Independent;	//ADC工作模式:ADC1和ADC2工作在独立模式
	ADC_InitStructure.ADC_ScanConvMode = DISABLE;	//模数转换工作在扫描模式
	ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;	//模数转换工作在自动循环模式
	ADC_InitStructure.ADC_ExternalTrigConv = ADC_ExternalTrigConv_T2_CC2;	//转换由TIM2-CC2外部触发启动
	ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;	//ADC数据右对齐
	ADC_InitStructure.ADC_NbrOfChannel = 1;	//顺序进行规则转换的ADC通道的数目
	ADC_Init(ADC1, &ADC_InitStructure);	//根据ADC_InitStruct中指定的参数初始化外设ADCx的寄存器   

  
	ADC_Cmd(ADC1, ENABLE);	//使能指定的ADC1
	
	ADC_ResetCalibration(ADC1);	//使能复位校准  
	while(ADC_GetResetCalibrationStatus(ADC1));	//等待复位校准结束
	ADC_StartCalibration(ADC1);	 //开启AD校准
	while(ADC_GetCalibrationStatus(ADC1));	 //等待校准结束
	
  ADC_RegularChannelConfig(ADC1, ADC_Channel_0, 1, ADC_SampleTime_1Cycles5);	//ADC1,ADC通道,采样时间为239.5周期		
	ADC_ExternalTrigConvCmd(ADC1, ENABLE);//设置外部触发模式使能
	ADC_DMACmd(ADC1, ENABLE);	
	
	//初始化DMA通道一
								
	RCC_AHBPeriphClockCmd(RCC_AHBPeriph_DMA1, ENABLE);
										
	DMA_DeInit(DMA1_Channel1);//将DMA通道1寄存器重设为缺省值				
	DMA_StructInit(&DMA_InitStructure);

	DMA_InitStructure.DMA_BufferSize = NPT;//缓冲区大小
	DMA_InitStructure.DMA_DIR = DMA_DIR_PeripheralSRC;//传输方向
	DMA_InitStructure.DMA_M2M = DMA_M2M_Disable;//内存到内存模式
	DMA_InitStructure.DMA_Priority = DMA_Priority_Medium;//优先级
										
	DMA_InitStructure.DMA_MemoryBaseAddr = (u32)&AdcData;//存储器内存地址
	DMA_InitStructure.DMA_MemoryDataSize=DMA_MemoryDataSize_HalfWord;//内存宽度
	DMA_InitStructure.DMA_MemoryInc = DMA_MemoryInc_Enable;//内存增长方式

  DMA_InitStructure.DMA_Mode = DMA_Mode_Circular;//DMA模式、多次运输
	
	DMA_InitStructure.DMA_PeripheralBaseAddr = (u32)&(ADC1->DR);//外设地址
	DMA_InitStructure.DMA_PeripheralDataSize = DMA_PeripheralDataSize_HalfWord;//外设宽度
	DMA_InitStructure.DMA_PeripheralInc = DMA_PeripheralInc_Disable;//外设地址增长方式
	
	DMA_Init(DMA1_Channel1, &DMA_InitStructure);
	DMA_ITConfig(DMA1_Channel1, DMA_IT_TC, ENABLE);//使能传输完成中断
	
	//中断配置
	NVIC_InitStructure.NVIC_IRQChannel = DMA1_Channel1_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority  = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);	
	
	//使能定时器和DMA
	TIM_Cmd(TIM2, ENABLE);//使能定时器
	DMA_Cmd(DMA1_Channel1, ENABLE);//使能DMA		
}
//---------DMA1_Channel1中断---------
//extern u8 ADC_Get_Flag;
void DMA1_Channel1_IRQHandler(void){
		static u16 count=0;
		int temp = 0;
	if(DMA_GetITStatus(DMA1_IT_TC1)!=RESET){
		TIM_Cmd(TIM2, DISABLE);//不使能定时器
		for(count=0; count<NPT; count++){
			temp = AdcData[count];
			lBufInArray[count] = ((u16)temp)<<16;
		}
		//启动FFT转换出128个点
		cr4_fft_256_stm32(lBufOutArray, lBufInArray, NPT);		
		GetPowerMag();			
		
		DMA_ClearITPendingBit(DMA1_IT_TC1);
	}
}
