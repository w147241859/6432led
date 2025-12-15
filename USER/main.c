#include "sys.h"
#include "ALL_Component_Init.h"
#include "HUB75.h"
#include "HUB_show-color.h"
#include "Mode_ChangeAndExecute.h"


 int main(void)
 {	
	u16 count=0;
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);//配置中断优先级分组 
	ALL_Component_Init();//各组件初始化
	 
	while(1){
		
		HUB75_Show(Luminance);

		Task_Execute();
	
		}
 }
 
