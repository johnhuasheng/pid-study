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

/*编码器测试*/
/*下载此段程序后，手动旋转电机编码器，OLED上会显示旋转速度和位置*/
int16_t Speed;
int16_t Location;

int main(void)
{
	/*模块初始化*/
	OLED_Init();		//OLED初始化
	Encoder_Init();		//编码器初始化
	
	Timer_Init();		//定时器初始化，1ms定时中断一次
	
	while (1)
	{
		OLED_Printf(0, 0, OLED_8X16, "Speed:%+05d", Speed);			//OLED显示速度
		OLED_Printf(0, 16, OLED_8X16, "Location:%+05d", Location);	//OLED显示位置
		
		OLED_Update();		//OLED更新
	}
}

void TIM1_UP_IRQHandler(void)
{
	static uint16_t Count;		//定义静态变量，默认初始化为0，函数结束后，仍保留值和存储空间
	
	if (TIM_GetITStatus(TIM1, TIM_IT_Update) == SET)
	{
		/*定时中断函数1ms自动执行一次*/
		
		Count ++;				//使用Count变量计次进行分频
		if (Count >= 40)		//计次到达40后，进入一次if，即40ms进一次if
		{
			Count = 0;			//Count清零，以便下一个周期的计数
			
			/*获取编码器的计次值增量，即为速度*/
			/*此Encoder_Get函数，可以获取两次读取编码器的计次值增量*/
			/*此Speed值正比于速度，所以可以表示速度，但它的单位并不是速度的标准单位*/
			/*此处每隔40ms获取一次计次值增量，电机旋转一周的计次值增量约为408*/
			/*因此如果想转换为标准单位，比如转/秒*/
			/*则可将此句代码改成Speed = Encoder_Get() / 408.0 / 0.04;*/
			/*注意Speed变量的类型改为float*/
			Speed = Encoder_Get();
			
			/*速度累加，即为位置*/
			Location += Speed;
		}
		
		TIM_ClearITPendingBit(TIM1, TIM_IT_Update);
	}
}
