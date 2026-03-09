#ifndef TRADITION
#define TRADITION

#include <iostream>
#include <string>
#include <string.h>
#include <algorithm>
#include <time.h>
#include <vector>

#define GRIDSIZE 15
#define INF 0x3f3f3f3f
#define BLACK 0   // 黑子
#define WHITE 1   // 白子
#define NOCHESS 2 // 无子

#define threshold 970
#define tssTime 500
#define antiTssTime 500
//#define start 2
#ifndef max
#define max(a, b) ((a) > (b) ? (a) : (b))
#endif // !max
#ifndef min
#define min(a, b) ((a) < (b) ? (a) : (b))
#endif // !min
using namespace std;
namespace tr {
	int turnID;                             // 回合数
	int currBotColor;                       // 本方所执子颜色（1为黑，-1为白，棋盘状态亦同）
	int gridInfo[GRIDSIZE][GRIDSIZE] = { 0 }; // 先x后y，记录棋盘状态
	int t = clock();                        // 程序开始时间
	int alphaBetaDepth;
	int alphaBetaMaxNode;
	int tssDepth;
	int tssMaxNode;
	int antiTssDepth;
	int antiMaxNode;
}
//////////////////////////////////////////////////////////////////////////////////////////////
bool isLegal(int row, int col)
{
	return row >= 0 && row < GRIDSIZE && col >= 0 && col < GRIDSIZE;
}
inline int getDuringTime()
{
	return (clock() - tr::t) * 1000 / CLOCKS_PER_SEC;
}
// 按路估值分数评价，对方路和我方路的估值不同
const int score[7] = { 0, 9, 52, 168, 789, 689, 1000000 };
int scoreList[2][7] = { {0, 1, 20, 40, 200, 200, 1000000}, {0, 1, 25, 50, 6000, 6000, 1000000} };
int firstScoreList[2][7] = { {0, 1, 20, 40, 0, 0, 100000}, {0, 5, 40, 80, 1000, 2500, 100000} };
// 四个方向
const int DIR[4][2] =
{
	{0, 1}, {1, 0}, {1, 1}, {1, -1} };

// 更新为动态开局库
const int open[4][4] =
{
	{1, 0, 0, 1},
	{-1, 0, 0, 1},
	{-1, 0, 0, -1},
	{1, 0, 0, -1},
};
class Point
{
public:
	int x, y;
	Point(int x, int y)
	{
		this->x = x;
		this->y = y;
	}
	Point() {};
};
// 长为六的路
class Road
{
public:
	int row;     // 起点行
	int col;     // 起点列
	int dir;     // 该路的方向
	int* num;    // 该路中白子黑子的数量
	int index;   // 路在tables中的下标
	bool active; // 是否有效，定义有效：该路中白子为0或者黑子为0
	Road() : num(new int[3]()) {}
	Road(int row, int col, int dir, bool active, int index) : num(new int[3]())
	{
		this->row = row;
		this->col = col;
		this->dir = dir;
		this->active = active;
		this->index = index;
	}
};
class Table
{
public:
	// 路数组
	Road* roadVector[GRIDSIZE * GRIDSIZE * 4];
	int size;
	Table() { size = 0; };
	void Add(Road& road)
	{
		roadVector[size] = &road;
		road.index = size++;
	}
	// 删除元素，把最后一个元素放在被删除的元素上，然后减小size
	void Remove(Road& road)
	{
		roadVector[road.index] = roadVector[--size];
		roadVector[road.index]->index = road.index;
	}
};
class Step
{
public:
	int pos[4], value;
	Step(int x1, int y1, int x2, int y2)
	{
		this->pos[0] = x1;
		this->pos[1] = y1;
		this->pos[2] = x2;
		this->pos[3] = y2;
	}
	Step()
	{
		memset(pos, -1, sizeof(pos));
	};
	// 用户启发式排序
	bool operator<(const Step p) const
	{
		return value > p.value;
	}
};

class ChessBoard
{
private:
	bool vis[GRIDSIZE][GRIDSIZE];
	vector<Point> pointVector;

public:
	// tables[i][j]表示这条路中我方有i个子，对方有j个子
	Table tables[7][7];
	int board[GRIDSIZE][GRIDSIZE];
	// 每个点四个方向上的路
	Road segment[GRIDSIZE][GRIDSIZE][4];
	// 初始化
	void init()
	{
		for (int i = 0; i < 7; i++)
		{
			for (int j = 0; j < 7; j++)
			{
				tables[i][j].size = 0;
			}
		}
		for (int i = 0; i < GRIDSIZE; i++)
		{
			for (int j = 0; j < GRIDSIZE; j++)
			{
				board[i][j] = tr::gridInfo[i][j];
			}
		}
		for (int i = 0; i < GRIDSIZE; i++)
		{
			for (int j = 0; j < GRIDSIZE; j++)
			{

				for (int k = 0; k < 4; k++)
				{
					int xt = i, yt = j;
					Road road(i, j, k, true, 0);
					road.num[tr::gridInfo[i][j]]++;
					for (int h = 0; h < 5; h++)
					{
						// bug

						xt += DIR[k][0], yt += DIR[k][1];
						if (isLegal(xt, yt))
						{
							road.num[tr::gridInfo[xt][yt]]++;
						}
						else
							break;
					}
					if (isLegal(i + 5 * DIR[k][0], j + 5 * DIR[k][1]))
					{
						segment[i][j][k] = road;
						tables[road.num[0]][road.num[1]].Add(segment[i][j][k]);
						if (segment[i][j][k].num[0] && segment[i][j][k].num[1])
						{
							segment[i][j][k].active = false;
						}
					}
					else
						segment[i][j][k].active = false;
				}
			}
		}
	}

