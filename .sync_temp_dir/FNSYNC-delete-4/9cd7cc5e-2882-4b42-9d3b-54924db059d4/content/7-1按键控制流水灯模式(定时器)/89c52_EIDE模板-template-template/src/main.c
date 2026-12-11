#include "Delay.h"
#include "IndependentKey.h"
#include "LED.h"
#include <LCD1602.h>
#include <STC89C5xRC.h>

void main(void)
{
    while (1)
    {
        /* 定时器延时初始化，必须最先 */
        Delay_Init();

        /* LCD1602 初始化，用于冲突提示 */
        LCD_Init();

        /*------------------------------------------------
         * 启动滚动流水灯：
         *   按键1切换方向，每个灯亮 300ms
         *------------------------------------------------*/
        RunningLED_ToggleDir(1, 500);

        /* 正常情况不会执行到这里（函数内部无限循环） */
        while (1);
    }
}