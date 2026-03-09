#ifndef WIDGETH
#define WIDGETH
#include <graphics.h>
#include <functional>
#include <string>
#include <fstream>
#include <vector>
#include <iostream>
#include<vector>
#include <mmsystem.h>
#pragma comment(lib,"winmm.lib")
#include"button.h"
#include"textbox.h"
#include "bot.h"
#define WIDTH 1080  //窗口宽度 
#define HEIGHT 720  //窗口高度
#define CHESS_SIZE 19 //棋盘大小
using namespace std;
enum PageType //页面
{
    LOGIN,
    ANALYSIS,
    BOT_BOT,
    HUMAN_HUMAN,
    HUMAN_BOT,
    
};
struct ChessPoint
{
    int x;
    int y;
    int color;
    ChessPoint(int _x, int _y, int _color) :x(_x), y(_y), color(_color) {}
    ChessPoint() {}
};
//存储下棋顺序
vector<Point> botways;

// 绘图函数，补充透明度 AA
void drawAlpha(IMAGE* image, int x, int y, int width, int height, int pic_x, int pic_y, double AA = 1)
{
    // 变量初始化
    DWORD* dst = GetImageBuffer();			// GetImageBuffer() 函数，用于获取绘图设备的显存指针， EasyX 自带
    DWORD* draw = GetImageBuffer();
    DWORD* src = GetImageBuffer(image);		// 获取 picture 的显存指针
    int imageWidth = image->getwidth();		// 获取图片宽度
    int imageHeight = image->getheight();	// 获取图片宽度
    int dstX = 0;							// 在 绘图区域 显存里像素的角标
    int srcX = 0;							// 在 image 显存里像素的角标
    // 实现透明贴图 公式： Cp=αp*FP+(1-αp)*BP ， 贝叶斯定理来进行点颜色的概率计算
    for (int iy = 0; iy < height; iy++)
    {
        for (int ix = 0; ix < width; ix++)
        {
            // 防止越界
            if (ix + pic_x >= 0 && ix + pic_x < imageWidth && iy + pic_y >= 0 && iy + pic_y < imageHeight &&
                ix + x >= 0 && ix + x < WIDTH && iy + y >= 0 && iy + y < HEIGHT)
            {
                // 获取像素角标
                int srcX = (ix + pic_x) + (iy + pic_y) * imageWidth;
                dstX = (ix + x) + (iy + y) * WIDTH;
                int sa = ((src[srcX] & 0xff000000) >> 24) * AA;			// 0xAArrggbb; AA 是透明度
                int sr = ((src[srcX] & 0xff0000) >> 16);				// 获取 RGB 里的 R
                int sg = ((src[srcX] & 0xff00) >> 8);					// G
                int sb = src[srcX] & 0xff;								// B
                // 设置对应的绘图区域像素信息
                int dr = ((dst[dstX] & 0xff0000) >> 16);
                int dg = ((dst[dstX] & 0xff00) >> 8);
                int db = dst[dstX] & 0xff;
                draw[dstX] = ((sr * sa / 255 + dr * (255 - sa) / 255) << 16)  //公式： Cp=αp*FP+(1-αp)*BP  ； αp=sa/255 , FP=sr , BP=dr
                    | ((sg * sa / 255 + dg * (255 - sa) / 255) << 8)         //αp=sa/255 , FP=sg , BP=dg
                    | (sb * sa / 255 + db * (255 - sa) / 255);              //αp=sa/255 , FP=sb , BP=db
            }
        }
    }
}



class Widget
{
private:
    vector<int> pages;
    vector<vector<Button*>> buttons;
    vector<vector<TextBox*>>textBoxs;
    vector<vector<ImgButton*>> imgbuttons;
    int currentIndex;

    IMAGE login; //登录图片
    IMAGE bk; //背景图片
    IMAGE name; // 标题贴图
    IMAGE DLJ; //贴图
    IMAGE word; //贴图
    IMAGE ret; //返回贴图
    IMAGE board; //棋盘贴图
    IMAGE black; //黑子贴图
    IMAGE white; //白子贴图
    bool isPlayWordAnimation = true; //是否播放login界面word的动画
    bool isPlayTitleAnimation = true; //是否播放login界面title的动画
    int wordAnimation[12] = { 38, 68, 100, 135, 165, 200, 235, 270, 300, 330, 360, 400};
    int isShowScope = 0; //是否显示范围
    bool isShowThreat = false; //是否显示迫着点
    bool isShowOpeningBook = false; //是否显示开局库的位置
    bool isbotGame = false; //是否机器博弈
    int curColor = grid_black; //第一步棋一定是黑色
    bool isFirstPiece = true; //是否是第一步下
    int turn = 0; //记录到谁的回合
    void addPage()
    {
        pages.push_back(1);
        buttons.push_back({});
        textBoxs.push_back({});
        imgbuttons.push_back({});
    }
    void addButton(int index, Button* button)
    {
        if (index >= 0 && index < buttons.size())
        {
            buttons[index].push_back(button);
        }
    }

    void addTextBox(int index, TextBox* textBox)
    {
        if (index >= 0 && index < textBoxs.size())
        {
            textBoxs[index].push_back(textBox);
        }
    }
    void addImgButton(int index, ImgButton* imgbutton)
    {
        if (index >= 0 && index < imgbuttons.size())
        {
            imgbuttons[index].push_back(imgbutton);
        }
    }