	// 获取局面估值
	int getValue(int type)
	{
		int res = 0;
		//		// 先手前几步贪心堵
		//		if (currBotColor == BLACK && turnID <= start)
		//		{
		//			for (int i = 1; i <= 6; i++)
		//			{
		//				res += (tables[i][0].size * firstScoreList[0][i] - tables[0][i].size * firstScoreList[1][i]);
		//			}
		//			return res;
		//		}
				// 如果传入是我方，则我方防守敌人进攻
		if (type == tr::currBotColor)
		{
			if (type == BLACK) // 传入黑色
			{
				for (int i = 1; i <= 6; i++)
				{
					res += (tables[i][0].size * scoreList[0][i] - tables[0][i].size * scoreList[1][i]);
				}
			}
			else // 传入白色
			{
				for (int i = 1; i <= 6; i++)
				{
					res += (tables[0][i].size * scoreList[0][i] - tables[i][0].size * scoreList[1][i]);
				}
			}
		}
		else // 如果传入是敌方，则敌方进攻，我方防守
		{
			if (type == BLACK) // 传入黑色
			{
				for (int i = 1; i <= 6; i++)
				{
					res += (tables[i][0].size * scoreList[1][i] - tables[0][i].size * scoreList[0][i]);
				}
			}
			else // 传入白色
			{
				for (int i = 1; i <= 6; i++)
				{
					res += (tables[0][i].size * scoreList[1][i] - tables[i][0].size * scoreList[0][i]);
				}
			}
		}

		return res;
	}

	// 获取颜色
	int getCell(int row, int col)
	{
		return board[row][col];
	}

	// 真正落子
	void makeMove(int row, int col, int type)
	{
		int xt, yt;
		board[row][col] = type;
		// 更新路表
		for (int i = 0; i < 4; i++)
		{
			xt = row, yt = col;
			if (segment[xt][yt][i].active)
			{
				Road& road = segment[xt][yt][i];
				tables[road.num[0]][road.num[1]].Remove(road);
				road.num[type]++;
				tables[road.num[0]][road.num[1]].Add(road);
			}
			for (int j = 0; j < 5; j++)
			{
				xt -= DIR[i][0], yt -= DIR[i][1];
				if (isLegal(xt, yt))
				{
					if (segment[xt][yt][i].active)
					{
						Road& road = segment[xt][yt][i];
						tables[road.num[0]][road.num[1]].Remove(road);
						road.num[type]++;
						tables[road.num[0]][road.num[1]].Add(road);
					}
				}
				else
					break;
			}
		}
	}
	// 真正取消落子
	void unMakeMove(int row, int col, int type)
	{
		int xt, yt;
		board[row][col] = NOCHESS;
		for (int i = 0; i < 4; i++)
		{
			xt = row, yt = col;
			if (segment[xt][yt][i].active)
			{
				Road& road = segment[xt][yt][i];
				tables[road.num[0]][road.num[1]].Remove(road);
				road.num[type]--;
				tables[road.num[0]][road.num[1]].Add(road);
			}
			for (int j = 0; j < 5; j++)
			{
				xt -= DIR[i][0], yt -= DIR[i][1];
				if (isLegal(xt, yt))
				{
					if (segment[xt][yt][i].active)
					{
						Road& road = segment[xt][yt][i];
						tables[road.num[0]][road.num[1]].Remove(road);
						road.num[type]--;
						tables[road.num[0]][road.num[1]].Add(road);
					}
				}
				else
					break;
			}
		}
	}
	// 计算是否存在双迫着，TSS辅助函数
	int countDoubleThreats(int type)
	{
		Table& four = (type == BLACK ? tables[0][4] : tables[4][0]);
		Table& five = (type == BLACK ? tables[0][5] : tables[5][0]);
		if (four.size + five.size == 0)
			return 0;
		// 如果四字就存在双迫着，五子一定存在双迫着
		Table& tab = (four.size == 0 ? five : four);

		for (int i = 0; i < 6; i++)
		{
			int x = tab.roadVector[0]->row + i * DIR[tab.roadVector[0]->dir][0];
			int y = tab.roadVector[0]->col + i * DIR[tab.roadVector[0]->dir][1];
			if (getCell(x, y) != NOCHESS)
				continue;
			// 获取空格，虚拟落子，如果迫着消失，证明是单迫着
			makeMove(x, y, type);
			int t = four.size + five.size;
			unMakeMove(x, y, type);
			if (t == 0)
				return 1;
		}
		return 2;
	}

