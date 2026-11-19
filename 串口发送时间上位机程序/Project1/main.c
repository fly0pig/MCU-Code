#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <windows.h>  // 为了使用 Sleep()
#include <time.h>
#include "SerialPort.h"

/*========================================================
 * 函数：Get_Formatted_Time
 * 功能：获取当前时间，按指定协议格式化
 * 新格式：2026 11 19 18 55 00 4\r\n
 *======================================================*/
void Get_Formatted_Time(char* buffer, int bufferSize)
{
    time_t rawtime;
    struct tm* timeinfo;
    int wday;

    time(&rawtime);
    timeinfo = localtime(&rawtime);

    // C语言中 tm_wday 是 0-6（0=周日，1=周一），转换为 1-7
    wday = (timeinfo->tm_wday == 0) ? 7 : timeinfo->tm_wday;

    // ★ 修改这里：纯数字，空格分隔
    sprintf(buffer, "%04d %02d %02d %02d %02d %02d %d\r\n",
        timeinfo->tm_year + 1900,
        timeinfo->tm_mon + 1,
        timeinfo->tm_mday,
        timeinfo->tm_hour,
        timeinfo->tm_min,
        timeinfo->tm_sec,
        wday);
}

/*========================================================
 * 主函数
 *======================================================*/
int main()
{
    char txBuffer[64];

    // 1. 打开串口 (请根据实际情况修改 COM 口和波特率)
    if (!Serial_Open("COM7", 4800)) {
        return 1;
    }

    printf("上位机对时程序已启动，按 Ctrl+C 停止...\n\n");

    // 2. 无限循环，每隔 1 秒对时一次
    while (1)
    {
        // 获取电脑系统时间
        Get_Formatted_Time(txBuffer, sizeof(txBuffer));

        // 通过串口发送给单片机
        Serial_SendString(txBuffer);

        // 在电脑屏幕上打印出来，方便调试
        printf("已发送对时信息: %s", txBuffer);

        // 暂停 1000 毫秒 (1秒)
        Sleep(1000);
    }

    // 3. 安全退出 (虽然死循环跳不到这里，但这是好习惯)
    Serial_Close();
    return 0;
}