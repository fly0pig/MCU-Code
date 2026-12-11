#include "OneWire.h"

void Delay500us(void) //@11.0592MHz
{
    unsigned char data i, j;

    i = 6;
    j = 93;
    do
    {
        while (--j)
            ;
    } while (--i);
}

void Delay50us(void)	//@11.0592MHz
{
	unsigned char data i;

	_nop_();
	i = 135;
	while (--i);
}


void Delay70us(void) //@11.0592MHz
{
    unsigned char data i;

    _nop_();
    _nop_();
    i = 190;
    while (--i)
        ;
}

void Delay10us(void)	//@11.0592MHz
{
	unsigned char data i;

	_nop_();
	_nop_();
	_nop_();
	i = 24;
	while (--i);
}

void Delay5us(void)	//@11.0592MHz
{
	unsigned char data i;

	_nop_();
	_nop_();
	_nop_();
	i = 10;
	while (--i);
}


// 初始化 OneWire 总线，返回应答信号，0 表示有应答，1 表示无应答
unsigned char OneWire_Init(void)
{

    unsigned char AckBit;
    EA = 0;//关闭中断
    OneWire_DQ = 1; // 拉高数据线
    _nop_();
    _nop_();
    OneWire_DQ = 0;      // 拉低数据线，开始初始化
    Delay500us();        // 延时 500us
    OneWire_DQ = 1;      // 释放数据线
    Delay70us();         // 延时 70us
    AckBit = OneWire_DQ; // 读取应答信号
    Delay500us();        // 延时 500us
    return AckBit;       // 返回应答信号，0 表示有应答，1 表示无应答
    EA = 1;//开启中断
}

// 写入一个位到 OneWire 总线
void OneWire_WriteBit(unsigned char Bit)
{
    EA = 0;//关闭中断
    OneWire_DQ = 0; // 拉低数据线，开始写入
    Delay10us();        // 延时约 10us
    OneWire_DQ = Bit; // 写入数据位
    Delay50us();        // 延时约 50us
    OneWire_DQ = 1; // 释放数据线
    EA = 1;//开启中断
}

// 从 OneWire 总线读取一个位
unsigned char OneWire_ReadBit(void)
{
    unsigned char data  Bit;
    EA = 0;//关闭中断
    OneWire_DQ = 0; // 拉低数据线，开始读取
    Delay5us();         // 延时约 5us
    OneWire_DQ = 1; // 释放数据线
    Delay5us();         // 延时约 5us
    Bit = OneWire_DQ; // 读取数据位
   Delay50us();        // 延时约 50us
    return Bit;       // 返回读取到的数据位
    EA = 1;//开启中断
}
// 写入一个字节到 OneWire 总线
void OneWire_WriteByte(unsigned char Byte)
{
    unsigned char i;
    for (i = 0; i < 8; i++)
    {
        OneWire_WriteBit(Byte & 0x01); // 先写入最低位
        Byte >>= 1;                    // 数据右移一位，准备写入下一位
    }
}

// 从 OneWire 总线读取一个字节
unsigned char OneWire_ReadByte(void)
{
    unsigned char i, Byte = 0;
    for (i = 0; i < 8; i++)
    {
        Byte >>= 1; // 数据右移一位，准备读取下一位
        if (OneWire_ReadBit()) // 读取数据位
        {
            Byte |= 0x80; // 如果读取到的是 1，则将最高位置为 1
        }
    }
    return Byte; // 返回读取到的字节
}