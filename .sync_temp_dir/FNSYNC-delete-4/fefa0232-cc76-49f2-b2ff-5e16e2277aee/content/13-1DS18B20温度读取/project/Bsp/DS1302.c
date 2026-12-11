
#include <STC12C5A60S2.H>
#include "DS1302.h"
#include <intrins.h>
#include "UART.h"

// 包含 _nop_() 空指令

/*========================================================
 * 文件：DS1302.c
 * 功能：实时时钟芯片 DS1302 驱动 (适配 STC12 1T高速单片机)
 *======================================================*/

/*========================================================
 * 内部私有函数：微秒级极短延时
 * 说明：STC12 是 1T 单片机，如果不加延时，SCLK 的高低电平
 * 变化太快，DS1302 反应不过来，会导致读出的数据全是乱的。
 *======================================================*/
static void DS1302_Delay_us(void)
{
    _nop_();
    _nop_();
    _nop_();
    _nop_();
}

/*========================================================
 * 内部私有函数：十进制转 BCD 码
 * 说明：十进制 23 -> 十六进制 0x23
 *======================================================*/
static unsigned char DecToBcd(unsigned char dec)
{
    return ((dec / 10) << 4) | (dec % 10);
}

/*========================================================
 * 内部私有函数：BCD 码转十进制
 * 说明：十六进制 0x23 -> 十进制 23
 *======================================================*/
static unsigned char BcdToDec(unsigned char bcd)
{
    return ((bcd >> 4) * 10) + (bcd & 0x0F);
}

/*========================================================
 * 函数：DS1302_Init
 * 功能：初始化引脚状态
 *======================================================*/
void DS1302_Init(void)
{
    DS1302_CE   = 0; // 初始不使能芯片
    DS1302_SCLK = 0; // 时钟线拉低
}

/*========================================================
 * 函数：DS1302_WriteByte
 * 功能：向 DS1302 写入一个字节（低位在前，上升沿写入）
 *======================================================*/
void DS1302_WriteByte(unsigned char Command, unsigned char Data)
{
    unsigned char i;

    DS1302_CE   = 0; // 先拉低复位通信
    DS1302_SCLK = 0;
    DS1302_CE   = 1; // ★ 拉高使能，整个期间保持高电平

    // 1. 写入命令字 (8位)
    for (i = 0; i < 8; i++) {
        DS1302_IO = Command & 0x01; // 提取最低位
        Command >>= 1;              // 数据右移

        DS1302_SCLK = 1; // ★ 上升沿写入
        DS1302_Delay_us();
        DS1302_SCLK = 0; // 恢复低电平
    }

    // 2. 写入数据 (8位)
    for (i = 0; i < 8; i++) {
        DS1302_IO = Data & 0x01;
        Data >>= 1;

        DS1302_SCLK = 1; // ★ 上升沿写入
        DS1302_Delay_us();
        DS1302_SCLK = 0;
    }

    DS1302_CE = 0; // 结束通信
}

/*========================================================
 * 函数：DS1302_ReadByte
 * 功能：从 DS1302 读取一个字节（低位在前，下降沿读出）
 *======================================================*/
unsigned char DS1302_ReadByte(unsigned char Command)
{
    unsigned char i;
    unsigned char Data = 0x00;

    DS1302_CE   = 0;
    DS1302_SCLK = 0;
    DS1302_CE   = 1; // 拉高使能

    // 1. 写入命令字
    for (i = 0; i < 8; i++) {
        DS1302_IO = Command & 0x01;
        Command >>= 1;

        DS1302_SCLK = 1;
        DS1302_Delay_us();
        DS1302_SCLK = 0;
    }

    // 2. 读取数据
    for (i = 0; i < 8; i++) {
        Data >>= 1; // 腾出最高位
        if (DS1302_IO) {
            Data |= 0x80; // 如果IO为高，最高位置1
        }

        DS1302_SCLK = 1;
        DS1302_Delay_us();
        DS1302_SCLK = 0; // ★ 产生下降沿，DS1302 输出下一位数据
        DS1302_Delay_us();
    }

    DS1302_CE = 0;
    DS1302_IO = 0; // 释放总线
    return Data;
}

/*========================================================
 * 函数：DS1302_SetTime
 * 功能：设置时间（支持 12/24 小时制）
 * 参数：hour   - 统一传入 0~23 的标准 24 小时制时间
 *       format - 直接填入 12 或 24（填入其他值默认按 24 处理）
 *======================================================*/
void DS1302_SetTime(DS1302_Time_t *time, unsigned char format)
{
    unsigned char hour_bcd;
    unsigned char am_pm     = 0;          // 0 = AM, 1 = PM
    unsigned char temp_hour = time->hour; // 从结构体获取绝对小时

    // 1. 判断用户要求的是 12 小时制还是 24 小时制
    if (format == 12) {
        // --- 处理 12 小时制 ---
        if (temp_hour == 0) {
            temp_hour = 12; // 凌晨 0 点显示为 12 AM
            am_pm     = 0;
        } else if (temp_hour == 12) {
            temp_hour = 12; // 中午 12 点显示为 12 PM
            am_pm     = 1;
        } else if (temp_hour > 12) {
            temp_hour -= 12; // 下午时间减去 12 (如 14点 -> 2点)
            am_pm = 1;
        } else {
            am_pm = 0; // 上午时间保持不变 (0~11点)
        }

        // 转换为 BCD 码
        hour_bcd = DecToBcd(temp_hour);

        // 设置 AM/PM 位 (Bit 5)
        if (am_pm == 1) {
            hour_bcd |= 0x20; // 置 1 为 PM
        }

        // 设置 12 小时制标志 (Bit 7 置 1)
        hour_bcd |= 0x80;
    } else {
        // --- 处理 24 小时制 (或者传入非法参数时默认的备用方案) ---
        // 直接转 BCD 码，Bit 7 保持默认的 0
        hour_bcd = DecToBcd(time->hour);
    }

    // 2. 解除写保护
    DS1302_WriteByte(DS1302_WP_W, 0x00);

    // 3. 写入时间数据
    DS1302_WriteByte(DS1302_YEAR_W, DecToBcd(time->year));
    DS1302_WriteByte(DS1302_MON_W, DecToBcd(time->month));
    DS1302_WriteByte(DS1302_DATE_W, DecToBcd(time->date));
    DS1302_WriteByte(DS1302_HOUR_W, hour_bcd); // 写入处理好的小时数据
    DS1302_WriteByte(DS1302_MIN_W, DecToBcd(time->min));
    DS1302_WriteByte(DS1302_SEC_W, DecToBcd(time->sec));
    DS1302_WriteByte(DS1302_WEEK_W, DecToBcd(time->week));

    // 4. 恢复写保护
    DS1302_WriteByte(DS1302_WP_W, 0x80);
}

