#include "ne.h" 

void Timer0_Init(void)		//100微秒@12.000MHz
{
	AUXR &= 0x7F;			//定时器时钟12T模式
	TMOD &= 0xF0;			//设置定时器模式  //低四位清0
	TMOD |= 0x05;			//设置计数器模式
	TL0 = 0x00;				//设置定时初始值
	TH0 = 0x00;				//设置定时初始值
	TF0 = 0;				//清除TF0标志
	TR0 = 1;				//定时器0开始计时
}

unsigned int Ne_Read(void)
{
	unsigned int Freq=0;
	Freq=(TH0<<8)|TL0;
	TL0 = 0x00;
	TH0 = 0x00;
	return Freq;
}
