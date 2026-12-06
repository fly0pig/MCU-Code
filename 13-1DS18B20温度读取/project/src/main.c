#include "DS18B20.h"
#include "Delay.h"
#include "LCD1602.h"
#include <STC12C5A60S2.H>
#include <MATH.H>
float temperature; // 定义全局变量存储温度值

void Delay1000ms(void)	//@11.0592MHz
{
	unsigned char data i, j, k;

	i = 43;
	j = 6;
	k = 203;
	do
	{
		do
		{
			while (--k);
		} while (--j);
	} while (--i);
}


// 显示温度值的函数
void Thermometer(int PointLocation, float temperature)
{
    if (PointLocation < 0 || PointLocation > 4)
    {  
        LCD_ShowString(2, 1, "Invalid Point Location"); // 显示错误信息
        return; // 如果小数点位置不在 1~4 范围内，直接返回
    }
    if (temperature < 0)
    {
        LCD_ShowString(2, 1, "-"); // 显示负号
        temperature = -temperature;
    }
    else
    {
        LCD_ShowString(2, 1, " ");// 显示空格，清除上一位的负号
    }
    LCD_ShowNum(2, 2, (int)temperature, 3);                                                    // 显示整数部分
    LCD_ShowString(2, 5, ".");                                                                 // 显示小数点
    LCD_ShowNum(2, 6, (int)((temperature - (int)temperature) * pow(10, PointLocation)), PointLocation); // 显示小数部分
}

void main(void)
{
   
    LCD_Init();
    LCD_ShowString(1, 1, "Temperature: ");
    DS18B20_Init();
    DS18B20_ConvertTemperature();
    Delay1000ms(); // 延时 1 秒，等待系统稳定
   

    while (1)
    {
        DS18B20_ConvertTemperature();
        temperature = DS18B20_ReadTemperature();
        Thermometer(4, temperature);
    }
}
