#include "gameengine.h"


GameEngine::GameEngine() : currentPlayer(1) {
    // 初始化棋盘状态
    board.resize(5);
    for (int i = 0; i < 5; ++i) {
     board[i].resize(5, 0);  // 初始状态为空
    }
    //////////////////////////////////////


}
void GameEngine::reset() {
    board.assign(BoardSize, std::vector<int>(BoardSize, 0)); // 重置棋盘

     gameLock=false;
     gamePhase=0;
     currentNumber = 1;
     currentPlayer = 1;
     firstPlayer = 1;        // 玩家 1 先手

}
int GameEngine::getCell(int row, int col) const {
    return board[row][col];
}
bool GameEngine::placePiece(int row, int col, int player) {
    if (row < 0 || row >= BoardSize || col < 0 || col >= BoardSize || board[row][col] != 0) {
        return false; // 位置无效或已经有棋子
    }
    board[row][col] = player;

    return true;
}
//检测输赢
bool GameEngine::checkCornerVictory(int row, int col,int player) {
    if (player == 1) { // 绿方
        return row == 4 && col == 4; // 到达蓝方的出发角点
    } else if (player == 2) { // 蓝方
        return row == 0 && col == 0; // 到达绿方的出发角点
    }
    return false;
}
bool GameEngine::checkPiecesVictory() {
    // 统计绿方和蓝方棋子的数量
    int player1Count = 0, player2Count = 0;

    for (const auto& row : board) {
        for (int cell : row) {
            if (cell == 1) player1Count++; // 绿方棋子
            if (cell == 2) player2Count++; // 蓝方棋子
        }
    }

    // 若某方棋子数为 0，返回 true（对方获胜）
    if (player1Count == 0 || player2Count == 0) {
        return true;
    }

    return false;
}
bool GameEngine::checkVictory(int row, int col, int player) {
    // 检测角点获胜
    if (checkCornerVictory(row, col, player)) {
        return true;
    }

    // 检测棋子数获胜
    if (checkPiecesVictory()) {
        return true;
    }

    return false;
}
void GameEngine::switchPlayer() {
    currentPlayer = (currentPlayer == 1) ? 2 : 1;

}
void GameEngine::changeboard(int startRow, int startCol, int endRow, int endCol)
{
    board[endRow][endCol]=board[startRow][startCol];
    board[startRow][startCol]=0;

}
//棋子移动
bool GameEngine::movePiece(int startRow, int startCol, int endRow, int endCol) {
    // 检查目标位置是否在棋盘范围内
    if (endRow < 0 || endRow >= board.size() || endCol < 0 || endCol >= board[0].size()) {
        return false;
    }

    // 检查目标位置是否为空或为己方棋子（允许吃掉己方棋子）


    // 计算移动矢量
    int dx = endCol - startCol;
    int dy = endRow - startRow;

    // 检查是否为相邻格
    if (abs(dx) > 1 || abs(dy) > 1) {
        return false;
    }
    // 根据当前玩家的合法移动方向验证
    if (currentPlayer == 1) { // 绿方
        if (!((dx == 1 && dy == 0) ||       // 向右
              (dx == 0 && dy == 1) ||       // 向下
              (dx == 1 && dy == 1))) {      // 向右下
            return false;
        }
    } else if (currentPlayer == 2) { // 蓝方
        if (!((dx == -1 && dy == 0) ||      // 向左
              (dx == 0 && dy == -1) ||      // 向上
              (dx == -1 && dy == -1))) {    // 向左上
            return false;
        }
    }
    return true;
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////

static double RED_VALUE[5][5] = { {0,1,1,1,1},{1,2,2,2,2.5},{1,2,4,4,5},{1,2,4,8,10},{1,2.5,5,10,100} };
static double BLUE_VALUE[5][5] = { {100,10,5,2.5,1} ,{10,8,4,2,1},{5,4,4,2,1},{2.5,2,2,2,1},{1,1,1,1,0} };





void Loc::Set(int x, int y)
{
    Loc::x = x;
    Loc::y = y;
}
void GameEngine::initiboard(int arr[5][5])
{
    RedState[0] = 6;
    BlueState[0] = 6;
    for (int i = 1; i <= 6; i++)
    {
        RedState[i] =1;
        BlueState[i] =1;
    }

    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++)
            board2[i][j] = arr[i][j];
}

