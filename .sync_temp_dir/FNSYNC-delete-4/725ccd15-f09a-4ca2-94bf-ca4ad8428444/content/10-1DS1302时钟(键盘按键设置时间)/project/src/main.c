#include "DS1302.h"
#include "Delay.h"
#include "IndependentKey.h"
#include "LCD1602.h"
#include <STC12C5A60S2.H>

/*========================================================
 * 全局变量定义
 *======================================================*/
// 按顺序对应：年, 月, 日, 时, 分, 秒, 星期, am_pm(24小时制填0)
// 结构体变量，用于暂存从 DS1302 读出的时间，或准备写入的时间
DS1302_Time_t NowTime = {23, 11, 19, 14, 30, 0, 7, 0};

/*========================================================
 * 状态机宏定义
 * 使用宏定义可以让代码可读性更强，一眼看出状态含义
 *======================================================*/
#define STATE_NORMAL 0  // 0: 正常走时模式
#define STATE_SETTING 1 // 1: 设置时间模式

unsigned char CurrentState = STATE_NORMAL; // 当前系统所处状态
unsigned char SetProject = 1;              // 当前调整的项目：1年，2月，3日，4周，5时，6分，7秒
unsigned char BlinkFlag = 1;               // 闪烁标志：1正常显示，0显示空白（用于制造视觉闪烁）

/*========================================================
 * 函数：GetDaysInMonth
 * 功能：获取某年某月有多少天（完美解决大小月及闰年问题）
 * 参数：year - 年份（00-99），month - 月份（1-12）
 * 返回：该月的天数（28, 29, 30, 31）
 *======================================================*/
unsigned char GetDaysInMonth(unsigned char year, unsigned char month)
{
    // 1. 处理特殊的2月
    if (month == 2)
    {
        // 闰年判断规则：能被4整除且不能被100整除，或者能被400整除
        if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
            return 29; // 闰年2月29天
        return 28;     // 平年2月28天
    }
    // 2. 处理小月（4, 6, 9, 11月），每月30天
    if (month == 4 || month == 6 || month == 9 || month == 11)
        return 30;

    // 3. 其余为大月，每月31天
    return 31;
}

/*========================================================
 * 函数：Real_timeShowTime
 * 功能：刷新 LCD1602 屏幕显示
 * 核心逻辑：如果当前正在设置某个项目，且 BlinkFlag 为 0，则显示空格（闪烁）
 *======================================================*/
void Real_timeShowTime(void)
{
    /*------------------------------------------------
     * 第1行显示：年-月-日
     * 语法：if (正处于该项目 && 需要闪烁隐藏) 显示空格; else 显示数字;
     *------------------------------------------------*/
    if (SetProject == 1 && BlinkFlag == 0)
        LCD_ShowString(1, 1, "  ");
    else
        LCD_ShowNum(1, 1, NowTime.year, 2);
    LCD_ShowChar(1, 3, '-');
    if (SetProject == 2 && BlinkFlag == 0)
        LCD_ShowString(1, 4, "  ");
    else
        LCD_ShowNum(1, 4, NowTime.month, 2);
    LCD_ShowChar(1, 6, '-');
    if (SetProject == 3 && BlinkFlag == 0)
        LCD_ShowString(1, 7, "  ");
    else
        LCD_ShowNum(1, 7, NowTime.date, 2);

    /*------------------------------------------------
     * 第1行右侧显示：星期
     *------------------------------------------------*/
    if (SetProject == 4 && BlinkFlag == 0)
    {
        LCD_ShowString(1, 10, "   "); // 正在设置星期，闪烁时显示空格
    }
    else
    {
        // 正常显示对应英文缩写
        switch (NowTime.week)
        {
        case 1:
            LCD_ShowString(1, 10, "Mon");
            break;
        case 2:
            LCD_ShowString(1, 10, "Tue");
            break;
        case 3:
            LCD_ShowString(1, 10, "Wed");
            break;
        case 4:
            LCD_ShowString(1, 10, "Thu");
            break;
        case 5:
            LCD_ShowString(1, 10, "Fri");
            break;
        case 6:
            LCD_ShowString(1, 10, "Sat");
            break;
        case 7:
            LCD_ShowString(1, 10, "Sun");
            break;
        default:
            LCD_ShowString(1, 10, "err");
            break; // 异常保护
        }
    }

    /*------------------------------------------------
     * 第2行显示：时:分:秒
     *------------------------------------------------*/
    if (SetProject == 5 && BlinkFlag == 0)
        LCD_ShowString(2, 1, "  ");
    else
        LCD_ShowNum(2, 1, NowTime.hour, 2);
    LCD_ShowChar(2, 3, ':');
    if (SetProject == 6 && BlinkFlag == 0)
        LCD_ShowString(2, 4, "  ");
    else
        LCD_ShowNum(2, 4, NowTime.min, 2);
    LCD_ShowChar(2, 6, ':');
    if (SetProject == 7 && BlinkFlag == 0)
        LCD_ShowString(2, 7, "  ");
    else
        LCD_ShowNum(2, 7, NowTime.sec, 2);
}

/*========================================================
 * 主函数：状态机核心
 *======================================================*/
