#include "AT24C02.h"
#include "Delay.h"
#include "IndependentKey.h"
#include "LCD1602.h"
#include "SevenSegment.h"
#include <STC12C5A60S2.H>

/*========================================================
 * 全局变量定义
 *======================================================*/
unsigned char minute = 0;   // 当前分钟
unsigned char second = 0;   // 当前秒钟
unsigned char millisec = 0; // 当前毫秒(实际是10ms节拍，即0.01秒)

// 用于暂存从 EEPROM 读出来的数据
unsigned char MinuteRead = 0;
unsigned char SecondRead = 0;
unsigned char MillisecRead = 0;

unsigned char KeyNum = 0;          // 存储当前键码
static unsigned char KeyCount = 0; // 1ms计数器，用于凑齐 20ms 扫描一次按键
bit isRunning = 0;                 // ★ 核心状态机：0 为暂停，1 为运行中

/*========================================================
 * 函数：StopwatchDisplay
 * 功能：将时间数据显示到数码管上
 *======================================================*/
void StopwatchDisplay(unsigned char min, unsigned char sec, unsigned char ms)
{
    // ★ 核心：既然 pos=1 是最右边，那么高位（分钟）就要放在最左边（pos=7, 8）
    
    // 1. 分钟（放在最左边）
    SevenSeg_ShowNum(8, min / 10); // 分钟十位 (最左)
    SevenSeg_ShowNum(7, min % 10); // 分钟个位

    SevenSeg_ShowNum(6, SEG_DASH); // 分隔符 '-'

    // 2. 秒钟（放在中间）
    SevenSeg_ShowNum(5, sec / 10); // 秒十位
    SevenSeg_ShowNum(4, sec % 10); // 秒个位

    SevenSeg_ShowNum(3, SEG_DASH); // 分隔符 '-'

    // 3. 厘秒（放在最右边）
    SevenSeg_ShowNum(2, ms / 10);  // 毫秒十位
    SevenSeg_ShowNum(1, ms % 10);  // 毫秒个位 (最右)
}

/*========================================================
 * 函数：Stopwatch_Tick
 * 功能：秒表计时核心逻辑
 * 说明：每次收到 10ms 节拍时，毫秒加1，并处理进位
 *======================================================*/
void Stopwatch_Tick(void)
{
    // 依赖定时器产生的 10ms 标志位
    if (Flag_10ms)
    {
        Flag_10ms = 0; // 进门立刻清零，防止重复执行
        millisec++;

        if (millisec >= 100) // 满 100 毫秒（10ms * 100 = 1秒）
        {
            millisec = 0;
            second++;

            if (second >= 60) // 满 60 秒
            {
                second = 0;
                minute++;

                if (minute >= 60) // 满 60 分
                {
                    minute = 0; // 此时可以视需求做一个小时，或者循环
                }
            }
        }
    }
}

/*========================================================
 * 主函数
 *======================================================*/
void main()
{
    // 1. 初始化外设
    Delay_Init();     // 开启 1ms 定时器中断
    LCD_Init();       // 初始化 LCD
    SevenSeg_Clear(); // 清空数码管显示

    // 2. 死循环（时间片轮询引擎）
    while (1)
    {
        /*------------------------------------------------
         * 任务 1：秒表计时 (仅当 isRunning == 1 时执行)
         *------------------------------------------------*/
        if (isRunning)
        {
            Stopwatch_Tick(); // 只有处于运行状态，时间才会增加
        }

        /*------------------------------------------------
         * 任务 2：数码管刷新 (无条件执行)
         * ★ 避坑点：不管是否按了按键，每圈都要刷新屏幕。
         * 这是解决你原代码中“不按键屏幕就不动”的关键。
         *------------------------------------------------*/
        StopwatchDisplay(minute, second, millisec);

        /*------------------------------------------------
         * 任务 3：按键扫描 (每 20ms 执行一次，实现软件消抖)
         *------------------------------------------------*/
        if (Flag_1ms) // 每 1ms 进来一次
        {
            Flag_1ms = 0; // 清除 1ms 标志
            KeyCount++;   // 计数器加 1

            if (KeyCount >= 20) // 数了 20 次，说明 20ms 过去了
            {
                KeyCount = 0; // 计数器清零

                // 扫描按键事件 (前面集成了边沿检测，按住不放只返回一次)
                KeyNum = IndependentKey_GetEvent();

                // 如果有新按键按下
                if (KeyNum != 0)
                {
                    switch (KeyNum)
                    {
                    case 1: // 【按键 1】：开始 / 暂停
                        // 用取反操作，按一下变成 1（运行），再按一下变成 0（暂停）
                        isRunning = !isRunning;
                        break;

                    case 2: // 【按键 2】：清零
                        // ★ 安全校验：必须处于暂停状态才能清零
                        if (!isRunning)
                        {
                            minute = 0;
                            second = 0;
                            millisec = 0;
                            LCD_ShowString(1, 1, "TimeCleared!");
                        }
                        else
                        {
                            LCD_ShowString(1, 1, "StopFirst!");
                        }
                        break;

                    case 3: // 【按键 3】：保存到 EEPROM
                        // 只有暂停时才能保存，防止保存一个一直在变的数
                        if (!isRunning)
                        {
                            AT24C02_WriteByte(0x00, minute);   // 存分
                            AT24C02_WriteByte(0x01, second);   // 存秒
                            AT24C02_WriteByte(0x02, millisec); // 存毫秒
                            LCD_ShowString(1, 1, "TimeSaved!");
                        }
                        else
                        {
                            LCD_ShowString(1, 1, "StopFirst!");
                        }
                        break;

                    case 4: // 【按键 4】：从 EEPROM 读取
                        // 1. 把数据从 EEPROM 读出来
                        MinuteRead = AT24C02_ReadByte(0x00);
                        SecondRead = AT24C02_ReadByte(0x01);
                        MillisecRead = AT24C02_ReadByte(0x02);

                        // 2. 覆盖到当前显示的变量上
                        minute = MinuteRead;
                        second = SecondRead;
                        millisec = MillisecRead;

                        // 3. ★ 避坑点：读取后强制暂停。
                        // 否则如果你在运行状态下按了读取，读出来的时间会立刻被 Tick 继续加走，导致你看到的数字不是存的数字。
                        isRunning = 0;

                        LCD_ShowString(1, 1, "TimeRead!");
                        break;
                    }
                }
            }
        }
    }
}