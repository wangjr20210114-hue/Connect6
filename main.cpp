#define _CRT_SECURE_NO_WARNINGS
//#define BOTZONE
#include"widget.h"


#ifdef BOTZONE
int main()
{
   ///* freopen("input.txt", "r", stdin);
   // Connect6Interface();*/
   // downChess({ Point(0, 1) }, grid_black, gridBlack, gridWhite, gridScope);
   // downChess({ Point(1, 1) }, grid_white, gridBlack, gridWhite, gridScope);
   // downChess({ Point(2, 2) }, grid_white, gridBlack, gridWhite, gridScope);
   // downChess({ Point(3, 3) }, grid_black, gridBlack, gridWhite, gridScope);
   // downChess({ Point(2, 3) }, grid_black, gridBlack, gridWhite, gridScope);
   // Point point(3, 2);
   // PointAffect paffect;
   // int startTime = clock();
   // for (int i = 0; i < 10000000; i++)
   //     calAffect(point, grid_black, gridBlack, gridWhite, paffect, ALL_DIRECTION);
   // int endTime = clock();
   // cout << "deltaTime: " << endTime - startTime << endl;
    freopen("D:\\repos\\Connect6666\\input.txt", "r", stdin);
    Connect6Interface();
    return 0;
}
//int main()
//{
//    //freopen("D:\\repos\\Connect6666\\output.txt", "w", stdout);
//   
//    BotMessage blackBot;//黑色Bot
//    BotMessage whiteBot; //白色Bot
//    while (1)
//    {
//        Connect6Init();
//        if (blackBot.turnID == 1)
//            blackBot.stepVector.push_back({ DualPoint(-1, -1, -1, -1) });
//        if (gameover)
//            break;
//        DualPoint result_black;
//        Connect6InterfaceBot(blackBot, result_black);
//        blackBot.turnID++;
//        blackBot.stepVector.push_back(result_black);
//        //白子记录黑子位置
//        whiteBot.stepVector.push_back(result_black);
//        //showChessBoard();
//        Connect6Reset();
//
//        DualPoint result_white;
//        Connect6InterfaceBot(whiteBot, result_white);
//        whiteBot.turnID++;
//        whiteBot.stepVector.push_back(result_white);
//        blackBot.stepVector.push_back(result_white);
//        showChessBoard();
//        Connect6Reset();
//    }
//    cout << "It's end" << endl;
//    return 0;
//}
#endif // BOTZONE

#ifndef BOTZONE
int main()
{
    freopen("D:\\repos\\Connect6666\\output.txt", "w", stdout);
    Widget widget;
    widget.init();
    widget.run();
    widget.close();
    return 0;
}
#endif // !BOTZONE

