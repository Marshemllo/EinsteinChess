#ifndef GAMEENGINE_H
#define GAMEENGINE_H

#include <qcontainerfwd.h>
#include<vector>
#include<cstdlib>
#include <QVector>
#include <QPair>
#include <QStack>
#include <QQueue>
#include <stdlib.h>


struct Loc
{
    int x;
    int y;
    void Set(int x, int y);
};

struct New_And_Old_Loc
{
    Loc oloc;
    Loc nloc;
};

struct MovePiece
{
    Loc loc;
    int piece;
};


struct Move_Recording						//棋盘移动信息记录
{
    Loc end_move_piece;						//终点
    Loc start_move_piece;					//起点
    int covered_piece;						//被覆盖的子
    void Set(Loc start_move_piece, Loc end_move_piece, int covered_piece)
    {
        Move_Recording::start_move_piece = start_move_piece;
        Move_Recording::end_move_piece = end_move_piece;
        Move_Recording::covered_piece = covered_piece;
    }
};



class GameEngine
{
public:
    GameEngine();
    //棋盘大小
    static const int BoardSize = 5;
    //获取棋盘状态
    int getCell(int row, int col) const;
    //放置棋子
     bool placePiece(int row, int col, int player);
    //检查获胜条件
     bool checkCornerVictory(int row, int col,int player);
     bool checkPiecesVictory();
     bool checkVictory(int row, int col, int player);
    //切换玩家
     void switchPlayer();
    //重置游戏
    void reset();
    //当前玩家
     int getCurrentPlayer() const { return currentPlayer; }
    //是否上锁
     bool isLock() const
     {
         return gameLock;
     }
     //上锁
     void gamelock()
     {
         gameLock=true;
     }
     void unlock()
     {
         gameLock=false;
     }
     //棋子移动
      bool movePiece(int startRow, int startCol, int endRow, int endCol);
     void setFirstPlayer(int player) {
         firstPlayer = player;
     }
     void setFirstPlayer2(int player) {
         firstPlayer = player;
         currentPlayer=player;
     }
     int getFirstPlayer() const {
         return firstPlayer;
     }
     void changeboard(int ,int ,int ,int );
     int evaluateMove(int ,int ,int ,int,int );

     int gamePhase=0;  // 0=放置棋子  1=棋子移动
     int currentNumber = 1;        // 当前分配的数字
     int pieceNumbers[5][5] = {0}; // 用于记录棋盘中每个位置的棋子数字 正数表示绿方，负数表示蓝方
     ////////////////////////////////////////////////////////////////////////////////////////////////////////////////


     void initiboard(int arr[5][5]);                                  //初始化
     Loc GetPiece(int piece);							 //得到棋子位置
     int GetPiece(Loc loc);								 //得到该位置的棋子值
     inline int GetPieceFaction(int piece);				 //判断棋子阵营
     inline bool GetPieceLegality(Loc ploc);				 //判断走子合法性
     inline bool IsAlive(int piece);						 //获得棋子存活状态
     int GetStep();										 //获得当前执行步数
     bool Is_Waning_Zone(Loc loc);						 //判断是否为禁区（距离）

     //
     int GetAllMoves(MovePiece* Moves, int Piece);		 //获得所有的走法

     int GetLargerPiece(int Piece);						 //转到号大的棋子
     int GetSmallerPiece(int Piece);						 //转到号小的棋子

     int Winner();										 //判断输赢
     void Move(Loc nloc, int piece);						 //移子

     //
     double GameState();									 //局面评估



private:
    std::vector<std::vector<int>> board; // 棋盘状态
    int firstPlayer=1;                    //默认绿方先手
    int currentPlayer=1;                   // 当前玩家  1=绿方 2=蓝方
    bool gameLock=false;
    ///////////////////////////////////////////////////////////////////////////////////////////////

    int board2[5][5];		 //5×5棋盘
    int RedNum=0;				 //红方势力数
    int BlueNum=0;			 //蓝方势力数
    int RedState[7]={0};         //红方棋子状态（下标0代表棋子存活个数，下标从1至6代表存活状态）
    int BlueState[7]={0};        //蓝方棋子状态

};


////////////////////////////////////////////////////////////////////////////////////////////////////////

#define MC_CONSTANT 10000											 //模拟次数

//普通蒙特卡洛

void RandMove(GameEngine& CB, int Piece);															 //随机走子
int GetMCWinner(GameEngine& CB, int NextPlayer, int algorithm);                                       //模拟
double GetMCEvalution(GameEngine& CB, int NextPlayer, int times, int algorithm);				         //评估
New_And_Old_Loc MonteCarloMove(GameEngine& CB, int Piece, int algorithm);      //移子

//////////////////////////////////////////////////////////////////////////////////////////////////

//混合局面评估的蒙特卡洛
void Rand_Best_Move(GameEngine& CB, int Picece);										  //从所有最好的局面中随机走子

///////////////////////////////////////////////////////////////////////////////////////////////////
inline int RandDice()
{
    return rand() % 6 + 1;
}
#endif // GAMEENGINE_H
