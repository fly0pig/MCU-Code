#include "Delay.h"
#include "LCD1602.h"
#include "UART.h"
#include <STC89C5xRC.h>
#include "LED.h"

void main(void)
{
    unsigned char cmd;
    unsigned char hex_val;

    Delay_Init();   
    LCD_Init();     
    Uart1_Init();   

    P2 = 0xFF; // 初始化全灭 (低电平点亮)
    UART_SendString("Text Mode Ready.\r\n");
    UART_SendString("Send '1'~'8' for single LED.\r\n");
    UART_SendString("Send '0x66' for multi-LED.\r\n");

    while (1)
    {
        if (UART_RxFlag == 1)
        {
            /*--------------------------------------------
             * 判断是不是 "0x" 或 "0X" 开头的十六进制指令
             *--------------------------------------------*/
            if (UART_RxBuffer[0] == '0' && (UART_RxBuffer[1] == 'x' || UART_RxBuffer[1] == 'X'))
            {
                // 调用 UART 模块自带的解析函数
                hex_val = UART_StringToHex((char *)UART_RxBuffer);
                
                // 直接赋值给 P2 口
                P2 = hex_val; 
                
                UART_SendString("Hex P2 Set OK\r\n");
            }
            /*--------------------------------------------
             * 如果不是 "0x" 开头，走原来的单字符逻辑
             *--------------------------------------------*/
            else
            {
                cmd = UART_RxBuffer[0];

                switch (cmd)
                {
                    case '1':
                        LED_Toggle(1); // 翻转 P2.0
                        UART_SendString("LED1 Toggled\r\n");
                        break;
                    case '2':
                        LED_Toggle(2);
                        UART_SendString("LED2 Toggled\r\n");
                        break;
                    case '3':
                        LED_Toggle(3);
                        UART_SendString("LED3 Toggled\r\n");
                        break;
                    case '4':
                        LED_Toggle(4);
                        UART_SendString("LED4 Toggled\r\n");
                        break;
                    case '5':
                        LED_Toggle(5);
                        UART_SendString("LED5 Toggled\r\n");
                        break;
                    case '6':
                        LED_Toggle(6);
                        UART_SendString("LED6 Toggled\r\n");
                        break;
                    case '7':
                        LED_Toggle(7);
                        UART_SendString("LED7 Toggled\r\n");
                        break;
                    case '8':
                        LED_Toggle(8);
                        UART_SendString("LED8 Toggled\r\n");
                        break;
                    case '0':
                        P2 ^= 0xFF;  // 全灭
                        UART_SendString("All LEDs OFF\r\n");
                        break;
                    default:
                        UART_SendString("Invalid Command\r\n");
                        break;
                }
            }

            // 处理完毕，清空接收缓冲区
            UART_ClearRxBuffer(); 
        }
    }
}