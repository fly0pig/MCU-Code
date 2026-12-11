#include "MatrixLED.h"
#include "Delay.h"

/*========================================================
 * 文件：MatrixLED.c
 * 功能：8x8 LED点阵屏驱动 (基于74HC595)
 *======================================================*/

/*--------------------------------------------------------
 * 引脚与端口定义
 *--------------------------------------------------------*/
#define MatrixLEDPort P0      // 控制列的端口 (注意拼写修正)
sbit RCK = P3 ^ 5;            // RCLK，锁存时钟
sbit SCK = P3 ^ 6;            // SRCLK，移位时钟
sbit SER = P3 ^ 4;            // SER，串行数据输入

/*========================================================
 * 函数：WriteByte_74HC595
 * 功能：向 74HC595 发送一个字节的数据（控制 8 行）
 *======================================================*/
void WriteByte_74HC595(unsigned char Byte)
{
    unsigned char i;
    for (i = 0; i < 8; i++)
    {
        // 从最高位开始发送
        SER = Byte & (0x80 >> i);
        
        SCK = 1; // 移位寄存器上升沿，数据移入
        SCK = 0; // 下降沿，准备下一次移位
    }
    // 发送完毕后，产生锁存时钟脉冲，将数据输出到引脚
    RCK = 1;
    RCK = 0;
}

/*========================================================
 * 函数：MatrixLED_Init
 * 功能：初始化点阵屏
 *======================================================*/
void MatrixLED_Init(void)
{
    SCK = 0;
    RCK = 0;
    MatrixLEDPort = 0xFF; // 初始状态列全关（假设低电平选中列）
}

/*========================================================
 * 函数：MatrixLED_ShowColumn
 * 功能：动态扫描显示某一列
 *======================================================*/
void MatrixLED_ShowColumn(unsigned char Column, unsigned char Data)
{
    // 1. 把该列的 8 行数据发给 74HC595
    WriteByte_74HC595(Data);
    
    // 2. 选中对应的列 (0x80 >> Column 相当于选中第 Column 列)
    // 假设列选是低电平有效，所以取反
    MatrixLEDPort = ~(0x80 >> Column);
    
    // 3. 保持一小段时间，让人眼产生视觉暂留
    Delay(1);
    
    // 4. 消影！关闭所有列，防止列与列之间数据串扰（出现鬼影）
    MatrixLEDPort = 0xFF;
}

/*========================================================
 * 函数：MatrixLED_ShowFrame
 * 功能：显示一整帧 8x8 的图像
 * 参数：Frame —— 指向图像数据的指针（8个字节）
 *======================================================*/
void MatrixLED_ShowFrame(unsigned char *Frame)
{
    unsigned char i;
    // 快速遍历 0~7 列
    for (i = 0; i < 8; i++)
    {
        MatrixLED_ShowColumn(i, Frame[i]);
    }
}

/*========================================================
 * 函数：MatrixLED_ScrollText
 * 参数 Speed: 速度控制值。填 1 极快，填 50 很慢。
 *======================================================*/
void MatrixLED_ScrollText(unsigned char *Text, unsigned int TextLength, unsigned char Speed)
{
    static unsigned int offset = 0;       
    static unsigned char speed_cnt = 0;

    // 如果数组长度小于等于 8 或数据为空，直接退出，什么都不显示
    if (TextLength <= 8 || Text == 0) return;

    // 1. 刷新当前的一屏（8列）
    MatrixLED_ShowFrame(Text + offset);

    // 2. 速度控制：每刷新 Speed 次，画面才向左挪动一列
    speed_cnt++;
    if (speed_cnt >= Speed)
    {
        speed_cnt = 0; // 计数器清零
        offset++;      // 偏移量加 1（画面左移）

        // 3. 边界判断：防止越界读到乱码
        if (offset > (TextLength - 8))
        {
            offset = 0; // 滚到底了，回到开头
        }
    }
}