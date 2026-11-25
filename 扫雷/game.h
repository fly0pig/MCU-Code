#ifndef __GAME_H__
#define __GAME_H__



#define BoardRow 9 //棋盘显示范围
#define BoardCol 9
#define BoardDateRow (BoardRow + 2) //棋盘数组真实范围
#define BoardDateCol (BoardCol + 2)
#define SetBoomNum 9
#define BoomInitChar '0'
#define Boom '#' //炸弹表示符号
#define Flag '!' //表示旗子
#define ShowInitChar '*'


void menu();

#endif