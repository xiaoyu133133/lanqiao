#include "relay.h"

void Relay_Write(unsigned char val)
{
	if(val)
		P0|=0x10;
	else
		P0&=0xef;
	P2=(P2&0x1f)|0xa0;
	P2&=0x1f;
}