Loc GameEngine::GetPiece(int piece)
{
    Loc loc;
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++)
            if (piece == board2[i][j])
            {
                loc.Set(i, j);
                break;
            }
    return loc;
}

bool GameEngine::IsAlive(int piece)
{
    if (piece > 0)
        return RedState[piece];
    else
        return BlueState[-piece];
}

int GameEngine::GetPieceFaction(int	piece)
{
    if (piece > 0)
        return 1;              //红方为1
    else if (piece < 0)
        return -1;			   //蓝方为-1
    else
        return 0;
}

bool GameEngine::GetPieceLegality(Loc ploc)
{
    if (ploc.x >= 0 && ploc.x < 5 && ploc.y >= 0 && ploc.y < 5)
        return true;
    return false;
}

int GameEngine::GetLargerPiece(int piece)
{
    if (piece > 0)
    {
        for (int i = piece + 1; i <= 6; i++)
            if (IsAlive(i))
                return i;
    }
    else if (piece < 0)
    {
        for (int i = piece - 1; i >= -6; i--)
            if (IsAlive(i))
                return i;
    }
    return 0;
}

int GameEngine::GetSmallerPiece(int piece)
{
    if (piece > 0)
    {
        for (int i = piece - 1; i > 0; i--)
            if (IsAlive(i))
                return i;
    }
    else if (piece < 0)
    {
        for (int i = piece + 1; i < 0; i++)
            if (IsAlive(i))
                return i;
    }
    return 0;
}

bool GameEngine::Is_Waning_Zone(Loc loc)
{
    int f = GetPieceFaction(board2[loc.x][loc.y]);
    if ((f * loc.x >= 2 * f + 1) && (f * loc.y >= 2 * f + 1))				//禁区公式
        return true;
    else
        return false;
}

int GameEngine::GetAllMoves(MovePiece* Moves, int piece)
{
    int MoveNum = 0;
    int Direction[3][2] = { { 1, 0 },{ 1, 1 },{ 0, 1 } };				//三个走子方向
    int f = GetPieceFaction(piece);										//向量(棋子阵营)
    Loc nloc;															//移动后坐标
    Loc ploc;															//棋子坐标
    if (IsAlive(piece))
    {
        ploc = GetPiece(piece);

        /////////////////////////////////////////////////////////////
        if (Is_Waning_Zone(ploc))					     ////
        {											     ////
            nloc.Set(2 + 2 * f, 2 + 2 * f);			     ////
            Moves[0] = { nloc,piece };					 ////禁区定式
            return 1;									 ////
        }												 ////
        /////////////////////////////////////////////////////////////
        for (int i = 0; i < 3; i++)
        {
            nloc.Set(ploc.x + f * Direction[i][0], ploc.y + f * Direction[i][1]);
            if (GetPieceLegality(nloc))
            {
                Moves[MoveNum] = { nloc,piece };
                MoveNum++;
            }
        }
    }
    else
    {
        int L = GetLargerPiece(piece);
        int S = GetSmallerPiece(piece);
        if (L != 0)
        {

            ploc = GetPiece(L);
            /////////////////////////////////////////////////////////////
            if (Is_Waning_Zone(ploc))					 ////
            {											 ////
                nloc.Set(2 + 2 * f, 2 + 2 * f);		     ////
                Moves[0] = { nloc,L };				     ////禁区定式
                return 1;								 ////
            }											 ////
            /////////////////////////////////////////////////////////////
            for (int i = 0; i < 3; i++)
            {
                nloc.Set(ploc.x + f * Direction[i][0], ploc.y + f * Direction[i][1]);
                if (GetPieceLegality(nloc))
                {
                    Moves[MoveNum] = { nloc,L };
                    MoveNum++;
                }
            }
        }
        if (S != 0)
        {
            ploc = GetPiece(S);
            /////////////////////////////////////////////////////////////
            if (Is_Waning_Zone(ploc))					 ////
            {											 ////
                nloc.Set(2 + 2 * f, 2 + 2 * f);		     ////
                Moves[0] = { nloc,S };					 ////禁区定式
                return 1;								 ////
            }											 ////
            /////////////////////////////////////////////////////////////
            for (int i = 0; i < 3; i++)
            {
                nloc.Set(ploc.x + f * Direction[i][0], ploc.y + f * Direction[i][1]);
                if (GetPieceLegality(nloc))
                {
                    Moves[MoveNum] = { nloc,S };
                    MoveNum++;
                }
            }
        }
    }
    return MoveNum;
}

