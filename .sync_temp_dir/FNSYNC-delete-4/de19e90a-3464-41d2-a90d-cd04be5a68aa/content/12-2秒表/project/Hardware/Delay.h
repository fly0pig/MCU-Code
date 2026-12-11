#ifndef __DELAY_H__
#define __DELAY_H__

#include <STC12C5A60S2.H>
#include "SevenSegment.h"

void Delay_Init(void);
void Delay(unsigned int ms);

/* 新增：向外部声明 1 秒标志位 */
extern volatile bit Flag_1s;
/* 新增：向外部声明 10ms 标志位 */
extern volatile bit Flag_10ms;
/* 新增：向外部声明 1 毫秒标志位 */
extern volatile bit Flag_1ms;

#endif