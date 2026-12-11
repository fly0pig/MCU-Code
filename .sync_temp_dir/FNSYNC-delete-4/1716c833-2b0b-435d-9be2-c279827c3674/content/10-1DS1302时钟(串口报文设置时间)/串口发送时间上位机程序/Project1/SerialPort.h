#ifndef __SERIAL_PORT_H__
#define __SERIAL_PORT_H__

/*========================================================
 * 电脑端串口通信模块 (Windows API)
 *======================================================*/

 /* 打开串口并配置参数 (如 "COM6", 4800) */
int Serial_Open(const char* portName, int baudRate);

/* 发送字符串 */
void Serial_SendString(const char* str);

/* 关闭串口 */
void Serial_Close(void);

#endif
