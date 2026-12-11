#include "Delay.h"
#include <STC12C5A60S2.H>
#include "LCDDisplayClock.h"



void main(void)
{
    Delay_Init(); // 定时器初始化，必须最先
    LCD_Init();
    
    DisplayTime(2, 1); // 先显示初始时间

    while(1)
    {
        // 检查 1 秒标志位是否到了
        if(Flag_1s == 1)
        {
            Flag_1s = 0; // 进门第一件事：关门（清除标志）
            
            Clock_Tick(2, 1, 24); // 让时间走 1 秒并刷新屏幕
        }
        
        // ★ 以后你随时可以在这里加按键扫描，完全不会被阻塞
        // if(IndependentKey() == 1) { ... }
    }
}