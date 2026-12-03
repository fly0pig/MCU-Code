#include "LED.h"
#include "Delay.h"
#include "IndependentKey.h"
#include "LCD1602.h"

/*========================================================
 * LED 引脚定义（低电平点亮）
 *======================================================*/
sbit LED1 = P2^0;
sbit LED2 = P2^1;
sbit LED3 = P2^2;
sbit LED4 = P2^3;
sbit LED5 = P2^4;
sbit LED6 = P2^5;
sbit LED7 = P2^6;
sbit LED8 = P2^7;

/* 按键检测步长：10ms，兼顾灵敏度与 CPU 占用 */
#define TICK_MS 10

/*========================================================
 * 按键占用表
 * KeyInUse[1]~KeyInUse[4] 对应按键1~4
 * 1 表示已被某个流水函数占用，0 表示空闲
 * 用于键位冲突检测
 *======================================================*/
static unsigned char KeyInUse[5] = {0, 0, 0, 0, 0};


/*========================================================
 * 函数：LED_On
 * 功能：点亮指定编号的 LED
 *======================================================*/
void LED_On(unsigned char num)
{
    switch(num)
    {
        case 1: LED1 = 0; break;
        case 2: LED2 = 0; break;
        case 3: LED3 = 0; break;
        case 4: LED4 = 0; break;
        case 5: LED5 = 0; break;
        case 6: LED6 = 0; break;
        case 7: LED7 = 0; break;
        case 8: LED8 = 0; break;
        default: break;
    }
}


/*========================================================
 * 函数：LED_Off
 * 功能：熄灭指定编号的 LED
 *======================================================*/
void LED_Off(unsigned char num)
{
    switch(num)
    {
        case 1: LED1 = 1; break;
        case 2: LED2 = 1; break;
        case 3: LED3 = 1; break;
        case 4: LED4 = 1; break;
        case 5: LED5 = 1; break;
        case 6: LED6 = 1; break;
        case 7: LED7 = 1; break;
        case 8: LED8 = 1; break;
        default: break;
    }
}

/*========================================================
 * 函数：LED_OffRange
 * 功能：熄灭指定范围内所有 LED
 *======================================================*/
void LED_Toggle(unsigned char LEDNum)
{
    switch (LEDNum)
    {
        case 1: LED1 = ~LED1; break;
        case 2: LED2 = ~LED2; break;
        case 3: LED3 = ~LED3; break;
        case 4: LED4 = ~LED4; break;
        case 5: LED5 = ~LED5; break;
        case 6: LED6 = ~LED6; break;
        case 7: LED7 = ~LED7; break;
        case 8: LED8 = ~LED8; break;
        default: break;
    }
}
/*========================================================
 * 函数：LED_OffRange
 * 功能：熄灭指定范围内所有 LED
 *======================================================*/
void LED_OffRange(unsigned char start_led, unsigned char end_led)
{
    unsigned char i;

    for(i = start_led; i <= end_led; i++)
    {
        LED_Off(i);
    }
}


/*========================================================
 * 函数：RunningLED_UntilKey
 * 功能：范围内流水，直到指定按键按下
 *       （加入键位冲突检测）
 *======================================================*/


 
void RunningLED_UntilKey(unsigned char key_num,
                         unsigned int interval_ms,
                         unsigned char start_led,
                         unsigned char end_led)
{
    unsigned char key;
    unsigned char current_led;
    unsigned int cnt = 0;
    unsigned int threshold;

    /* 参数保护 */
    if(start_led < 1) start_led = 1;
    if(end_led > 8)   end_led = 8;
    if(start_led > end_led) return;
    if(key_num < 1 || key_num > 4)
    {
        LCD_ShowString(1, 1, "Key Error   ");
        Delay(1000);
        return;
    }

    /* 键位冲突检测 */
    if(KeyInUse[key_num])
    {
        LCD_ShowString(1, 1, "Key Conflict");
        Delay(1000);
        return;
    }

    /* 占用按键 */
    KeyInUse[key_num] = 1;

    threshold = interval_ms / TICK_MS;
    if(threshold == 0) threshold = 1;

    LED_OffRange(1, 8);
    current_led = start_led;
    LED_On(current_led);

    while((key = IndependentKey()) != key_num)
    {
        Delay(TICK_MS);
        cnt++;

        if(cnt >= threshold)
        {
            cnt = 0;
            LED_Off(current_led);
            current_led++;
            if(current_led > end_led) current_led = start_led;
            LED_On(current_led);
        }
    }

    LED_OffRange(start_led, end_led);

    /* 释放按键 */
    KeyInUse[key_num] = 0;
}