void GameEngine::Move(Loc nloc, int piece)
{
    Loc oloc = GetPiece(piece);
    board[nloc.x][nloc.y]=board[oloc.x][oloc.y];
    board[oloc.x][oloc.y]=0;

    int f = board2[nloc.x][nloc.y];
    if (f > 0)
    {
        RedState[0]=RedState[0]-1;
        RedState[f]=0;
    }
    if (f < 0)
    {
        BlueState[0]=BlueState[0]-1;
        BlueState[-f]=0;
    }
    board2[oloc.x][oloc.y] = 0;
    board2[nloc.x][nloc.y] = piece;
    pieceNumbers[oloc.x][oloc.y]=0;
    pieceNumbers[nloc.x][nloc.y] = piece;
}

int GameEngine::Winner()
{
    if (BlueState[0] == 0 || board2[4][4] > 0)
        return 1;				//红胜
    else if (RedState[0] == 0 || board2[0][0] < 0)
        return -1;				//蓝胜
    else
        return 0;               //未分出胜负
}

double GameEngine::GameState()											//进攻值：威胁值=1:0.17
{
    float Red_w[7] = { 0 }, Blue_w[7] = { 0 };
    double Red_Value = 0, Blue_Value = 0;
    ////////////////////////////////////////////////////////////////////////////////////////////////
    //计算棋子移动概率（结果×6）
    for (int i = 1; i <= 6; i++)
    {
        if (RedState[i] == 0)
            continue;
        Red_w[i]++;
        for (int j = i - 1; RedState[j] == 0 && j >= 1; j--)
            Red_w[i]++;
        for (int j = i + 1; RedState[j] == 0 && j <= 6; j++)
            Red_w[i]++;
    }
    for (int i = 1; i <= 6; i++)
    {
        if (BlueState[i] == 0)
            continue;
        Blue_w[i]--;
        for (int j = i - 1; BlueState[j] == 0 && j >= 1; j--)
            Blue_w[i]--;
        for (int j = i + 1; BlueState[j] == 0 && j <= 6; j++)
            Blue_w[i]--;
    }
    ///////////////////////////////////////////////////////////////////////////////////////////////
    //计算进攻值
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++)
        {
            if (board2[i][j] > 0)
                Red_Value += Red_w[board2[i][j]] * RED_VALUE[i][j];
            else if (board2[i][j] < 0)
                Blue_Value += Blue_w[-board2[i][j]] * BLUE_VALUE[i][j];
            //cout << Blue_w[-board[i][j]] << BLUE_VALUE[i][j] << Blue_Value << endl;
        }
    //cout << Red_Value << endl << Blue_Value << endl;
    //////////////////////////////////////////////////////////////////////////////////////////////
    //计算威胁值
    Loc loc, point_temp;
    double max, value_temp;
    int f;                        //阵营
    int Direction[3][2] = { { 1, 0 },{ 1, 1 },{ 0, 1 } };
    for (int i = 0; i < 5; i++)
        for (int j = 0; j < 5; j++)
        {
            max = 0;
            loc.Set(i, j);
            f = GetPieceFaction(GetPiece(loc));
            if (f > 0)             //红子
            {
                for (int i = 0; i < 3; i++)
                {
                    point_temp.Set(loc.x + f * Direction[i][0], loc.y + f * Direction[i][1]);
                    if (GetPiece(point_temp) < 0)
                    {
                        value_temp = Blue_w[-GetPiece(point_temp)] * BLUE_VALUE[point_temp.x][point_temp.y];
                        max = (max < value_temp) ? max : value_temp;
                    }
                }
                Red_Value -= (0.17 * max);
            }
            if (f < 0)				   //蓝子
            {
                for (int i = 0; i < 3; i++)
                {
                    point_temp.Set(loc.x + f * Direction[i][0], loc.y + f * Direction[i][1]);
                    if (GetPiece(point_temp) > 0)
                    {
                        value_temp = Red_w[GetPiece(point_temp)] * RED_VALUE[point_temp.x][point_temp.y];
                        max = (max > value_temp) ? max : value_temp;
                    }
                }
                Blue_Value -= (0.17 * max);
            }
        }
    return (Red_Value + Blue_Value);
}

