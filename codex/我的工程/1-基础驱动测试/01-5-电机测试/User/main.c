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

/*电机测试*/
/*下载此段程序后，按下K1，电机速度增加，按下K2，电机速度减小，按下K3，电机停止*/
uint8_t KeyNum;
int16_t PWM;

int main(void)
{
	/*模块初始化*/
	OLED_Init();		//OLED初始化
	Key_Init();			//非阻塞式按键初始化
	Motor_Init();		//电机初始化
	
	Timer_Init();		//定时器初始化，1ms定时中断一次
	
	while (1)
	{
		KeyNum = Key_GetNum();		//获取键码
		if (KeyNum == 1)			//如果K1按下
		{
			PWM += 10;				//PWM变量加10
			if (PWM > 100) {PWM = 100;}		//加到100后不再增加
		}
		if (KeyNum == 2)			//如果K2按下
		{
			PWM -= 10;				//PWM变量减10
			if (PWM < -100) {PWM = -100;}	//减到-100后不再减小
		}
		if (KeyNum == 3)			//如果K3按下
		{
			PWM = 0;				//PWM变量归0
		}
		
		Motor_SetPWM(PWM);			//电机设定PWM，将PWM变量的值给电机
		
		OLED_Printf(0, 0, OLED_8X16, "PWM:%+04d", PWM);		//OLED显示PWM变量值
		
		OLED_Update();				//OLED更新
	}
}

void TIM1_UP_IRQHandler(void)
{
	if (TIM_GetITStatus(TIM1, TIM_IT_Update) == SET)
	{
		/*定时中断函数1ms自动执行一次*/
		
		Key_Tick();		//调用按键模块的Tick函数，用于驱动按键模块工作
		
		TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
	}
}
