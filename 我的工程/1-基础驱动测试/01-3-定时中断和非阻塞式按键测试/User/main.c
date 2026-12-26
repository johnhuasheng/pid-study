#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OLED.h"
#include "LED.h"
#include "Timer.h"
#include "Key.h"
#include "RP.h"
#include "Motor.h"
#include "Encoder.h"
#include "Serial.h"

/*定时中断和非阻塞式按键测试*/
/*下载此段程序后，OLED显示变量i会1ms自增一次*/
/*按下K1按键，OLED显示变量j加1，按下K2，j减1，按下K3，j加10，按下K4，j减10*/
uint16_t i;
uint16_t j;
uint8_t KeyNum;

int main(void)
{
	/*模块初始化*/
	OLED_Init();		//OLED初始化
	Key_Init();			//非阻塞式按键初始化
	
	Timer_Init();		//定时器初始化，1ms定时中断一次
	
	while (1)
	{
		KeyNum = Key_GetNum();		//获取键码
		if (KeyNum == 1)			//如果K1按下
		{
			j ++;					//变量j加1
		}
		if (KeyNum == 2)			//如果K2按下
		{
			j --;					//变量j减1
		}
		if (KeyNum == 3)			//如果K3按下
		{
			j += 10;				//变量j加10
		}
		if (KeyNum == 4)			//如果K4按下
		{
			j -= 10;				//变量j减10
		}
		
		/*OLED显示*/
		OLED_Printf(0, 0, OLED_8X16, "i:%05d", i);		//显示变量i
		OLED_Printf(0, 16, OLED_8X16, "j:%05d", j);		//显示变量j
		
		/*OLED更新*/
		OLED_Update();
	}
}

void TIM1_UP_IRQHandler(void)
{
	if (TIM_GetITStatus(TIM1, TIM_IT_Update) == SET)
	{
		/*定时中断函数1ms自动执行一次*/
		
		i ++;			//测试变量i自增
		
		Key_Tick();		//调用按键模块的Tick函数，用于驱动按键模块工作
		
		TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
	}
}
