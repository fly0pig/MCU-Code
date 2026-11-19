#include <STC12C5A60S2.H>

void Uart1_Init(void)
{
    SCON = 0x50;        // 8位数据, 模式1, 允许接收
    AUXR |= 0x40;       // ★ 定时器1 跑 1T 模式
    AUXR &= 0xFE;       // ★ 用定时器1做波特率
    TMOD &= 0x0F;       
    TMOD |= 0x20;       // ★ 定时器1，模式2 (8位自动重载)
    
    TL1 = 0xB8;         // ★ 1T 模式 4800bps 初值
    TH1 = 0xB8;         
    
    TR1 = 1;            
}

void main(void)
{
    Uart1_Init();

    while(1)
    {
        SBUF = 'A';
        while(TI == 0);
        TI = 0;
        
        // 简单的软件延时
        {
            unsigned int i = 20000;
            while(i--);
        }
    }
}