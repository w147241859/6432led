#ifndef _DEBUGMODEONE_H_
#define _DEBUGMODEONE_H_
#include "sys.h"

#define DEBUG_MODE1_CLEAR_SCREEN 1
#define DEBUG_MODE1_NO_CLEAR     0
//自检模式一初始化
void Debug_Mode1_Init();

//自检模式一任务事件
void Debug_Mode1_Task();

//自检模式一退出
void Debug_Mode1_Exit();

#endif
