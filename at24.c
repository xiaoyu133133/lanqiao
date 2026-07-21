#include "at24.h"

void At24_Write(unsigned char Address,unsigned char val)
{
	I2CStart();
	I2CSendByte(0xa0);
	I2CWaitAck();
	I2CSendByte(Address);
	I2CWaitAck();
	I2CSendByte(val);
	I2CWaitAck();
	I2C_Delay(200);
	I2CStop();
}

unsigned char At24_Read(unsigned char Address)
{
	unsigned char val=0;
	I2CStart();
	I2CSendByte(0xa0);
	I2CWaitAck();
	I2CSendByte(Address);
	I2CWaitAck();
	
	I2CStart();
	I2CSendByte(0xa1);
	I2CWaitAck();
	val=I2CReceiveByte();
	I2CSendAck(1);
	I2CStop();
	return val;
}