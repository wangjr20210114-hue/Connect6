#ifndef OPTIMIZATION
#define OPTIMIZATION

#include <iostream>
#include <string>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <cmath>
#include <algorithm>
#include <vector>
#include <queue>
//#include <direct.h>

#define GRIDSIZE 19	 // 棋盘大小
#define grid_blank 0 // 空格
#define grid_black 1 // 黑子
#define grid_white -1 // 白子

//选点的范围选择
#define FIRST_SCOPE 1
#define SECOND_SCOPE 2
// 记录每个点范围一格内上下左右限界
#define scopeLX(x, scope) max(x - scope, 0)
#define scopeRX(x, scope) min(x + scope, GRIDSIZE - 1)
#define scopeLY(y, scope) max(y - scope, 0)
#define scopeRY(y, scope) min(y + scope, GRIDSIZE - 1)
using namespace std;

int turnID = 0;								// 回合数
int selfBotColor;						// 本方所执子颜色（1为黑，-1为白，棋盘状态亦同）
int signBlack, signWhite;				// 如果我方为黑棋，signBlack = 1, signWhite = -1; 如果我方为白棋，signBlack = -1, signWhite = 1;
int gridInfo[GRIDSIZE][GRIDSIZE] = { 0 }; // 先x后y，记录棋盘状态
int fileNumber = 0; // 记录文件的个数,用于开局库训练
int startime; // 记录程序开始的时间,用于计时
int tssPathCount = 0; // 记录tss路径长度
bool enableTss = true; // 判断是否能进入tss搜索
bool blackwin = false; //黑子是否已经胜利
bool whitewin = false; //白子是否已经胜利
int openingType = 1; //开局库的种类
bool startOpeningBlack = false; //是否开启黑子开局库
bool startOpeningWhite = false; //是否开启白子开局库
int weTssCnt = 0; //我方进入TSS函数的次数
int oppTssCnt = 0; // 敌方进入TSS函数的次数
int blacksOpeningScore = 0; //黑方开局库分数
int whiteOpeningScore = 0; //白方开局库分数
int blackThreatNumbers = 0;
int whiteThreatNumbers = 0;
int blackRemoveThreatNumbers = 0;
int whiteRemoveThreatNumbers = 0;
// 记录开局库中我方要下的两步棋
int katagoX1, katagoY1, katagoX2, katagoY2;
// 记录一条路上黑白子数向路类型的映射
int roadTypeBlack[7][7]; // roadTypeBlack[i][j] 一条路上i个黑子，j个白子的类型
int roadTypeWhite[7][7]; // roadTypeWhite[i][j] 一条路上i个白子，j个黑子的类型

// 记录点到路的映射辅助数组
int rsx[GRIDSIZE][GRIDSIZE] = { 0 }; // rsx[i][j] 代表 point(i, j)对应横路的起始点起始横坐标，纵坐标因为不变故不需记录，row_start_x
int rex[GRIDSIZE][GRIDSIZE] = { 0 }; // rex[i][j] 代表 point(i, j)对应横路的起始点终止横坐标，纵坐标因为不变故不需记录，row_end_x
int csy[GRIDSIZE][GRIDSIZE] = { 0 }; // csy[i][j] 代表 point(i, j)对应纵路的起始点起始纵坐标，横坐标因为不变故不需记录，col_start_y
int cey[GRIDSIZE][GRIDSIZE] = { 0 }; // cey[i][j] 代表 point(i, j)对应纵路的起始点终止纵坐标，横坐标因为不变故不需记录，col_end_y
int psx[GRIDSIZE][GRIDSIZE] = { 0 }; // psx[i][j] 代表 point(i, j)对应主对角线的起始点起始横坐标，primary_start_x
int pex[GRIDSIZE][GRIDSIZE] = { 0 }; // pex[i][j] 代表 point(i, j)对应主对角线的起始点终止横坐标，primary_end_x
int psy[GRIDSIZE][GRIDSIZE] = { 0 }; // psy[i][j] 代表 point(i, j)对应副对角线的起始点起始纵坐标，primary_start_y
int pey[GRIDSIZE][GRIDSIZE] = { 0 }; // pey[i][j] 代表 point(i, j)对应副对角线的起始点终止纵坐标，primary_end_y
int ssx[GRIDSIZE][GRIDSIZE] = { 0 }; // ssx[i][j] 代表 point(i, j)对应副对角线的起始点起始横坐标，secondary_start_x
int ssy[GRIDSIZE][GRIDSIZE] = { 0 }; // ssy[i][j] 代表 point(i, j)对应副对角线的起始点起始纵坐标，secondary_start_y
int sex[GRIDSIZE][GRIDSIZE] = { 0 }; // sex[i][j] 代表 point(i, j)对应副对角线的起始点终止横坐标，secondary_end_x
int sey[GRIDSIZE][GRIDSIZE] = { 0 }; // sey[i][j] 代表 point(i, j)对应副对角线的起始点终止纵坐标，secondary_end_y

// 记录一轮中随博弈而变化的黑子、白子、范围
int gridBlack[GRIDSIZE][GRIDSIZE] = { 0 }; // 记录一轮中随博弈而变化的黑子
int gridWhite[GRIDSIZE][GRIDSIZE] = { 0 }; // 记录一轮中随博弈而变化的白子
int gridScope[GRIDSIZE][GRIDSIZE] = { 0 }; // 记录一轮中随博弈而变化的范围
const int INF = 0x3f3f3f3f;
// 时间限界1s
const int LIMIT_CLOCKS = CLOCKS_PER_SEC * 1;
const int clockThreshold = LIMIT_CLOCKS;
// tss最高深度限界
const int TSS_DEPTH = 15;
// ab树最高限界
const int AB_DEPTH = 6;
//const int AB_DEPTH_ = 5;
// 评分表 敌我相同 保持中庸
int roadScore[7] = { 0, 17, 78, 141, 788, 1030, 100000 };
// 选点广度表, 选点广度随深度递减, 作用ab树
int widthTable[AB_DEPTH] = { 64, 64, 10, 10, 10, 1 };

/************************************ 结构体定义 ******************************************************/
enum AffectType // 影响的类型
{
	AFFECT_COMMON = 0,	// 普通点
	AFFECT_THREAT = 1,	// 威胁点
	AFFECT_PREVENT = 2, // 解除对方威胁点
	AFFECT_END = 4,		// 结束点
};
enum ChessState // 棋盘状态
{
	COMMON = 0, // 普通棋盘状态
	WE_THREAT,	// 我方威胁对方
	OPP_THREAT, // 对方威胁我方
	END,		// 结束状态
};
enum DirectionBit // 位状态方向
{
	ROW_DIRECTION = 1,	// 横向方向 0001
	COL_DIRECTION = 2,	// 纵向方向 0010
	PRI_DIRECTION = 4,	// 主对角线方向 0100
	SEC_DIRECTION = 8,	// 副对角线方向 1000
	ALL_DIRECTION = 15, // 所有方向 1111
};
enum DirectionType // 方向类型
{
	ROW = 0, // 横向方向
	COL,	 // 纵向方向
	PRI,	 // 主对角线方向
	SEC,	 // 副对角线方向
};
struct Point
{
	int x, y;								// 点的坐标
	//Point() : x(-1), y(-1) {}					// 默认构造函数
	Point() {}
	Point(int _x, int _y) : x(_x), y(_y) {} // 构造函数
};
struct EvalResult // 局面的评估结果
{
	// 局面的状态
	ChessState currentState, simulateState;
	int lineBlackRoadNumber[4][8];
	int lineWhiteRoadNumber[4][8];
	// 局面的评估值
	int currentValue, simulateValue, deltaValue;
};
struct PointAffect // 每个点的影响
{
	int value;																 // 该点的价值
	int affect;																 // 该点的影响
	EvalResult evalResult;													 // 该点的评估结果
	PointAffect() : value(0), affect(0) {}									 // 默认构造函数
	PointAffect(int _value, int _affect) : value(_value), affect(_affect) {} // 构造函数
};
struct Step // 双点 一步
{
	Point p1, p2;									 // 两点
	int affect1, affect2;							 // 两点的影响
	int value;										 // 两点的总价值
	Step() {}										 // 默认构造函数
	Step(Point _p1, Point _p2) : p1(_p1), p2(_p2) {} // 构造函数
	bool operator<(const Step& s) const				 // 重载小于运算符
	{
		return value < s.value; // 用于优先队列
	}
	bool operator>(const Step& s) const // 重载大于运算符
	{
		return value > s.value; // 用于优先队列
	}
};
struct DualPoint
{
	int x1, y1, x2, y2;
	DualPoint() :x1(-1), y1(-1), x2(-1), y2(-1) {}
	DualPoint(int _x1, int _y1, int _x2, int _y2) :x1(_x1), y1(_y1), x2(_x2), y2(_y2) {}
};
// 机器博弈专用
struct BotMessage
{
	int turnID;
	int size;
	vector<DualPoint> stepVector;
	BotMessage():turnID(1), size(0) {}
	void clear()
	{
		turnID = 1;
		size = 0;
		stepVector.clear();
	}
	void print()
	{
		for (int i = 0; i < stepVector.size(); i++)
		{
			cout << stepVector[i].x1 << ' ' << stepVector[i].y1 << ' ' << stepVector[i].x2 << ' ' << stepVector[i].y2 << endl;
		}
	}
	vector<DualPoint> getPreviousChess()
	{
		vector<DualPoint> tempStepVector;
		if (size <= 0 || stepVector.empty() || size > stepVector.size())
			return tempStepVector;
		int k = 0;
		for (int i = 0; i < size; i++)
			tempStepVector.push_back(stepVector[i]);
		return tempStepVector;
	}
};
BotMessage blackBot;//黑色Bot
BotMessage whiteBot; //白色Bot
/*****************************************************************************************************/
// 全局量 ---> TSS
vector<Step> tssSteps; //tss目前存储的走法步数
vector<Step> tssMaxSteps; //tss目前存储的最多走法步数



