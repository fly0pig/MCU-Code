#include <stdio.h>
#include "game.h"
#include <stdlib.h>
#include <time.h>



char BoomDateArr[BoardDateRow][BoardDateCol];
char FlagShowArr[BoardDateRow][BoardDateCol];

void menu() {
	printf("----------------------------------\n");
	printf("----------  1.Play  --------------\n");
	printf("----------  0.Exit----------------\n");
	printf("----------------------------------\n");
	printf("请输入：");
}

//棋盘初始化

void BoardInit(char arr[BoardDateRow][BoardDateCol], char InitChar)
{
	int Row = BoardDateRow;
	int Col = BoardDateCol;

	for (int i = 0; i < Row; i++)
	{
		for (int j = 0; j < Col; j++)
		{
			if (i == 0 && j == 0)
			{
				arr[i][j] = ' ';
			}
			else if (i == 0 && j > 0 )
			{
				arr[i][j] = '0' + (j % 10);
				
			}
			else if (j == 0 && i > 0 )
			{
				arr[i][j] = '0' + (i % 10);
				
			}
			else
			{
				arr[i][j] = InitChar;
			}
		}
	}
}

// 随机布置函数
void PlaceRandomNumbers(char arr[BoardRow][BoardCol])
{
	// 假设我们要随机放置 9 个数字
	int count = SetBoomNum;
	srand((unsigned int)time(NULL));

	while (count > 0)
	{
		// 随机生成行号 (1 到 9) 和列号 (1 到 9)
		// 避免覆盖掉 0 行/列的表头和 10 行/列的边界
		int randRow = rand() % 9 + 1;
		int randCol = rand() % 9 + 1;

		// 如果这个格子还是初始的 '0'，我们就把随机生成的数字填进去
		if (arr[randRow][randCol] == '0')
		{
			// 随机生成 1~9 的字符
			arr[randRow][randCol] = Boom;
			count--;
		}
	}
}

//打印棋盘

// 打印棋盘
void PrintBoard(char arr[BoardDateRow][BoardDateCol])
{
	for (int i = 0; i <= BoardRow; i++) {
		for (int j = 0; j <= BoardCol; j++) {
			printf("%2c", arr[i][j]);
		}
		printf("\n");
	}
}
//删除旗子
int EditFlag(int Row, int Col) {
	if (FlagShowArr[Row][Col] == Flag) {
		FlagShowArr[Row][Col] = ShowInitChar;
		return 1;
	}
	else {
		return 0;
	}
}

//修改旗子,返回1全部旗子已删除,

int EditFlag(int Choose, int ChooseFlagRow, int ChooseFlagCol, int DelFlagCount) {
	printf("你的旗子已用完，但并没有找到所有地雷，是否需要删除其中的旗子？");
	
	do {
		printf("需要删除输入1，不需要输入0则退出修改");
		printf("请输入：");
		scanf("%d", &Choose);
		
		if (Choose != 0 && Choose != 1) {
			printf("输入有误请重新输入！");
			continue;
		}
		else if (Choose == 0) {//退出修改
			return 0;
			break;

		}else {
			printf("请输入删除旗子的行号：");
			scanf("%d", &ChooseFlagRow);
			printf("请输入删除旗子的列号：");
			scanf("%d", &ChooseFlagCol);
			if (ChooseFlagRow > 10 || ChooseFlagRow < 0 || ChooseFlagCol > 10 || ChooseFlagCol < 0) {
				printf("输入有误请重新输入！");
				continue;
			}
		}

		if (EditFlag(ChooseFlagRow, ChooseFlagCol) == 1) {
			printf("修改成功！");

			DelFlagCount++;

		}
		if (DelFlagCount = SetBoomNum) {
			printf("所有旗子已全部删除！");
			return 1;
			break;
		}


	} while (Choose);
	
}

