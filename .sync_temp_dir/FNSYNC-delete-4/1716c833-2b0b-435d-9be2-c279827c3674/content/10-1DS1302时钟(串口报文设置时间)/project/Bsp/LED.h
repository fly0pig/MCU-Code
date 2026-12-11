#ifndef __LED_H__
#define __LED_H__

#include <STC12C5A60S2.H>

void LED_On(unsigned char num);
void LED_Off(unsigned char num);
void LED_OffRange(unsigned char start_led, unsigned char end_led);

/* 范围内流水，直到指定按键按下 */
void RunningLED_UntilKey(unsigned char key_num,
                         unsigned int interval_ms,
                         unsigned char start_led,
                         unsigned char end_led);

                         
/*========================================================
 * 函数：RunningLED_ToggleDir
 * 功能：LED1~LED8 范围内滚动流水，指定按键切换方向
 *
 * 参数：
 *   dir_key     —— 切换方向的按键编号（1~4）
 *   interval_ms —— 每个 LED 点亮时长（毫秒）
 *
 * 方向切换规则（退一步再反向）：
 *   例：当前第 5 灯亮，方向向右（1→8）
 *       按键按下后：第 4 灯亮，方向变为向左（8→1）
 *   例：当前第 5 灯亮，方向向左（8→1）
 *       按键按下后：第 6 灯亮，方向变为向右（1→8）
 *
 * 键位冲突：
 *   若 dir_key 已被其他流水函数占用，或参数非法，
 *   不执行流水灯，LCD 显示提示后返回。
 *
 * 注意：
 *   正常启动后本函数不返回（持续滚动），
 *   仅冲突/参数错误时提前返回。
 *======================================================*/


void RunningLED_ToggleDir(unsigned char dir_key, unsigned int interval_ms);

//LED状态反转函数
void LED_Toggle(unsigned char LEDNum);

#endif