    //点击获取相应坐标
    Point getPointByClick(int mouseX, int mouseY)
    {
        Point p;
        int d = (620 - 50) / CHESS_SIZE;
        p.x = (mouseX - 50) / d;
        p.y = (620 - mouseY) / d;
        return p;
    }

    void setCurrentIndex(int index)
    {
        if (index >= 0 && index < pages.size())
        {
            currentIndex = index;
        }
    }
    void mouseClickDown(int mouseX, int mouseY)
    {
        if (currentIndex >= 0 && currentIndex < buttons.size())
        {
            for (Button* button : buttons[currentIndex])
            {
                if (button->checkClickDown(mouseX, mouseY))
                {
                    break;
                }
            }
        }
        if (currentIndex >= 0 && currentIndex < imgbuttons.size())
        {
            for (ImgButton* imgbutton : imgbuttons[currentIndex])
            {
                if (imgbutton->checkClickDown(mouseX, mouseY))
                {
                    break;
                }
            }
        }
        if (currentIndex >= 0 && currentIndex < textBoxs.size())
        {
            for (auto textbox : textBoxs[currentIndex])
            {
                textbox->checkClick(mouseX, mouseY);
            }
        }
        // 如果在分析界面点在棋盘上(下棋)
        if (currentIndex == ANALYSIS && mouseX >= 50 && mouseX <= 620 && mouseY >= 50 && mouseY <= 620)
        {
            Point p = getPointByClick(mouseX, mouseY);
            
            if (gridInfo[p.x][p.y] == grid_blank)
            {
                downChess(p, curColor, gridBlack, gridWhite, gridScope);
                gridInfo[p.x][p.y] = curColor;
                if (isFirstPiece)
                {
                    botways.push_back(p);
                    curColor = -curColor;
                    isFirstPiece = false;
                }
                else
                {
                    turn++;
                    botways.push_back(p);
                    if (turn == 2)
                    {
                        turn = 0;
                        curColor = -curColor;
                    }
                }
            }
        }
    }
    void mouseClickUp(int mouseX, int mouseY)
    {
        if (currentIndex >= 0 && currentIndex < buttons.size())
        {
            for (Button* button : buttons[currentIndex])
            {
                if (button->checkClickUp(mouseX, mouseY))
                {
                    break;
                }
            }
        }
        if (currentIndex >= 0 && currentIndex < imgbuttons.size())
        {
            for (ImgButton* imgbutton : imgbuttons[currentIndex])
            {
                if (imgbutton->checkClickUp(mouseX, mouseY))
                {
                    break;
                }
            }
        }
    }
    void mouseRClickDown(int mouseX, int mouseY)
    {
        // 如果在分析界面点在棋盘上(下棋)
        if (currentIndex == ANALYSIS && mouseX >= 50 && mouseX <= 620 && mouseY >= 50 && mouseY <= 620)
        {
            isShowOpeningBook = false; //关闭开局库
            if (!botways.empty())
            {
                Point p = botways.back();
                if(turn == 0)
                    upChess(p, -curColor, gridBlack, gridWhite, gridScope);
                else if(turn == 1)
                    upChess(p, curColor, gridBlack, gridWhite, gridScope);
                gridInfo[p.x][p.y] = grid_blank;
                if (botways.size() == 1)
                {
                    turn = 0;
                    curColor = grid_black;
                    isFirstPiece = true;
                    botways.pop_back();
                }
                else
                {
                    turn--;
                    botways.pop_back();
                    if (turn == -1)
                    {
                        turn = 1;
                        curColor = -curColor;
                    }
                }
            }
        }
    }
    void mouseMove(int mouseX, int mouseY)
    {

        if (currentIndex >= 0 && currentIndex < buttons.size())
        {
            for (Button* button : buttons[currentIndex])
            {
                button->checkMouseOver(mouseX, mouseY);
            }
        }
        if (currentIndex >= 0 && currentIndex < imgbuttons.size())
        {
            for (ImgButton* imgbutton : imgbuttons[currentIndex])
            {
                imgbutton->checkMouseOver(mouseX, mouseY);
            }
        }
    }