	// 计算所有的迫着数量
	int countAllThreats(int type)
	{
		memset(vis, false, sizeof(vis));
		pointVector.clear();
		Table& four = (type == BLACK ? tables[0][4] : tables[4][0]);
		Table& five = (type == BLACK ? tables[0][5] : tables[5][0]);

		if (five.size + four.size == 0)
			return 0;

		Table& tab = (four.size == 0 ? five : four);

		for (int i = 0; i < 6; i++)
		{
			int x = tab.roadVector[0]->row + i * DIR[tab.roadVector[0]->dir][0];
			int y = tab.roadVector[0]->col + i * DIR[tab.roadVector[0]->dir][1];
			if (getCell(x, y) != NOCHESS)
				continue;

			makeMove(x, y, type);
			int t = four.size + five.size;
			unMakeMove(x, y, type);
			if (t == 0)
				return 1;
		}

		for (int i = 0; i < five.size; i++)
		{
			for (int j = 0; j < 6; j++)
			{
				int x = five.roadVector[i]->row + j * DIR[five.roadVector[i]->dir][0];
				int y = five.roadVector[i]->col + j * DIR[five.roadVector[i]->dir][1];
				if (getCell(x, y) != NOCHESS)
					continue;
				Point p(x, y);
				if (!vis[x][y])
				{
					vis[x][y] = true;
					pointVector.push_back(p);
				}
			}
		}

		for (int i = 0; i < four.size; i++)
		{
			for (int j = 0; j < 6; j++)
			{
				int x = four.roadVector[i]->row + j * DIR[four.roadVector[i]->dir][0];
				int y = four.roadVector[i]->col + j * DIR[four.roadVector[i]->dir][1];
				if (getCell(x, y) != NOCHESS)
					continue;
				Point p(x, y);
				if (!vis[x][y])
				{
					vis[x][y] = true;
					pointVector.push_back(p);
				}
			}
		}

		bool flag = false;
		int temp = pointVector.size();

		for (int i = 0; i < temp && !flag; i++)
		{
			for (int j = i + 1; j < temp && !flag; j++)
			{
				makeMove(pointVector[i].x, pointVector[i].y, type);
				makeMove(pointVector[j].x, pointVector[j].y, type);
				if (four.size + five.size == 0)
				{
					flag = true;
				}
				unMakeMove(pointVector[i].x, pointVector[i].y, type);
				unMakeMove(pointVector[j].x, pointVector[j].y, type);
			}
		}
		return (flag ? 2 : 3);
	}
	// 计算敌人所有的迫着数量
	int countTSSAllThreats(int type)
	{
		memset(vis, false, sizeof(vis));
		pointVector.clear();
		Table& four = (type == BLACK ? tables[0][4] : tables[4][0]);
		Table& five = (type == BLACK ? tables[0][5] : tables[5][0]);
		// 如果敌方活四，活五，则不存在迫着
		if (four.size == 0 && five.size == 0)
			return 0;
		// 判断是不是单迫着(单迫着一定由眠四眠五产生)
		if (four.size != 0 || five.size != 0)
		{
			Table& tab = (four.size == 0 ? five : four);
			for (int i = 0; i < 6; i++)
			{

				int x = tab.roadVector[0]->row + i * DIR[tab.roadVector[0]->dir][0];
				int y = tab.roadVector[0]->col + i * DIR[tab.roadVector[0]->dir][1];
				if (board[x][y] != NOCHESS)
					continue;
				// 获取空格，虚拟落子，如果迫着消失，证明是单迫着
				makeMove(x, y, type);
				int t = four.size + five.size;
				unMakeMove(x, y, type);
				if (t == 0)
					return 1;
			}
		}
		// 不是单迫着，就一定是多迫着
		// 把活五的威胁算进去
		for (int i = 0; i < five.size; i++)
		{
			for (int j = 0; j < 6; j++)
			{
				int x = five.roadVector[i]->row + j * DIR[five.roadVector[i]->dir][0];
				int y = five.roadVector[i]->col + j * DIR[five.roadVector[i]->dir][1];
				if (board[x][y] != NOCHESS)
					continue;
				Point p(x, y);
				if (!vis[x][y])
				{
					vis[x][y] = true;
					pointVector.push_back(p);
				}
			}
		}
		// 把活四的威胁算进去
		for (int i = 0; i < four.size; i++)
		{
			for (int j = 0; j < 6; j++)
			{
				int x = four.roadVector[i]->row + j * DIR[four.roadVector[i]->dir][0];
				int y = four.roadVector[i]->col + j * DIR[four.roadVector[i]->dir][1];
				if (board[x][y] != NOCHESS)
					continue;
				Point p(x, y);
				if (!vis[x][y])
				{
					vis[x][y] = true;
					pointVector.push_back(p);
				}
			}
		}
		bool flag = false;
		int temp = pointVector.size();

		for (int i = 0; i < temp && !flag; i++)
		{
			for (int j = i + 1; j < temp && !flag; j++)
			{
				makeMove(pointVector[i].x, pointVector[i].y, type);
				makeMove(pointVector[j].x, pointVector[j].y, type);

				if (four.size == 0 && five.size == 0)
				{

					flag = true;
				}
				unMakeMove(pointVector[i].x, pointVector[i].y, type);
				unMakeMove(pointVector[j].x, pointVector[j].y, type);
			}
		}
		return (flag ? 2 : 3);
	}
};
class Move
{
public:
	vector<Step> moveList;
	// TSS中用于存储敌方堵棋
	vector<Step> enemyList;
	vector<Point> pointList;
	bool visit[GRIDSIZE][GRIDSIZE];
	// 开摆棋
	void getRandomChess(ChessBoard& chessBoard)
	{
		for (int i = 0; i < GRIDSIZE; i++)
		{
			for (int j = 0; j < GRIDSIZE; j++)
			{
				if (chessBoard.board[i][j] == NOCHESS)
				{
					Point p(i, j);
					pointList.push_back(p);
				}
			}
		}
	}
	// 产生着法，用于alpha_beta搜索
	void createMove(ChessBoard& chessBoard, int type)
	{
		moveList.clear();
		pointList.clear();
		// 计算对方威胁
		int threats = chessBoard.countAllThreats(type);
		// 博弈树中找必胜的点

		// 堵一个攻击另一个
		if (threats == 1)
		{
			generateSingleBlocks(chessBoard, type);
		}
		// 两个全部用来堵
		else if (threats >= 2)
		{
			generateDoubleBlocks(chessBoard, type);
		}
		// 产生好点
		else
		{
			generateGoodValuePoints(chessBoard, type);
		}

		// 排序，启发式搜索
		sortMove();
	}