//传入标记雷的旗帜的坐标行和列，如果输入1为表示该位置为炸弹，输入2表示这个位置不是炸弹，并将该位置计算周围有多少个雷的数字填入标记位置对应数组FlagShowArr被炸死返回0，没被炸死游戏继续直到找到所有炸弹返回1游戏并打印BoomDateArr结束返回选择菜单
int BoomFound(int Row, int Col, int BoomFalg) {

	int BoomCount = 0;//炸弹计数变量
	int FlagCorCount = 0;//正确标记地雷的次数
	int FlagCount = 0;//总标记次数
	if (Row > 0 && Row < 11 && Col > 0 && Col < 11) {
		if (BoomDateArr[Row][Col] == Boom && BoomFalg == 2) {
			printf("Boom!你被地雷炸死了！\n");
			

			return 0;
		}else if (BoomDateArr[Row][Col] == '0' && BoomFalg == 2) {//标记位置不是地雷
			if (BoomDateArr[Row - 1][Col - 1] == Boom) {
				BoomCount++;
			}
			if(BoomDateArr[Row][Col - 1] == Boom){
				BoomCount++;
			}
			if (BoomDateArr[Row + 1][Col - 1] == Boom) {
				BoomCount++;
			}
			if (BoomDateArr[Row + 1][Col] == Boom) {
				BoomCount++;
			}
			if (BoomDateArr[Row+1][Col + 1] == Boom) {
				BoomCount++;
			}
			if (BoomDateArr[Row][Col + 1] == Boom) {
				BoomCount++;
			}
			if(BoomDateArr[Row - 1][Col + 1] == Boom) {
				BoomCount++;
			}
			if (BoomDateArr[Row - 1][Col] == Boom) {
				BoomCount++;
			}
			
			if (FlagShowArr[Row][Col] == ShowInitChar) {//判断标记位置是否已经标记
				FlagShowArr[Row][Col] = '0' + (BoomCount % 10);
				return 1;
			}

			
		}
		if (FlagShowArr[Row][Col] == Boom && BoomFalg == 1) {//正确标记此处是地雷
			FlagCorCount++;

			if (FlagShowArr[Row][Col] == ShowInitChar) {//
				FlagShowArr[Row][Col] = Flag;
			}
		}
		if (BoomFalg == 1) {
			if (FlagShowArr[Row][Col] == ShowInitChar) {//
				FlagShowArr[Row][Col] = Flag;
			}
			FlagCount++;
		}
		if (FlagCorCount == FlagCount) {//标记了所有地雷游戏结束
			return 3;
		}
		else if (FlagCount == SetBoomNum && FlagCorCount != FlagCount) {//插旗次数已用完且没有全部标记所有地雷
			int Choose = 0;
			int ChooseFlagRow = 0;
			int ChooseFlagCol = 0;
			int DelFlagCount = 0;
			
			 int Del = EditFlag(Choose, ChooseFlagRow, ChooseFlagCol, DelFlagCount);
			 if (Del = 1) {//旗子已全部删除游戏继续
				 return 4;
			 }
			 if (Del == 0) {
				 return 4;
			 }

			


		}
		


		
	}
	else {
		printf("输入有误请重新输入!\n");
			return 2;
	}
	
	
	
}

void game() {

	int GameFlag = 0;
	int Row = 0;
	int Col = 0;
	int BoomFalg = 0;

	BoardInit(BoomDateArr, BoomInitChar);//初始化
	BoardInit(FlagShowArr, ShowInitChar);
	//填入炸弹位置
	PlaceRandomNumbers(BoomDateArr);
	//FlagShowArr填入计算
	PrintBoard(FlagShowArr);
	PrintBoard(BoomDateArr);
	do {
		printf("请输入标记位置(1~9)\n");
		printf("请输入行号:");
		scanf("%d", &Row);
		printf("请输入列号:");
		scanf("%d", &Col);
		printf("请输该位置是否标记为雷，是为1，否为2:\n");
		scanf("%d", &BoomFalg);
		GameFlag = BoomFound(Row, Col, BoomFalg);
		if (GameFlag == 0) {
			printf("炸弹的分布如下所示（井号为炸弹）：");
			PrintBoard(BoomDateArr);
			break;
		}
		if (GameFlag == 2) {
			continue;
		}
		if (GameFlag == 3) {
			printf("恭喜您成功找到了所有地雷！\n");


				break;
		}
		if (GameFlag == 4) {
			continue;
		}
		PrintBoard(FlagShowArr);
		PrintBoard(BoomDateArr);



	} while (GameFlag);


	



}