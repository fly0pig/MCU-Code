#ifndef __DELAY_H__
#define __DELAY_H__

#include <STC89C5xRC.h>

void Delay_Init(void);
void Delay(unsigned int ms);

/* 新增：向外部声明 1 秒标志位 */
extern volatile bit Flag_1s;

#endif