	// 产生双威胁着法，用于TSS搜索
	void createDoubleThreatsMoveForTSS(ChessBoard& chessBoard, int type)
	{

		moveList.clear();
		pointList.clear();
		// 首先生成必胜着法
		generateWinMoveForTSS(chessBoard, type);
		if (moveList.size() != 0)
			return;
		// 如果没有必胜的棋，展开双威胁
		generateDoubleThreatsForTSS(chessBoard, type);
	}

	void sortMove()
	{
		sort(moveList.begin(), moveList.end());
	}

	void findblanks(Road* road, ChessBoard& chessBoard)
	{
		for (int i = 0; i < 6; i++)
		{
			int x = road->row + i * DIR[road->dir][0];
			int y = road->col + i * DIR[road->dir][1];
			if (!isLegal(x, y) || chessBoard.getCell(x, y) != NOCHESS)
				continue;
			if (visit[x][y] == false)
			{
				Point p(x, y);
				pointList.push_back(p);
				visit[x][y] = true;
			}
		}
	}

	// 获取潜力点，即可能成为威胁的点
	void getPotentialPoints(ChessBoard& chessBoard, int type)
	{
		// 我方连二或者连三的点即为潜力点
		Table& ownTwo = (type == BLACK ? chessBoard.tables[2][0] : chessBoard.tables[0][2]);
		Table& ownThree = (type == BLACK ? chessBoard.tables[3][0] : chessBoard.tables[0][3]);
		int lenOwnTwo = ownTwo.size, lenOwnThree = ownThree.size;
		for (int k = 0; k < lenOwnTwo; k++)
		{
			findblanks(ownTwo.roadVector[k], chessBoard);
		}
		for (int k = 0; k < lenOwnThree; k++)
		{
			findblanks(ownThree.roadVector[k], chessBoard);
		}
	}
	// 产生必胜着法
	void generateWinMoveForTSS(ChessBoard& chessBoard, int type)
	{
		moveList.clear();
		Table& four = (type == BLACK ? chessBoard.tables[4][0] : chessBoard.tables[0][4]);
		Table& five = (type == BLACK ? chessBoard.tables[5][0] : chessBoard.tables[0][5]);
		Step step;
		if (four.size != 0)
		{
			for (int i = 0, ind = 0; i < 6; i++)
			{
				int x = four.roadVector[0]->row + i * DIR[four.roadVector[0]->dir][0];
				int y = four.roadVector[0]->col + i * DIR[four.roadVector[0]->dir][1];
				if (chessBoard.board[x][y] != NOCHESS)
					continue;
				if (ind == 0)
				{
					step.pos[0] = x;
					step.pos[1] = y;
					ind++;
				}
				else
				{
					step.pos[2] = x;
					step.pos[3] = y;
				}
			}
			moveList.push_back(step);
		}

		if (five.size != 0 && moveList.size() == 0)
		{
			pointList.clear();
			getRandomChess(chessBoard);
			int rowlen = pointList.size();
			for (int i = 0; i < rowlen; i++)
			{
				for (int j = i + 1; j < rowlen; j++)
				{
					step.pos[0] = pointList[i].x;
					step.pos[1] = pointList[i].y;
					step.pos[2] = pointList[j].x;
					step.pos[3] = pointList[j].y;
					break;
				}
				break;
			}

			for (int i = 0; i < 6; i++)
			{
				int x = five.roadVector[0]->row + i * DIR[five.roadVector[0]->dir][0];
				int y = five.roadVector[0]->col + i * DIR[five.roadVector[0]->dir][1];
				if (chessBoard.board[x][y] != NOCHESS)
					continue;
				step.pos[0] = x;
				step.pos[1] = y;
			}

			moveList.push_back(step);
		}
	}
	// 两个子全部用来堵
	void generateDoubleBlocks(ChessBoard& chessBoard, int type)
	{
		// 对方连四或者连五
		Table& four = (type == BLACK ? chessBoard.tables[0][4] : chessBoard.tables[4][0]);
		Table& five = (type == BLACK ? chessBoard.tables[0][5] : chessBoard.tables[5][0]);
		int lenfour = four.size, lenfive = five.size;
		pointList.clear();
		memset(visit, false, sizeof(visit));
		// 先把空白块存起来
		for (int k = 0; k < lenfour; k++)
		{
			findblanks(four.roadVector[k], chessBoard);
		}

		for (int k = 0; k < lenfive; k++)
		{
			findblanks(five.roadVector[k], chessBoard);
		}

		int rowlen = pointList.size();
		// 计算空白块，看看它能不能真正破除威胁
		for (int i = 0; i < rowlen; i++)
		{
			for (int j = i + 1; j < rowlen; j++)
			{
				chessBoard.makeMove(pointList[i].x, pointList[i].y, type);
				chessBoard.makeMove(pointList[j].x, pointList[j].y, type);
				// 能破除，上升
				if (four.size + five.size == 0)
				{
					Step step(pointList[i].x, pointList[i].y, pointList[j].x, pointList[j].y);
					step.value = chessBoard.getValue(type);
					moveList.push_back(step);
				}
				chessBoard.unMakeMove(pointList[j].x, pointList[j].y, type);
				chessBoard.unMakeMove(pointList[i].x, pointList[i].y, type);
			}
		}
		if (moveList.size() == 0)
		{
			Step step(pointList[0].x, pointList[0].y, pointList[1].x, pointList[1].y);
			step.value = -1;
			moveList.push_back(step);
		}
	}
	// 两个子全部用来堵（TSS专用）
	void generateDoubleBlocksForTSS(ChessBoard& chessBoard, int type)
	{

		// 对方连四或者连五
		Table& four = (type == BLACK ? chessBoard.tables[0][4] : chessBoard.tables[4][0]);
		Table& five = (type == BLACK ? chessBoard.tables[0][5] : chessBoard.tables[5][0]);
		int lenfour = four.size, lenfive = five.size;
		enemyList.clear();
		pointList.clear();
		memset(visit, false, sizeof(visit));
		// 先把空白块存起来
		for (int k = 0; k < lenfour; k++)
		{
			findblanks(four.roadVector[k], chessBoard);
		}

		for (int k = 0; k < lenfive; k++)
		{
			findblanks(five.roadVector[k], chessBoard);
		}

		int rowlen = pointList.size();

		// 计算空白块，看看它能不能真正破除威胁
		for (int i = 0; i < rowlen; i++)
		{
			for (int j = i + 1; j < rowlen; j++)
			{
				chessBoard.makeMove(pointList[i].x, pointList[i].y, type);
				chessBoard.makeMove(pointList[j].x, pointList[j].y, type);
				if (four.size + five.size == 0)
				{
					Step step(pointList[i].x, pointList[i].y, pointList[j].x, pointList[j].y);
					enemyList.push_back(step);
				}
				chessBoard.unMakeMove(pointList[j].x, pointList[j].y, type);
				chessBoard.unMakeMove(pointList[i].x, pointList[i].y, type);
			}
		}
		// cout<<pointList.size()<<endl;
		// 实在堵不住，随便下两步开摆！
		if (enemyList.size() == 0)
		{

			Step step(pointList[0].x, pointList[0].y, pointList[1].x, pointList[1].y);
			enemyList.push_back(step);
		}
	}

