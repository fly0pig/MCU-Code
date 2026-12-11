#ifndef __BUZZER_H__
#define __BUZZER_H__

#include <STC12C5A60S2.H>

// 引脚定义 (A2开发板蜂鸣器接 P2.5)
sbit Buzzer = P2 ^ 5; 

// 初始化蜂鸣器引脚模式（强推挽，提升响度）
void Buzzer_Init(void);

// 让蜂鸣器响指定的毫秒数 (2.7kHz 频率，最大响度)
void Buzzer_Beep(unsigned int ms);

#endif