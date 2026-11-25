#include <stdio.h>
#include"game.h"

//游戏主逻辑



int main() {

	int input = 0;//输入选择

	//打印游玩是否继续选择菜单

	do {
		menu();
		scanf("%d", &input);
		switch (input) {
		case 1:
			printf("游戏开始\n");
			game();
			break;
			printf("游戏结束\n");
			break;
		default:
			printf("输入有误请重新输入！\n");

		}



	} while (input);
	return 0;
}