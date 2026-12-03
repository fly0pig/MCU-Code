#ifndef __MATRIXLED_H__
#define __MATRIXLED_H__

#include <STC12C5A60S2.H>

/* 初始化点阵屏（主要是初始化 74HC595 的引脚状态） */
void MatrixLED_Init(void);

/* 在指定的列显示特定的数据 (单次刷新)
 * 参数 Column: 0~7 列号
 * 参数 Data: 这一列的 8 个像素状态 (1 亮 0 灭) */
void MatrixLED_ShowColumn(unsigned char Column, unsigned char Data);

/* 显示一整帧图像 (全屏刷新)
 * 参数 Frame: 指向 8 个字节数组的指针（必须加 code 关键字存入 Flash） */
void MatrixLED_ShowFrame(unsigned char *Frame);

/* 滚动显示文字/图案
 * 参数 Text: 存放字模数据的数组指针
 * 参数 TextLength: 数组的总长度（总共多少列）
 * 参数 Speed: 滚动速度（数值越大滚得越慢，建议 20~100）
 */
void MatrixLED_ScrollText(unsigned char *Text, unsigned int TextLength, unsigned char Speed);

#endif