    void keyInput(wchar_t ch)
    {
        if (currentIndex >= 0 && currentIndex < textBoxs.size())
        {
            for (auto textbox : textBoxs[currentIndex])
            {
                if (textbox->getSelect())
                {
                    textbox->keyInput(ch);
                }
            }
        }
    }
    //画棋子
    void drawChessPoint(int x, int y, int botColor)
    {
        if (x == -1 && y == -1)
            return;
        //圆的直径
        int d = (620 - 50) / CHESS_SIZE; 
        if (botColor == grid_black)
            setfillcolor(BLACK);
        else setfillcolor(WHITE);
        fillcircle(50 + x * d + d / 2, 620 - y * d - d / 2, d / 2 - 2);
    }
    // 棋子上画数字
    void drawNumberonPiece(int x, int y, int botColor, int number)
    {
        if (x == -1 && y == -1)
            return;
        settextstyle(20, 0, _T("微软雅黑"));

        int d = (620 - 50) / CHESS_SIZE;
        wchar_t numBuf[10];
        if(number < 10)
            swprintf_s(numBuf, _T("0%d"), number);
        else swprintf_s(numBuf, _T("%d"), number);
        if (number > 99)
            settextstyle(18, 0, _T("微软雅黑"));
        if (botColor == grid_black)
            settextcolor(WHITE);
        else settextcolor(BLACK);
        
        outtextxy(50 + x * d + d / 2 - 10, 620 - y * d - d / 2 - 10, numBuf);
    }
    // 画开局库所计算的虚线棋子
    void drawVirtualPiece(int x, int y)
    {
        if (x == -1 && y == -1)
            return;
        //圆的直径
        int d = (620 - 50) / CHESS_SIZE;
        setlinecolor(RED);
        setlinestyle(PS_DASH); //虚线
        circle(50 + x * d + d / 2, 620 - y * d - d / 2, d / 2 - 2);
    }
    //一次画两个棋子
    void drawChessPoint(int x1, int y1, int x2, int y2, int botColor)
    {
        drawChessPoint(x1, y1, botColor);
        drawChessPoint(x2, y2, botColor);
    }
    //画选择框框 type为1 选择 type为0 不选择
    void drawCheckRectangle(int x, int y)
    {
        if (x == -1 && y == -1)
            return;
        int d = (620 - 50) / CHESS_SIZE;
        setfillcolor(BLUE);
        fillrectangle(50 + x * d, 620 - y * d - d, 50 + x * d + d, 620 - y * d);
    }
    //画刚下的两个点（给刚下的点做个标记）1 做标记 0 撤回标记
    void drawRecentPoints(int x, int y, int BotColor)
    {
        if (x == -1 && y == -1)
            return;
        int d = (620 - 50) / CHESS_SIZE;
        setfillcolor(RED);
        fillcircle(50 + x * d + d / 2, 620 - y * d - d / 2, 5);
    }
    void drawInitChessBoard()
    {
        //画棋盘黄色背景
        setfillcolor(WHITE);
        fillrectangle(50, 50, 620, 620);

        //画横线 570 /19 = 30 每一个格子都是30*30的大小
        for (int i = 0; i <= CHESS_SIZE; i++)
            line(50, 50 + i * (620 - 50) / CHESS_SIZE, 620, 50 + i * (620 - 50) / CHESS_SIZE);
        //画竖线
        for (int i = 0; i <= CHESS_SIZE; i++)
            line(50 + i * (620 - 50) / CHESS_SIZE, 50, 50 + i * (620 - 50) / CHESS_SIZE, 620);
        //画横坐标字母
        for (int i = 0; i < CHESS_SIZE; i++)
        {
            wchar_t buf[10];
            swprintf_s(buf, _T("%c"), 'A' + i);
            outtextxy(60 + i * (620 - 50) / CHESS_SIZE, 630, buf);
            outtextxy(60 + i * (620 - 50) / CHESS_SIZE, 20, buf);
        }
        //画纵坐标数字
        for (int i = CHESS_SIZE; i >= 1; i--)
        {
            wchar_t buf[10];
            swprintf_s(buf, _T("%d"), i);
            outtextxy(20, 55 + (CHESS_SIZE - i) * (620 - 50) / CHESS_SIZE, buf);
            outtextxy(630, 55 + (CHESS_SIZE - i) * (620 - 50) / CHESS_SIZE, buf);
        }
    }
    void drawBotChess(vector<DualPoint> stepVector)
    {
        int curColor = grid_black;
        int k = 1;
        for (int i = 0; i < stepVector.size(); i++)
        {
            if (stepVector[i].x1 == -1)
            {
                continue;
            }
            drawChessPoint(stepVector[i].x1, stepVector[i].y1, stepVector[i].x2, stepVector[i].y2, curColor);
            if(stepVector[i].x1 != -1)
                drawNumberonPiece(stepVector[i].x1, stepVector[i].y1, curColor, k++);
            if (stepVector[i].x2 != -1)
                drawNumberonPiece(stepVector[i].x2, stepVector[i].y2, curColor, k++);
            curColor = -curColor;
        }
    }
    // 画选点范围
    void drawScope(int x, int y)
    {
        if (x == -1 && y == -1)
            return;
        int d = (620 - 50) / CHESS_SIZE;
        setfillcolor(YELLOW);
        fillrectangle(50 + x * d, 620 - y * d - d, 50 + x * d + d, 620 - y * d);
    }
    // 画点的影响
    void drawAffect(int x, int y, int affect)
    {
        if (x == -1 && y == -1)
            return;
        int d = (620 - 50) / CHESS_SIZE;
        settextcolor(BLACK);
        wchar_t af;
        if (affect == AFFECT_COMMON)
        {
            setfillcolor(GREEN);
            af = L'C';
        }   
        else if (affect & AFFECT_THREAT)
        {
            //cout << "affect" << affect << endl;
            if (affect & AFFECT_PREVENT)
                setfillcolor(RGB(255, 165, 0));
            else
                setfillcolor(BLUE);
            af = L'W';
        }   
        else if ((affect & AFFECT_PREVENT) && !(affect & AFFECT_THREAT))
        {
            setfillcolor(RGB(255, 192, 203)); //粉色
            af = L'O';
        }           
        else if(affect == AFFECT_END)
        {
            setfillcolor(RED);
            af = L'E';
        }            
        fillrectangle(50 + x * d, 620 - y * d - d, 50 + x * d + d, 620 - y * d);
        outtextxy(50 + x * d + d / 2 - 6, 620 - y * d - d / 2 - 10, af);
    }
    void drawChessBoard()
    {
        drawInitChessBoard();
        int firstScope = FIRST_SCOPE, secondScope = SECOND_SCOPE;
        if (isShowScope == 0)
            outtextxy(700, 20, L"选点范围:关闭状态");
        else if (isShowScope == 1)
        {
            firstScope = FIRST_SCOPE, secondScope = FIRST_SCOPE;
            outtextxy(700, 20, L"选点范围:先一后一");
        }
        else if (isShowScope == 2)
        {
            firstScope = FIRST_SCOPE, secondScope = SECOND_SCOPE;
            outtextxy(700, 20, L"选点范围:先一后二");
        }
        else if (isShowScope == 3)
        {
            firstScope = SECOND_SCOPE, secondScope = FIRST_SCOPE;
            outtextxy(700, 20, L"选点范围:先二后一");
        }
        else
        {
            firstScope = SECOND_SCOPE, secondScope = SECOND_SCOPE;
            outtextxy(700, 20, L"选点范围:先二后二");
        }
        //以下接入bot.h才能用
        //画棋子
        for (int i = 0; i < GRIDSIZE; i++)
        {
            for (int j = 0; j < GRIDSIZE; j++)
            {
                if (gridInfo[i][j] != grid_blank)
                {
                    drawChessPoint(i, j, gridInfo[i][j]);
                }
            }
        }
        //给棋子画上顺序
        for (int i = 0; i < botways.size(); i++)
        {
            drawNumberonPiece(botways[i].x, botways[i].y, gridInfo[botways[i].x][botways[i].y], i + 1);
        }
        int curScope = firstScope;
        if (turn == 1)
            curScope = firstScope;
        else curScope = secondScope;
        // 显示范围
        for (int i = 0; i < GRIDSIZE && isShowScope; i++)
            for (int j = 0; j < GRIDSIZE; j++)
                if (gridInfo[i][j] != grid_blank)
                    for (int rx = scopeLX(i, curScope); rx <= scopeRX(i, curScope); rx++)
                        for (int ry = scopeLY(j, curScope); ry <= scopeRY(j, curScope); ry++)
                            if (gridInfo[rx][ry] == grid_blank)
                                drawScope(rx, ry);
        //显示影响
        for (int i = 0; i < GRIDSIZE && isShowThreat; i++)
            for (int j = 0; j < GRIDSIZE; j++)
                if (gridScope[i][j] != 0 && gridInfo[i][j] == grid_blank)
                {
                    PointAffect paffect;
                    Point p(i, j);
                    // 函数中用到了 selfBotColor, 这里需要更新
                    selfBotColor = curColor;
                    signBlack = selfBotColor * grid_black;
                    signWhite = selfBotColor * grid_white;
                    calAffect(p,curColor, gridBlack, gridWhite, paffect, ALL_DIRECTION);
                    drawAffect(i, j, paffect.affect);
                }
        if (isShowOpeningBook) //展示开局库应该下的点
        {
            drawVirtualPiece(katagoX1, katagoY1);
            drawVirtualPiece(katagoX2, katagoY2);
        }
    }

