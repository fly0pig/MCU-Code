#ifndef __LCD1602_H__
#define __LCD1602_H__

/*========================================================
 * 文件：LCD1602.h
 * 功能：LCD1602 液晶屏驱动头文件
 * 说明：
 *   1. 使用前需确保硬件接线与本文件的引脚定义一致
 *   2. 所有函数均针对 8位并行接口、两行显示模式
 *======================================================*/

#include <STC12C5A60S2.H>  // STC12 系列单片机寄存器定义
#include <STRING.H>         // 字符串相关函数支持

/*--------------------------------------------------------
 * 引脚定义 (根据 A2 开发板实际接线)
 *--------------------------------------------------------*/
sbit LCD_RS = P2 ^ 6;       // 数据/命令选择：0=写命令，1=写数据
sbit LCD_RW = P2 ^ 5;       // 读/写选择：0=写，1=读 (本驱动只写不读，恒为0)
sbit LCD_E  = P2 ^ 7;       // 使能信号：高脉冲锁存数据，下降沿生效

// 8位数据端口，接 P0 口
// 注：命名 LCD_DatePort 是沿用了你的代码拼写，实际含义为 DataPort
#define LCD_DatePort P0

/*--------------------------------------------------------
 * 底层控制函数
 *--------------------------------------------------------*/

// 初始化 LCD1602（设置显示模式、开显示、清屏）
void LCD_Init(void);

// 向 LCD 写入控制指令（RS=0）
void LCD_WriteCommand(unsigned char Command);

// 向 LCD 写入一个字节的数据（RS=1）
// 注：原 .c 文件中实现了此函数，头文件补上声明防止警告
void LCD_WriteData(unsigned char Data);

// 设置光标位置
// Line：行号(1~2)；Column：列号(1~16)
void LCD_SetCursor(unsigned char Line, unsigned char Column);

/*--------------------------------------------------------
 * 字符与字符串显示函数
 *--------------------------------------------------------*/

// 在指定行列显示一个字符
// Line：行号(1~2)；Column：列号(1~16)；Char：要显示的字符(ASCII)
void LCD_ShowChar(unsigned char line, unsigned char Column, unsigned char Char);

// 从指定位置开始显示字符串（以 '\0' 结尾）
// Line：行号；Column：列号；String：字符串指针
void LCD_ShowString(unsigned char Line, unsigned char Column, unsigned char *String);

/*--------------------------------------------------------
 * 数字显示函数
 *--------------------------------------------------------*/

// 显示无符号十进制整数（自动跳过前导0）
// Line：行号；Column：列号；Number：数值范围 0~65535
void LCD_ShowUnsignedNum(unsigned char Line, unsigned char Column, unsigned int Number);

// 显示有符号十进制整数（正数不加符号，负数带 '-'）
// Line：行号；Column：列号；Number：数值范围 -32768~32767
void LCD_ShowSignedNum(unsigned char Line, unsigned char Column, int Number);

// 固定显示4位十六进制数（不足补0，如 0x0A 显示 000A）
// Line：行号；Column：列号；Number：数值范围 0~65535
void LCD_ShowHexNum4(unsigned char Line, unsigned char Column, unsigned int Number);

// 显示二进制数（只显示有效位，跳过前导0；0 显示为 "0"）
// Line：行号；Column：列号；Number：数值范围 0~65535（最多16位）
void LCD_ShowBinNum(unsigned char Line, unsigned char Column, unsigned int Number);

#endif