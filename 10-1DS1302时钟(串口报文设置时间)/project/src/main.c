#include <string.h>
#include "UART.h"
#include "DS1302.h"
#include "Delay.h"
#include "LCD1602.h"
#include <STC12C5A60S2.H>

// 全局时间结构体（随时供读取和显示）
DS1302_Time_t nowTime;

void main(void)
{
    // 1. 所有初始化必须最先执行
    Delay_Init();
    Uart1_Init();
    DS1302_Init();
    LCD_Init();

    // 2. 开机问候
    UART_SendString("System Ready! Waiting for Time...\r\n");

    while(1)
    {
        /*------------------------------------------------
         * 任务 1：处理上位机串口对时 (非阻塞)
         * 这个函数内部没有 while(1) 和死延时。
         * 如果串口收到了数据，它会自动解析并写入 DS1302。
         *------------------------------------------------*/
        UART_SetTimeToDS1302();

        /*------------------------------------------------
         * 任务 2：从 DS1302 读取当前时间
         * 每次循环都读，保证屏幕刷新最快
         *------------------------------------------------*/
        DS1302_GetTime(&nowTime);

        /*------------------------------------------------
         * 任务 3：刷新 LCD1602 屏幕
         *------------------------------------------------*/
        // 显示时间: HH:MM:SS
        LCD_ShowNum(1, 1, nowTime.hour, 2);
        LCD_ShowChar(1, 3, ':');
        LCD_ShowNum(1, 4, nowTime.min, 2);
        LCD_ShowChar(1, 6, ':');
        LCD_ShowNum(1, 7, nowTime.sec, 2);

        // 显示日期: 20YY-MM-DD
        LCD_ShowString(2, 1, "20");
        LCD_ShowNum(2, 3, nowTime.year, 2);
        LCD_ShowChar(2, 5, '-');
        LCD_ShowNum(2, 6, nowTime.month, 2);
        LCD_ShowChar(2, 8, '-');
        LCD_ShowNum(2, 9, nowTime.date, 2);
    }
}