/*========================================================
 * 函数：RunningLED_ToggleDir
 * 功能：LED1~LED8 滚动流水，指定按键切换方向
 *
 * 方向切换逻辑（退一步再反向）：
 *   当前灯 current_led，方向 dir（1=向右，-1=向左）
 *   按下切换键时：
 *       1. 熄灭当前灯
 *       2. current_led -= dir（退一步）
 *       3. dir = -dir（方向翻转）
 *       4. 边界回绕（1~8）
 *       5. 点亮新位置灯
 *       6. cnt 清零，重新计时
 *
 * 验证：
 *   current=5, dir=1  → current=4, dir=-1，第4灯亮，向左 ✓
 *   current=5, dir=-1 → current=6, dir=1， 第6灯亮，向右 ✓
 *   current=1, dir=1  → current=8, dir=-1，第8灯亮，向左 ✓
 *   current=8, dir=-1 → current=1, dir=1， 第1灯亮，向右 ✓
 *======================================================*/
void RunningLED_ToggleDir(unsigned char dir_key, unsigned int interval_ms)
{
    unsigned char key;
    unsigned char last_key = 0;     /* 上一次扫描到的键，用于边沿检测 */
    unsigned char current_led;
    unsigned int cnt = 0;
    unsigned int threshold;
    signed char dir;                /* 1=向右(1→8)，-1=向左(8→1) */

    /*------------------------------------------------
     * 参数检查
     *------------------------------------------------*/
    if(dir_key < 1 || dir_key > 4)
    {
        LCD_ShowString(1, 1, "Key Error   ");
        Delay(1000);
        return;
    }

    /*------------------------------------------------
     * 键位冲突检查
     *------------------------------------------------*/
    if(KeyInUse[dir_key])
    {
        LCD_ShowString(1, 1, "Key Conflict");
        Delay(1000);
        return;
    }

    /* 占用按键 */
    KeyInUse[dir_key] = 1;

    /*------------------------------------------------
     * 计算切换阈值
     *------------------------------------------------*/
    threshold = interval_ms / TICK_MS;
    if(threshold == 0) threshold = 1;

    /*------------------------------------------------
     * 起始状态：全部熄灭，第1灯亮，方向向右
     *------------------------------------------------*/
    LED_OffRange(1, 8);
    current_led = 1;
    dir = 1;
    LED_On(current_led);

    /*------------------------------------------------
     * 主循环：按键边沿检测 + 流水切换
     *------------------------------------------------*/
    while(1)
    {
        key = IndependentKey_GetEvent();

        /*------------------------------------------------
         * 边沿检测：上次无键，这次按下 dir_key
         * 按住不放只触发一次，松开后再按才再次触发
         *------------------------------------------------*/


        if(last_key == 0 && key == dir_key)
        {
            /* 1. 熄灭当前灯 */
            LED_Off(current_led);

            /* 2. 退一步（沿原方向的反方向退一格） */
            current_led -= dir;

            /* 3. 方向翻转 */
            dir = -dir;

            /* 4. 边界回绕 */
            if(current_led < 1) current_led = 8;
            if(current_led > 8) current_led = 1;

            /* 5. 点亮新位置灯 */
            LED_On(current_led);

            /* 6. 重新计时，保证切换后新位置至少亮 interval_ms */
            cnt = 0;
        }

        last_key = key;

        /*------------------------------------------------
         * 流水计时
         *------------------------------------------------*/


        Delay(TICK_MS);
        cnt++;

        if(cnt >= threshold)
        {
            cnt = 0;

            LED_Off(current_led);

            current_led += dir;

            if(current_led < 1) current_led = 8;
            if(current_led > 8) current_led = 1;

            LED_On(current_led);
        }
    }
}