	// 堵一个攻击另一个
	void generateSingleBlocks(ChessBoard& chessBoard, int type)
	{
		Table& four = (type == BLACK ? chessBoard.tables[0][4] : chessBoard.tables[4][0]);
		Table& five = (type == BLACK ? chessBoard.tables[0][5] : chessBoard.tables[5][0]);
		int lenfour = four.size, lenfive = five.size;
		pointList.clear();
		memset(visit, false, sizeof(visit));
		for (int k = 0; k < lenfour; k++)
		{
			findblanks(four.roadVector[k], chessBoard);
		}

		for (int k = 0; k < lenfive; k++)
		{
			findblanks(five.roadVector[k], chessBoard);
		}

		// 防御第一个点，攻击第二个点
		int temp1 = pointList.size();
		getGoodConnectPoints(chessBoard, type);
		int temp2 = pointList.size();
		for (int i = 0; i < temp1; i++)
		{
			// 破除
			chessBoard.makeMove(pointList[i].x, pointList[i].y, type);
			if (four.size + five.size == 0)
			{
				for (int j = temp1; j < temp2; j++)
				{
					chessBoard.makeMove(pointList[j].x, pointList[j].y, type);
					Step step(pointList[i].x, pointList[i].y, pointList[j].x, pointList[j].y);
					step.value = chessBoard.getValue(type);
					moveList.push_back(step);
					chessBoard.unMakeMove(pointList[j].x, pointList[j].y, type);
				}
			}
			chessBoard.unMakeMove(pointList[i].x, pointList[i].y, type);
		}
	}
	// 对方连1到底要不要 bug
	// 产生连接上的好点，定义好点：我方连1，2，3，对方连1, 2，3
	void getGoodConnectPoints(ChessBoard& chessBoard, int type)
	{
		Table& two = (type == BLACK ? chessBoard.tables[0][2] : chessBoard.tables[2][0]);
		Table& three = (type == BLACK ? chessBoard.tables[0][3] : chessBoard.tables[3][0]);
		Table& ownOne = (type == BLACK ? chessBoard.tables[1][0] : chessBoard.tables[0][1]);
		Table& ownTwo = (type == BLACK ? chessBoard.tables[2][0] : chessBoard.tables[0][2]);
		Table& ownThree = (type == BLACK ? chessBoard.tables[3][0] : chessBoard.tables[0][3]);

		int lenOwnOne = ownOne.size, lenOwnTwo = ownTwo.size, lenthree = three.size, lentwo = two.size,
			lenOwnThree = ownThree.size;

		for (int k = 0; k < lenthree; k++)
		{
			findblanks(three.roadVector[k], chessBoard);
		}

		for (int k = 0; k < lentwo; k++)
		{
			findblanks(two.roadVector[k], chessBoard);
		}
		for (int k = 0; k < lenOwnThree; k++)
		{
			findblanks(ownThree.roadVector[k], chessBoard);
		}
		for (int k = 0; k < lenOwnTwo; k++)
		{
			findblanks(ownTwo.roadVector[k], chessBoard);
		}
		for (int k = 0; k < lenOwnOne; k++)
		{
			findblanks(ownOne.roadVector[k], chessBoard);
		}
		int len = pointList.size();
		// 连活路都没有了，说明已经平局了，那直接随便下两个点
		if (len == 0)
		{
			getRandomChess(chessBoard);
		}
	}

