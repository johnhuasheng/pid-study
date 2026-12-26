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

/*LED测试*/
/*下载此段程序后，STM32板载的LED会以1s为周期闪烁*/
int main(void)
{
	/*模块初始化*/
	LED_Init();				//LED初始化，此LED为STM32板载连接在PC13端口的LED
	
	while (1)
	{
		LED_ON();			//LED点亮
		Delay_ms(500);		//延时500ms
		LED_OFF();			//LED熄灭
		Delay_ms(500);		//延时500ms
		LED_Turn();			//LED亮灭状态取反
		Delay_ms(500);		//延时500ms
		LED_Turn();			//LED亮灭状态取反
		Delay_ms(500);		//延时500ms
	}
}
