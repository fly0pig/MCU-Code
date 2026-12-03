#include "Delay.h"
#include "LCD1602.h"
#include "UART.h"
#include <string.h> // 如果用到了字符串处理函数

void main(void)
{
    Delay_Init();   
    LCD_Init();     
    Uart1_Init();   

    

    while (1)
    {
       
    }
}