	// 综合评估，产生好的着法
	void generateGoodValuePoints(ChessBoard& chessBoard, int type)
	{
		pointList.clear();
		memset(visit, false, sizeof(visit));
		getGoodConnectPoints(chessBoard, type);
		int len = pointList.size();
		int temp = len;
		for (int i = 0; i < len; i++)
		{
			for (int j = i + 1; j < temp; j++)
			{
				chessBoard.makeMove(pointList[i].x, pointList[i].y, type);
				chessBoard.makeMove(pointList[j].x, pointList[j].y, type);
				Step step(pointList[i].x, pointList[i].y, pointList[j].x, pointList[j].y);
				step.value = chessBoard.getValue(type);
				moveList.push_back(step);
				chessBoard.unMakeMove(pointList[j].x, pointList[j].y, type);
				chessBoard.unMakeMove(pointList[i].x, pointList[i].y, type);
			}
			temp--;
		}
	}

	// 产生双威胁着法
	void generateDoubleThreatsForTSS(ChessBoard& chessBoard, int type)
	{

		pointList.clear();
		moveList.clear();
		memset(visit, false, sizeof(visit));
		getPotentialPoints(chessBoard, type);
		int len = pointList.size();
		for (int i = 0; i < len; i++)
		{
			for (int j = i + 1; j < len; j++)
			{
				// 从潜力点中进行筛选，得到真正威胁点
				chessBoard.makeMove(pointList[i].x, pointList[i].y, type);
				chessBoard.makeMove(pointList[j].x, pointList[j].y, type);
				if (chessBoard.countDoubleThreats(type ^ 1) >= 2)
				{
					Step step(pointList[i].x, pointList[i].y, pointList[j].x, pointList[j].y);
					moveList.push_back(step);
				}
				chessBoard.unMakeMove(pointList[j].x, pointList[j].y, type);
				chessBoard.unMakeMove(pointList[i].x, pointList[i].y, type);
			}
		}
	}
};
class Search
{
private:
	vector<Step> moveVector;
	vector<Step> abVector;
	vector<Step> reviseVector;
	Step bestMove;

public:
	Step findBestMove(int type, ChessBoard& chessBoard)
	{
		// 首先进行TSS搜索
		// 使用最短胜利路径
		if (TSS(type, chessBoard, tr::tssDepth))
		{
			// cout << "tss成功！" << endl;
			// cout<<"tss用时："<<getDuringTime()<<"ms"<<endl;
			return bestMove;
		}
		//cout << "TSS用时：" << getDuringTime() << endl;
		// TSS失败，进行alphaBeta搜索
		alphaBeta(tr::alphaBetaDepth, -INF, INF, type, chessBoard);
		// cout<<isTssSuccess<<"234"<<endl;
		// cout<<temp.pos[0]<<' '<<temp.pos[1]<<' '<<temp.pos[2]<<' '<<temp.pos[3]<<endl;
		// cout<<bestMove.pos[0]<<' '<<bestMove.pos[1]<<' '<<bestMove.pos[2]<<' '<<bestMove.pos[3]<<endl;
		//cout << "博弈树用时：" << getDuringTime() << endl;
		return bestMove;
	}
	// 负极大值搜索，alpha_beta + PVS剪枝
	int alphaBeta(int depth, int alpha, int beta, int type, ChessBoard& chessBoard)
	{
		if (getDuringTime() > threshold)
			return alpha;
		if (depth == 0)
		{
			return chessBoard.getValue(type);
		}
		int value = -INF;
		bool flag = false;
		Move move;
		move.createMove(chessBoard, type);
		int num = move.moveList.size();
		num = min(tr::alphaBetaMaxNode, num);
		//		// 先手开局直接贪心
		//		if (currBotColor == BLACK && turnID <= start)
		//		{
		//			bestMove = move.moveList[0];
		//			return alpha;
		//		}
				// cout<<num<<endl;
				// bug, 可以调整反tss的时机
		if (depth == tr::alphaBetaDepth)
			bestMove = move.moveList[0];
		if (depth == tr::alphaBetaDepth)
		{
			for (int i = 0; i < num; i++)
			{
				// cout<<move.moveList[i].pos[0]<<' '<<move.moveList[i].pos[1]<<' '<<move.moveList[i].pos[2]<<' '<<move.moveList[i].pos[3]<<endl;
				chessBoard.makeMove(move.moveList[i].pos[0], move.moveList[i].pos[1], type);
				chessBoard.makeMove(move.moveList[i].pos[2], move.moveList[i].pos[3], type);
				if (!antiTSS(type ^ 1, chessBoard, tr::antiTssDepth))
				{
					reviseVector.push_back(move.moveList[i]);
				}
				chessBoard.unMakeMove(move.moveList[i].pos[2], move.moveList[i].pos[3], type);
				chessBoard.unMakeMove(move.moveList[i].pos[0], move.moveList[i].pos[1], type);
				if (getDuringTime() > antiTssTime)
					break;
			}
			// 如果有不被敌方迫着的点
			if (reviseVector.size() != 0)
			{
				move.moveList = reviseVector;
				// cout<<"pre:"<<num<<endl;
				num = reviseVector.size();
				// cout<<"after:"<<num<<endl;
			}
			// cout<<"anti_tss用时:"<<getDuringTime()<<endl;
		}

		for (int i = 0; i < num; i++)
		{
			chessBoard.makeMove(move.moveList[i].pos[0], move.moveList[i].pos[1], type);
			chessBoard.makeMove(move.moveList[i].pos[2], move.moveList[i].pos[3], type);
			// abVector.push_back(move.moveList[i]);
			if (flag)
			{
				// 空窗试探
				value = -alphaBeta(depth - 1, -alpha - 1, -alpha, type ^ 1, chessBoard);
				if (value > alpha && value < beta)
				{
					value = -alphaBeta(depth - 1, -beta, -alpha, type ^ 1, chessBoard);
				}
			}
			else
			{
				value = -alphaBeta(depth - 1, -beta, -alpha, type ^ 1, chessBoard);
			}
			// abVector.pop_back();
			chessBoard.unMakeMove(move.moveList[i].pos[2], move.moveList[i].pos[3], type);
			chessBoard.unMakeMove(move.moveList[i].pos[0], move.moveList[i].pos[1], type);
			if (value >= beta)
			{
				return beta;
			}
			if (value > alpha)
			{
				alpha = value;
				flag = true;
				if (depth == tr::alphaBetaDepth)
				{
					// cout<<345<<endl;
					bestMove = move.moveList[i];
				}
			}
		}
		return alpha;
	}
	bool TSS(int type, ChessBoard& chessBoard, int depth)
	{
		if (getDuringTime() > tssTime)
			return false;
		// 我方目前下子存在威胁直接赢
		if (chessBoard.countTSSAllThreats(type ^ 1) != 0)
		{
			// 如果刚开始我方就能赢，那直接赢
			if (depth == tr::tssDepth)
			{
				Move move;
				move.createDoubleThreatsMoveForTSS(chessBoard, type);
				moveVector.push_back(move.moveList[0]);
			}
			bestMove = moveVector[0];
			return true;
		}

		// 敌方如果形成威胁，我方返回false
		if (chessBoard.countTSSAllThreats(type) != 0)
			return false;

		// depth为0，return false；
		if (depth == 0)
			return false;
		// 行棋
		Move move;
		move.createDoubleThreatsMoveForTSS(chessBoard, type);
		int num = move.moveList.size();
		num = min(num, tr::tssMaxNode);
		// 我方没形成威胁
		if (num == 0)
			return false;
		// 推测所有可能赢或者形成威胁的点
		for (int i = 0; i < num; i++)
		{
			chessBoard.makeMove(move.moveList[i].pos[0], move.moveList[i].pos[1], type);
			chessBoard.makeMove(move.moveList[i].pos[2], move.moveList[i].pos[3], type);
			moveVector.push_back(move.moveList[i]);
			move.generateDoubleBlocksForTSS(chessBoard, type ^ 1);
			int eNum = move.enemyList.size();
			bool flag = false;
			for (int j = 0; j < eNum; j++)
			{
				chessBoard.makeMove(move.enemyList[j].pos[0], move.enemyList[j].pos[1], type ^ 1);
				chessBoard.makeMove(move.enemyList[j].pos[2], move.enemyList[j].pos[3], type ^ 1);
				flag = TSS(type, chessBoard, depth - 1);
				chessBoard.unMakeMove(move.enemyList[j].pos[2], move.enemyList[j].pos[3], type ^ 1);
				chessBoard.unMakeMove(move.enemyList[j].pos[0], move.enemyList[j].pos[1], type ^ 1);
				if (flag == false)
					break;
			}
			moveVector.pop_back();
			chessBoard.unMakeMove(move.moveList[i].pos[2], move.moveList[i].pos[3], type);
			chessBoard.unMakeMove(move.moveList[i].pos[0], move.moveList[i].pos[1], type);
			if (flag == true)
				return true;
		}
		// 推测出这条路我方未取得胜利
		return false;
	}