/**********************************  基础判断函数， 多为内联类型 ********************************************/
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
		if (!inMap(x0, y0) || gridInfo[x0][y0] != grid_blank)
			return false;
		if (!check_only)
		{
			gridInfo[x0][y0] = grid_color;
		}
		return true;
	}
	else
	{
		if ((!inMap(x0, y0)) || (!inMap(x1, y1)))
			return false;
		if (gridInfo[x0][y0] != grid_blank || gridInfo[x1][y1] != grid_blank)
			return false;
		if (!check_only)
		{
			gridInfo[x0][y0] = grid_color;
			gridInfo[x1][y1] = grid_color;
		}
		return true;
	}
}
//判断是否为空
inline bool isBlank(const Point& p)
{
	if (!inMap(p.x, p.y))
		return false;
	return !gridBlack[p.x][p.y] && !gridWhite[p.x][p.y];
}
// 是否为空
inline bool isBlank(const Point& p, int blacks[GRIDSIZE][GRIDSIZE], int whites[GRIDSIZE][GRIDSIZE])
{
	if (!inMap(p.x, p.y))
		return false;
	return !blacks[p.x][p.y] && !whites[p.x][p.y];
}
//判断是否为空
inline bool isBlank2(const Point& p)
{
	if (!inMap(p.x, p.y))
		return false;
	return gridInfo[p.x][p.y] == grid_blank;
}
//判断是否为空棋盘
inline bool isBlankChess()
{
	for (int i = 0; i < GRIDSIZE; i++)
		for (int j = 0; j < GRIDSIZE; j++)
			if (gridInfo[i][j] != grid_blank)
				return false;
	return true;
}
// 是否为scope内的点位
inline bool isCandidate(const Point& p, int blacks[][GRIDSIZE], int whites[][GRIDSIZE], int scope[][GRIDSIZE])
{
	if (!isBlank(p, blacks, whites))
		return false;
	return scope[p.x][p.y];
}
// 将走法加入大根堆，即保存最大值，当大根堆满了，如果此时新来的way的value大于大根堆的顶部，则弹出顶部，再插入新way
inline void pushDoublePointsInHeap(priority_queue<Step, vector<Step>, greater<Step>>& heap, const Step& step, int width)
{
	if (heap.size() < width)
	{
		heap.push(step);
	}
	else if (step.value > (heap.top()).value)
	{
		heap.pop();
		heap.push(step);
	}
}
// 将走法加入小根堆，即保存最小值，当小根堆满了，如果此时新来的way的value小于小根堆的顶部，则弹出顶部，再插入新way
inline void pushDoublePointsInHeap(priority_queue<Step, vector<Step>, less<Step>>& heap, const Step& step, int width)
{
	if (heap.size() < width)
	{
		heap.push(step);
	}
	else if (step.value < (heap.top()).value)
	{
		heap.pop();
		heap.push(step);
	}
}
/*****************************************************************************************************/

