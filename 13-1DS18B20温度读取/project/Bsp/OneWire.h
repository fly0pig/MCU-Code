#ifndef __ONEWIRE_H__
#define __ONEWIRE_H__


#include <STC12C5A60S2.H>
#include <INTRINS.H>


sbit OneWire_DQ = P3 ^ 7; // DS18B20 数据线连接到 P3.7

// 函数声明
// 初始化 OneWire 总线，返回应答信号，0 表示有应答，1 表示无应答
unsigned char OneWire_Init(void);
// 写入一个位到 OneWire 总线
void OneWire_WriteBit(unsigned char Bit);
// 从 OneWire 总线读取一个位
unsigned char OneWire_ReadBit(void);
// 写入一个字节到 OneWire 总线
void OneWire_WriteByte(unsigned char Byte);
// 从 OneWire 总线读取一个字节
unsigned char OneWire_ReadByte(void);

#endif