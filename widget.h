#ifndef WIDGET_H
#define WIDGET_H

#include"gameengine.h"
#include"diceinputdialog.h"
#include <QWidget>
#include <QProcess>
#include <QPushButton>

QT_BEGIN_NAMESPACE
namespace Ui {
class Widget;
}
QT_END_NAMESPACE



class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

private slots:
    void handleButtonClick(int row, int col);  //按钮点击处理
    void resetBoard();

    void startGame();

    void makeAIMove();

    void executeAIMove(int a);

private:
    Ui::Widget *ui;
    GameEngine gameEngine;                  // 游戏逻辑管理类
    QPushButton* gridButtons[5][5];         // 棋盘按钮

    std::pair<int,int> selectedPiece;      //记录选中的棋子
    bool pieceSelected;                     //标记是否有棋子被选中
    int selectedRow = -1; // 当前选中棋子的行
    int selectedCol = -1; // 当前选中棋子的列

    void createBoard();  // 声明 createBoard 函数
};


#endif // WIDGET_H
