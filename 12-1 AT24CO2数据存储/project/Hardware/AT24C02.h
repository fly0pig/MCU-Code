#ifndef __AT24C02_H__
#define __AT24C02_H__

#include <STC12C5A60S2.H>
#include "I2C.h"
#include "Delay.h"


#define AT24C02_Address  0xA0

unsigned char AT24C02_WriteByte(unsigned char WordAddress, unsigned char Data);
unsigned char AT24C02_ReadByte(unsigned char WordAddress);


#endif