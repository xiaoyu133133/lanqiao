#include "key.h"

unsigned char Key_Read(void)
{
	unsigned char val=0;
	P44=0;P42=1;
	if(P33==0) val=4;
	if(P32==0) val=5;
	
	P44=1;P42=0;
	if(P33==0) val=8;
	if(P32==0) val=9;
	return val;
}