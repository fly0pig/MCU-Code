#ifndef __LCDDISPLAYCLOCK_H__
#define __LCDDISPLAYCLOCK_H__

/* 显示时间函数声明 */
void DisplayTime(unsigned char Line, unsigned char Col);

/* 时钟走1秒逻辑声明 */
void Clock_Tick(unsigned char Line, unsigned char Col, unsigned char HourFormat);

#endif