/************************************ 初始化函数 ******************************************************/
// 路表辅助函数 黑路类型的初始化
void roadTypeBlackInit()
{
	int black, white;
	const int NaN = 7; // 一条路上同时存在黑白两子，这是无效的路类型
	// 初始化黑子有效路类型
	for (white = 0, black = 1; black <= 6; black++)
		roadTypeBlack[black][white] = black;
	// 黑子一个都没有，均为白子，对于黑子来说是0路
	for (black = 0, white = 1; white <= 6; white++)
		roadTypeBlack[black][white] = NaN;
	// 初始化无效路类型
	for (black = 1; black <= 6; black++)
		for (white = 1; white <= 6; white++)
			roadTypeBlack[black][white] = NaN;
}
// 路表辅助函数 白路类型的初始化
void roadTypeWhiteInit()
{
	int black, white;
	const int NaN = 7; // 一条路上同时存在黑白两子，这是无效的路类型
	// 白子一个都没有， 均为黑子，对于白子来说是0路
	for (white = 0, black = 1; black <= 6; black++)
		roadTypeWhite[black][white] = NaN;
	// 初始化白子有效路类型
	for (black = 0, white = 1; white <= 6; white++)
		roadTypeWhite[black][white] = white;
	// 初始化无效路类型
	for (black = 1; black <= 6; black++)
		for (white = 1; white <= 6; white++)
			roadTypeWhite[white][black] = NaN;
}
// 点到路的映射，通过一个点找到其对应路的起始点坐标和终止点坐标
void pointToRoadInit()
{
	for (int x = 0; x < GRIDSIZE; x++)
	{
		for (int y = 0; y < GRIDSIZE; y++)
		{
			// 横路起始点向前回溯5格，并保证不越界
			rsx[x][y] = max(0, x - 5);
			rex[x][y] = min(x, GRIDSIZE - 6);
			// 纵路起始点向前回溯5格，并保证不越界
			csy[x][y] = max(0, y - 5);
			cey[x][y] = min(y, GRIDSIZE - 6);
			// 主对角线起始点向前回溯5格，并保证不越界
			if (min(x, y) < 5)
			{
				if (x < y) // 如果横向越界
					psx[x][y] = 0, psy[x][y] = y - x;
				else // 如果纵向越界
					psx[x][y] = x - y, psy[x][y] = 0;
			}
			else // x, y都不越界
			{
				psx[x][y] = x - 5;
				psy[x][y] = y - 5;
			}
			pex[x][y] = min(x, GRIDSIZE - 6);
			pey[x][y] = min(y, GRIDSIZE - 6);
			// 副对角线起始点向前回溯5格，并保证不越界
			if (min(x, GRIDSIZE - 1 - y) < 5)
			{
				if (x < GRIDSIZE - 1 - y) // 如果横向越界
					ssx[x][y] = 0, ssy[x][y] = y + x;
				else // 如果纵向越界
					ssx[x][y] = x - (GRIDSIZE - 1 - y), ssy[x][y] = GRIDSIZE - 1;
			}
			else // x, y都不越界
			{
				ssx[x][y] = x - 5;
				ssy[x][y] = y + 5;
			}
			sex[x][y] = min(x, GRIDSIZE - 6);
			sey[x][y] = max(y, 5);
		}
	}
}
/*****************************************************************************************************/
// 落子/抬子 伴随空点范围的变化
void moveChess(const Point& p, bool isDown, int curColor, int blacks[GRIDSIZE][GRIDSIZE], int whites[GRIDSIZE][GRIDSIZE], int scope[GRIDSIZE][GRIDSIZE])
{
	if (!inMap(p.x, p.y))
		return;
	int(*curColors)[GRIDSIZE];
	curColors = (curColor == grid_black) ? blacks : whites;
	curColors[p.x][p.y] = isDown;
	int scopeValue = (isDown) ? 1 : -1;
	int lx = scopeLX(p.x, FIRST_SCOPE);
	int rx = scopeRX(p.x, FIRST_SCOPE);
	int ly = scopeLY(p.y, FIRST_SCOPE);
	int ry = scopeRY(p.y, FIRST_SCOPE);
	for (int sx = lx; sx <= rx; sx++)
		for (int sy = ly; sy <= ry; sy++)
			scope[sx][sy] += scopeValue;
}
// 落子
void downChess(const Point& p, int curColor, int blacks[GRIDSIZE][GRIDSIZE], int whites[GRIDSIZE][GRIDSIZE], int scope[GRIDSIZE][GRIDSIZE])
{
	moveChess(p, true, curColor, blacks, whites, scope);
}
// 抬子
void upChess(const Point& p, int curColor, int blacks[GRIDSIZE][GRIDSIZE], int whites[GRIDSIZE][GRIDSIZE], int scope[GRIDSIZE][GRIDSIZE])
{
	moveChess(p, false, curColor, blacks, whites, scope);
}
// flag = true return 4 or 5 number of roads
// 评估函数 评估单点对局面的影响 传入棋盘（blacks, whites） 是否模拟预测一下第二个点的价值 评估结果 选择特定的某条路（加快评估速度）
int evaluate(Point p, int curColor, int blacks[GRIDSIZE][GRIDSIZE], int whites[GRIDSIZE][GRIDSIZE], bool simulate, EvalResult& result, int checkLine)
{
	if (!inMap(p.x, p.y))
		return 0;
	int sumBlack, sumWhite;								// 记录黑白子总数
	auto blackRoadNumbers = result.lineBlackRoadNumber; // 记录黑白子在各条路上的数量
	auto whiteRoadNumbers = result.lineWhiteRoadNumber; // 记录黑白子在各条路上的数量
	//int blackRoadNumbers[4][8], whiteRoadNumbers[4][8]; // 记录黑白子在各条路上的数量

	// 横向
	if (checkLine & ROW_DIRECTION)
	{
		memset(blackRoadNumbers[ROW], 0, sizeof(blackRoadNumbers[ROW]));
		memset(whiteRoadNumbers[ROW], 0, sizeof(whiteRoadNumbers[ROW]));
		sumBlack = sumWhite = 0;
		// 先遍历一条路，之后的5条路通过颜色偏移计算
		// 这里横向和纵向一定不会越界，因为初始化时已经保证不越界
		// 斜向有可能越界，故斜向单独判断
		for (int i = rsx[p.x][p.y]; i <= rsx[p.x][p.y] + 5; i++)
		{
			sumBlack += blacks[i][p.y];
			sumWhite += whites[i][p.y];
		}
		blackRoadNumbers[ROW][roadTypeBlack[sumBlack][sumWhite]]++;
		whiteRoadNumbers[ROW][roadTypeWhite[sumBlack][sumWhite]]++;
		// 遍历其他5条路，只使用偏移量加速计算
		for (int i = rsx[p.x][p.y] + 1; i <= rex[p.x][p.y]; i++)
		{
			sumBlack += blacks[i + 5][p.y] - blacks[i - 1][p.y];
			sumWhite += whites[i + 5][p.y] - whites[i - 1][p.y];
			blackRoadNumbers[ROW][roadTypeBlack[sumBlack][sumWhite]]++;
			whiteRoadNumbers[ROW][roadTypeWhite[sumBlack][sumWhite]]++;
		}
	}
	// 纵向
	if (checkLine & COL_DIRECTION)
	{
		memset(blackRoadNumbers[COL], 0, sizeof(blackRoadNumbers[COL]));
		memset(whiteRoadNumbers[COL], 0, sizeof(whiteRoadNumbers[COL]));
		sumBlack = sumWhite = 0;
		for (int i = csy[p.x][p.y]; i <= csy[p.x][p.y] + 5; i++)
		{
			sumBlack += blacks[p.x][i];
			sumWhite += whites[p.x][i];
		}
		blackRoadNumbers[COL][roadTypeBlack[sumBlack][sumWhite]]++;
		whiteRoadNumbers[COL][roadTypeWhite[sumBlack][sumWhite]]++;
		for (int i = csy[p.x][p.y] + 1; i <= cey[p.x][p.y]; i++)
		{
			sumBlack += blacks[p.x][i + 5] - blacks[p.x][i - 1];
			sumWhite += whites[p.x][i + 5] - whites[p.x][i - 1];
			blackRoadNumbers[COL][roadTypeBlack[sumBlack][sumWhite]]++;
			whiteRoadNumbers[COL][roadTypeWhite[sumBlack][sumWhite]]++;
		}
	}
	// 主对角线
	if (checkLine & PRI_DIRECTION)
	{
		memset(blackRoadNumbers[PRI], 0, sizeof(blackRoadNumbers[PRI]));
		memset(whiteRoadNumbers[PRI], 0, sizeof(whiteRoadNumbers[PRI]));
		sumBlack = sumWhite = 0;
		if (inMap(psx[p.x][p.y] + 5, psy[p.x][p.y] + 5)) // 如果路是存在的
		{
			for (int i = psx[p.x][p.y], j = psy[p.x][p.y]; i <= psx[p.x][p.y] + 5 && j <= psy[p.x][p.y] + 5; i++, j++)
			{
				sumBlack += blacks[i][j];
				sumWhite += whites[i][j];
			}
			blackRoadNumbers[PRI][roadTypeBlack[sumBlack][sumWhite]]++;
			whiteRoadNumbers[PRI][roadTypeWhite[sumBlack][sumWhite]]++;
			for (int i = psx[p.x][p.y] + 1, j = psy[p.x][p.y] + 1; i <= pex[p.x][p.y] && j <= pey[p.x][p.y]; i++, j++)
			{
				sumBlack += blacks[i + 5][j + 5] - blacks[i - 1][j - 1];
				sumWhite += whites[i + 5][j + 5] - whites[i - 1][j - 1];

				blackRoadNumbers[PRI][roadTypeBlack[sumBlack][sumWhite]]++;
				whiteRoadNumbers[PRI][roadTypeWhite[sumBlack][sumWhite]]++;
			}
		}
	}
	// 副对角线
	if (checkLine & SEC_DIRECTION)
	{
		memset(blackRoadNumbers[SEC], 0, sizeof(blackRoadNumbers[SEC]));
		memset(whiteRoadNumbers[SEC], 0, sizeof(whiteRoadNumbers[SEC]));
		sumBlack = sumWhite = 0;
		if (inMap(ssx[p.x][p.y] + 5, ssy[p.x][p.y] - 5)) // 如果路是存在的
		{
			for (int i = ssx[p.x][p.y], j = ssy[p.x][p.y]; i <= ssx[p.x][p.y] + 5 && j >= ssy[p.x][p.y] - 5; i++, j--)
			{
				sumBlack += blacks[i][j];
				sumWhite += whites[i][j];
			}
			blackRoadNumbers[SEC][roadTypeBlack[sumBlack][sumWhite]]++;
			whiteRoadNumbers[SEC][roadTypeWhite[sumBlack][sumWhite]]++;
			for (int i = ssx[p.x][p.y] + 1, j = ssy[p.x][p.y] - 1; i <= sex[p.x][p.y] && j >= sey[p.x][p.y]; i++, j--)
			{
				sumBlack += blacks[i + 5][j - 5] - blacks[i - 1][j + 1];
				sumWhite += whites[i + 5][j - 5] - whites[i - 1][j + 1];
				blackRoadNumbers[SEC][roadTypeBlack[sumBlack][sumWhite]]++;
				whiteRoadNumbers[SEC][roadTypeWhite[sumBlack][sumWhite]]++;
			}
		}
	}
	int blackSumRoadNumbers[7], whiteSumRoadNumbers[7]; // 记录黑白子在各条路上的总数量
	// 计算分数
	for (int i = 0; i < 7; i++)
	{
		blackSumRoadNumbers[i] = blackRoadNumbers[ROW][i] + blackRoadNumbers[COL][i] + blackRoadNumbers[PRI][i] + blackRoadNumbers[SEC][i];
		whiteSumRoadNumbers[i] = whiteRoadNumbers[ROW][i] + whiteRoadNumbers[COL][i] + whiteRoadNumbers[PRI][i] + whiteRoadNumbers[SEC][i];

		//scoreBlack += blackSumRoadNumbers[i] * roadScore[i];
		//scoreWhite += whiteSumRoadNumbers[i] * roadScore[i];
	}
	int scoreBlack = 0, scoreWhite = 0;
	for (int i = 1; i <= 6; i++)
	{
		scoreBlack += blackSumRoadNumbers[i] * roadScore[i];
		scoreWhite += whiteSumRoadNumbers[i] * roadScore[i];
	}
	result.currentValue = signBlack * scoreBlack + signWhite * scoreWhite;
	// 计算一个点的影响
	int* selfColorRoadNumbers = (curColor == grid_black ? blackSumRoadNumbers : whiteSumRoadNumbers);
	int* oppColorRoadNumbers = (curColor == grid_black ? whiteSumRoadNumbers : blackSumRoadNumbers);
	result.currentState = COMMON;
	if (oppColorRoadNumbers[4] || oppColorRoadNumbers[5]) // 对方有活四或活五，对方迫着我方
		result.currentState = OPP_THREAT;
	if (selfColorRoadNumbers[4] || selfColorRoadNumbers[5]) // 本方有活四或活五，我方迫着对方
		result.currentState = WE_THREAT;
	if (selfColorRoadNumbers[6])
		result.currentState = END;
	if (!simulate)
		return result.currentValue;
	result.simulateValue = 0;
	for (int i = 1; i <= 6; i++) // i-1 的原因是，我方此时还没落子，故找四路只需要找三路即可
		result.simulateValue += selfColorRoadNumbers[i - 1] * roadScore[i];
	result.simulateValue *= (curColor == grid_black) ? signBlack : signWhite;
	result.simulateState = COMMON;
	if (selfColorRoadNumbers[3] || selfColorRoadNumbers[4]) // 落子方有三路和四路，则再下一子可形成四路五路迫着
		result.simulateState = WE_THREAT;
	if (selfColorRoadNumbers[5])
		result.simulateState = END;
	result.deltaValue = result.simulateValue - result.currentValue;
	return result.currentValue;
}
// 计算某点的影响
int calAffect(const Point& p, int curColor, int blacks[GRIDSIZE][GRIDSIZE], int whites[GRIDSIZE][GRIDSIZE], PointAffect& affect, int checkLine)
{
	int& paffect = affect.affect = AFFECT_COMMON;
	if (!inMap(p.x, p.y))
		return 0;
	EvalResult& result = affect.evalResult;
	evaluate(p, curColor, blacks, whites, true, result, checkLine);
	//cout<<"aa"<<result.deltaValue<<endl;
	// 如果下在p点后为普通状态
	if (result.simulateState == COMMON)
	{
		// 下之前对方迫着我方
		if (result.currentState == OPP_THREAT)
			paffect |= AFFECT_PREVENT;
		// 下之前我方迫着对方, 下之后不可能为普通状态
		// 下之前我方为普通状态， 下之后仍为普通状态不需变化
	}
	// 如果下在p点后为落子方方迫着对方
	else if (result.simulateState == WE_THREAT)
	{
		// 下之前我方迫着对方
		// 下之前我方为普通状态
		// 下之前我方被敌方迫着
		// 这三种情况都可以转换为我方迫着对方
		// 而下之前我方被敌方迫着应加一层状态
		paffect |= AFFECT_THREAT;
		if (result.currentState == OPP_THREAT)
			paffect |= AFFECT_PREVENT;
	}
	// 如果下在p点后为对方方迫着落子方
	// 在evaluate函数中保证了对方局部路全灭故不可能迫着我方
	else if (result.simulateState == OPP_THREAT)
	{
		// 我方下到p点反被迫着 不可能发生
	}
	// 如果下在p点后结束游戏
	else if (result.simulateState == END)
	{
		paffect = AFFECT_END;
	}
	return affect.value = result.deltaValue;
}
// 统计当前可落子点位
void findBlanks(vector<Point>& listPoints, int blacks[][GRIDSIZE], int whites[][GRIDSIZE], int scope[][GRIDSIZE])
{
	Point p;
	for (p.x = 0; p.x < GRIDSIZE; p.x++)
	{
		for (p.y = 0; p.y < GRIDSIZE; p.y++)
		{
			if (isCandidate(p, blacks, whites, scope))
				listPoints.push_back(p);
		}
	}
}
// 两点在一条线上，返回线的方向（类型）
int coincideType(const Point& a, const Point& b)
{
	const int NONE_COINCIDE = 0; //无重叠
	// 这两个点是否重叠在一条线上，重叠的是哪条线
	if (abs(a.x - b.x) <= 5 && abs(a.y - b.y) <= 5)
	{
		if (a.x == b.x) // 同一列
			return COL_DIRECTION;
		if (a.y == b.y) // 同一行
			return ROW_DIRECTION;
		if (a.x - b.x == a.y - b.y) // 同一主对角线
			return PRI_DIRECTION;
		if (a.x - b.x == b.y - a.y) // 同一副对角线
			return SEC_DIRECTION;
	}
	// 无重叠
	return NONE_COINCIDE;
}
#ifdef TEST_OPENING
//贪心策略 配合训练开局库 
void greedyStep(int width, int curColor, int blacks[GRIDSIZE][GRIDSIZE], int whites[GRIDSIZE][GRIDSIZE], int scope[GRIDSIZE][GRIDSIZE]
	, vector<Step>& listSteps)
{
	//记录第一颗子的位置
	bool visit[GRIDSIZE][GRIDSIZE];
	memset(visit, false, sizeof(visit));
	// 记录每个空点的影响,并和x,y产生映射
	PointAffect paffects[GRIDSIZE][GRIDSIZE];

	//装独立点
	vector<Point> listPoints;
	// 装入第一个点
	findBlanks(listPoints, blacks, whites, scope);
	// 标记第一个点的位置 计算影响
	for (Point& p : listPoints)
	{
		calAffect(p, curColor, blacks, whites, paffects[p.x][p.y], ALL_DIRECTION);
		visit[p.x][p.y] = true;
	}
	int(*curColors)[GRIDSIZE] = (curColor == grid_black ? blacks : whites);
	priority_queue<Step, vector<Step>, greater<Step>> maxWidthHeapDoublePoints; // 保存最大的前width个way
	for (int i = 0; i < listPoints.size(); i++)
	{
		// 记录第二个子的数量,抬第一个子需要pop出去
		int secondCount = 0;
		Point fp = listPoints[i]; //第一个子
		Point sp; //第二个子
		// 找第二个子的位置
		for (sp.x = exscopeLx[fp.x][fp.y]; sp.x <= exscopeRx[fp.x][fp.y]; sp.x++)
		{
			for (sp.y = exscopeLy[fp.x][fp.y]; sp.y <= exscopeRy[fp.x][fp.y]; sp.y++)
			{
				if (!visit[sp.x][sp.y] && isBlank(sp, blacks, whites))
				{
					secondCount++;
					listPoints.push_back(sp);
					calAffect(sp, curColor, blacks, whites, paffects[sp.x][sp.y], ALL_DIRECTION);
				}
			}
		}
		Point& p1 = listPoints[i]; //第一个子
		int p1value, p2value; // 第一个点和第二个点的价值
		int p1affect, p2affect; //第一个点和第二个点的影响
		PointAffect& save1 = paffects[p1.x][p1.y]; //第一个点的影响
		curColors[p1.x][p1.y] = 1; // 落子
		p1value = save1.value; // 计算p1的价值
		p1affect = save1.affect; // 计算p1的影响
		Step way;
		for (int j = i + 1; j < listPoints.size(); j++)
		{
			Point& p2 = listPoints[j]; // 第二个子
			// 先下第一子，计算，再下第二子，计算，不能一起下再计算，不然会有重复算的路
			PointAffect& save2 = paffects[p2.x][p2.y]; //第二个点的影响
			int overlapLine = coincideType(p1, p2); // 计算第一个点和第二个点是否在一条路上
			// 加工已经保存的独立点:快速计算含p0的影响
			if (overlapLine)
			{


				PointAffect tempSave2 = save2;
				// 注意不能直接用save2，不然save2会被改变，存的就不是独立点了
				calAffect(p2, curColor, blacks, whites, tempSave2, overlapLine);

				p2value = tempSave2.value; // 计算p2的value
				//cout <<"curColor: " << curColor << " " <<"p2value: " << p2value << endl;
				p2affect = tempSave2.affect; // 计算p2的影响
			}
			else
			{
				// p1 p2 互不影响，可直接用独立点值
				p2value = save2.value; // 计算p2的value
				p2affect = save2.affect; // 计算p2的影响
			}
			curColors[p2.x][p2.y] = 1; //落第二个子
			way.p1 = p1, way.p2 = p2; // 装载点对
			way.value = p1value + p2value; //计算总价值
			way.affect1 = p1affect, way.affect2 = p2affect; // 装载影响
			pushDoublePointsInHeap(maxWidthHeapDoublePoints, way, width); //放在优先队列里启发式搜索

			// 抬第二个子
			curColors[p2.x][p2.y] = 0;
		}
		curColors[p1.x][p1.y] = 0;
		// 释放掉第二层新加的点
		while (secondCount--)
		{
			listPoints.pop_back();
		}
	}
	// 从优先队列中装载点对
	for (int i = 0; i < width && !maxWidthHeapDoublePoints.empty(); i++)
	{
		listSteps.push_back(maxWidthHeapDoublePoints.top());
		maxWidthHeapDoublePoints.pop();
	}
	char filename[256];
	snprintf(filename, sizeof(filename), "C:\\Users\\wangjr\\Desktop\\autogui\\data\\steps\\%d.txt", fileNumber);
	FILE* files = fopen(filename, "w");
	cout << listSteps.size() << endl;
	for (auto step : listSteps)
	{
		fprintf(files, "%d %d %d %d\n", step.p1.x, step.p1.y, step.p2.x, step.p2.y);
		cout << "yes!" << endl;
	}
	fclose(files);
}
# endif
// width: 优先队列的宽度, 优先选择多少点
// isSelfBotColor: 目前这一层是否是自己
// listSteps: 最后选的点对
// finalSteps: 能直接胜利(isSelfBotColor)或失败(!isSelfBotColor)的点
// blacks whites scope : 黑子 白子 选点范围(第一个点)
// threatPoints: 敌方迫着我方的点对, 由敌人上一步下的两个子确定, 故threatPoints.size()最大为2
void generatePossibleWays(int width, bool isSelfBotColor, vector<Step>& listSteps, Step& finalSteps,
	int blacks[][GRIDSIZE], int whites[][GRIDSIZE], int scope[][GRIDSIZE],const vector<Point>& threatPoints)
{
	// 记录第一颗子的位置
	bool firstSearchedPoint[GRIDSIZE][GRIDSIZE];
	memset(firstSearchedPoint, false, sizeof(firstSearchedPoint));
	// 装空点
	vector<Point> listPoints;
	findBlanks(listPoints, blacks, whites, scope);
	// 标记第一颗子的位置
	for (Point p : listPoints)
		firstSearchedPoint[p.x][p.y] = true;
	int curColor = isSelfBotColor ? selfBotColor : -selfBotColor; // 目前落子者的颜色
	int(*curColors)[GRIDSIZE] = (curColor == grid_black ? blacks : whites);
	Step possibleSteps; // 存储可能的走法
	Step bestLostSteps; //存储最好的输法
	bestLostSteps.p1.x = -1; //先设置个标记
	int affect1; // 第一个点的影响
	int affect2; // 第二个点的影响
	int totalAffect; // 两个点总影响
	totalAffect = AFFECT_COMMON;  // 总影响初始值设置为COMMON
	priority_queue<Step, vector<Step>, greater<Step>> maxWidthHeapDoublePoints; // 保存最大的前width个way
	priority_queue<Step, vector<Step>, less<Step>> minWidthHeapDoublePoints;	// 保存最小的前width个way
	PointAffect freePointSave[GRIDSIZE][GRIDSIZE];
	// 针对第二个点的visit，它不能代替firstSearchedPoint
	bool visited[GRIDSIZE][GRIDSIZE];
	memset(visited, false, sizeof(visited));
	// 对特殊的迫着点评分
	EvalResult threatEval[2];
	for (int i = 0; i < threatPoints.size(); i++)
		evaluate(threatPoints[i], -curColor, blacks, whites, false, threatEval[i], ALL_DIRECTION);
	// 对每一个单点计算影响
	for (auto& fp : listPoints)
	{
		calAffect(fp, curColor, gridBlack, gridWhite, freePointSave[fp.x][fp.y], ALL_DIRECTION);
		visited[fp.x][fp.y] = true;
	}
	int listPointsSize = listPoints.size();
	for (int i = 0; i < listPointsSize; i++)
	{
		// 记录第二个点的数量,之后会pop出去
		int secondListCount = 0;
		Point fp = listPoints[i], sp;
		// 找到第二个点 并计算未下第一颗子时, 第二颗子的影响
		for (sp.x = scopeLX(fp.x, SECOND_SCOPE); sp.x <= scopeRX(fp.x, SECOND_SCOPE); sp.x++)
		{
			for (sp.y = scopeLY(fp.y, SECOND_SCOPE); sp.y <= scopeRY(fp.y, SECOND_SCOPE); sp.y++)
			{
				if (firstSearchedPoint[sp.x][sp.y] == false && isBlank(sp, blacks, whites))
				{
					listPoints.push_back(sp);
					secondListCount++;
					if (!visited[sp.x][sp.y])
					{
						calAffect(sp, curColor, gridBlack, gridWhite, freePointSave[sp.x][sp.y], ALL_DIRECTION);
						visited[sp.x][sp.y] = true;
					}
				}
			}
		}

		Point& p1 = listPoints[i]; // 获得第一颗子
		int p1value, p2value; // 声明第一颗子和第二课子的价值
		PointAffect& save1 = freePointSave[p1.x][p1.y]; // 定义第一颗子的影响
		curColors[p1.x][p1.y] = 1; // 落第一颗子
		p1value = save1.value; // 获取第一颗子的价值
		affect1 = save1.affect; // 获取第一颗子的影响
		for (int j = i + 1; j < listPoints.size(); j++)
		{
			Point& p2 = listPoints[j];
			// 先下第一子，计算，再下第二子，计算，不能一起下再计算，不然会有重复算的路
			PointAffect& save2 = freePointSave[p2.x][p2.y];
			int overlapLine = coincideType(p1, p2);
			// 加工已经保存的独立点:快速计算含p0的影响
			if (overlapLine) // 如果第一颗子和第二颗子在同一路上
			{
				PointAffect tempSave2 = save2;
				// 注意不能直接用save2，不然save2会被改变，存的就不是独立点了
				calAffect(p2, curColor, gridBlack, gridWhite, tempSave2, overlapLine);
				p2value = tempSave2.value;
				affect2 = tempSave2.affect;
			}
			else
			{
				// p1 p2 互不影响，可直接用独立点值
				p2value = save2.value;
				affect2 = save2.affect;
			}
			// 落第二颗子
			curColors[p2.x][p2.y] = 1;
			Step step; // 声明组合后的点对
			step.p1 = p1, step.p2 = p2; // 点对赋值
			step.value = p1value + p2value; // 计算点对的总价值
			step.affect1 = affect1, step.affect2 = affect2; // 计算点对的总影响
			// 如果敌我都无迫着点, 那就将选点进行启发式排序(大根堆 小根堆)
			if (threatPoints.empty())
			{
				if (isSelfBotColor)
					pushDoublePointsInHeap(maxWidthHeapDoublePoints, step, width);
				else
					pushDoublePointsInHeap(minWidthHeapDoublePoints, step, width);
			}
			else // 进行迫着特判
			{
				if ((affect1 | affect2) & AFFECT_PREVENT)
				{ // 存在一个落子解除局部将军
					bool safe = true;
					possibleSteps = step;
					if (affect1 & AFFECT_PREVENT && affect2 & AFFECT_PREVENT)
						bestLostSteps = step;
					for (int k = 0; k < threatPoints.size(); k++)
					{
						EvalResult tmpEval = threatEval[k];
						// 计算对方对我方的迫着
						evaluate(threatPoints[k], -curColor, blacks, whites, false, tmpEval,
							coincideType(p1, threatPoints[k]) | coincideType(p2, threatPoints[k]));
						if (tmpEval.currentState == WE_THREAT)
							safe = false; // 对方仍然将军我方,说明我方不安全
					}
					if (safe) // 如果解除对方局部将军, 那就放到走法生成器中
					{
						if (isSelfBotColor)
							pushDoublePointsInHeap(maxWidthHeapDoublePoints, step, width);
						else
							pushDoublePointsInHeap(minWidthHeapDoublePoints, step, width);
					}
				}
			}
			// 抬第二个子
			curColors[p2.x][p2.y] = 0;
			// 因为是局部扫描，end1 end2可能不同
			// 特殊考虑这一步直接胜利或者平局的情况
			totalAffect = affect1 | affect2; // 对WIN位取或
			if (listPoints.size() <= 2)
				totalAffect = AFFECT_END;
			if (totalAffect & AFFECT_END)
			{
				finalSteps = step;
				curColors[p1.x][p1.y] = 0; // p1的释放的优化到外部了，这里返回前要补上
				return;
			}
		}
		// 抬第一个子
		curColors[p1.x][p1.y] = 0;
		// 释放掉第二层新加的点
		while (secondListCount--)
		{
			listPoints.pop_back();
		}
	}
	// 如果堵不住了, 就堵一次算了
	if (maxWidthHeapDoublePoints.empty() && minWidthHeapDoublePoints.empty())
	{
		if (bestLostSteps.p1.x != -1)
			finalSteps = bestLostSteps;
		else
			finalSteps = possibleSteps;
			//cout << "curColor:" << curColor << "ccc" << endl;
		if (isSelfBotColor)
			finalSteps.value = -INF;
		else
			finalSteps.value = INF;
	}
	else // 否则将走法释放到最终走法数组中
	{
		if (isSelfBotColor)
		{
			for (int i = 0; i < width && !maxWidthHeapDoublePoints.empty(); i++)
			{
				listSteps.push_back(maxWidthHeapDoublePoints.top());
				maxWidthHeapDoublePoints.pop();
			}
		}
		else
		{
			for (int i = 0; i < width && !minWidthHeapDoublePoints.empty(); i++)
			{
				listSteps.push_back(minWidthHeapDoublePoints.top());
				minWidthHeapDoublePoints.pop();
			}
		}
	}
}
// 限时函数
void timeSchedule(int& depLimit)
{ // 通过控制第二层以下宽度和深度使第一层宽度尽量满足要求
	int remainTime = LIMIT_CLOCKS - (clock() - startime);
	if (remainTime < LIMIT_CLOCKS - clockThreshold)
	{ // 特判超时，尽快结束搜索
		depLimit = 0;
		return;
	}
	if (remainTime < LIMIT_CLOCKS * 0.15)
	{
		enableTss = false;
		if (remainTime < LIMIT_CLOCKS * 0.08)
		{
			widthTable[3] = 1; // 不展开第四层
			depLimit = 4;	   // 减层数，注意必须与AB_MAX_DEPTH同奇偶（即最终层是同一方行棋）
			if (remainTime < LIMIT_CLOCKS * 0.03)
			{
				widthTable[1] = 1;
				depLimit = 2;
			}
		}
	}
}
// selfColor: 传入当前"我方"的颜色
// isSelfBotColor: 是否是我方实际的颜色
// depth: 当前深度
// threatPoints: 迫着点数组
// preparedSteps: 已经准备好的数组, 在ab树中调用,不必每次都使用走法生成器算一遍

