#include "AT24C02.h"
#include "IndependentKey.h"
#include "LCD1602.h"
#include <STC12C5A60S2.H>

unsigned int Data = 0;    // 读取数据中转
unsigned int KeyCode = 0; // 按键码中转

void main()
{

    LCD_Init();
    Delay_Init();

    LCD_ShowNum(1, 1, KeyCode, 5);

    while (1)
    {
        switch (IndependentKey_GetEvent())
        {
        case 1: // 按下第一个按键数字增加
            KeyCode++;
            KeyCode %= 65536;
            LCD_ShowNum(1, 1, KeyCode, 5);

            break;
        case 2:
            
            if (KeyCode == 0)
                KeyCode = 65536;
            KeyCode--;
            LCD_ShowNum(1, 1, KeyCode, 5);

            break;
        case 3:                                     // 按下第三个按键写入数据
            AT24C02_WriteByte(0x01, KeyCode / 256); // 写入高字节
            AT24C02_WriteByte(0x00, KeyCode % 256); // 写入低字节
            
            LCD_ShowString(2, 1, "Write OK!");
            Delay(1000);
            LCD_ShowString(2, 1, "          ");
            break;
        case 4:
            Data = AT24C02_ReadByte(0x00);       // 读取低字节
            Data |= AT24C02_ReadByte(0x01)<< 8; // 读取高字节并组合
            LCD_ShowNum(1, 1, Data, 5); // 显示读取的数据
            LCD_ShowString(2, 1, "Read OK!");
            Delay(1000);
            LCD_ShowString(2, 1, "          ");
            break;
        }
    }
}