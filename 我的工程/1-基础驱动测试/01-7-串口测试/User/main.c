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

/*串口测试*/
/*下载此段程序后，分别旋转4个电位器旋钮，OLED显示的4个AD值会对应变化*/
/*同时这些值也会通过串口以文本格式发送出去*/
uint16_t RP1, RP2, RP3, RP4;

int main(void)
{
	/*模块初始化*/
	OLED_Init();		//OLED初始化
	RP_Init();			//电位器旋钮初始化
	Serial_Init();		//串口初始化，波特率9600
	
	while (1)
	{
		/*获取4个电位器旋钮的AD值*/
		RP1 = RP_GetValue(1);
		RP2 = RP_GetValue(2);
		RP3 = RP_GetValue(3);
		RP4 = RP_GetValue(4);
		
		/*OLED显示4个电位器旋钮的AD值*/
		OLED_Printf(0, 0, OLED_8X16, "RP1:%04d", RP1);
		OLED_Printf(0, 16, OLED_8X16, "RP2:%04d", RP2);
		OLED_Printf(0, 32, OLED_8X16, "RP3:%04d", RP3);
		OLED_Printf(0, 48, OLED_8X16, "RP4:%04d", RP4);
		
		/*OLED更新*/
		OLED_Update();
		
		/*使用串口格式化打印函数，将4个AD值通过串口发送出去*/
		Serial_Printf("%d,%d,%d,%d\r\n", RP1, RP2, RP3, RP4);
		
		/*延时10ms，避免发送过快*/
		Delay_ms(10);
	}
}
