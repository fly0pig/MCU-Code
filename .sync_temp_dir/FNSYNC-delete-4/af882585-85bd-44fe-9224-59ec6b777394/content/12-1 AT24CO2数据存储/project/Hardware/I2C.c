#include "I2C.h"
#include <intrins.h> // 包含 _nop_() 空指令函数

/*========================================================
 * I2C 底层驱动 (适配 STC12 1T 单片机)
 *
 * 核心注意：
 * STC12 速度极快，一定要加微秒级延时，否则时序太快
 * 导致从机(如AT24C02)无法识别。
 *======================================================*/

// 微秒级极短延时 (满足 I2C 的时序要求)
static void I2C_Delay(void)
{
    _nop_();
    _nop_();
    _nop_();
    _nop_();
}

/*========================================================
 * 函数：I2C_Start
 * 功能：发送起始信号
 * 时序：SCL 为高电平时，SDA 由高变低
 *======================================================*/
void I2C_Start(void)
{
    I2C_SDA = 1; // 1. 保证 SDA 为高
    I2C_SCL = 1; // 2. 保证 SCL 为高
    I2C_Delay();
    I2C_SDA = 0; // 3. SCL 高电平期间，SDA 拉低 (产生起始信号)
    I2C_Delay();
    I2C_SCL = 0; // 4. 钳住时钟线，准备发送数据
}

/*========================================================
 * 函数：I2C_Stop
 * 功能：发送停止信号
 * 时序：SCL 为高电平时，SDA 由低变高
 *======================================================*/
void I2C_Stop(void)
{
    I2C_SDA = 0; // 1. 保证 SDA 为低
    I2C_SCL = 1; // 2. 保证 SCL 为高
    I2C_Delay();
    I2C_SDA = 1; // 3. SCL 高电平期间，SDA 拉高 (产生停止信号)
    I2C_Delay();
}

/*========================================================
 * 函数：I2C_SendByte
 * 功能：发送一个字节 (高位先行)
 *======================================================*/
void I2C_SendByte(unsigned char Byte)
{
    unsigned char i;
    for (i = 0; i < 8; i++)
    {
        // 提取最高位，并放到 SDA 线上
        if (Byte & 0x80)
            I2C_SDA = 1;
        else
            I2C_SDA = 0;

        Byte <<= 1; // 将数据左移，准备下一次发送

        I2C_Delay();
        I2C_SCL = 1; // SCL 拉高，从机此时读取 SDA 数据
        I2C_Delay();
        I2C_SCL = 0; // SCL 拉低，允许 SDA 改变
        I2C_Delay();
    }
}

/*========================================================
 * 函数：I2C_ReceiveByte
 * 功能：接收一个字节 (高位先行)
 *======================================================*/
unsigned char I2C_ReceiveByte(void)
{
    unsigned char Byte = 0x00;
    unsigned char i;

    I2C_SDA = 1; // 主机释放 SDA 线，准备读取从机数据

    for (i = 0; i < 8; i++)
    {
        Byte <<= 1; // 数据左移，腾出最低位

        I2C_Delay();
        I2C_SCL = 1; // SCL 拉高，从机把数据放到 SDA 上
        I2C_Delay();

        if (I2C_SDA == 1) // 读取 SDA 线上的数据
        {
            Byte |= 0x01; // 如果为 1，最低位置 1
        }

        I2C_SCL = 0; // SCL 拉低，准备下一次读取
        I2C_Delay();
    }
    return Byte;
}

/*========================================================
 * 函数：I2C_SendAck
 * 功能：主机发送应答信号
 * 参数：AckBit - 0为应答(ACK)，1为非应答(NACK)
 *======================================================*/
void I2C_SendAck(unsigned char AckBit)
{
    if (AckBit == 0)
        I2C_SDA = 0; // 应答：拉低 SDA
    else
        I2C_SDA = 1; // 非应答：拉高 SDA

    I2C_Delay();
    I2C_SCL = 1; // 产生第 9 个时钟脉冲
    I2C_Delay();
    I2C_SCL = 0;
    I2C_Delay();
}

/*========================================================
 * 函数：I2C_ReceiveAck
 * 功能：主机接收从机的应答信号
 * 返回：0 - 应答(ACK)，1 - 非应答(NACK)
 *======================================================*/
unsigned char I2C_ReceiveAck(void)
{
    unsigned char AckBit;

    I2C_SDA = 1; // 主机必须释放 SDA 线，否则从机无法拉低它
    I2C_Delay();

    I2C_SCL = 1; // 产生第 9 个时钟脉冲
    I2C_Delay();

    AckBit = I2C_SDA; // 读取 SDA 线的电平

    I2C_SCL = 0; // 钳住总线，结束应答周期
    I2C_Delay();

    return AckBit;
}