bool TSS(int selfColor, bool isSelfBotColor, int depth, const vector<Point>& threatPoints, const vector<Step>* preparedSteps)
{
	// 进入第一层为我方， 假设我方被迫着，true为必输
	if (clock() - startime > LIMIT_CLOCKS * 0.9)
		return false;

	if (depth >= TSS_DEPTH)
	{
		if (tssMaxSteps.size() < tssSteps.size())
			tssMaxSteps = tssSteps;
		return true;
	}
	Step finalStep; // 终局
	vector<Step> listSteps;
	vector<Point> subThreatPoints;
	// 实际的我方
	int curColor = isSelfBotColor ? selfColor : -selfColor;
	// 相对的我方
	int curColorSign = (curColor == grid_black ? signBlack : signWhite);
	int width = isSelfBotColor ? 64 : 3;
	finalStep.p1.x = -1;
	// 如果已经准备好走法了, 那直接使用准备好的
	if (preparedSteps)
		listSteps = *preparedSteps;
	else
		generatePossibleWays(width, curColor == selfBotColor, listSteps, finalStep, gridBlack, gridWhite, gridScope, threatPoints);
	if (isSelfBotColor)
	{
		if (finalStep.p1.x != -1)
		{
			if (finalStep.value * curColorSign < 0)
			{
				if (tssMaxSteps.size() < tssSteps.size())
					tssMaxSteps = tssSteps;
				tssPathCount++;
				return true;
			}
		}
		for (auto& step : listSteps)
		{
			if (!(step.affect1 & AFFECT_PREVENT && step.affect2 & AFFECT_PREVENT))
			{
				return false;
			}
		}
	}
	bool isLost = isSelfBotColor ? true : false;
	for (auto it = listSteps.rbegin(); it != listSteps.rend(); it++)
	{
		Step& step = *it;
		if (isSelfBotColor)
		{
			if (!isLost) //我方TSS成功了，直接退出
				break;
		}
		else
		{
			if (isLost) //对手已经输了 退出
				break;
			if (!(step.affect1 & AFFECT_THREAT || step.affect2 & AFFECT_THREAT))
				continue;
		}
		subThreatPoints.clear();
		downChess(step.p1, curColor, gridBlack, gridWhite, gridScope);
		downChess(step.p2, curColor, gridBlack, gridWhite, gridScope);
		if (step.affect1 & AFFECT_THREAT)
			subThreatPoints.push_back(step.p1); // 我方落子将军，对下一层的对方是有威胁的
		if (step.affect2 & AFFECT_THREAT)
			subThreatPoints.push_back(step.p2); // 如果有威胁路，必是新下的子导致的，故子的影响局部就包含了所有的威胁路
		tssSteps.push_back(step);
		if (isSelfBotColor)
			// 与或树：必输成立：我方：所有走法都必输；对方：一个我方必输的走法
			isLost = isLost && TSS(selfColor, !isSelfBotColor, depth + 1, subThreatPoints, NULL);
		else
			isLost = isLost || TSS(selfColor, !isSelfBotColor, depth + 1, subThreatPoints, NULL);
		tssSteps.pop_back();
		upChess(step.p1, curColor, gridBlack, gridWhite, gridScope);
		upChess(step.p2, curColor, gridBlack, gridWhite, gridScope);
	}
	return isLost;
}
// 搜索主体，minmax和alpha-beta算法
// alpha, beta: ab剪枝
// selfColor: 己方的颜色
// isMax: 功能即isSelfBotColor, ab树Max结点为我方
// depLimit: 深度极限,我们设为6层
// depth: 当前深度
// preValue: 未落子时局面的估值
// threatPoints: 迫着点对数组
// ansSteps: 存结果路线的数组
// isLost: 游戏是否失败
int alpha_beta(int alpha, int beta, int selfColor, bool isMax, int depLimit, int depth, int preValue,
	const vector<Point>& threatPoints, vector<Step>& ansSteps, bool& isLost)
{
	vector<Step> listSteps;
	int curColor = isMax ? selfColor : -selfColor;
	int curColorSign = (curColor == grid_black ? signBlack : signWhite);
	isLost = false;
	Step finalStep;
	vector<Step> subAnsSteps;
	ansSteps.clear();
	finalStep.p1.x = -1; // 先弄个无效的
	// 根据单层收益贪心预选子节点，对max节点获取局部最有利的width种下法，min节点获取局部最不利的width种下法
	generatePossibleWays(widthTable[depth], isMax, listSteps, finalStep, gridBlack, gridWhite, gridScope, threatPoints);
	// 两种叶节点的特判
	if (finalStep.p1.x != -1) // 如果已经有一方获取了胜利
	{
		if (depth == 0)
		{
			if (selfBotColor == grid_black)
			{
				if (finalStep.value * curColorSign < 0)
					blackwin = true;
				else whitewin = true;
			}
			else
			{
				if (finalStep.value * curColorSign < 0)
					whitewin = true;
				else blackwin = true;
			}
		}
		ansSteps.push_back(finalStep);
		// 如果我方胜利
		if (finalStep.value * curColorSign < 0)
			isLost = true;
		return preValue + finalStep.value;
	}
	// 如果深度达到上限
	if (depth + 1 >= depLimit)
	{
		// 第一层dep = 0,这里实际就是第depLimit层
		// 由于在堆中释放到listSteps的时候是倒序释放的,所以最好点在listSteps的末尾
		ansSteps.push_back(listSteps[listSteps.size() - 1]);
		return preValue + listSteps[listSteps.size() - 1].value;
	}
	if (enableTss && depth > 0 && depth <= 4 && listSteps[0].affect1 & AFFECT_PREVENT && listSteps[0].affect2 & AFFECT_PREVENT)
	{ // 如果所有着法都是双迫着，第一个也是双迫着
		tssSteps.clear();
		tssMaxSteps.clear();
		tssPathCount = 0;
		if (curColor == selfBotColor)
			weTssCnt++;
		else oppTssCnt++;
		if (TSS(curColor, true, 0, threatPoints, &listSteps) && tssPathCount)
		{
			// 双迫着搜索，不受深度限制进行迫着
			isLost = true;
			int ret = -curColorSign * (23333 - tssMaxSteps.size());
			// 倒序
			while (!tssMaxSteps.empty())
			{
				ansSteps.push_back(tssMaxSteps.back());
				tssMaxSteps.pop_back();
			}
			
			return ret;
		}
	}
	vector<Point> subThreatPoints;
	ansSteps.push_back(listSteps[listSteps.size() - 1]); // 保险，防止第一个没跑完
	bool oppoLost, earlyOppoLost = false;
	if (isMax)
	{
		for (auto it = listSteps.rbegin(); it != listSteps.rend(); it++)
		{
			Step& step = *it;
			subThreatPoints.clear();
			downChess(step.p1, curColor, gridBlack, gridWhite, gridScope);
			downChess(step.p2, curColor, gridBlack, gridWhite, gridScope);
			if (step.affect1 & AFFECT_THREAT)
				subThreatPoints.push_back(step.p1); // 我方落子将军，对下一层的对方是有威胁的
			if (step.affect2 & AFFECT_THREAT)
				subThreatPoints.push_back(step.p2); // 如果有威胁路，必是新下的子导致的，故子的影响局部就包含了所有的威胁路
			int ret = alpha_beta(alpha, beta, selfColor, isMax ^ 1, depLimit, depth + 1,
				preValue + step.value, subThreatPoints, subAnsSteps, oppoLost);
			if (ret > alpha || oppoLost)
			{
				if (earlyOppoLost &&
					(ansSteps.size() < subAnsSteps.size() + 1 ||
						(ansSteps.size() == subAnsSteps.size() + 1 && !(ret > alpha))))
				{
					// 按原走法也是必胜，路线还更短(或者一样长但是新的估值没有更好)，就不应替换
				}
				else
				{
					alpha = ret;
					earlyOppoLost = oppoLost;
					subAnsSteps.push_back(step);
					ansSteps = subAnsSteps;
				}
			}
			upChess(step.p2, curColor, gridBlack, gridWhite, gridScope);
			upChess(step.p1, curColor, gridBlack, gridWhite, gridScope);
			if (alpha >= beta)
				break;	
			timeSchedule(depLimit);
			
			if (depth + 1 >= depLimit)
				break;
		}
		return alpha;
	}
	else
	{
		for (auto it = listSteps.rbegin(); it != listSteps.rend(); it++)
		{
			Step& step = *it;
			subThreatPoints.clear();
			downChess(step.p1, curColor, gridBlack, gridWhite, gridScope);
			downChess(step.p2, curColor, gridBlack, gridWhite, gridScope);
			if (step.affect1 & AFFECT_THREAT)
				subThreatPoints.push_back(step.p1);
			if (step.affect2 & AFFECT_THREAT)
				subThreatPoints.push_back(step.p2);
			int ret = alpha_beta(alpha, beta, selfColor, isMax ^ 1, depLimit, depth + 1,
				preValue + step.value, subThreatPoints, subAnsSteps, oppoLost);
			if (ret < beta || oppoLost)
			{
				if (earlyOppoLost &&
					(ansSteps.size() < subAnsSteps.size() + 1 ||
						(ansSteps.size() == subAnsSteps.size() + 1 && !(ret < beta))))
				{
				}
				else
				{
					beta = ret;
					subAnsSteps.push_back(step);
					ansSteps = subAnsSteps;
				}
			}
			upChess(step.p2, curColor, gridBlack, gridWhite, gridScope);
			upChess(step.p1, curColor, gridBlack, gridWhite, gridScope);
			if (alpha >= beta)
				break;

			timeSchedule(depLimit);
			if (depth + 1 >= depLimit)
				break;
		}
		return beta;
	}
}
// 开局库的构造
struct EasyChess
{
	int** chess;
	int x_len, y_len;
	int should_x1, should_y1, should_x2, should_y2;
	EasyChess(int x_len = 0, int y_len = 0, int should_x1 = 0, int should_y1 = 0, int should_x2 = 0, int should_y2 = 0) : x_len(x_len), y_len(y_len), should_x1(should_x1), should_y1(should_y1), should_x2(should_x2), should_y2(should_y2)
	{
		if (x_len == 0 || y_len == 0)
			chess = NULL;
		chess = new int* [x_len];
		for (int i = 0; i < x_len; i++)
			chess[i] = new int[y_len];
	}
	// 传入1-3
	EasyChess change(int changeType, int num = 1)
	{
		if (num == 1)
		{
			EasyChess temp;
			if (changeType == 0)
				temp = EasyChess(y_len, x_len);
			else if (changeType == 1)
				temp = EasyChess(x_len, y_len);
			else if (changeType == 2)
				temp = EasyChess(x_len, y_len);
			for (int i = 0; i < x_len; i++)
			{
				for (int j = 0; j < y_len; j++)
				{
					if (changeType == 0)
					{
						temp.chess[y_len - 1 - j][i] = chess[i][j];
					}
					else if (changeType == 1)
					{
						temp.chess[i][y_len - 1 - j] = chess[i][j];
					}
					else if (changeType == 2)
					{
						temp.chess[x_len - 1 - i][j] = chess[i][j];
					}
				}
			}
			if (changeType == 0)
			{
				temp.should_y1 = should_x1;
				temp.should_x1 = y_len - 1 - should_y1;
				temp.should_y2 = should_x2;
				temp.should_x2 = y_len - 1 - should_y2;
			}
			else if (changeType == 1)
			{
				temp.should_x1 = should_x1;
				temp.should_y1 = y_len - 1 - should_y1;
				temp.should_x2 = should_x2;
				temp.should_y2 = y_len - 1 - should_y2;
			}
			else
			{
				temp.should_x1 = x_len - 1 - should_x1;
				temp.should_y1 = should_y1;
				temp.should_x2 = x_len - 1 - should_x2;
				temp.should_y2 = should_y2;
			}

			return temp;
		}
		else if (num > 1)
		{
			EasyChess temp = *this;
			for (int i = 0; i < num; i++)
			{
				temp = temp.change(changeType, 1);
			}
			return temp;
		}
	}

