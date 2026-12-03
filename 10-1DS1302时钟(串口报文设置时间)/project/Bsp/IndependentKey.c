#include "IndependentKey.h"
#include "Delay.h"
#include <STC12C5A60S2.H>

/* 按键引脚定义 */
sbit KEY1 = P3 ^ 1;
sbit KEY2 = P3 ^ 0;
sbit KEY3 = P3 ^ 2;
sbit KEY4 = P3 ^ 3;

/*========================================================
 * 函数：IndependentKey
 * 功能：阻塞版按键扫描，消抖 + 等待释放
 * 返回：0 无键，1~4 对应按键
 *======================================================*/
unsigned char IndependentKey(void)
{
    unsigned char KeyNumber = 0;

    if (KEY1 == 0)
    {
        Delay(20);
        if (KEY1 == 0)
        {
            KeyNumber = 1;
            while (KEY1 == 0)
                ;
            Delay(20);
        }
    }

    if (KEY2 == 0)
    {
        Delay(20);
        if (KEY2 == 0)
        {
            KeyNumber = 2;
            while (KEY2 == 0)
                ;
            Delay(20);
        }
    }

    if (KEY3 == 0)
    {
        Delay(20);
        if (KEY3 == 0)
        {
            KeyNumber = 3;
            while (KEY3 == 0)
                ;
            Delay(20);
        }
    }

    if (KEY4 == 0)
    {
        Delay(20);
        if (KEY4 == 0)
        {
            KeyNumber = 4;
            while (KEY4 == 0)
                ;
            Delay(20);
        }
    }

    return KeyNumber;
}

/*========================================================
 * 函数：IndependentKey_NoWait
 * 功能：非阻塞版按键扫描，只返回当前按下的键
 * 返回：0 无键，1~4 对应按键
 *
 * 说明：
 *   1. 不消抖、不等待释放，只读当前引脚电平
 *   2. 配合 10ms 轮询，本身就有消抖效果
 *   3. 按住不放会一直返回同一个键码，
 *      需要在调用处做"边沿检测"（上次0、这次非0才触发）
 *======================================================*/
unsigned char IndependentKey_NoWait(void)
{
    if (KEY1 == 0)
        return 1;
    if (KEY2 == 0)
        return 2;
    if (KEY3 == 0)
        return 3;
    if (KEY4 == 0)
        return 4;

    return 0;
}