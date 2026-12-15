#include <STC12C5A60S2.H>
#include "LCD1602.h"
void Delay500ms(void)	//@11.0592MHz
{
	unsigned char data i, j, k;

	_nop_();
	_nop_();
	i = 22;
	j = 3;
	k = 227;
	do
	{
		do
		{
			while (--k);
		} while (--j);
	} while (--i);
}


void main(){
    LCD_Init();

    LCD_ShowChar(1,1,'Q');
    LCD_ShowString(1,2,"Holle");
    LCD_ShowUnsignedNum(1,7,65536);
    LCD_ShowSignedNum(1,8,-1);
    LCD_ShowString(1,16,"Welcome to China");
    while (1)
    {
        LCD_WriteCommand(0x18);
        Delay500ms();

    }
    


}