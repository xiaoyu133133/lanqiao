#include "led.h"

void Led_Write(unsigned val)
{
	P0=~val;
	P2=(P2&0x1f)|0x80;
	P2=P2&0x1f;
}