	bool antiTSS(int type, ChessBoard& chessBoard, int depth)
	{
		// 我方目前下子存在威胁直接赢
		if (chessBoard.countTSSAllThreats(type ^ 1) != 0)
			return true;
		// 敌方如果形成威胁，我方返回false
		if (chessBoard.countTSSAllThreats(type) != 0)
			return false;
		// depth为0，敌方已经迫着了我depth回合，预测以后可能还会迫着，层数太深复杂度高，目前的折中策略；
		//  bug 这里的取值需要讨论到底是true or false
		if (depth == 0)
			return true;

		// 行棋
		Move move;
		move.createDoubleThreatsMoveForTSS(chessBoard, type);
		int num = move.moveList.size();
		num = min(num, tr::antiMaxNode);
		// 我方没形成威胁
		if (num == 0)
			return false;
		// 推测所有可能赢或者形成威胁的点
		for (int i = 0; i < num; i++)
		{
			chessBoard.makeMove(move.moveList[i].pos[0], move.moveList[i].pos[1], type);
			chessBoard.makeMove(move.moveList[i].pos[2], move.moveList[i].pos[3], type);
			abVector.push_back(move.moveList[i]);
			move.generateDoubleBlocksForTSS(chessBoard, type ^ 1);
			int eNum = move.enemyList.size();
			bool flag = false;
			for (int j = 0; j < eNum; j++)
			{
				chessBoard.makeMove(move.enemyList[j].pos[0], move.enemyList[j].pos[1], type ^ 1);
				chessBoard.makeMove(move.enemyList[j].pos[2], move.enemyList[j].pos[3], type ^ 1);
				flag = antiTSS(type, chessBoard, depth - 1);
				chessBoard.unMakeMove(move.enemyList[j].pos[2], move.enemyList[j].pos[3], type ^ 1);
				chessBoard.unMakeMove(move.enemyList[j].pos[0], move.enemyList[j].pos[1], type ^ 1);
				if (flag == false)
					break;
			}
			abVector.pop_back();
			chessBoard.unMakeMove(move.moveList[i].pos[2], move.moveList[i].pos[3], type);
			chessBoard.unMakeMove(move.moveList[i].pos[0], move.moveList[i].pos[1], type);
			if (flag == true)
				return true;
		}
		// 推测出这条路我方未取得胜利
		return false;
	}
};

