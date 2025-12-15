#ifndef _FFT_H_
#define _FFT_H_
#include "sys.h"

#define NPT 256
#define PI2 6.28318530717959
#define Fs 44800

extern u32 lBufInArray[NPT];	 //初始量
extern u32 lBufOutArray[NPT/2];//转换后的量
extern u32 lBufMagArray[NPT/2];//幅值
extern u16 AdcData[NPT];				 //采集的初始ADC值

void GetPowerMag();//计算各次谐波幅值

#endif//_FFT_H_
