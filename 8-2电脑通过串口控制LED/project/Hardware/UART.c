#include "UART.h"
#include "Delay.h"

/*========================================================
 * 文件：UART.c
 * 功能：串口通信底层驱动 (含中断接收)
 *======================================================*/

/* 定义接收变量 */
unsigned char UART_RxBuffer[UART_RX_MAX_LEN];
unsigned char UART_RxIndex = 0;
bit UART_RxFlag = 0;

/*========================================================
 * 函数：Uart1_Init
 * 功能：初始化串口1，波特率 4800bps @ 11.0592MHz
 *======================================================*/
void Uart1_Init(void)
{
    PCON &= 0x7F; // 波特率不倍速
    SCON = 0x50;  // 8位数据, 模式1, 允许接收 (REN=1)

    TMOD &= 0x0F; // 清除定时器1的模式位
    TMOD |= 0x20; // 设置定时器1为模式2 (8位自动重装载)
    TL1 = 0xFA;   // 4800bps 初值
    TH1 = 0xFA;   // 4800bps 重载值
    ET1 = 0;      // 禁止定时器1中断
    TR1 = 1;      // 定时器1开始计时
    EA = 1;       // 启动所有中断
    ES = 1;       // 开启串口中断 (接收必须开启)
    // 注意：EA = 1 (总中断) 已经在 Delay_Init() 里开启过了
}

/*========================================================
 * 函数：UART_SendByte
 * 功能：串口发送单个字节
 *======================================================*/
void UART_SendByte(unsigned char Byte)
{
    SBUF = Byte;
    while (TI == 0)
        ; // 等待发送完成
    TI = 0;
}

/*========================================================
 * 函数：UART_SendString
 * 功能：串口发送字符串
 *======================================================*/
void UART_SendString(char *String)
{
    while (*String != '\0')
    {
        UART_SendByte((unsigned char)*String);
        String++;
    }
}

/*========================================================
 * 函数：UART_ClearRxBuffer
 * 功能：清空接收缓冲区 (主函数处理完数据后调用)
 *======================================================*/
void UART_ClearRxBuffer(void)
{
    unsigned char i;
    for (i = 0; i < UART_RX_MAX_LEN; i++)
    {
        UART_RxBuffer[i] = 0;
    }
    UART_RxIndex = 0;
    UART_RxFlag = 0; // 清除接收完成标志
}

/*========================================================
 * 函数：UART_SendTestData
 * 功能：发送 0x00 ~ 0xFF 的测试数据
 *======================================================*/
void UART_SendTestData(void)
{
    unsigned int i;
    for (i = 0x00; i <= 0xFF; i++)
    {
        UART_SendByte((unsigned char)i);
        Delay(500);
    }
}

/*========================================================
 * 函数：UART_ISR (串口中断服务函数)
 * 功能：硬件自动调用，当收到数据或发送完成时进入
 * 中断号：4 (串口1)
 *======================================================*/
void UART_ISR(void) interrupt 4
{
    /*------------------------------------------------
     * 注意：千万不要在这里写 if(TI==1) TI=0;
     * 因为主函数是在轮询等待 TI，如果在中断里清除了，
     * 主函数会死锁在 while(TI==0) 里！
     *------------------------------------------------*/

    /*------------------------------------------------
     * 处理接收中断
     *------------------------------------------------*/
    if (RI == 1)
    {
        unsigned char rx_data = SBUF; // 读取接收到的数据
        RI = 0;                       // 硬件标志位，必须软件清零！

        // 防止缓冲区溢出
        if (UART_RxIndex < (UART_RX_MAX_LEN - 1))
        {
            UART_RxBuffer[UART_RxIndex] = rx_data;
            UART_RxIndex++;
        }

        // 如果收到回车符 (\r) 或 换行符 (\n)，则认为一帧文本数据接收完毕
        if (rx_data == '\r' || rx_data == '\n')
        {
            if (UART_RxIndex > 0 && UART_RxBuffer[UART_RxIndex - 1] == '\r')
            {
                UART_RxBuffer[UART_RxIndex - 1] = '\0'; // 剔除回车符
            }
            else
            {
                UART_RxBuffer[UART_RxIndex] = '\0';
            }
            UART_RxFlag = 1;
        }
    }
}

/*========================================================
 * 函数：UART_StringToHex
 * 功能：将 "0x66" 这样的字符串，转换为数值 0x66 (即 102)
 * 参数：str —— 指向字符串 "0x66" 的指针
 * 返回：解析后的 8 位十六进制数值
 *======================================================*/
unsigned char UART_StringToHex(char *str)
{
    unsigned char value = 0;
    unsigned char i = 2; // 跳过前面的 '0' 和 'x'
    unsigned char c;

    // 如果前两个字符不是 "0x" 或 "0X"，直接返回 0
    if (str[0] != '0' || (str[1] != 'x' && str[1] != 'X'))
    {
        return 0;
    }

    // 遍历后面的字符
    while (str[i] != '\0')
    {
        c = str[i];

        // 遇到非法字符（比如空格），直接跳出
        if (!((c >= '0' && c <= '9') ||
              (c >= 'A' && c <= 'F') ||
              (c >= 'a' && c <= 'f')))
        {
            break;
        }

        // 把已解析的数值左移 4 位，腾出低 4 位
        value = value << 4;

        // 如果是数字 '0'~'9'
        if (c >= '0' && c <= '9')
        {
            value += (c - '0');
        }
        // 如果是大写字母 'A'~'F'
        else if (c >= 'A' && c <= 'F')
        {
            value += (c - 'A' + 10);
        }
        // 如果是小写字母 'a'~'f'
        else if (c >= 'a' && c <= 'f')
        {
            value += (c - 'a' + 10);
        }

        i++;
    }

    return value;
}

// ... (后面的中断函数 UART_ISR 保持不变) ...