/*========================================================
 * 函数：DS1302_GetTime (结构体版)
 * 功能：读取时间（统一返回 0~23 的十进制数值，并带出 AM/PM 标志）
 *======================================================*/
void DS1302_GetTime(DS1302_Time_t *time)
{
    unsigned char hour_bcd;

    time->year  = BcdToDec(DS1302_ReadByte(DS1302_YEAR_R));
    time->month = BcdToDec(DS1302_ReadByte(DS1302_MON_R));
    time->date  = BcdToDec(DS1302_ReadByte(DS1302_DATE_R));
    time->min   = BcdToDec(DS1302_ReadByte(DS1302_MIN_R));
    time->sec   = BcdToDec(DS1302_ReadByte(DS1302_SEC_R));
    time->week  = BcdToDec(DS1302_ReadByte(DS1302_WEEK_R));

    // 读取小时寄存器
    hour_bcd = DS1302_ReadByte(DS1302_HOUR_R);

    // 判断芯片内部是不是 12 小时制 (Bit 7 == 1)
    if (hour_bcd & 0x80) {//只有当前为12小时制时才成进入
        // 提取 AM/PM 标志 (Bit 5)
        if (hour_bcd & 0x20) {
            time->am_pm = 1; // PM
        } else {
            time->am_pm = 0; // AM
        }

        // 屏蔽掉 Bit 7 和 Bit 5，只保留低 5 位数值
        hour_bcd &= 0x1F;
        time->hour = BcdToDec(hour_bcd);//得到当前是几点

        // 修复 12 点的转换逻辑，统一转回 24 小时制
        if (time->hour == 12) {//如果当前时间是12点，则有可能是中文12点也有可能是凌晨12点
            time->hour = 0; // 12 AM / 12 PM 先暂时归零
        }
        if (time->am_pm == 1) {//如果从芯片中读取到当前是
            time->hour += 12; // 如果是 PM，则加 12 (12 PM 归零后加12变回12)
        }
    } else {//Bit 7 == 0 当前为24小时制
        // 24 小时制，屏蔽掉保留位 Bit 6
        hour_bcd &= 0x3F;
        time->hour = BcdToDec(hour_bcd);
        time->am_pm = 0; // 24 小时制默认返回 AM
    }
}
// 辅助函数：将两位 ASCII 字符转为数字
unsigned char CharToNum(unsigned char tens, unsigned char units)
{
    return (tens - '0') * 10 + (units - '0');
}

/* 上位机通过串口发送(2026 11 19 19 33 58 4)
                    年    月 日 时 分 秒 星期
    单片机接收到字符串转换为数字，并传入 DS1302_SetTime(y, m, d, hour, min, sec, week, 24);
*/

/*========================================================
 * 函数：UART_SetTimeToDS1302
 * 功能：非阻塞检查串口数据，如果收到合法的对时报文则写入芯片
 * 协议格式："2026 11 19 19 33 58 4\r\n" (共 21 个字符)
 * 
 * 注意：这里去掉了 while(1)，函数执行一次就会退出。
 * 必须在 main 函数的 while(1) 里循环调用！
 *======================================================*/
void UART_SetTimeToDS1302(void)
{
    DS1302_Time_t rxTime; // 在栈上创建一个临时结构体来装数据

    // 1. 没有收到完整一帧数据，直接退出
    if (UART_RxFlag == 0) return;

    // 2. 校验数据长度
    if (UART_RxIndex >= 21) 
    {
        // 提取年份（取后两位：2026 -> 26）
        rxTime.year  = CharToNum(UART_RxBuffer[2], UART_RxBuffer[3]);
        
        rxTime.month = CharToNum(UART_RxBuffer[5], UART_RxBuffer[6]);
        rxTime.date  = CharToNum(UART_RxBuffer[8], UART_RxBuffer[9]);
        
        rxTime.hour  = CharToNum(UART_RxBuffer[11], UART_RxBuffer[12]);
        rxTime.min   = CharToNum(UART_RxBuffer[14], UART_RxBuffer[15]);
        rxTime.sec   = CharToNum(UART_RxBuffer[17], UART_RxBuffer[18]);
        
        rxTime.week  = UART_RxBuffer[20] - '0';

        // 3. 把结构体地址交给底层去写入（24小时制）
        DS1302_SetTime(&rxTime, 24);

        UART_SendString("Time Set OK!\r\n");
    } 
    else 
    {
        UART_SendString("Data Format Error!\r\n");
    }

    // 4. 无论如何，处理完后清空缓冲区，准备下一次接收
    UART_ClearRxBuffer();
}