#ifndef __UART_H__
#define __UART_H__

#include <STC12C5A60S2.H>

/*========================================================
 * 串口通信模块 (基于定时器1)
 * 默认配置：4800bps @ 11.0592MHz 晶振
 *======================================================*/

/* 接收缓冲区大小 */
#define UART_RX_MAX_LEN 32

/* 对外暴露的接收变量 */
extern unsigned char UART_RxBuffer[UART_RX_MAX_LEN]; // 接收缓存数组
extern unsigned char UART_RxIndex;                   // 当前接收到的字节数
extern bit UART_RxFlag;                              // 接收完成标志(收到回车符时置1)

/* 初始化串口 (包含中断开启) */
void Uart1_Init(void);

/* 发送单个字节 */
void UART_SendByte(unsigned char Byte);

/* 发送一个字符串 (以 '\0' 结尾) */
void UART_SendString(char *String);

/* 发送 0x00 ~ 0xFF 的测试数据 (带延时) */
void UART_SendTestData(void);

/* 清空接收缓冲区 */
void UART_ClearRxBuffer(void);

/*========================================================
 * 新增：将 "0x66" 这样的字符串转换为 0x66 数值
 * 说明：传入的字符串必须以 "0x" 或 "0X" 开头
 *======================================================*/
unsigned char UART_StringToHex(char *str);

#endif