// 判断是否在棋盘内
inline bool inMap(int x, int y)
{
	if (x < 0 || x >= GRIDSIZE || y < 0 || y >= GRIDSIZE)
		return false;
	return true;
}

// 在坐标处落子，检查是否合法或模拟落子
bool ProcStep(int x0, int y0, int x1, int y1, int grid_color, bool check_only)
{
	if (x1 == -1 || y1 == -1)
	{
		if (!inMap(x0, y0) || tr::gridInfo[x0][y0] != NOCHESS)
			return false;
		if (!check_only)
		{
			tr::gridInfo[x0][y0] = grid_color;
		}
		return true;
	}
	else
	{
		if ((!inMap(x0, y0)) || (!inMap(x1, y1)))
			return false;
		if (tr::gridInfo[x0][y0] != NOCHESS || tr::gridInfo[x1][y1] != NOCHESS)
			return false;
		if (!check_only)
		{
			tr::gridInfo[x0][y0] = grid_color;
			tr::gridInfo[x1][y1] = grid_color;
		}
		return true;
	}
}
struct BotMessage;
void Connect6Info(BotMessage* botmessage)
{
	srand(time(NULL));
	//freopen("input.txt", "r", stdin);
	//freopen("out.txt", "w+", stdout);
	Step enemyStep;
	enemyStep.pos[0] = 0, enemyStep.pos[1] = 0, enemyStep.pos[2] = 0, enemyStep.pos[3] = 0;
	int x0, y0, x1, y1;
	// 初始化棋盘
	for (int i = 0; i < GRIDSIZE; i++)
		for (int j = 0; j < GRIDSIZE; j++)
			tr::gridInfo[i][j] = NOCHESS;

	// 分析自己收到的输入和自己过往的输出，并恢复棋盘状态
	cin >> tr::turnID;
	tr::currBotColor = WHITE; // 先假设自己是白方
	for (int i = 0; i < tr::turnID; i++)
	{
		// 根据这些输入输出逐渐恢复状态到当前回合
		cin >> x0 >> y0 >> x1 >> y1;
		if (x0 == -1)
			tr::currBotColor = BLACK; // 第一回合收到坐标是-1, -1，说明我是黑方
		if (x0 >= 0)
			ProcStep(x0, y0, x1, y1, tr::currBotColor ^ 1, false); // 模拟对方落子
		if (i < tr::turnID - 1)
		{
			cin >> x0 >> y0 >> x1 >> y1;
			if (x0 >= 0)
				ProcStep(x0, y0, x1, y1, tr::currBotColor, false); // 模拟己方落子
		}
		if (i == tr::turnID - 1)
		{
			enemyStep.pos[0] = x0;
			enemyStep.pos[1] = y0;
			enemyStep.pos[2] = x1;
			enemyStep.pos[3] = y1;
		}
	}
	/************************************************************************************/
	/***在下面填充你的代码，决策结果（本方将落子的位置）存入startX、startY、resultX、resultY中*****/
	// 下面仅为随机策略的示例代码，且效率低，可删除
	bool selfFirstBlack = (tr::turnID == 1 && tr::currBotColor == BLACK);  // 本方是黑方先手
	bool selfSecondWhite = (tr::turnID == 1 && tr::currBotColor == WHITE); // 本方是白方后手
	Step bestMove;
	if (selfFirstBlack)
	{
		bestMove.pos[0] = 7;
		bestMove.pos[1] = 7;
		bestMove.pos[2] = -1;
		bestMove.pos[3] = -1;
	}
	else if (selfSecondWhite)
	{
		while (1)
		{
			int i = rand() % 4;
			int x1 = enemyStep.pos[0] + open[i][0];
			int y1 = enemyStep.pos[1] + open[i][1];
			int x2 = enemyStep.pos[0] + open[i][2];
			int y2 = enemyStep.pos[1] + open[i][3];
			if (isLegal(x1, y1) && isLegal(x2, y2))
			{
				bestMove.pos[0] = x1;
				bestMove.pos[1] = y1;
				bestMove.pos[2] = x2;
				bestMove.pos[3] = y2;
				break;
			}
		}
	}
	else
	{
		// 开局回合深度为2
		// 第二回合最好多活二或者堵别人活二，深度太高没意义
		if (tr::turnID <= 3)
		{
			tr::alphaBetaDepth = 3;
			tr::alphaBetaMaxNode = 60;
			tr::tssDepth = 5;
			tr::tssMaxNode = 12;
			tr::antiTssDepth = 4;
			tr::antiMaxNode = 12;
		}
		else
		{
			tr::alphaBetaDepth = 4;
			tr::alphaBetaMaxNode = 25;
			tr::tssDepth = 5;
			tr::tssMaxNode = 12;
			tr::antiTssDepth = 3;
			tr::antiMaxNode = 12;
		}
		Search s;
		ChessBoard chessBoard;
		chessBoard.init();
		// cout<<"初始化用时："<<getDuringTime()<<"ms"<<endl;
		bestMove = s.findBestMove(tr::currBotColor, chessBoard);
	}

	/****在上方填充你的代码，决策结果（本方将落子的位置）存入startX、startY、resultX、resultY中****/
	/************************************************************************************/

	// 决策结束，向平台输出决策结果

	cout << bestMove.pos[0] << ' ' << bestMove.pos[1] << ' ' << bestMove.pos[2] << ' ' << bestMove.pos[3] << endl;
	// cout<<"博弈树用时："<<getDuringTime()<<"ms"<<endl;
}
#endif