    void draw()
    {
        setlinestyle(PS_SOLID);
        if (currentIndex >= 0 && currentIndex < pages.size())
        {
            static int wordAnindex = 0;
            static int titleAnindex = 0;
            static int wordIndex = 0;
            int speed = 8;
            //绘制画面
            if (currentIndex == LOGIN) //如果是登录界面
            {
                drawAlpha(&login, 0, 0, WIDTH, HEIGHT, 0, 0, 1);
                if (!isPlayWordAnimation)
                {
                    if (isPlayTitleAnimation)
                    {
                        drawAlpha(&name, 530, 110, 500, 200, 0, 0, (double)titleAnindex / 100);
                        titleAnindex++;
                        if (titleAnindex == 100)
                        {
                            isPlayTitleAnimation = false;
                            titleAnindex = 0;
                        }
                    }
                    else
                        drawAlpha(&name, 530, 110, 500, 200, 0, 0, 1);
                }
                    
                //drawAlpha(&DLJ, 300, 170, 800 - 10, 800 - 10, 0, 0, 0.15);
                if (isPlayWordAnimation)
                {
                    if(wordAnindex == 0)
                        mciSendString(L"play music/keyboard.mp3 repeat", 0, 0, 0);
                    if (wordIndex >= 0 && wordIndex <= 12 && wordAnindex >= wordAnimation[wordIndex] && wordAnindex < wordAnimation[wordIndex + 1])
                    {
                        drawAlpha(&word, 100, 130, wordAnimation[wordIndex], 80, 0, 0, (double)wordAnindex/400);
                        if (wordAnindex + speed >= wordAnimation[wordIndex + 1])
                            wordIndex++;
                    }
                    wordAnindex += speed;
                    if (wordAnindex >= 400)
                    {
                        isPlayWordAnimation = false;
                        wordAnindex = 0;
                        wordIndex = 0;
                        mciSendString(L"pause music/keyboard.mp3", 0, 0, 0);
                    }
                }
                else
                    drawAlpha(&word, 100, 130, 400, 80, 0, 0, 1);
            }
            else if (currentIndex == HUMAN_HUMAN) //如果是人人对战
            {
                //drawAlpha(&bk, 0, 0, WIDTH, HEIGHT, 0, 0, 1);
                setfillcolor(WHITE);
                fillrectangle(0, 0, WIDTH, HEIGHT);
                drawInitChessBoard();
            }
            else if (currentIndex == HUMAN_BOT) //如果是人机对战
            {
                //drawAlpha(&bk, 0, 0, WIDTH, HEIGHT, 0, 0, 1);
                setfillcolor(WHITE);
                fillrectangle(0, 0, WIDTH, HEIGHT);
                drawInitChessBoard();
            }
            else if (currentIndex == BOT_BOT) //如果是机器机器对战
            {
                //drawAlpha(&bk, 0, 0, WIDTH, HEIGHT, 0, 0, 1);
                setfillcolor(WHITE);
                fillrectangle(0, 0, WIDTH, HEIGHT);
                drawInitChessBoard();
                // 触发TSS的时机
                wchar_t tssBuf[256];
                swprintf_s(tssBuf, _T("turnId: %d"), blackBot.turnID);
                outtextxy(700, 20, tssBuf);
                wchar_t openingBuf[256];
                swprintf_s(openingBuf, _T("openingType is: %d"), openingType);
                outtextxy(700, 70, openingBuf);
                wchar_t isBlackOpeningBuf[256];
                swprintf_s(isBlackOpeningBuf, _T("is opening Black Library? : %d"), startOpeningBlack);
                outtextxy(700, 120, isBlackOpeningBuf);
                wchar_t isWhiteOpeningBuf[256];
                swprintf_s(isWhiteOpeningBuf, _T("is opening White Library? : %d"), startOpeningWhite);
                outtextxy(700, 170, isWhiteOpeningBuf);
         
                if (isbotGame)
                    drawBotChess(blackBot.getPreviousChess());
            }
            else if (currentIndex == ANALYSIS) //如果是分析界面
            {
                //drawAlpha(&bk, 0, 0, WIDTH, HEIGHT, 0, 0, 1);
                setfillcolor(WHITE);
                fillrectangle(0, 0, WIDTH, HEIGHT);
                drawChessBoard();
            }
            //绘制按钮
            if (currentIndex >= 0 && currentIndex < buttons.size())
            {
                if (currentIndex == LOGIN && isPlayTitleAnimation || isPlayWordAnimation)
                {
                }
                else
                {
                    for (Button* button : buttons[currentIndex])
                    {
                        button->draw();
                    }
                }
                
            }
            //绘制输入框
            if (currentIndex >= 0 && currentIndex < textBoxs.size())
            {
                for (auto textbox : textBoxs[currentIndex])
                {
                    if (textbox->getSelect())
                    {
                        textbox->updateCursor();
                    }
                    textbox->draw();
                }
            }
            //绘制特殊按钮
            if (currentIndex >= 0 && currentIndex < imgbuttons.size())
            {
                if (currentIndex == LOGIN && isPlayTitleAnimation || isPlayWordAnimation)
                {
                }
                else
                {
                    for (ImgButton* imgbutton : imgbuttons[currentIndex])
                    {
                        imgbutton->draw();
                    }
                }

            }
        }
    }
    string getCurrentTime() 
    {
        // 获取当前时间
        time_t now = std::time(nullptr);
        // 将时间转换为本地时间
        tm* localTime = std::localtime(&now);
        // 创建一个字符串流用于格式化时间
        char buffer[100];
        strftime(buffer, sizeof(buffer), "%Y.%m.%d %H:%M", localTime);
        // 返回格式化后的时间字符串
        return string(buffer);
    }
    void calOffset(ChessPoint p1, ChessPoint p2, ChessPoint p3, int& offsetx, int& offsety)
    {
        ChessPoint tempoint;
        int offset1 = p1.x - 9 + p1.y - 9;
        int offset2 = p2.x - 9 + p2.y - 9;
        int offset3 = p3.x - 9 + p3.y - 9;
        if (offset1 <= offset2 && offset2 <= offset3)
            tempoint = p2;
        else if (offset3 <= offset2 && offset2 <= offset3)
            tempoint = p2;
        else if (offset2 <= offset1 && offset1 <= offset3)
            tempoint = p1;
        else if (offset3 <= offset1 && offset1 <= offset2)
            tempoint = p1;
        else if (offset2 <= offset3 && offset3 <= offset1)
            tempoint = p3;
        else if (offset1 <= offset3 && offset3 <= offset2)
            tempoint = p3;
        offsetx = tempoint.x - 9;
        offsety = tempoint.y - 9;
    }
    void calOffset(ChessPoint p1, int& offsetx, int& offsety)
    {
        offsetx = p1.x - 9;
        offsety = p1.y - 9;
    }

public:
    Widget() {}
    ~Widget() {}

