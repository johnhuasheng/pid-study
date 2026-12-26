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

/*OLED测试*/
/*下载此段程序后，OLED屏幕上会显示一些测试内容*/
int main(void)
{
	/*模块初始化*/
	OLED_Init();	//OLED初始化
	
	/*显示测试字符串*/
	/*其中汉字必须事先取模，数据存入OLED_Data.c中的OLED_CF16x16数组*/
	/*此OLED模块与STM32入门教程中的OLED模块不一样，不能通用*/
	/*OLED模块教程，可以参考链接：https://www.bilibili.com/video/BV1EN41177Pc*/
	OLED_ShowString(0, 0, "Hello,世界。", OLED_8X16);
	
	/*显示测试浮点数*/
	OLED_ShowFloatNum(0, 16, 12.345, 2, 3, OLED_8X16);
	
	/*OLED_Printf格式化打印测试*/
	OLED_Printf(0, 32, OLED_8X16, "Num=%d", 666);
	
	/*调用OLED功能函数后，必须调用OLED_Update，否则OLED将不会收到任何数据*/
	OLED_Update();
	
	while (1)
	{
		
	}
}
