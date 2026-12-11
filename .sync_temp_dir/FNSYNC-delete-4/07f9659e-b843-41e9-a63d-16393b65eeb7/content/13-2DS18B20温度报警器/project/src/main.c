#include "AT24C02.h"
#include "Buzzer.h"
#include "DS18B20.h"
#include "Delay.h"
#include "IndependentKey.h"
#include "LCD1602.h"
#include <MATH.H>
#include <STC12C5A60S2.H>

// ★ 注意：你的 Buzzer.h 里应该已经定义了 sbit Buzzer = P2^5;
// 这句宏定义其实可以删掉，如果留着可能会和头文件里的定义冲突。
#define Buzzer P25

/*========================================================
 * 全局变量定义
 *======================================================*/
float temperature, TempShow; // temperature: 当前实际温度; TempShow: 用于显示负数时的绝对值
int TempHight = 20;          // 当前运行的上限温度 (默认 20)
int TempLow = 10;            // 当前运行的下限温度 (默认 10)
int THight;                  // 从 EEPROM 读出的初始上限
int TLow;                    // 从 EEPROM 读出的初始下限
int flage = 0;               // 标志位：用于短暂清除 LCD 上的提示信息

/*========================================================
 * 函数：Delay_Soft_ms
 * 功能：纯软件毫秒级延时 (不依赖中断，防止在关中断时死锁)
 *======================================================*/
void Delay_Soft_ms(unsigned int ms)
{
    unsigned int i, j;
    for (i = 0; i < ms; i++)
    {
        // 300 是经验值，在 STC12 1T 模式下大概等于 1ms
        for (j = 0; j < 300; j++)
            ;
    }
}

/*========================================================
 * 函数：Delay1000ms
 * 功能：精准 1 秒延时 (通过 STC-ISP 软件自动生成的代码)
 *======================================================*/
void Delay1000ms(void) //@11.0592MHz
{
    unsigned char data i, j, k;

    i = 43;
    j = 6;
    k = 203;
    do
    {
        do
        {
            while (--k)
                ;
        } while (--j);
    } while (--i);
}

/*========================================================
 * 函数：GetIntegerPartLength
 * 功能：获取温度整数部分有几位 (用于动态对齐显示)
 *======================================================*/
unsigned char GetIntegerPartLength(float temperature)
{
    unsigned char length = 0;
    unsigned int integerPart = (unsigned int)temperature; // 获取整数部分

    if (integerPart == 0)
    {
        return 1; // 整数部分为0时，长度为1
    }

    while (integerPart != 0)
    {
        integerPart /= 10; // 去掉最后一位数字
        length++;          // 长度加1
    }

    return length;
}

/*========================================================
 * 函数：ThermometerDisplay
 * 功能：在 LCD 上显示温度值，支持动态前移，防止空格难看
 * 参数：PointLocation (小数点后保留几位), temperature (温度值)
 *======================================================*/
void ThermometerDisplay(int PointLocation, float temperature)
{
    unsigned char integerPartLength = GetIntegerPartLength(temperature);
    // 获取小数部分 (注意：pow 函数极其消耗单片机资源，仅做测试可用，商业项目建议用乘法代替)
    unsigned int fractionalPart = (unsigned int)((temperature - (int)temperature) * pow(10, PointLocation));

    if (PointLocation < 0 || PointLocation > 4)
    {
        LCD_ShowString(2, 1, "Invalid Point Location");
        return;
    }

    // 负数处理
    if (temperature < 0)
    {
        TempShow = -temperature;
        LCD_ShowString(1, 6, "-");                                                // 显示负号
        LCD_ShowNum(1, 6 + integerPartLength, (int)TempShow, integerPartLength);  // 显示整数部分 (紧贴负号)
        LCD_ShowString(1, 6 + integerPartLength, ".");                            // 显示小数点
        LCD_ShowNum(1, 6 + integerPartLength + 1, fractionalPart, PointLocation); // 显示小数部分
    }
    // 正数处理 (紧凑前移)
    else
    {
        LCD_ShowNum(1, 6, (int)temperature, integerPartLength);                   // 显示整数部分 (紧贴冒号)
        LCD_ShowString(1, 6 + integerPartLength, ".");                            // 显示小数点
        LCD_ShowNum(1, 6 + integerPartLength + 1, fractionalPart, PointLocation); // 显示小数部分
    }
}

/*========================================================
 * 函数：SetTempLimit
 * 功能：独立按键处理函数，用于修改上下限并保存
 *======================================================*/
