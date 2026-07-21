#include "sound.h"
#include <intrins.h>

void Delay12us(void)	//@12.000MHz
{
	unsigned char data i;

	_nop_();
	_nop_();
	i = 33;
	while (--i);
}


void Sound_Start(void)
{
	unsigned char i=0;
	for(i=0;i<8;i++)
	{
		P10=0;
		Delay12us();
		P10=1;
		Delay12us();
	}
}

unsigned char Sound_Read(void)
{
	unsigned char distance=0;
	unsigned int time=0;
	CH=0;CL=0;
	Sound_Start();
	CR=1;
	while(CF==0&&P11==1);
	CR=0;
	if(CF==1) CF=0;
	else time=(CH<<8)|CL;
	distance = time*0.017; //单位cm
	return distance;
}