#include "AT24C02.h"
#include "DS18B20.h"
#include "Delay.h"
#include "IndependentKey.h"
#include "LCD1602.h"
#include <MATH.H>
#include <STC12C5A60S2.H>
#include "Buzzer.h"

#define Buzzer  P25

float temperature, TempShow; // 定义全局变量存储温度值
int TempHight = 20;
int TempLow = 10;
int THight;
int TLow;
int TimeCount1 = 0; // 500毫秒计数器
int TimeCount2 = 0; // 1秒计数器
int flage = 0;

// ★ 把下面这个函数加进去
void Delay_Soft_ms(unsigned int ms)
{
    unsigned int i, j;
    for (i = 0; i < ms; i++)
    {
        // 如果觉得太慢，把 300 改小；觉得太快，把 300 改大
        for (j = 0; j < 300; j++)
            ;
    }
}

void Delay1000ms(void) // 延时1秒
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
 * 函数：Buzzer_Beep_Once
 * 功能：非阻塞蜂鸣器短鸣（给无源蜂鸣器输出方波，有源也会响）
 * 参数：ms - 响铃时长，建议填 50~100
 *======================================================*/
void Buzzer_Beep_Once(unsigned int ms)
{
    unsigned int i, j;

    // 产生约 2kHz 的方波驱动无源蜂鸣器
    for (i = 0; i < ms; i++)
    {
        for (j = 0; j < 100; j++)
        {
            Buzzer = ~Buzzer;
        }
    }

    // ★ 响完后必须拉高，让蜂鸣器彻底停止（普中板子通常是高电平关闭）
    Buzzer = 1;
}

// 获取温度整数部分的长度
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

// 显示温度值的函数
// PointLocation: 小数点位置，范围：1~4
// temperature: 温度值，范围：-99.999~99.999
void ThermometerDisplay(int PointLocation, float temperature)
{
    unsigned char integerPartLength = GetIntegerPartLength(temperature);                                     // 获取整数部分的长度
    unsigned int fractionalPart = (unsigned int)((temperature - (int)temperature) * pow(10, PointLocation)); // 获取小数部分
    if (PointLocation < 0 || PointLocation > 4)
    {
        LCD_ShowString(2, 1, "Invalid Point Location"); // 显示错误信息
        return;                                         // 如果小数点位置不在 1~4 范围内，直接返回
    }
    if (temperature < 0)
    {
        TempShow = -temperature;
        LCD_ShowString(1, 6, "-");                                                // 显示负号
        LCD_ShowNum(1, 6 + integerPartLength, (int)TempShow, integerPartLength);  // 显示整数部分
        LCD_ShowString(1, 6 + integerPartLength, ".");                            // 显示小数点
        LCD_ShowNum(1, 6 + integerPartLength + 1, fractionalPart, PointLocation); // 显示小数部分
    }
    else
    {
        LCD_ShowNum(1, 6, (int)temperature, integerPartLength);                   // 显示整数部分
        LCD_ShowString(1, 6 + integerPartLength, ".");                            // 显示小数点
        LCD_ShowNum(1, 6 + integerPartLength + 1, fractionalPart, PointLocation); // 显示小数部分
    }
}
// 设置温度范围
void SetTempLimit(unsigned char Key)
{
    if (Key >= 1 && Key <= 4)
    {
        switch (Key)
        {
        case 1: //
            TempHight++;
            if (TempHight > 125)
            {
                TempHight = 125;

                LCD_ShowString(1, 13, "TH:H");
                flage = 1;
            }
            else if (TempHight <= TempLow)
            {
                TempHight = TempLow;
                LCD_ShowString(1, 13, "TH:L");
                flage = 1;
            }
            break;
        case 2:
            TempHight--;
            if (TempHight < -55)
            {
                TempHight = -55;
                LCD_ShowString(1, 13, "TH:L");
                flage = 1;
            }
            else if (TempHight <= TempLow)
            {
                TempHight = TempLow;
                LCD_ShowString(1, 13, "TH:L");
                flage = 1;
            }

            break;
        case 3:
            TempLow++;
            if (TempLow >= TempHight)
            {
                TempLow = TempHight;
                LCD_ShowString(1, 13, "TL:H");
                flage = 1;
            }

            break;
        case 4:
            TempLow--;
            if (TempLow <= -55)
            {
                TempLow = -55;
                LCD_ShowString(1, 13, "TL:L");
                flage = 1;
            }
            break;
        default:
            LCD_ShowString(1, 13, "ERR");
            flage = 1;
            break;
        }
        AT24C02_WriteByte(1, (unsigned char)TempHight);
        AT24C02_WriteByte(2, (unsigned char)TempLow);
    }
}
void main(void)
{

    LCD_Init(); // 初始化 LCD1602
    Buzzer_Init();    // ★ 一定要先初始化！
    LCD_ShowString(1, 1, "Temp:"); // 显示温度提示信息
    LCD_ShowString(2, 1, "TH:");   // 显示温度上限
    LCD_ShowString(2, 7, "TL:");   // 显示温度下限

    DS18B20_Init();               // 初始化 DS18B20 温度传感器
    DS18B20_ConvertTemperature(); // 启动温度转换
    Delay1000ms();                // 延时 1 秒，等待系统稳定
    THight = (signed char)AT24C02_ReadByte(1);
    TLow = (signed char)AT24C02_ReadByte(2);
    // 独立按键控制温度上限和下限的调整按键1上限值增加，按键2减少。按键3下限值增加，按键4减少。、
    if (THight <= 125 && TempLow >= -55 && THight >= TLow)
    {
        TempHight = THight;
        TempLow = TLow;
    }
    LCD_ShowSignedNum(2, 4, TempHight, 3); // 显示上限温度
    LCD_ShowSignedNum(2, 10, TempLow, 3);  // 显示下限温度
    while (1)
    {

        DS18B20_ConvertTemperature();            // 启动温度转换
        temperature = DS18B20_ReadTemperature(); // 读取温度值
        ThermometerDisplay(4, temperature);      // 显示温度值，保留 4 位小数
        LCD_ShowSignedNum(2, 4, TempHight, 3);   // 显示上限温度
        LCD_ShowSignedNum(2, 10, TempLow, 3);    // 显示下限温度

        SetTempLimit(IndependentKey_GetEvent());
        LCD_ShowSignedNum(2, 4, TempHight, 3);
        LCD_ShowSignedNum(2, 10, TempLow, 3);

        /*------------------------------------------------
         * 报警逻辑（独立节奏版）
         *------------------------------------------------*/
        if (temperature > TempHight)
        {
            LCD_ShowString(1, 14, "T:H"); 
            
             Buzzer_Beep(100);     // ★ 高温：响 50ms (2.7kHz)
            
        }
        else if (temperature < TempLow)
        {
            LCD_ShowString(1, 14, "T:L"); 
            
            Buzzer_Beep(200);    // ★ 低温：响 100ms (声音更长)
            
        }
        else
        {
            // 温度正常，清空提示，确保静音
            if (flage == 0) {
                LCD_ShowString(1, 14, "   ");
            }
            Buzzer = 0; 
            
           Delay_Soft_ms(100);
            
        }

        // 清除越界提示
        if (flage)
        {
            flage = 0;
            LCD_ShowString(1, 14, "    ");
        } 
     
    }
}