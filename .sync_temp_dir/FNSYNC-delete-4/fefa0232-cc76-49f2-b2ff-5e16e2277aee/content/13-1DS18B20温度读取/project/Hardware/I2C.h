#ifndef __I2C_H__
#define __I2C_H__

#include <STC12C5A60S2.H>

/*========================================================
 * 引脚定义 (根据你的实际接线修改)
 *======================================================*/
sbit I2C_SCL = P2 ^ 1;
sbit I2C_SDA = P2 ^ 0;

/*========================================================
 * 函数声明
 *======================================================*/
void I2C_Start(void);
void I2C_Stop(void);
void I2C_SendByte(unsigned char Byte);
unsigned char I2C_ReceiveByte(void);
void I2C_SendAck(unsigned char AckBit);
unsigned char I2C_ReceiveAck(void);

#endif