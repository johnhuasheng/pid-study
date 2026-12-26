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

/*电位器旋钮测试*/
/*下载此段程序后，分别旋转4个电位器旋钮，OLED显示的4个AD值会对应变化*/
int main(void)
{
	/*模块初始化*/
	OLED_Init();		//OLED初始化
	RP_Init();			//电位器旋钮初始化
	
	while (1)
	{
		/*OLED显示*/
		OLED_Printf(0, 0, OLED_8X16, "RP1:%04d", RP_GetValue(1));		//显示电位器旋钮RP1的AD值
		OLED_Printf(0, 16, OLED_8X16, "RP2:%04d", RP_GetValue(2));		//显示电位器旋钮RP2的AD值
		OLED_Printf(0, 32, OLED_8X16, "RP3:%04d", RP_GetValue(3));		//显示电位器旋钮RP3的AD值
		OLED_Printf(0, 48, OLED_8X16, "RP4:%04d", RP_GetValue(4));		//显示电位器旋钮RP4的AD值
		
		/*OLED更新*/
		OLED_Update();
	}
}