void main()
{
    unsigned char key;              // 存放当前读到的键码
    unsigned int blink_count = 500; // 闪烁计数器，用于控制闪烁频率单位(ms)

    /* 1. 系统初始化 */
    Delay_Init();                 // 定时器初始化
    LCD_Init();                   // 屏幕初始化
    DS1302_Init();                // RTC 芯片引脚初始化
    DS1302_SetTime(&NowTime, 24); // 把默认时间写进芯片

    /* 2. 死循环（状态机引擎） */
    while (1)
    {
        // 每一个循环都去读一次按键
        // (IndependentKey 内部自带松手检测，不会连按)
        key = IndependentKey();

        // 根据当前状态，执行不同的逻辑
        switch (CurrentState)
        {
        /*================================================
         * 状态 0：正常走时模式
         *==============================================*/
        case STATE_NORMAL:
            if (key == 1)
            {
                // 【状态切换】按下按键1：进入设置模式
                CurrentState = STATE_SETTING;
                SetProject = 1; // 默认从第一项“年”开始设置
                BlinkFlag = 1;  // 进入时先保持全亮，随后开始闪烁
                blink_count = 0;
            }
            else
            {
                // 【正常逻辑】读取芯片时间，刷新屏幕
                // 注意：这里每循环一次就读一次，所以秒钟是实时跳动的
                DS1302_GetTime(&NowTime);
                Real_timeShowTime();
            }
            break;

        /*================================================
         * 状态 1：设置时间模式
         *==============================================*/
        case STATE_SETTING:
            // 注意：这里没有调用 DS1302_GetTime()，所以时间处于“暂停”状态

            if (key == 1)
            {
                // 【状态切换】再次按下按键1：确认保存，退出设置
                DS1302_SetTime(&NowTime, 24); // 把修改后的时间写回芯片
                CurrentState = STATE_NORMAL;  // 回到正常模式
                BlinkFlag = 1;                // 恢复常亮标志

                // 清屏一次，防止从设置模式退出时，屏幕上残留闪烁的空格
                LCD_ShowString(1, 1, "                ");
                LCD_ShowString(2, 1, "                ");
            }
            else if (key == 2)
            {
                // 【数值递增】按下按键2：当前选中的项目 +1
                switch (SetProject)
                {
                // 使用 if 判断边界，避免 unsigned char 减到负数后变成 255 的溢出问题
                case 1:
                    NowTime.year++;
                    if (NowTime.year > 99)
                        NowTime.year = 0;
                    break;
                case 2:
                    NowTime.month++;
                    if (NowTime.month > 12)
                        NowTime.month = 1;
                    break;
                case 3:
                    NowTime.date++;
                    // 利用我们写的函数，判断是否超过了当月最大天数
                    if (NowTime.date > GetDaysInMonth(NowTime.year, NowTime.month))
                        NowTime.date = 1;
                    break;
                case 4:
                    NowTime.week++;
                    if (NowTime.week > 7)
                        NowTime.week = 1;
                    break;
                case 5:
                    NowTime.hour++;
                    if (NowTime.hour > 23)
                        NowTime.hour = 0;
                    break;
                case 6:
                    NowTime.min++;
                    if (NowTime.min > 59)
                        NowTime.min = 0;
                    break;
                case 7:
                    NowTime.sec++;
                    if (NowTime.sec > 59)
                        NowTime.sec = 0;
                    break;
                }
            }
            else if (key == 3)
            {
                // 【数值递减】按下按键3：当前选中的项目 -1
                switch (SetProject)
                {
                case 1:
                    if (NowTime.year == 0)
                        NowTime.year = 99;
                    else
                        NowTime.year--;
                    break;
                case 2:
                    if (NowTime.month == 1)
                        NowTime.month = 12;
                    else
                        NowTime.month--;
                    break;
                case 3:
                    // 如果已经是1号，再减就变成上个月的最后一天
                    if (NowTime.date == 1)
                        NowTime.date = GetDaysInMonth(NowTime.year, NowTime.month);
                    else
                        NowTime.date--;
                    break;
                case 4:
                    if (NowTime.week == 1)
                        NowTime.week = 7;
                    else
                        NowTime.week--;
                    break;
                case 5:
                    if (NowTime.hour == 0)
                        NowTime.hour = 23;
                    else
                        NowTime.hour--;
                    break;
                case 6:
                    if (NowTime.min == 0)
                        NowTime.min = 59;
                    else
                        NowTime.min--;
                    break;
                case 7:
                    if (NowTime.sec == 0)
                        NowTime.sec = 59;
                    else
                        NowTime.sec--;
                    break;
                }
            }
            else if (key == 4)
            {
                // 【切换项目】按下按键4：移动到下一个要设置的项目
                SetProject++;
                if (SetProject > 7)
                    SetProject = 1; // 1~7 循环
            }

            /*------------------------------------------------
             * 闪烁核心控制区
             * 每循环 10 次（配合下方 Delay(30) 约等于 300ms），
             * 翻转一次 BlinkFlag，产生 1.5Hz 左右的闪烁频率
             *------------------------------------------------*/
            blink_count++;
            if (blink_count >= 10)
            {
                blink_count = 0;
                BlinkFlag = !BlinkFlag; // 1变0，0变1
            }

            Real_timeShowTime(); // 调用刷新函数，此时选中的项目会一黑一亮地闪烁
            Delay(30);           // 必须加小延时，否则单片机跑太快，肉眼看不见闪烁，按键也过于灵敏
            break;
        }
    }
}