	void show(int x_min = 0, int y_min = 0)
	{
		for (int i = 0; i < x_len; i++)
		{
			for (int j = 0; j < y_len; j++)
			{
				if (chess[i][j] == 1)
					cout << "1" << " ";
				else if (chess[i][j] == 2)
					cout << "2" << " ";
				else
					cout << "-" << " ";
			}
			cout << endl;
		}
		cout << endl;
		cout << "hash_str:" << hash_str() << endl;
		cout << endl;
		cout << x_min + should_x1 << " " << y_min + should_y1 << " " << x_min + should_x2 << " " << y_min + should_y2 << endl;
		cout << endl;
	}

	string hash_str()
	{
		string str = "";
		for (int i = 0; i < x_len; i++)
		{
			for (int j = 0; j < y_len; j++)
			{
				if (chess[i][j] != 0)
				{
					str += char(i + 'A');
					str += char(j + 'A');
					if (chess[i][j] == grid_black)
						str += char(grid_black + 48);
					else str += char(2 + 48);
				}
			}
		}
		return str;
	}
};

vector<EasyChess> get_all_chesses(EasyChess normal)
{
	vector<EasyChess> chesses;
	chesses.push_back(normal);

	EasyChess rotate1 = normal.change(0, 1);
	chesses.push_back(rotate1);

	EasyChess rotate2 = normal.change(0, 2);
	chesses.push_back(rotate2);

	EasyChess rotate3 = normal.change(0, 3);
	chesses.push_back(rotate3);

	EasyChess X = normal.change(1);
	chesses.push_back(X);

	EasyChess Y = normal.change(2);
	chesses.push_back(Y);

	EasyChess P = X.change(0);
	chesses.push_back(P);

	EasyChess S = P.change(0, 2);
	chesses.push_back(S);

	sort(chesses.begin(), chesses.end(), [](EasyChess& a, EasyChess& b)
		{ return a.hash_str() < b.hash_str(); });
	return chesses;
}
// 打印棋盘
void showChessBoard()
{
	cout << "chessBoard:" << endl;
	for (int i = 0; i < GRIDSIZE; i++)
	{
		for (int j = 0; j < GRIDSIZE; j++)
		{
			if (gridInfo[i][j] == grid_blank)
				cout << "-" << " ";
			else if (gridInfo[i][j] == grid_black)
				cout << "B" << " ";
			else if (gridInfo[i][j] == grid_white)
				cout << "W" << " ";
		}
		cout << endl;
	}
	cout << endl;
}
bool judgeChessExist(bool isCreate = false, int x1 = 0, int y1 = 0, int x2 = 0, int y2 = 0)
{
	// 寻找x, y范围, 以及相对偏移量
	int x_min = GRIDSIZE, x_max = 0, y_min = GRIDSIZE, y_max = 0;
	for (int i = 0; i < GRIDSIZE; i++)
	{
		for (int j = 0; j < GRIDSIZE; j++)
		{
			if (gridInfo[i][j] == grid_black || gridInfo[i][j] == grid_white)
			{
				x_min = min(x_min, i);
				x_max = max(x_max, i);
				y_min = min(y_min, j);
				y_max = max(y_max, j);
			}
		}
	}
	int x_len = x_max - x_min + 1;
	int y_len = y_max - y_min + 1;
	//showChessBoard();
	EasyChess normal = EasyChess(x_len, y_len, x1 - x_min, y1 - y_min, x2 - x_min, y2 - y_min);
	//printf("should_x1: %d, should_y1: %d, should_x2: %d, should_y2: %d\n", normal.should_x1, normal.should_y1, normal.should_x2, normal.should_y2);
	for (int i = x_min; i <= x_max; i++)
	{
		for (int j = y_min; j <= y_max; j++)
		{
			if (gridInfo[i][j] == grid_white || gridInfo[i][j] == grid_black)
				normal.chess[i - x_min][j - y_min] = gridInfo[i][j];
			else
				normal.chess[i - x_min][j - y_min] = 0;
		}
	}
	vector<EasyChess> chesses = get_all_chesses(normal);
	EasyChess firstChess = chesses[0];
	string hashStr = firstChess.hash_str();
	//cout << "hashStr: " << hashStr << endl;
	FILE* fp = fopen(("./data/c6/" + hashStr).c_str(), "r");
	if (fp)
	{
		fscanf(fp, "%d %d %d %d", &firstChess.should_x1, &firstChess.should_y1, &firstChess.should_x2, &firstChess.should_y2);
		chesses = get_all_chesses(firstChess);
		for (int i = 0; i < chesses.size(); i++)
		{
			if (chesses[i].hash_str() != normal.hash_str())
				continue;
			//printf("find data for %s\n", hashStr.c_str());
			katagoX1 = chesses[i].should_x1 + x_min;
			katagoY1 = chesses[i].should_y1 + y_min;
			katagoX2 = chesses[i].should_x2 + x_min;
			katagoY2 = chesses[i].should_y2 + y_min;
			//cout << char(chesses[i].should_x1 + x_min + 'A') << ' ' << chesses[i].should_y1 + y_min + 1 << ", " << char(chesses[i].should_x2 + x_min + 'A') << ' ' << chesses[i].should_y2 + y_min + 1 << endl;
			//printf("%d %d %d %d\n", chesses[i].should_x1 + x_min, chesses[i].should_y1 + y_min, chesses[i].should_x2 + x_min, chesses[i].should_y2 + y_min);
			return true;
		}
	}
	if (isCreate)
	{
		//printf("create new data for %s\n", hashStr.c_str());

		//printf("%d %d %d %d", firstChess.should_x1, firstChess.should_y1, firstChess.should_x2, firstChess.should_y2);
		FILE* fp = fopen(("./data/c6/" + hashStr).c_str(), "w+");
		fprintf(fp, "%d %d %d %d", firstChess.should_x1, firstChess.should_y1, firstChess.should_x2, firstChess.should_y2);
		fclose(fp);
		return true;
	}
	katagoX1 = -1;
	katagoY1 = -1;
	katagoX2 = -1;
	katagoY2 = -1;
	//printf("can't find data for %s\n", hashStr.c_str());
	return false;
}
// Connect6初始化
void Connect6Init()
{
	turnID = 0;
	blackwin = false;
	whitewin = false;
	roadTypeBlackInit();
	roadTypeWhiteInit();
	pointToRoadInit();
}