void SetTempLimit(unsigned char Key)
{
    if (Key >= 1 && Key <= 4)
    {
        switch (Key)
        {
        case 1: // 按键1：上限增加
            TempHight++;
            if (TempHight > 125)
            {
                TempHight = 125;
                LCD_ShowString(1, 13, "TH:H"); // 提示：已达到物理上限
                flage = 1;
            }
            else if (TempHight <= TempLow) // 边界保护：上限不能小于等于下限
            {
                TempHight = TempLow + 1; // ★ 建议改为 +1，强行拉开差距
                LCD_ShowString(1, 13, "TH:L");
                flage = 1;
            }
            break;

        case 2: // 按键2：上限减少
            TempHight--;
            if (TempHight < -55) // DS18B20 的物理下限是 -55℃
            {
                TempHight = -55;
                LCD_ShowString(1, 13, "TH:L");
                flage = 1;
            }
            else if (TempHight <= TempLow)
            {
                TempHight = TempLow + 1; // ★ 同样建议改为 +1
                LCD_ShowString(1, 13, "TH:L");
                flage = 1;
            }
            break;

        case 3: // 按键3：下限增加
            TempLow++;
            if (TempLow >= TempHight)
            {
                TempLow = TempHight - 1; // 边界保护
                LCD_ShowString(1, 13, "TL:H");
                flage = 1;
            }
            break;

        case 4: // 按键4：下限减少
            TempLow--;
            if (TempLow <= -55)
            {
                TempLow = -55;
                LCD_ShowString(1, 13, "TL:L");
                flage = 1;
            }
            else if (TempLow >= TempHight) // ★ 新增保护，防止下限超上限
            {
                TempLow = TempHight - 1;
                LCD_ShowString(1, 13, "TL:H");
                flage = 1;
            }
            break;

        default:
            LCD_ShowString(1, 13, "ERR");
            flage = 1;
            break;
        }

        // ★ 注意：每次按按键都直接写 EEPROM，如果手抖按得极快，会缩短 EEPROM 寿命。
        // 优化方案：加个防抖延时，或者判断只有在按键松手时才存。
        AT24C02_WriteByte(1, (unsigned char)TempHight);
        AT24C02_WriteByte(2, (unsigned char)TempLow);
    }
}

/*========================================================
 * 主函数
 *======================================================*/
void main(void)
{
    /*------------------------------------------------
     * 1. 系统初始化
     *------------------------------------------------*/
    LCD_Init();    // 初始化 LCD1602
    Buzzer_Init(); // 初始化蜂鸣器引脚 (强推挽，非常关键)

    // 显示固定 UI 框架
    LCD_ShowString(1, 1, "Temp:");
    LCD_ShowString(2, 1, "TH:");
    LCD_ShowString(2, 7, "TL:");

    DS18B20_Init();               // 初始化 DS18B20 温度传感器
    DS18B20_ConvertTemperature(); // 启动第一次温度转换
    Delay1000ms();                // 延时 1 秒，等待第一次转换完成（DS18B20 需要 750ms）

    /*------------------------------------------------
     * 2. 从 EEPROM 读取断电前的设置
     *------------------------------------------------*/
    THight = (signed char)AT24C02_ReadByte(1); // 强转 signed char 还原负数
    TLow = (signed char)AT24C02_ReadByte(2);

    // 数据合法性校验（防止全新的空芯片全是 0xFF，或者数据损坏）
    // ★ 这里原代码有个 Bug：你的校验条件写成了 `TempLow >= -55`，应该判断刚刚读出来的 `TLow`。
    if (THight <= 125 && TLow >= -55 && THight >= TLow)
    {
        TempHight = THight;
        TempLow = TLow;
    }

    // 首次开机显示一次上下限
    LCD_ShowSignedNum(2, 4, TempHight, 3);
    LCD_ShowSignedNum(2, 10, TempLow, 3);

    /*------------------------------------------------
     * 3. 主循环
     *------------------------------------------------*/
    while (1)
    {
        // 任务 1：读取并显示当前温度
        DS18B20_ConvertTemperature();            // 发送转换指令
        temperature = DS18B20_ReadTemperature(); // 读回温度值
        ThermometerDisplay(4, temperature);      // 保留 4 位小数显示

        // 任务 2：按键扫描与处理
        SetTempLimit(IndependentKey_GetEvent()); // 只有按键按下才会执行里面的代码

        // 按键可能导致数值变化，重新刷新显示上下限
        LCD_ShowSignedNum(2, 4, TempHight, 3);
        LCD_ShowSignedNum(2, 10, TempLow, 3);

        // 任务 3：报警逻辑（独立节奏版）
        if (temperature > TempHight)
        {
            LCD_ShowString(1, 14, "T:H"); // 提示高温
            Buzzer_Beep(100);             // 响 100ms。由于主循环没有额外的延时，它会马上接着响，形成急促的滴-滴-滴
        }
        else if (temperature < TempLow)
        {
            LCD_ShowString(1, 14, "T:L"); // 提示低温
            Buzzer_Beep(200);             // 响 200ms。频率相对较低
        }
        else
        {
            // 温度正常
            if (flage == 0)
            {
                LCD_ShowString(1, 14, "   "); // 清空超限提示
            }
            Buzzer = 1; // 强制拉高，确保静音

            // ★ 之前你一直说屏幕闪烁、按键卡顿，这里加了 100ms 延时非常关键。
            // 它控制了主循环的刷新频率。但是在高温报警时，代码不会走到这里，
            // 所以报警时主循环会全速空跑，滴-滴-滴的声音会非常急促。
            Delay_Soft_ms(100);
        }

        // 任务 4：清除错误提示（如 TH:H 等提示只显示一瞬间）
        if (flage)
        {
            flage = 0;
            LCD_ShowString(1, 14, "    ");
        }
    }
}