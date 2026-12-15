#include "LCD1602.h"
#include <intrins.h>   // ★ 使用 _nop_() 空指令必须包含此头文件

/*========================================================
 * 函数：Delay1ms
 * 功能：软件延时约 1ms（适配 STC12 1T / 11.0592MHz）
 * 说明：
 *   - LCD1602 的使能脉冲 E 需要保持一段时间，
 *     太快会让屏幕无法识别，因此每次读写后都延时。
 *   - data 关键字表示把变量放在内部 RAM，访问速度更快。
 *======================================================*/
void Delay1ms(void)
{
    unsigned char data i, j;

    _nop_();        // 空指令，微调时序
    i = 11;
    j = 190;
    do
    {
        while (--j); // 内层循环
    } while (--i);   // 外层循环
}

/*========================================================
 * 函数：LCD_WriteCommand
 * 功能：向 LCD1602 写入一条控制指令
 * 时序：
 *   RS=0 表示写指令，RW=0 表示写操作，
 *   数据放到 P0，然后给 E 一个高脉冲锁存。
 *======================================================*/
void LCD_WriteCommand(unsigned char Command)
{
    LCD_RS = 0;                 // 选择指令寄存器
    LCD_RW = 0;                 // 写操作
    LCD_DatePort = Command;     // 把指令放到数据口 P0
    LCD_E = 1;                  // 使能有效，LCD 开始读取
    Delay1ms();                 // 保持足够时间
    LCD_E = 0;                  // 下降沿锁存数据
    Delay1ms();                 // 等待 LCD 内部处理完成
}

/*========================================================
 * 函数：LCD_WriteData
 * 功能：向 LCD1602 写入一个字节显示数据
 * 说明：
 *   RS=1 表示写数据（显示字符），RW=0 写操作。
 *======================================================*/
void LCD_WriteData(unsigned char Date)
{
    LCD_RS = 1;                 // 选择数据寄存器
    LCD_RW = 0;                 // 写操作
    LCD_DatePort = Date;        // 数据放到 P0
    LCD_E = 1;                  // 使能
    Delay1ms();
    LCD_E = 0;                  // 锁存
    Delay1ms();
}

/*========================================================
 * 函数：LCD_SetCursor
 * 功能：设置光标位置（也就是下一次显示从哪开始）
 * 参数：
 *   Line   - 行号，1 或 2
 *   Column - 列号，1 ~ 16
 * 说明：
 *   LCD1602 第一行地址范围 0x00~0x0F，
 *   第二行地址范围 0x40~0x4F；
 *   写地址命令为 0x80 | 地址。
 *======================================================*/
void LCD_SetCursor(unsigned char Line, unsigned char Column)
{
    // 越界保护，非法参数直接退出
    if (Line < 1 || Line > 2 || Column < 1 || Column > 16)
        return;

    if (Line == 1)
        LCD_WriteCommand(0x80 | (Column - 1));            // 第一行
    else
        LCD_WriteCommand(0x80 | (Column - 1) + 0x40);     // 第二行
}

/*========================================================
 * 函数：LCD_Init
 * 功能：LCD1602 上电初始化
 * 说明：
 *   0x38：8 位数据接口，2 行显示，5×7 点阵
 *   0x0C：开显示，关光标，关闪烁
 *   0x06：写入数据后光标自动右移，画面不滚动
 *   0x01：清屏，光标回到左上角
 *======================================================*/
void LCD_Init(void)
{
    LCD_WriteCommand(0x38);
    LCD_WriteCommand(0x0C);
    LCD_WriteCommand(0x06);
    LCD_WriteCommand(0x01);
}

/*========================================================
 * 函数：LCD_ShowChar
 * 功能：在指定行列显示一个字符
 *======================================================*/
void LCD_ShowChar(unsigned char Line, unsigned char Column, unsigned char Char)
{
    LCD_SetCursor(Line, Column); // 先定位
    LCD_WriteData(Char);         // 再写入字符
}

/*========================================================
 * 函数：LCD_ShowString
 * 功能：从指定位置开始显示字符串
 * 说明：
 *   循环直到遇到结束符 '\0'；
 *   每写一个字符，LCD 光标会自动右移一格。
 *======================================================*/
void LCD_ShowString(unsigned char Line, unsigned char Column, unsigned char *String)
{
    unsigned char i;
    LCD_SetCursor(Line, Column);
    for (i = 0; String[i] != '\0'; i++)
    {
        LCD_WriteData(String[i]);
    }
}