// Connect6 接口
void Connect6Interface()
{
	Connect6Init();
	int x0 = 0, y0 = 0, x1 = 0, y1 = 0;
	int oppoDeltaValue;
	int totalValue = 0;
	bool isLost = false;
	
	// 定义敌方最后下的两个点的影响
	PointAffect paffect1, paffect2;
	int& affect1 = paffect1.affect;
	int& affect2 = paffect2.affect;
	// 定义敌方最后下的两个点
	Point p0(x0, y0);
	Point p1(x1, y1);
	// 分析自己收到的输入和自己过往的输出，并恢复棋盘状态
	cin >> turnID;
	selfBotColor = grid_white; // 先假设自己是白方
	signBlack = selfBotColor * grid_black;
	signWhite = selfBotColor * grid_white;
	for (int i = 0; i < turnID; i++)
	{
		// 根据这些输入输出逐渐恢复状态到当前回合
		cin >> x0 >> y0 >> x1 >> y1;
		if (x0 == -1)
		{
			selfBotColor = grid_black; // 第一回合收到坐标是-1, -1，说明我是黑方
			signBlack = selfBotColor * grid_black;
			signWhite = selfBotColor * grid_white;
		}
		if (x0 >= 0)
		{
			ProcStep(x0, y0, x1, y1, -selfBotColor, false);							  // 模拟对方落子
			if (i == turnID - 1) // 如果是最后一步敌方
			{
				p0 = Point(x0, y0);
				p1 = Point(x1, y1);
				oppoDeltaValue = calAffect(p0, -selfBotColor, gridBlack, gridWhite, paffect1, ALL_DIRECTION);
				//cout << "1.opp" << oppoDeltaValue << endl;
				downChess(p0, -selfBotColor, gridBlack, gridWhite, gridScope);
				oppoDeltaValue += calAffect(p1, -selfBotColor, gridBlack, gridWhite, paffect2, ALL_DIRECTION);
				downChess(p1, -selfBotColor, gridBlack, gridWhite, gridScope);
				totalValue += oppoDeltaValue;
				//cout << "totalValue: " << totalValue << endl;
			}
			else
			{
				downChess(Point(x0, y0), -selfBotColor, gridBlack, gridWhite, gridScope); // 记录对方落子的位置
				downChess(Point(x1, y1), -selfBotColor, gridBlack, gridWhite, gridScope); // 记录对方落子的位置
			}
		}
		if (i < turnID - 1)
		{
			cin >> x0 >> y0 >> x1 >> y1;
			if (x0 >= 0)
			{
				ProcStep(x0, y0, x1, y1, selfBotColor, false);							 // 模拟己方落子
				downChess(Point(x0, y0), selfBotColor, gridBlack, gridWhite, gridScope); // 记录己方落子的位置
				downChess(Point(x1, y1), selfBotColor, gridBlack, gridWhite, gridScope); // 记录己方落子的位置
			}
		}
	}
	startime = clock();
	int startX, startY, resultX, resultY;
	bool selfFirstBlack = (turnID == 1 && selfBotColor == grid_black); // 本方是黑方先手
	bool selfSecondWhite = (turnID == 1 && selfBotColor == grid_white); // 本方是白方后手
	if (selfFirstBlack) // 本方是黑方先手就下中间
	{
		startX = GRIDSIZE / 2;
		startY = GRIDSIZE / 2;
		resultX = -1;
		resultY = -1;
	}
	else if (selfSecondWhite) // 本方是白方后手,就固定下,也要考虑敌方"坑"我的情况
	{
		// 敌人正常落子
		if (x0 >= min(6, GRIDSIZE - 1) && y0 >= min(6, GRIDSIZE) && x0 <= max(0, GRIDSIZE - 6) && y0 <= max(0, GRIDSIZE - 6))
		{
			Point first(x0, y0);
			startX = first.x - 1;
			startY = first.y + 1;
			resultX = first.x + 2;
			resultY = first.y;
		}
		else
		{
			startX = GRIDSIZE / 2;
			startY = GRIDSIZE / 2;
			resultX = startX - 1;
			resultY = startY - 1;
		}
	}
	else
	{
		/*if (judgeChessExist())
		{
			startX = katagoX1;
			startY = katagoY1;
			resultX = katagoX2;
			resultY = katagoY2;
		}
		else
		{*/
			int preTotalValue = totalValue;
			vector<Point> threatPoints;
			if (affect1 & AFFECT_THREAT)
				threatPoints.push_back(p0);
			if (affect2 & AFFECT_THREAT)
				threatPoints.push_back(p1);
			vector<Step> ansSteps;
			// 开始搜索，predictValue为搜索算法所得dep深度下的局面估值，非实际估值,最优结果存在ans
			alpha_beta(-INF, INF, selfBotColor, true, AB_DEPTH, 0, preTotalValue, threatPoints, ansSteps, isLost);
			Step& ans = ansSteps.back();
			startX = ans.p1.x;
			startY = ans.p1.y;
			resultX = ans.p2.x;
			resultY = ans.p2.y;
			//cout << clock() - startime << endl;
		//}
	}
	//cout<< "abnode: " << abnodecnt << endl;
	cout << startX << ' ' << startY << ' ' << resultX << ' ' << resultY << endl;

}
// 全局变量的复原
void Connect6Reset()
{
	turnID = 0;
	selfBotColor = 0, signBlack = 0, signWhite = 0;
	enableTss = true;
	tssPathCount = 0;
	tssSteps.clear();
	tssMaxSteps.clear();
	for (int i = 0; i < GRIDSIZE; i++)
	{
		for (int j = 0; j < GRIDSIZE; j++)
		{
			gridBlack[i][j] = 0;
			gridWhite[i][j] = 0;
			gridScope[i][j] = 0;
			gridInfo[i][j] = grid_blank;
		}
	}
}
int weightImpact(int impact1, int impact2)
{
	if (impact1 == 1 && impact2 == 1)
		return 3;
	else if ((impact1 == 1 && impact2 == 0) || (impact1 == 0 && impact2 == 1))
		return 2;
	else if ((impact1 == 1 && impact2 == 2) || (impact1 == 2 && impact2 == 1))
		return 1;
	else if (impact1 == 0 && impact2 == 0)
		return 0;
	else if ((impact1 == 0 && impact2 == 2) || (impact1 == 2 && impact2 == 0))
		return -1;
	else if (impact1 == 2 && impact2 == 2)
		return -2;
}
// Connect6Bot 接口
void Connect6InterfaceBot(BotMessage botmessage, DualPoint& result)
{
	//Connect6Init();
	startime = clock();
	int x0 = 0, y0 = 0, x1 = 0, y1 = 0;
	int oppoDeltaValue;
	int totalValue = 0;
	bool isLost = false;
	// 定义敌方最后下的两个点的影响
	PointAffect paffect1, paffect2;
	int& affect1 = paffect1.affect;
	int& affect2 = paffect2.affect;
	// 定义敌方最后下的两个点
	Point p0(x0, y0);
	Point p1(x1, y1);
	// 分析自己收到的输入和自己过往的输出，并恢复棋盘状态
	//cin >> turnID;
	turnID = botmessage.turnID;
	selfBotColor = grid_white; // 先假设自己是白方
	signBlack = selfBotColor * grid_black;
	signWhite = selfBotColor * grid_white;
	int k = 0;
	for (int i = 0; i < turnID; i++)
	{
		//cout << "k = " <<k<< endl;
		// 根据这些输入输出逐渐恢复状态到当前回合
		x0 = botmessage.stepVector[k].x1;
		y0 = botmessage.stepVector[k].y1;
		x1 = botmessage.stepVector[k].x2;
		y1 = botmessage.stepVector[k].y2;
		k++;
		//cin >> x0 >> y0 >> x1 >> y1;
		if (x0 == -1)
		{
			selfBotColor = grid_black; // 第一回合收到坐标是-1, -1，说明我是黑方
			signBlack = selfBotColor * grid_black;
			signWhite = selfBotColor * grid_white;
		}
		if (x0 >= 0)
		{
			ProcStep(x0, y0, x1, y1, -selfBotColor, false);							  // 模拟对方落子
			if (i == turnID - 1) // 如果是最后一步敌方
			{
				p0 = Point(x0, y0);
				p1 = Point(x1, y1);
				oppoDeltaValue = calAffect(p0, -selfBotColor, gridBlack, gridWhite, paffect1, ALL_DIRECTION);
				downChess(p0, -selfBotColor, gridBlack, gridWhite, gridScope);
				oppoDeltaValue += calAffect(p1, -selfBotColor, gridBlack, gridWhite, paffect2, ALL_DIRECTION);
				downChess(p1, -selfBotColor, gridBlack, gridWhite, gridScope);
				totalValue += oppoDeltaValue;
			}
			else
			{
				downChess(Point(x0, y0), -selfBotColor, gridBlack, gridWhite, gridScope); // 记录对方落子的位置
				downChess(Point(x1, y1), -selfBotColor, gridBlack, gridWhite, gridScope); // 记录对方落子的位置
			}
		}
		if (i < turnID - 1)
		{
			x0 = botmessage.stepVector[k].x1;
			y0 = botmessage.stepVector[k].y1;
			x1 = botmessage.stepVector[k].x2;
			y1 = botmessage.stepVector[k].y2;
			k++;
			if (x0 >= 0)
			{
				ProcStep(x0, y0, x1, y1, selfBotColor, false);							 // 模拟己方落子
				downChess(Point(x0, y0), selfBotColor, gridBlack, gridWhite, gridScope); // 记录己方落子的位置
				downChess(Point(x1, y1), selfBotColor, gridBlack, gridWhite, gridScope); // 记录己方落子的位置
			}
		}
	}
	int startX, startY, resultX, resultY;
	bool selfFirstBlack = (turnID == 1 && selfBotColor == grid_black); // 本方是黑方先手
	bool selfSecondWhite = (turnID == 1 && selfBotColor == grid_white); // 本方是白方后手
	if (selfFirstBlack) // 本方是黑方先手就下中间
	{
		startX = GRIDSIZE / 2;
		startY = GRIDSIZE / 2;
		resultX = -1;
		resultY = -1;
	}
	else if (selfSecondWhite) // 本方是白方后手,就固定下,也要考虑敌方"坑"我的情况
	{
		// 敌人正常落子
		if (x0 >= min(6, GRIDSIZE - 1) && y0 >= min(6, GRIDSIZE) && x0 <= max(0, GRIDSIZE - 6) && y0 <= max(0, GRIDSIZE - 6))
		{
			Point first(x0, y0);

			if (openingType == 1) //我之开局
			{
				startX = first.x - 1;
				startY = first.y + 1;
				resultX = first.x + 2;
				resultY = first.y;
			}
			else if (openingType == 2)
			{
				startX = first.x;
				startY = first.y + 1;
				resultX = first.x;
				resultY = first.y - 1;
			}
			else if (openingType == 3)
			{
				startX = first.x + 1;
				startY = first.y + 1;
				resultX = first.x;
				resultY = first.y - 1;
			}
			else if (openingType == 4)
			{
				startX = first.x + 2;
				startY = first.y + 1;
				resultX = first.x;
				resultY = first.y - 1;
			}
			else if (openingType == 5)
			{
				startX = first.x + 1;
				startY = first.y;
				resultX = first.x;
				resultY = first.y - 1;
			}
			else if (openingType == 6)
			{
				startX = first.x + 2;
				startY = first.y;
				resultX = first.x;
				resultY = first.y - 1;
			}
			else if (openingType == 7)
			{
				startX = first.x + 1;
				startY = first.y - 1;
				resultX = first.x;
				resultY = first.y - 1;
			}
			else if (openingType == 8)
			{
				startX = first.x + 2;
				startY = first.y - 1;
				resultX = first.x;
				resultY = first.y - 1;
			}
			else if (openingType == 9)
			{
				startX = first.x;
				startY = first.y - 2;
				resultX = first.x;
				resultY = first.y - 1;
			}
			else if (openingType == 10)
			{
				startX = first.x + 1;
				startY = first.y - 2;
				resultX = first.x;
				resultY = first.y - 1;
			}
			else if (openingType == 11)
			{
				startX = first.x + 2;
				startY = first.y - 2;
				resultX = first.x;
				resultY = first.y - 1;
			}
			else if (openingType == 12)
			{
				startX = first.x;
				startY = first.y - 3;
				resultX = first.x;
				resultY = first.y - 1;
			}
			else if (openingType == 13)
			{
				startX = first.x + 1;
				startY = first.y - 3;
				resultX = first.x;
				resultY = first.y - 1;
			}
			else if (openingType == 14)
			{
				startX = first.x + 1;
				startY = first.y + 1;
				resultX = first.x - 1;
				resultY = first.y - 1;
			}
			else if (openingType == 15)
			{
				startX = first.x + 1;
				startY = first.y;
				resultX = first.x - 1;
				resultY = first.y - 1;
			}
			else if (openingType == 16)
			{
				startX = first.x + 1;
				startY = first.y - 1;
				resultX = first.x - 1;
				resultY = first.y - 1;
			}
			else if (openingType == 17)
			{
				startX = first.x + 1;
				startY = first.y - 2;
				resultX = first.x - 1;
				resultY = first.y - 1;
			}
			else if (openingType == 18)
			{
				startX = first.x + 1;
				startY = first.y - 3;
				resultX = first.x - 1;
				resultY = first.y - 1;
			}
			else if (openingType == 19)
			{
				startX = first.x;
				startY = first.y - 2;
				resultX = first.x - 1;
				resultY = first.y - 1;
			}
			else if (openingType == 20)
			{
				startX = first.x;
				startY = first.y - 3;
				resultX = first.x - 1;
				resultY = first.y - 1;
			}
			else if (openingType == 21)
			{
				startX = first.x - 1;
				startY = first.y - 2;
				resultX = first.x - 1;
				resultY = first.y - 1;
			}
			else if (openingType == 22)
			{
				startX = first.x - 1;
				startY = first.y - 3;
				resultX = first.x - 1;
				resultY = first.y - 1;
			}
			else if (openingType == 23)
			{
				startX = first.x - 2;
				startY = first.y - 2;
				resultX = first.x - 1;
				resultY = first.y - 1;
			}
			else if (openingType == 24)
			{
				startX = first.x - 2;
				startY = first.y - 3;
				resultX = first.x - 1;
				resultY = first.y - 1;
			}
		}
		else
		{
			startX = GRIDSIZE / 2;
			startY = GRIDSIZE / 2;
			resultX = startX - 1;
			resultY = startY - 1;
		}
	}
	else
	{
		if (((selfBotColor == grid_black && startOpeningBlack) || 
			(selfBotColor == grid_white && startOpeningWhite)) && judgeChessExist())
		{
			startX = katagoX1;
			startY = katagoY1;
			resultX = katagoX2;
			resultY = katagoY2;
			Point p1(startX, startY);
			Point p2(resultX, resultY);
			PointAffect pa1, pa2;
			calAffect(p1, selfBotColor, gridBlack, gridWhite, pa1, ALL_DIRECTION);
			downChess(p1, selfBotColor, gridBlack, gridWhite, gridScope);
			calAffect(p2, selfBotColor, gridBlack, gridWhite, pa2, ALL_DIRECTION);
			int score = pa1.value + pa2.value;
			if (selfBotColor == grid_black)
			{
				blacksOpeningScore += score * weightImpact(pa1.affect, pa2.affect);
				if (pa1.affect == 1 || pa2.affect == 1)
					blackThreatNumbers++;
				if (pa1.affect == 2 || pa2.affect == 2)
					blackRemoveThreatNumbers++;
			}
			else
			{
				whiteOpeningScore += score * weightImpact(pa1.affect, pa2.affect);
				if (pa1.affect == 1 || pa2.affect == 1)
					whiteThreatNumbers++;
				if (pa1.affect == 2 || pa2.affect == 2)
					whiteRemoveThreatNumbers++;
			}
			//cout << "turnID: " << turnID << ' ' << "color: " << selfBotColor << " " << "score: " << pa1.value+pa2.value << ' ' << "impacts: " << pa1.affect << ' ' << pa2.affect << endl;
		}
		else
		{
			int preTotalValue = totalValue;
			vector<Point> threatPoints;
			if (affect1 & AFFECT_THREAT)
				threatPoints.push_back(p0);
			if (affect2 & AFFECT_THREAT)
				threatPoints.push_back(p1);
			vector<Step> ansSteps;
			// 开始搜索，predictValue为搜索算法所得dep深度下的局面估值，非实际估值,最优结果存在ans
			int score = alpha_beta(-INF, INF, selfBotColor, true, AB_DEPTH, 0, preTotalValue, threatPoints, ansSteps, isLost);
			
			weTssCnt = 0;
			oppTssCnt = 0;
			Step& ans = ansSteps.back();
			if (turnID >= 1 && turnID <= 5)
			{
				int score = ans.value;
				if (selfBotColor == grid_black)
				{
					blacksOpeningScore += score * weightImpact(ans.affect1, ans.affect2);
					if (ans.affect1 == 1 || ans.affect2 == 1)
						blackThreatNumbers++;
					if (ans.affect1 == 2 || ans.affect2 == 2)
						blackRemoveThreatNumbers++;
				}
				else
				{
					whiteOpeningScore += score * weightImpact(ans.affect1, ans.affect2);
					if (ans.affect1 == 1 || ans.affect2 == 1)
						whiteThreatNumbers++;
					if (ans.affect1 == 2 || ans.affect2 == 2)
						whiteRemoveThreatNumbers++;
				}
			}
				//cout << "turnID: " << turnID << ' ' << "color: " << selfBotColor << " " << "score: " << ans.value << ' ' << "impacts: " << ans.affect1 << ' ' << ans.affect2 << endl;
			/*if (ans.value == -100000)
				gameover = true;*/
			startX = ans.p1.x;
			startY = ans.p1.y;
			resultX = ans.p2.x;
			resultY = ans.p2.y;
		}
	}
		result.x1 = startX;
		result.y1 = startY;
		result.x2 = resultX;
		result.y2 = resultY;
}
void getBotMessage()
{
	Connect6Reset();
	Connect6Init();
	while (1)
	{
		if (blackBot.turnID == 1)
			blackBot.stepVector.push_back({ DualPoint(-1, -1, -1, -1) });
		DualPoint result_black;
		Connect6InterfaceBot(blackBot, result_black);
		blackBot.turnID++;
		blackBot.stepVector.push_back(result_black);
		whiteBot.stepVector.push_back(result_black);
		if (selfBotColor == grid_black && whitewin)
			break;
		Connect6Reset();
		DualPoint result_white;
		Connect6InterfaceBot(whiteBot, result_white);
		whiteBot.turnID++;
		whiteBot.stepVector.push_back(result_white);
		blackBot.stepVector.push_back(result_white);
		if (selfBotColor == grid_white && blackwin)
			break;
		Connect6Reset();
	}
	
	//cout << "It's end" << endl;
}
#endif
//int main()
//{
//	//freopen("C:\\Users\\wangjr\\Desktop\\example\\input.txt", "r", stdin);
//	//freopen("C:\\Users\\wangjr\\Desktop\\example\\outputcnt6.txt", "w", stdout);
//	Connect6Interface();
//	return 0;
//}
