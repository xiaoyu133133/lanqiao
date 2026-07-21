#include "pcf.h"

unsigned char Pcf_Read(unsigned char channel)
{
	unsigned char val=0;
	I2CStart();
	I2CSendByte(0x90);
	I2CWaitAck();
	I2CSendByte(channel);
	I2CWaitAck();
	
	I2CStart();
	I2CSendByte(0x91);
	I2CWaitAck();
	val=I2CReceiveByte();
	I2CSendAck(0);
	val=I2CReceiveByte();
	I2CSendAck(1);
	I2CStop();
	return val;
}