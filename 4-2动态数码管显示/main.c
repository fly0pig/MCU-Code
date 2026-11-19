#include <STC12C5A60S2.H>

void Uart1_Init(void)
{
    SCON = 0x50;
    AUXR |= 0x40; 
    AUXR &= 0xFE; 
    TMOD &= 0x0F; 
    TMOD |= 0x00; 
    TL1 = 0xC0; // 4800bps @ 11.0592MHz
    TH1 = 0xFD; 
    TR1 = 1;
    // ★ 注意：这里不开启 EA 和 ES（不用中断）
}

void UART_SendByte(unsigned char Byte)
{
    SBUF = Byte;
    while (TI == 0);
    TI = 0;
}

void UART_SendString(char *String)
{
    while (*String != '\0') {
        UART_SendByte((unsigned char)*String);
        String++;
    }
}

void Delay_ms(unsigned int ms) // 简单的软件延时
{
    unsigned int i, j;
    for(i=0; i<ms; i++)
        for(j=0; j<110; j++);
}

void main(void)
{
    Uart1_Init();
    
    while(1)
    {
        UART_SendString("Hello World!\r\n");
        Delay_ms(1000); 
    }
}