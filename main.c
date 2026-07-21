#include <STC15F2K60S2.H>
#include "timer.h"
#include "seg.h"

unsigned char Seg_Arr[8]={1,2,3,4,5,6,7,8};

unsigned char Seg_Index=0;

void Timer1_Isr(void) interrupt 3
{
	Seg_Index++;Seg_Index=Seg_Index%8;
	Seg_Write(Seg_Index,Seg_Arr[Seg_Index]);
}


void main()
{
	Timer1_Init();
	while(1)
	{
		
	}
}