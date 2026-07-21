#include <STC15F2K60S2.H>
#include "i2c.h"

void At24_Write(unsigned char Address,unsigned char val);
unsigned char At24_Read(unsigned char Address);