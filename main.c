#include <STC15F2K60S2.H>
#include "timer.h"
#include "seg.h"
#include "key.h"
#include "led.h"

unsigned char Seg_Arr[8]={1,2,3+30,4,5,6+30,7,8};
unsigned char Led=0xff;//1111 1111 代表全亮

unsigned char Seg_Count=0,Key_Count=0;

unsigned char Seg_Index=0;

void Timer1_Isr(void) interrupt 3
{
	Seg_Index++;Seg_Index=Seg_Index%8;
	Seg_Count++;Key_Count++;
	Seg_Write(Seg_Index,Seg_Arr[Seg_Index]%30,Seg_Arr[Seg_Index]/30);
	Led_Write(Led);
}

void Seg_Proc(void)
{
	if(Seg_Count<90) return;
	Seg_Count=0;
	//
	Seg_Arr[0]++;
	Seg_Arr[0]%=10;
}

void Key_Proc(void)
{
	static unsigned char val=0,old=0,down=0;//val->本次值，old->上次，down->按下
	if(Key_Count<10) return;
	Key_Count=0;
	val = Key_Read();
	down = val&(val^old);
	if(down)
	{
		Seg_Arr[1]=down;
	}
	old = val;
}


void main()
{
	Timer1_Init();
	while(1)
	{
		Seg_Proc();
		Key_Proc();
	}
}