    void init()
    {
        //创建窗口
        initgraph(WIDTH, HEIGHT, EX_SHOWCONSOLE); 
        //freopen("C:\\Users\\wangjr\\Desktop\\autogui\\step.txt", "w+", stdout);
        //initgraph(WIDTH, HEIGHT);
        //加载图片
        loadimage(&login, L"gui/login.png", WIDTH, HEIGHT);
        drawAlpha(&login, 0, 0, WIDTH, HEIGHT, 0, 0, 1);
        loadimage(&name, L"gui/name.png", 500, 200);
        loadimage(&DLJ, L"gui/DLJ.png", 800, 800);
        loadimage(&word, L"gui/word.png", 400, 80);
        loadimage(&bk, L"gui/bk.jpg", WIDTH, HEIGHT);
        loadimage(&ret, L"gui/return.png", 100, 100);
        loadimage(&board, L"gui/board.png", HEIGHT, HEIGHT);
        loadimage(&black, L"gui/black.png", (620 - 50) / CHESS_SIZE - 4, (620 - 50) / CHESS_SIZE - 4);
        loadimage(&white, L"gui/white.png", (620 - 50) / CHESS_SIZE - 4, (620 - 50) / CHESS_SIZE - 4);
        //加载音乐
        mciSendString(L"open music/keyboard.mp3", 0, 0, 0);
        //初始化计算数据
        Connect6Init();

        // 创建页面1
        addPage();

        ////在界面1创建文本框1(黑方先手)
        //TextBox* textbox1_1 = new TextBox(WIDTH -360, 350, WIDTH / 4 + 50, 30, 18, RGB(255, 235, 205), L"宋体", false);
        //addTextBox(0, textbox1_1);

        ////在界面1创建文本框2(白方后手)
        //TextBox* textbox1_2 = new TextBox(WIDTH -360, 400, WIDTH / 4 + 50, 30, 18, RGB(255, 235, 205), L"宋体", false);
        //addTextBox(0, textbox1_2);

     

        Button* button1_3 = new Button(WIDTH - 260, 550, WIDTH / 8, 30, L"机器博弈", [&]() {
            if (!isPlayTitleAnimation && !isPlayWordAnimation)
            {
                setCurrentIndex(BOT_BOT);
            }
            
            }, BLACK, BLACK, RGB(0, 191, 255), RGB(30, 144, 255), L"YouYuan", 20);
        addButton(0, button1_3);

        // 在界面1创建按钮4(分析棋盘)
        Button* button1_4 = new Button(WIDTH - 260, 600, WIDTH / 8, 30, L"分析工具", [&]() {
            if (!isPlayTitleAnimation && !isPlayWordAnimation)
            {
                setCurrentIndex(ANALYSIS);
            }
            }, BLACK, BLACK, RGB(0, 191, 255), RGB(30, 144, 255), L"YouYuan", 20);
        addButton(0, button1_4);

        //创建界面2 分析界面
        addPage();

        // 在界面2创建按钮1(显示选点)
        Button* button2_1 = new Button(WIDTH - 260, 450, WIDTH / 8, 30, L"显示选点范围", [&]() {
            isShowScope++;
            if (isShowScope == 5)
                isShowScope = 0; // 关闭选点范围
            }, BLACK, BLACK, RGB(0, 191, 255), RGB(30, 144, 255), L"YouYuan", 20);
        addButton(1, button2_1);

        //在界面2创建按钮2（显示迫着）
        Button* button2_2 = new Button(WIDTH - 260, 500, WIDTH / 8, 30, L"显示迫着点对", [&]() {
            isShowThreat ^= 1;
            }, BLACK, BLACK, RGB(0, 191, 255), RGB(30, 144, 255), L"YouYuan", 20);
        addButton(1, button2_2);

        //// 在界面1创建按钮3(显示优先点对)
        //Button* button2_3 = new Button(WIDTH - 260, 550, WIDTH / 8, 30, L"生成开局素材", [&]() {
        //    vector<Step> listSteps;
        //    selfBotColor = curColor;
        //    signBlack = selfBotColor * grid_black;
        //    signWhite = selfBotColor * grid_white;
        //    char filename[256];
        //    snprintf(filename, sizeof(filename), "C:\\Users\\wangjr\\Desktop\\autogui\\data\\chessboard\\%d.txt", fileNumber);
        //    FILE* fileb = fopen(filename, "w");
        //    if (fileb == nullptr) {
        //        std::cerr << "Error: Could not open file " << filename << std::endl;
        //        // 你可以选择退出程序或执行其他错误处理
        //        return 1;
        //    }
        //    if (MessageBox(GetHWnd(), L"是否生成博弈点对?", L"提示", MB_OKCANCEL) == 1)
        //    {
        //        for (int i = 0; i < botways.size(); i++)
        //            fprintf(fileb, "%d %d %d\n", i, botways[i].x, botways[i].y);
        //        fclose(fileb);
        //        greedyStep(200, curColor, gridBlack, gridWhite, gridScope, listSteps);
        //        fileNumber++;
        //    }
        //    else
        //    {
        //        fclose(fileb);
        //    }
        //                   
        //    }, BLACK, BLACK, RGB(0, 191, 255), RGB(30, 144, 255), L"YouYuan", 20);
        //addButton(1, button2_3);

        // 在界面1创建按钮4(分析棋盘)
        Button* button2_4 = new Button(WIDTH - 260, 550, WIDTH / 8, 30, L"测试开局库", [&]() {
            isShowOpeningBook ^= 1;
            if (isShowOpeningBook)
            {
                //计算位置
                judgeChessExist();
            }
            }, BLACK, BLACK, RGB(0, 191, 255), RGB(30, 144, 255), L"YouYuan", 20);
        addButton(1, button2_4);

        ImgButton* imgbutton2_1 = new ImgButton(WIDTH - 110, HEIGHT-110, 100, 100, ret, [&]() {
            Connect6Reset();
            botways.clear();
            setCurrentIndex(0);
            });
        addImgButton(1, imgbutton2_1);

        //创建界面3 BOT对战
        addPage();
        // 在界面3创建按钮1(开始博弈)
        Button* button3_1 = new Button(WIDTH - 260, 300, WIDTH / 8, 30, L"开始博弈", [&]() {
            if (isbotGame == false)
            {
                // get bot_black bot_white
                getBotMessage();
                isbotGame = true;
                blackBot.size = blackBot.stepVector.size();
            }
            }, BLACK, BLACK, RGB(0, 191, 255), RGB(30, 144, 255), L"YouYuan", 20);
        addButton(2, button3_1);
        // 在界面3创建按钮2(结束博弈)
        Button* button3_2 = new Button(WIDTH - 260, 350, WIDTH / 8, 30, L"结束博弈", [&]() {
            if (isbotGame == true)
            {
                // get bot_black bot_white
                blackBot.clear();
                whiteBot.clear();
                isbotGame = false;
            }
            }, BLACK, BLACK, RGB(0, 191, 255), RGB(30, 144, 255), L"YouYuan", 20);
        addButton(2, button3_2);
        // 在界面3创建按钮2(增加开局库)
        Button* button3_3 = new Button(WIDTH - 260, 400, WIDTH / 16, 30, L"增加", [&]() {
            if (isbotGame == false)
            {
                openingType++;
                if (openingType > 24)
                    openingType = 1;
            }
            }, BLACK, BLACK, RGB(0, 191, 255), RGB(30, 144, 255), L"YouYuan", 20);
        addButton(2, button3_3);
        // 在界面3创建按钮4(是否开启黑方开局库)
        Button* button3_4 = new Button(WIDTH - 260, 450, WIDTH / 8, 30, L"开/关黑开局库", [&]() {
            if(isbotGame == false)
                startOpeningBlack ^= 1;
            }, BLACK, BLACK, RGB(0, 191, 255), RGB(30, 144, 255), L"YouYuan", 20);
        addButton(2, button3_4);
        // 在界面3创建按钮5(是否开启白方开局库)
        Button* button3_5 = new Button(WIDTH - 260, 500, WIDTH / 8, 30, L"开/关白开局库", [&]() {
            if(isbotGame == false)
                startOpeningWhite ^= 1;
            }, BLACK, BLACK, RGB(0, 191, 255), RGB(30, 144, 255), L"YouYuan", 20);
        addButton(2, button3_5);
        // 在界面3创建按钮6(减少开局库)
        Button* button3_6 = new Button(WIDTH - 260 + WIDTH /16, 400, WIDTH / 16, 30, L"减少", [&]() {
            if (isbotGame == false)
            {
                openingType--;
                if (openingType == 0)
                    openingType = 24;
            }
            }, BLACK, BLACK, RGB(0, 191, 255), RGB(30, 144, 255), L"YouYuan", 20);
        addButton(2, button3_6);
        // 在界面3创建按钮7(动态显示棋局)
        Button* button3_7 = new Button(WIDTH - 260, 550, WIDTH / 16, 30, L"<-", [&]() {
            if (isbotGame == true)
            {
                int& size = blackBot.size;
                size--;
                if (size < 0)
                    size = blackBot.stepVector.size();
            }
            }, BLACK, BLACK, RGB(0, 191, 255), RGB(30, 144, 255), L"YouYuan", 20);
        addButton(2, button3_7);
        // 在界面3创建按钮8(动态显示棋局)
        Button* button3_8 = new Button(WIDTH - 260 + WIDTH / 16, 550, WIDTH / 16, 30, L"->", [&]() {
            if (isbotGame == true)
            {
                int& size = blackBot.size;
                size++;
                if (size > blackBot.stepVector.size())
                    size = 0;
            }
            }, BLACK, BLACK, RGB(0, 191, 255), RGB(30, 144, 255), L"YouYuan", 20);
        addButton(2, button3_8);
        ImgButton* imgbutton3_1 = new ImgButton(WIDTH - 110, HEIGHT - 110, 100, 100, ret, [&]() {
            Connect6Reset();
            botways.clear();
            setCurrentIndex(0);
            });
        addImgButton(2, imgbutton3_1);
        //// 在界面1创建按钮4(分析棋盘)
        //Button* button2_5 = new Button(WIDTH - 260, 400, WIDTH / 8, 30, L"生成博弈点对", [&]() {
        //    Connect6Reset();
        //    int cnt = 0;
        //    bool isFirst = true;
        //    for (int i = 0; i < 959; i++)
        //    {
        //        char filename[256];
        //        snprintf(filename, sizeof(filename), "chess/%d.txt", i);
        //        FILE* fp = fopen(filename, "r");
        //        ChessPoint cp[7];
        //        for (int j = 0; j < 7; j++)
        //        {
        //            fscanf(fp, "%d %d %d", &cp[j].x, &cp[j].y, &cp[j].color);
        //            //cout << cp[j].x << ' ' << cp[j].y << ' ' << cp[j].color << endl;
        //        }
        //            
        //        fclose(fp);
        //        bool visit[7];
        //        ChessPoint pt[7];
        //        memset(visit, false, sizeof(visit));
        //        
        //        for (int j = 0; j < 7; j++) //
        //        {
        //            if (cp[j].color == 1 && !visit[0])
        //            {
        //                pt[0] = ChessPoint(cp[j].x, cp[j].y, cp[j].color);
        //                visit[0] = true;
        //            }
        //            else if (cp[j].color == 1 && !visit[3])
        //            {
        //                pt[3] = ChessPoint(cp[j].x, cp[j].y, cp[j].color);
        //                visit[3] = true;
        //            }
        //            else if (cp[j].color == 1 && !visit[4])
        //            {
        //                pt[4] = ChessPoint(cp[j].x, cp[j].y, cp[j].color);
        //                visit[4] = true;
        //            }
        //            else if (cp[j].color == 2 && !visit[1])
        //            {
        //                pt[1] = ChessPoint(cp[j].x, cp[j].y, cp[j].color);
        //                visit[1] = true;
        //            }
        //            else if (cp[j].color == 2 && !visit[2])
        //            {
        //                pt[2] = ChessPoint(cp[j].x, cp[j].y, cp[j].color);
        //                visit[2] = true;
        //            }
        //            else if (cp[j].color == 2 && !visit[5])
        //            {
        //                pt[5] = ChessPoint(cp[j].x, cp[j].y, cp[j].color);
        //                visit[5] = true;
        //            }
        //            else if (cp[j].color == 2 && !visit[6])
        //            {
        //                pt[6] = ChessPoint(cp[j].x, cp[j].y, cp[j].color);
        //                visit[6] = true;
        //            }
        //        }
        //        int offsetx = 0;
        //        int offsety = 0;
        //        calOffset(pt[0], pt[3], pt[4], offsetx, offsety);
        //        for (int j = 0; j < 7; j++) //
        //        {
        //            pt[j].x -= offsetx;
        //            pt[j].y -= offsety;
        //        }
        //        Connect6Reset();
        //        vector<Step> listSteps;
        //        selfBotColor = curColor = grid_black;
        //        signBlack = selfBotColor * grid_black;
        //        signWhite = selfBotColor * grid_white;
        //        for (int i = 0; i < 7; i++)
        //        {
        //            downChess({ Point(pt[i].x, pt[i].y) }, pt[i].color == 1 ? grid_black : grid_white, gridBlack, gridWhite, gridScope);
        //            botways.push_back({Point(pt[i].x, pt[i].y)});
        //        }
        //       
        //        char filename_[256];
        //        snprintf(filename_, sizeof(filename_), "C:\\Users\\wangjr\\Desktop\\autogui\\data\\chessboard\\%d.txt", fileNumber);
        //        FILE* fileb = fopen(filename_, "w");
        //        if (fileb == nullptr) {
        //            std::cerr << "Error: Could not open file " << filename_ << std::endl;
        //            // 你可以选择退出程序或执行其他错误处理
        //            return 1;
        //        }
        //        for (int i = 0; i < botways.size(); i++)
        //            fprintf(fileb, "%d %d %d\n", i, botways[i].x, botways[i].y);
        //        fclose(fileb);
        //        greedyStep(5, curColor, gridBlack, gridWhite, gridScope, listSteps);
        //        fileNumber++;
        //        for (int i = 0; i < 7; i++)
        //        {
        //            botways.pop_back();
        //        }
        //    }
        //  
        //    }, BLACK, BLACK, RGB(0, 191, 255), RGB(30, 144, 255), L"YouYuan", 20);
        //addButton(1, button2_5);
        
        //默认首界面是登录界面
        setCurrentIndex(0);

    }

    void run()
    {
        ExMessage msg;
        BeginBatchDraw();
        while (true)
        {
            if (peekmessage(&msg))
            {
                int mouseX = msg.x;
                int mouseY = msg.y;
                //如果是鼠标左键按下
                switch (msg.message)
                {
                case WM_LBUTTONDOWN:
                    mouseClickDown(mouseX, mouseY);
                    break;
                case WM_MOUSEMOVE:
                    mouseMove(mouseX, mouseY);
                    break;
                case WM_CHAR:
                    keyInput(msg.ch);
                    break;
                case WM_LBUTTONUP:
                    mouseClickUp(mouseX, mouseY);
                    break;
                case WM_RBUTTONDOWN:
                    mouseRClickDown(mouseX, mouseY);
                    break;
                }
            }
            draw();
            FlushBatchDraw();
            //Sleep(10);
        }
        EndBatchDraw();
    }

    void close()
    {
        closegraph();
    }
};
#endif // !WIDGETH

