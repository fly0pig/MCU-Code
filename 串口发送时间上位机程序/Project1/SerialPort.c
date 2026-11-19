#define _CRT_SECURE_NO_WARNINGS 
#include "SerialPort.h"
#include <stdio.h>
#include <windows.h>
#include <string.h>

/* 静态全局句柄，仅在当前文件内有效，防止外部误操作 */
static HANDLE hSerial = INVALID_HANDLE_VALUE;

/*========================================================
 * 函数：Serial_Open
 * 功能：打开并配置串口
 *======================================================*/
int Serial_Open(const char* portName, int baudRate)
{
    char fullPortName[20];
    // Windows API 要求 COM10 及以上必须加 "\\\\.\\" 前缀，加上兼容性更好
    sprintf(fullPortName, "\\\\.\\%s", portName);

    hSerial = CreateFileA(fullPortName,
        GENERIC_READ | GENERIC_WRITE,
        0, 0, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);

    if (hSerial == INVALID_HANDLE_VALUE) {
        printf("打开串口 %s 失败！请检查是否被串口助手占用。\n", portName);
        return 0;
    }

    // 获取当前参数
    DCB dcbSerialParams = { 0 };
    dcbSerialParams.DCBlength = sizeof(dcbSerialParams);
    if (!GetCommState(hSerial, &dcbSerialParams)) {
        printf("获取串口状态失败！\n");
        CloseHandle(hSerial);
        return 0;
    }

    // 配置参数 (8位数据, 无校验, 1停止位)
    dcbSerialParams.BaudRate = baudRate;
    dcbSerialParams.ByteSize = 8;
    dcbSerialParams.StopBits = ONESTOPBIT;
    dcbSerialParams.Parity = NOPARITY;

    if (!SetCommState(hSerial, &dcbSerialParams)) {
        printf("配置串口参数失败！\n");
        CloseHandle(hSerial);
        return 0;
    }

    printf("串口 %s 打开成功，波特率: %d\n", portName, baudRate);
    return 1;
}

/*========================================================
 * 函数：Serial_SendString
 * 功能：向串口发送字符串
 *======================================================*/
void Serial_SendString(const char* str)
{
    if (hSerial != INVALID_HANDLE_VALUE) {
        DWORD bytesWritten;
        // ★ 修复 C4267 警告：加一个 (DWORD) 强制类型转换
        WriteFile(hSerial, str, (DWORD)strlen(str), &bytesWritten, NULL);
    }
}

/*========================================================
 * 函数：Serial_Close
 * 功能：关闭串口释放资源
 *======================================================*/
void Serial_Close(void)
{
    if (hSerial != INVALID_HANDLE_VALUE) {
        CloseHandle(hSerial);
        hSerial = INVALID_HANDLE_VALUE;
        printf("串口已关闭。\n");
    }
}