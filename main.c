#include <STC15F2K60S2.H>
#include "timer.h"
#include "seg.h"
#include "key.h"
#include "led.h"
#include "ds18.h"
#include "pcf.h"
#include "at24.h"
#include "ds13.h"
#include "ne.h"
#include "sound.h"

unsigned char Seg_Arr[8]={1,2,3+30,4,5,6+30,7,8};
unsigned char Time[3]={12,15,30}; //时-分-秒
unsigned char Led=0xff;//1111 1111 代表全亮

unsigned char Seg_Count=0,Key_Count=0,Pcf_Count=0;
unsigned int Ds18_Count=0,At24_Count=0,Ds13_Count=0,Ne_Count=0,Sound_Count=0;

unsigned char Seg_Index=0;
unsigned char Seg_Mode=0;
unsigned char Pcf_Val=0,At24_Val=0,Sound_Val=0;
unsigned int Freq=0;
float t=0;

void Timer1_Isr(void) interrupt 3
{
	Seg_Index++;Seg_Index=Seg_Index%8;
	Seg_Count++;Key_Count++;Ds18_Count++;Pcf_Count++;At24_Count++;Ds13_Count++;Ne_Count++;Sound_Count++;
	if(Ne_Count>=1000)
	{
		Ne_Count=0;
		Freq=Ne_Read();
	}
	Seg_Write(Seg_Index,Seg_Arr[Seg_Index]%30,Seg_Arr[Seg_Index]/30);
	Led_Write(Led);
}

void Seg_Proc(void)
{
	if(Seg_Count<90) return;
	Seg_Count=0;
	if(Seg_Mode==0)
	{
		Seg_Arr[0]=(unsigned char)t/10;
		Seg_Arr[1]=(unsigned char)t%10+30;
		Seg_Arr[2]=(unsigned int)(t*10)%10;
		Seg_Arr[3]=Pcf_Val/100;
		Seg_Arr[4]=Pcf_Val/10%10;
		Seg_Arr[5]=Pcf_Val%10;
		Seg_Arr[6]=At24_Val/16;
		Seg_Arr[7]=At24_Val%16;
	}
	else if(Seg_Mode==1)
	{
		Seg_Arr[0]=Time[0]/10;
		Seg_Arr[1]=Time[0]%10;
		Seg_Arr[2]=17;
		Seg_Arr[3]=Time[1]/10;
		Seg_Arr[4]=Time[1]%10;
		Seg_Arr[5]=17;
		Seg_Arr[6]=Time[2]/10;
		Seg_Arr[7]=Time[2]%10;
	}
	else if(Seg_Mode==2)
	{
		Seg_Arr[0]=Freq/10000;
		Seg_Arr[1]=Freq/1000%10;
		Seg_Arr[2]=Freq/100%10;
		Seg_Arr[3]=Freq/10%10;
		Seg_Arr[4]=Freq%10;
		Seg_Arr[5]=16;
		Seg_Arr[6]=Sound_Val/10;
		Seg_Arr[7]=Sound_Val%10;
	}
}

void Key_Proc(void)
{
	static unsigned char val=0,old=0,down=0;//val->本次值，old->上次，down->按下
	if(Key_Count<10) return;
	Key_Count=0;
	val = Key_Read();
	down = val&(val^old);
	if(down==4)
	{
		Seg_Mode++;Seg_Mode%=3;
	}
	old = val;
}

void Ds18_Proc(void)
{
	if(Ds18_Count<750) return;
	Ds18_Count=0;
	t=Ds18_Read();
}

void Pcf_Proc(void)
{
	if(Pcf_Count<200) return;
	Pcf_Count=0;
	Pcf_Val=Pcf_Read(0x03);
}

void At24_Proc(void)
{
	if(At24_Count<1000) return;
	At24_Count=0;
	At24_Val=At24_Read(0x00);
}

void Ds13_Proc(void)
{
	if(Ds13_Count<1000) return;
	Ds13_Count=0;
	Ds13_Read(Time);
}

void Sound_Proc(void)
{
	if(Sound_Count<500) return;
	Sound_Count=0;
	Sound_Val=Sound_Read();
}

void main()
{
	Timer0_Init();
	Timer1_Init();
	Ds13_Init();
	At24_Write(0x00,0xaa);
	while(1)
	{
		Seg_Proc();
		Key_Proc();
		Ds18_Proc();
		Pcf_Proc();
		At24_Proc();
		Ds13_Proc();
		Sound_Proc();
	}
}