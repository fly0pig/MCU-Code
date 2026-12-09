#include "OneWire.h"

/*========================================================
 * 文件：OneWire.c
 * 功能：单总线通信底层驱动 (适配 DS18B20)
 * 
 * 核心要点：
 *  1. 1-Wire 对微秒级时序要求极其苛刻，必须用精准延时。
 *  2. 每次操作前必须关闭中断（EA=0），防止定时器中断打断时序。
 *  3. 使用 old_EA 保存并恢复中断状态，避免破坏系统整体逻辑。
 *======================================================*/

/*========================================================
 * 微秒级延时函数组 (依据 11.0592MHz STC12 1T 模式生成)
 *======================================================*/
void Delay500us(void) //@11.0592MHz
{
    unsigned char data i, j;
    i = 6; 
    j = 93;
    do { while (--j); } while (--i);
}

void Delay70us(void) //@11.0592MHz
{
    unsigned char data i;
    _nop_(); _nop_(); // 空指令微调时间
    i = 190;
    while (--i);
}

void Delay50us(void) //@11.0592MHz
{
	unsigned char data i;
	_nop_();
	i = 135;
	while (--i);
}

// 新增：30us 延时用于稳定读取应答信号
void Delay30us(void) 
{
    unsigned char data i;
    _nop_(); _nop_();
    i = 80;
    while (--i);
}

void Delay10us(void) //@11.0592MHz
{
	unsigned char data i;
	_nop_(); _nop_(); _nop_();
	i = 24;
	while (--i);
}

void Delay5us(void) //@11.0592MHz
{
	unsigned char data i;
	_nop_(); _nop_(); _nop_();
	i = 10;
	while (--i);
}

// ==========================================
// 以下为单总线核心通信协议
// ==========================================

/*========================================================
 * 函数：OneWire_Init
 * 功能：主机发送复位脉冲，并检测从机（DS18B20）的应答
 * 返回：0 - 存在应答（设备在线），1 - 无应答（设备离线）
 *======================================================*/
unsigned char OneWire_Init(void)
{
    unsigned char AckBit;
    unsigned char old_EA = EA; // ★ 1. 备份当前总中断状态
    
    EA = 0; // ★ 2. 关闭总中断，保证接下来的微秒级时序绝对不被打断
    
    OneWire_DQ = 1; // 主机拉高总线
    _nop_(); _nop_();
    
    OneWire_DQ = 0; // 3. 主机拉低总线，持续时间超过 480us 作为复位信号
    Delay500us();        
    
    OneWire_DQ = 1; // 4. 主机释放总线，等待从机应答
    Delay30us();    // ★ 优化：等待 30us，此时 DS18B20 内部会主动将总线拉低（发出应答）
    
    AckBit = OneWire_DQ; // 5. 读取总线电平。如果是 0，说明从机应答了
    Delay500us();        // 6. 等待复位/应答时序完全结束
    
    EA = old_EA;    // ★ 7. 恢复之前的中断状态，不破坏系统的运行
    return AckBit;       
}

/*========================================================
 * 函数：OneWire_WriteBit
 * 功能：向总线写入 1 个 Bit（写 0 和写 1 的低电平时长不同）
 *======================================================*/
void OneWire_WriteBit(unsigned char Bit)
{
   unsigned char old_EA = EA;// ★ 1. 备份当前总中断状态
    EA = 0; // 关中断保护时序
    
    OneWire_DQ = 0; // 所有写操作都必须先拉低总线，产生写时隙
    Delay10us();    // 保持低电平 10us
    
    // ★ 核心：这里决定了写 0 还是写 1
    // 如果 Bit 是 1，此时拉高总线，DS18B20 读到的就是 1
    // 如果 Bit 是 0，继续拉低总线，DS18B20 读到的就是 0
    OneWire_DQ = Bit; 
    
    Delay50us();    // 保持电平直到 60us 周期结束（10+50=60us）
    OneWire_DQ = 1; // 释放总线，准备下一次通信
    
    EA = old_EA;;
}

/*========================================================
 * 函数：OneWire_ReadBit
 * 功能：从总线读取 1 个 Bit
 *======================================================*/
unsigned char OneWire_ReadBit(void)
{
    unsigned char data Bit;
    unsigned char old_EA = EA;
    EA = 0; 
    
    OneWire_DQ = 0; // 主机拉低总线，产生读时隙
    Delay5us();     // 保持低电平 5us 以上（告诉从机我要读数据了）
    
    OneWire_DQ = 1; // 主机释放总线，把控制权交给从机
    Delay5us();     // ★ 等待 5us，此时从机应该已经把数据放在总线上了
    
    Bit = OneWire_DQ; // ★ 采样时刻：读取当前总线上的电平（0 或 1）
    
    Delay50us();    // 等待读时隙周期结束
    EA = old_EA;
    return Bit;     
}

/*========================================================
 * 函数：OneWire_WriteByte
 * 功能：写入一个字节（协议规定：低位在前，高位在后）
 *======================================================*/
void OneWire_WriteByte(unsigned char Byte)
{
    unsigned char i;
    for (i = 0; i < 8; i++)
    {
        // 每次只取最低位 (Bit 0) 发送
        OneWire_WriteBit(Byte & 0x01); 
        Byte >>= 1; // 右移一位，将下一位挪到 Bit 0 的位置
    }
}

/*========================================================
 * 函数：OneWire_ReadByte
 * 功能：读取一个字节（同样低位在前）
 *======================================================*/
unsigned char OneWire_ReadByte(void)
{
    unsigned char i, Byte = 0;
    for (i = 0; i < 8; i++)
    {
        Byte >>= 1; // 先右移腾出最高位 (Bit 7)
        
        if (OneWire_ReadBit()) // 读取 1 位数据
        {
            Byte |= 0x80; // 如果读到的是 1，则把刚腾出来的最高位设为 1
        }
        // 如果读到的是 0，最高位保持默认的 0 即可
    }
    return Byte; 
}