/*========================================================
 * 函数：LCD_ShowUnsignedNum
 * 功能：显示无符号十进制整数（只显示有效位，不补前导 0）
 * 原理：
 *   1. 不断对 10 取余，得到低位数字，存入 buf；
 *   2. 再把 buf 从后往前输出，就变成正常高位在前。
 * 注意：
 *   - buf 大小 6 足够存放 65535（5 位）+ 余量；
 *   - 存入的是数字 0~9，输出时要 + '0' 转 ASCII。
 *======================================================*/
void LCD_ShowUnsignedNum(unsigned char Line, unsigned char Column, unsigned int Number)
{
    unsigned char buf[6];          // 缓存每一位数字（0~9）
    unsigned char count = 0;       // 数字位数计数，必须初始化为0
    LCD_SetCursor(Line, Column);

    // 特殊处理 0，否则 while(Number>0) 一次也不执行
    if (Number == 0)
    {
        LCD_WriteData('0');
        return;
    }

    // 逐位提取，低位先放进数组
    while (Number > 0)
    {
        buf[count++] = Number % 10;
        Number /= 10;
    }

    // 倒序输出，保证高位先显示
    while (count > 0)
    {
        count--;
        LCD_WriteData(buf[count] + '0'); // 数字转 ASCII 字符
    }
}

/*========================================================
 * 函数：LCD_ShowSignedNum
 * 功能：显示有符号整数
 * 说明：
 *   - 正数：直接按无符号数显示，不加 '+' 号；
 *   - 负数：先显示 '-'，再取绝对值，并在下一列显示数字。
 * 注意：
 *   Column+1 可能到第 17 列，极端情况下会越界，
 *   实际使用时应避免在最后一列显示负数。
 *======================================================*/
void LCD_ShowSignedNum(unsigned char Line, unsigned char Column, int Number)
{
    unsigned int Num;

    if (Number >= 0)
    {
        Num = Number; // 正数直接转无符号
        LCD_ShowUnsignedNum(Line, Column, Num);
    }
    else
    {
        LCD_ShowChar(Line, Column, '-'); // 显示负号
        Num = -Number;                   // 取绝对值
        LCD_ShowUnsignedNum(Line, Column + 1, Num); // 数字右移一列
    }
}

/*========================================================
 * 函数：LCD_ShowHexNum4
 * 功能：固定显示 4 位十六进制数（不足补 0）
 * 例：0x0A -> "000A"，0xFFFF -> "FFFF"
 * 原理：
 *   从最高 4 位开始，每次右移取出一个 4 位 nibble，
 *   0~9 转 '0'~'9'，10~15 转 'A'~'F'。
 *======================================================*/
void LCD_ShowHexNum4(unsigned char Line, unsigned char Column, unsigned int Number)
{
    unsigned char i;
    unsigned char digit;

    if (Line < 1 || Line > 2 || Column < 1 || Column > 16) return;

    LCD_SetCursor(Line, Column);

    for (i = 4; i > 0; i--)
    {
        // 取第 i 个十六进制位（右移 (i-1)*4 位，再屏蔽低4位）
        digit = (Number >> ((i - 1) * 4)) & 0x0F;

        if (digit < 10)
            LCD_WriteData(digit + '0');        // 0~9
        else
            LCD_WriteData(digit - 10 + 'A');   // A~F
    }
}

/*========================================================
 * 函数：LCD_ShowBinNum
 * 功能：显示二进制数，只显示有效位（跳过前导 0）
 * 例：
 *   0     -> "0"
 *   5     -> "101"
 *   255   -> "11111111"
 * 原理：
 *   从最高位 Bit15 开始往下扫，
 *   遇到第一个 1 后才开始输出，之后 0/1 都输出。
 * 注意：
 *   - 变量名不能用 bit，因为 bit 是 C51 关键字，
 *     这里用 Bit（首字母大写）是合法的；
 *   - C51 建议变量声明放在代码块最前面，
 *     所以最好把 Bit 提到函数顶部声明（见下方优化提示）。
 *======================================================*/
void LCD_ShowBinNum(unsigned char Line, unsigned char Column, unsigned int Number)
{
    unsigned char i;
    unsigned char started = 0; // 0=还在跳过前导0，1=已经开始显示
    unsigned char Bit;         // ★ 建议提出来声明，别在循环体内声明

    if (Line < 1 || Line > 2 || Column < 1 || Column > 16) return;

    LCD_SetCursor(Line, Column);

    if (Number == 0)
    {
        LCD_WriteData('0');
        return;
    }

    // 从最高位 Bit15 扫到 Bit0
    for (i = 16; i > 0; i--)
    {
        Bit = (Number >> (i - 1)) & 0x01; // 取出当前位

        if (Bit == 1) started = 1; // 遇到第一个 1，开始显示

        if (started)
        {
            if (Column > 16) break; // 防止超过 LCD 一行 16 列
            LCD_WriteData(Bit + '0'); // 转 ASCII 输出
            Column++;
        }
    }
}