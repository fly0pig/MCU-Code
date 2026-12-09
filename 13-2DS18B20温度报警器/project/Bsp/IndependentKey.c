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
 * 函数：IndependentKey_GetEvent
 * 功能：带边沿检测的按键扫描
 * 返回：0 表示无新按键按下，1~4 表示对应的按键刚被按下
 * 
 * 说明：
 *   1. 内部使用 static 变量记忆上一次的电平状态
 *   2. 只有从“未按下(0)”变为“按下(1)”的那一瞬间，才会返回键码
 *   3. 按住不放，只会触发一次，必须松开再按才会再次触发
 *======================================================*/
unsigned char IndependentKey_GetEvent(void)
{
    // ★ static：只初始化一次，函数退出后值依然保留
    static unsigned char last_key = 0; 
    unsigned char current_key = 0;

    // 1. 获取当前瞬时按键状态
    if (KEY1 == 0) current_key = 1;
    else if (KEY2 == 0) current_key = 2;
    else if (KEY3 == 0) current_key = 3;
    else if (KEY4 == 0) current_key = 4;

    // 2. 边沿检测核心逻辑
    if (last_key == 0 && current_key != 0)
    {
        // 上次是 0(没按)，这次是 1(按了) -> 产生了一次“按下事件”
        last_key = current_key; // 更新记忆
        return current_key;     // 返回按下的键码 (只触发这一瞬间)
    }

    // 3. 其他情况（一直按着、或者一直没按），更新记忆并返回 0
    last_key = current_key;
    return 0; 
}