int GameEngine::GetPiece(Loc loc)
{
    if (GetPieceLegality(loc))
        return board2[loc.x][loc.y];
    return 0;
}

void RandMove(GameEngine& CB, int piece)
{
    MovePiece move[6];
    int dice = rand() % CB.GetAllMoves(move, piece);
    CB.Move(move[dice].loc, move[dice].piece);
}

int GetMCWinner(GameEngine& CB, int NextPlayer, int algorithm)
{
    GameEngine NCB = CB;
    int player = NextPlayer;
    int win;
    if (algorithm == 0)
    {
        while (1)
        {
            win = NCB.Winner();
            if (win != 0)
                return win;
            player *= -1;
            RandMove(NCB, player * RandDice());
        }
    }
    else
    {
        while (1)
        {
            win = NCB.Winner();
            if (win != 0)
                return win;
            player *= -1;
            Rand_Best_Move(NCB, player * RandDice());
        }
    }
}

double GetMCEvalution(GameEngine& CB, int NextPlayer, int times, int algorithm)
{
    GameEngine NCB = CB;
    int Eva = 0;															 //定义初始估值函数为0
    for (int i = 0; i < times; i++)
        if (GetMCWinner(NCB, NextPlayer, algorithm) == -NextPlayer)           //NextPlayer输
            Eva++;
    double Result = (double)Eva / (double)times;
    return Result;
}

New_And_Old_Loc MonteCarloMove(GameEngine& CB, int piece, int algorithm)
{
    int f = CB.GetPieceFaction(piece);
    double BestVal = -1;
    int BestMove = 0;
    MovePiece Moves[6];
    int MoveNum = CB.GetAllMoves(Moves, piece);
    for (int i = 0; i < MoveNum; i++)
    {
        GameEngine NCB = CB;
        NCB.Move(Moves[i].loc, Moves[i].piece);
        double val = GetMCEvalution(NCB, -f, MC_CONSTANT, algorithm);
        if (BestVal < val)
        {
            BestVal = val;
            BestMove = i;
        }
    }
    //Move_Recording temp;
    //temp.Set(CB.GetPiece(Moves[BestMove].piece), Moves[BestMove].loc, CB.GetPiece(Moves[BestMove].loc));
    //Recording.push(temp);
    New_And_Old_Loc loc;
    loc.nloc.Set(Moves[BestMove].loc.x,Moves[BestMove].loc.y);
    Loc oldloc;
    oldloc=CB.GetPiece(Moves[BestMove].piece);
    loc.oloc.Set(oldloc.x,oldloc.y);

    CB.Move(Moves[BestMove].loc, Moves[BestMove].piece);
    return loc;
}

///////////////////////////////////////////////////////////////////
void Rand_Best_Move(GameEngine& CB, int piece)
{
    QQueue<MovePiece> Q;
    MovePiece move[6];
    int Move_Num = CB.GetAllMoves(move, piece);
    double Best_Value = -100;
    int faction = CB.GetPieceFaction(piece);
    for (int i = 0; i < Move_Num; i++)
    {
        GameEngine NCB = CB;
        NCB.Move(move[i].loc, move[i].piece);
        if (Best_Value < faction * NCB.GameState())
        {
            Best_Value = faction * NCB.GameState();
            while (!Q.empty())
                Q.dequeue();
        }
        if (Best_Value == faction * NCB.GameState())
            Q.enqueue(move[i]);
    }
    int dice = rand() % Q.size();
    for (int i = 0; i < dice; i++)
        Q.dequeue();
    //cout << "false";
    CB.Move(Q.front().loc, Q.front().piece);
}



























