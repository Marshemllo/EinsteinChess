#include "widget.h"
#include "./ui_widget.h"
#include<QGridLayout>
#include<QButtonGroup>
#include<QMessageBox>
#include<QRadioButton>
#include<QLabel>

Widget::Widget(QWidget *parent)
    : QWidget(parent),pieceSelected(false)
    , ui(new Ui::Widget)
{
    ui->setupUi(this);

    createBoard();  // 调用函数来创建棋盘
}

Widget::~Widget()
{
    delete ui;
}

enum class GameMode{
    PVP,
    PVE
};

 GameMode gameMode;  //当前游戏模式


 enum class AISide
 {
     Green,
     Blue
 };

 AISide currentAISide = AISide::Green;  // 默认为没有AI

 void Widget::executeAIMove(int player) {
     // 弹出骰子输入对话框
     DiceInputDialog dialog(this);
     if (dialog.exec() == QDialog::Accepted) { // 用户点击确定
         int diceNumber = dialog.getDiceNumber();

         New_And_Old_Loc noloc;
         noloc=MonteCarloMove(gameEngine, player*diceNumber,1);

         // 更新目标位置 UI
         gridButtons[noloc.nloc.x][noloc.nloc.y]->setText(gridButtons[noloc.oloc.x][noloc.oloc.y]->text());
         gridButtons[noloc.nloc.x][noloc.nloc.y]->setStyleSheet(
             gameEngine.getCurrentPlayer() == 1 ? "background-color: lightgreen; color: black;"
                                                : "background-color: lightblue; color: black;"
             );

         // 恢复原位置 UI（清空）
         gridButtons[noloc.oloc.x][noloc.oloc.y]->setText("");
         gridButtons[noloc.oloc.x][noloc.oloc.y]->setStyleSheet("background-color: white; color: black;");

         // 检查是否胜利
         if (gameEngine.Winner()!=0) {
             pieceSelected = false;
             selectedRow = -1; // 重置选中状态
             selectedCol = -1;
             QMessageBox::information(this, "游戏结束", QString("玩家 %1 获胜！").arg(gameEngine.getCurrentPlayer()));
             gameEngine.reset();
             return;
         }

         // 切换玩家
         gameEngine.switchPlayer();

     } else {
         QMessageBox::warning(this, "提示", "AI 的行动被取消！");
     }
 }





void Widget::handleButtonClick(int row, int col)
{
    int currentPlayer = gameEngine.getCurrentPlayer();


    if(gameMode == GameMode::PVP)
    {
        if(gameEngine.gamePhase==0 && !gameEngine.isLock())//放置棋子
        {
            // 如果玩家点击空白按钮，在放置阶段允许放置棋子
            if(gameEngine.getCell(row,col)!=0) //此处已有棋子
            {
                QMessageBox::warning(this, "无效操作", "此处已有棋子！");
                return;
            }
            if (gameEngine.placePiece(row, col, currentPlayer)) //位置合法，放置棋子
            {
                gameEngine.pieceNumbers[row][col]=(currentPlayer==1)? gameEngine.currentNumber : -gameEngine.currentNumber;//记录数字
                // 更新 UI
                gridButtons[row][col]->setText(QString::number(gameEngine.currentNumber));
                gridButtons[row][col]->setStyleSheet(
                    currentPlayer == 1 ? "background-color: lightgreen; color: black;"
                                       : "background-color: lightblue; color: black;"
                    );

                gameEngine.currentNumber++;
                // 切换回合
                if(gameEngine.currentNumber > 6 && currentPlayer==1)
                {
                    gameEngine.currentNumber=1;
                    gameEngine.switchPlayer();
                }

                // 检查是否已进入移动阶段
                if (gameEngine.currentNumber > 6 && currentPlayer==2) {
                    gameEngine.gamePhase=1;
                    gameEngine.setFirstPlayer2(gameEngine.getFirstPlayer());
                    gameEngine.gamelock();//游戏被锁定禁止任何操作
                    QMessageBox::information(this, "阶段切换", "点击开始游戏移动棋子");
                    return; // 放置阶段结束
                }
            }
            else //位置不合法
            {
                QMessageBox::warning(this, "无效操作", "该位置无法放置棋子！");
            }
        }
        if(gameEngine.gamePhase==1 && !gameEngine.isLock())//棋子移动
        {
            if (pieceSelected) //已经选择了棋子，更新棋盘
            {
                // 尝试移动棋子

                // 再次点击取消选中
                if (selectedRow == row && selectedCol == col) {
                    gridButtons[selectedRow][selectedCol]->setText(gridButtons[selectedRow][selectedCol]->text());
                    gridButtons[selectedRow][selectedCol]->setStyleSheet(
                        gameEngine.getCurrentPlayer() == 1 ? "background-color: lightgreen; color: black;"
                                                           : "background-color: lightblue; color: black;"
                        );


                    pieceSelected = false;
                    selectedRow = -1; // 重置选中状态
                    selectedCol = -1;
                    return;
                }


                if (gameEngine.movePiece(selectedRow, selectedCol, row, col)) {
                    //更新棋盘状态
                    gameEngine.changeboard(selectedRow,selectedCol,row,col);
                    // 更新目标位置 UI
                    gridButtons[row][col]->setText(gridButtons[selectedRow][selectedCol]->text());
                    gridButtons[row][col]->setStyleSheet(
                        gameEngine.getCurrentPlayer() == 1 ? "background-color: lightgreen; color: black;"
                                                           : "background-color: lightblue; color: black;"
                        );

                    // 恢复原位置 UI（清空）
                    gridButtons[selectedRow][selectedCol]->setText("");
                    gridButtons[selectedRow][selectedCol]->setStyleSheet("background-color: white; color: black;");

                    // 检查是否胜利
                    if (gameEngine.checkVictory(row, col, gameEngine.getCurrentPlayer())) {
                        pieceSelected = false;
                        selectedRow = -1; // 重置选中状态
                        selectedCol = -1;
                        QMessageBox::information(this, "游戏结束", QString("玩家 %1 获胜！").arg(gameEngine.getCurrentPlayer()));
                        gameEngine.reset();
                        return;
                    }

                    // 切换玩家
                    gameEngine.switchPlayer();
                    pieceSelected = false;
                    selectedRow = -1; // 重置选中状态
                    selectedCol = -1;
                } else {
                    QMessageBox::warning(this, "无效移动", "此步不符合规则！");
                }
            }
            else //还没选棋子
            {
                if (gameEngine.getCell(row, col) == gameEngine.getCurrentPlayer()) {

                    // 设置新选中棋子的高亮
                    pieceSelected = true;
                    selectedRow = row;
                    selectedCol = col;
                    gridButtons[row][col]->setStyleSheet("background-color: yellow; color: black;"); // 高亮
                } else {
                    QMessageBox::warning(this, "无效选择", "请选择自己的棋子！");
                }
            }
        }
    }
    else if(gameMode == GameMode::PVE)
    {
        if(gameEngine.gamePhase==0 && !gameEngine.isLock())//放置棋子
        {
            // 如果玩家点击空白按钮，在放置阶段允许放置棋子
            if(gameEngine.getCell(row,col)!=0) //此处已有棋子
            {
                QMessageBox::warning(this, "无效操作", "此处已有棋子！");
                return;
            }
            if (gameEngine.placePiece(row, col, currentPlayer)) //位置合法，放置棋子
            {
                if(currentPlayer==1)//绿色方
                {
                    gameEngine.pieceNumbers[row][col]=gameEngine.currentNumber;
                }
                else
                {
                    gameEngine.pieceNumbers[row][col]=gameEngine.currentNumber*-1;
                }
                // 更新 UI
                gridButtons[row][col]->setText(QString::number(gameEngine.currentNumber));
                gridButtons[row][col]->setStyleSheet(
                    currentPlayer == 1 ? "background-color: lightgreen; color: black;"
                                       : "background-color: lightblue; color: black;"
                    );
                gameEngine.currentNumber++;

                // 切换回合
                if(gameEngine.currentNumber > 6 && currentPlayer==1)
                {
                    gameEngine.currentNumber=1;
                    gameEngine.switchPlayer();
                }

                // 检查是否已进入移动阶段
                if (gameEngine.currentNumber > 6 && currentPlayer==2) {
                    gameEngine.gamePhase=1;
                    gameEngine.setFirstPlayer2(gameEngine.getFirstPlayer());
                    gameEngine.gamelock();//游戏被锁定禁止任何操作
                    gameEngine.initiboard(gameEngine.pieceNumbers);
                    QMessageBox::information(this, "阶段切换", "点击开始游戏移动棋子");
                    return; // 放置阶段结束
                }
            }
            else //位置不合法
            {
                QMessageBox::warning(this, "无效操作", "该位置无法放置棋子！");
            }
        }
        if(gameEngine.gamePhase==1 && !gameEngine.isLock())//棋子移动
        {
            //gameEngine.GameState();
            if(currentAISide==AISide::Green && currentPlayer==1)//如果绿方为ai
            {
                executeAIMove(1);
                //return;
            }
            else if(currentAISide==AISide::Blue && currentPlayer==2)//如果蓝方为ai
            {
                executeAIMove(-1);
                //return;
            }
            else
            {
                if (pieceSelected) //已经选择了棋子，更新棋盘
                {
                    // 尝试移动棋子

                    // 再次点击取消选中
                    if (selectedRow == row && selectedCol == col) {
                        gridButtons[selectedRow][selectedCol]->setText(gridButtons[selectedRow][selectedCol]->text());
                        gridButtons[selectedRow][selectedCol]->setStyleSheet(
                            gameEngine.getCurrentPlayer() == 1 ? "background-color: lightgreen; color: black;"
                                                               : "background-color: lightblue; color: black;"
                            );


                        pieceSelected = false;
                        selectedRow = -1; // 重置选中状态
                        selectedCol = -1;
                        return;
                    }
                    if (gameEngine.movePiece(selectedRow, selectedCol, row, col)) {
                        //更新棋盘状态
                        Loc loc;
                        loc.Set(row,col);
                        gameEngine.Move(loc,gameEngine.pieceNumbers[selectedRow][selectedCol]);

                        //gameEngine.changeboard(selectedRow,selectedCol,row,col);
                        // 更新目标位置 UI
                        gridButtons[row][col]->setText(gridButtons[selectedRow][selectedCol]->text());
                        gridButtons[row][col]->setStyleSheet(
                            gameEngine.getCurrentPlayer() == 1 ? "background-color: lightgreen; color: black;"
                                                               : "background-color: lightblue; color: black;"
                            );

                        // 恢复原位置 UI（清空）
                        gridButtons[selectedRow][selectedCol]->setText("");
                        gridButtons[selectedRow][selectedCol]->setStyleSheet("background-color: white; color: black;");

                        // 检查是否胜利
                        if (gameEngine.Winner()!=0) {
                            pieceSelected = false;
                            selectedRow = -1; // 重置选中状态
                            selectedCol = -1;
                            QMessageBox::information(this, "游戏结束", QString("玩家 %1 获胜！").arg(gameEngine.getCurrentPlayer()));
                            gameEngine.reset();
                            return;
                        }

                        // 切换玩家
                        gameEngine.switchPlayer();
                        pieceSelected = false;
                        selectedRow = -1; // 重置选中状态
                        selectedCol = -1;
                    } else {
                        QMessageBox::warning(this, "无效移动", "此步不符合规则！");
                    }
                }
                else //还没选棋子
                {
                    if(gameEngine.getCell(row, col)==0)
                    {
                         QMessageBox::warning(this, "无效选择", "棋子状态为0");
                    }

                    else if (gameEngine.getCell(row, col) == gameEngine.getCurrentPlayer()) {

                        // 设置新选中棋子的高亮
                        pieceSelected = true;
                        selectedRow = row;
                        selectedCol = col;
                        gridButtons[row][col]->setStyleSheet("background-color: yellow; color: black;"); // 高亮
                    } else {
                        QMessageBox::warning(this, "无效选择", "请选择自己的棋子！test");
                    }
                }
            }
        }
    }
}



void Widget::resetBoard() {
    // 重置棋盘按钮状态
    for (int row = 0; row < 5; ++row) {
        for (int col = 0; col < 5; ++col) {
            gameEngine.pieceNumbers[row][col]=0;

            gridButtons[row][col]->setText(""); // 清空文本
            gridButtons[row][col]->setStyleSheet(
                "background-color: lightblue; color: black;"
                "border-radius: 10px;"
                "font-size: 14px;"
                "QPushButton:pressed {background-color: blue; color: white;}"
                );
        }
    }

    // 重置游戏引擎
    gameEngine.reset(); // 调用游戏引擎中的重置方法



    QMessageBox::information(this, "重置完成", "棋盘已重置，游戏重新开始！");
}



void Widget::createBoard() {
    // 修改窗口标题
    setWindowTitle("成理23级钟国进--爱因斯坦棋");

    // 棋盘布局
    QGridLayout *gridLayout = new QGridLayout;
    gridLayout->setSpacing(30);
    gridLayout->setContentsMargins(15, 15, 15, 15);

    // 创建棋盘按钮
    for (int row = 0; row < 5; ++row) {
        for (int col = 0; col < 5; ++col) {
            QPushButton *button = new QPushButton("", this);
            button->setFixedSize(60, 60);
            button->setStyleSheet(
                "background-color: lightblue; color: black;"
                "border-radius: 10px;"
                "font-size: 14px;"
                "QPushButton:pressed {background-color: blue; color: white;}"
                );
            gridLayout->addWidget(button, row, col);
            gridButtons[row][col] = button;

            // 连接按钮点击信号
            connect(button, &QPushButton::clicked, this, [this, row, col]() {
                handleButtonClick(row, col);
            });
        }
    }

    // 创建右侧布局
    QVBoxLayout *rightLayout = new QVBoxLayout;

    // 模式选择
    QLabel *modeLabel = new QLabel("选择游戏模式：", this);
    QRadioButton *pvpButton = new QRadioButton("PVP", this);
    QRadioButton *pveButton = new QRadioButton("PVE", this);
    QButtonGroup *modeGroup = new QButtonGroup(this);
    modeGroup->addButton(pvpButton);
    modeGroup->addButton(pveButton);
    pvpButton->setChecked(true);
    gameMode = GameMode::PVP;

    rightLayout->addWidget(modeLabel);
    rightLayout->addWidget(pvpButton);
    rightLayout->addWidget(pveButton);

    // AI 选择控件（默认隐藏）
    QLabel *aiSelectionLabel = new QLabel("选择AI方：", this);
    QRadioButton *greenAiButton = new QRadioButton("绿方AI", this);
    QRadioButton *blueAiButton = new QRadioButton("蓝方AI", this);
    QButtonGroup *aiGroup = new QButtonGroup(this);
    aiGroup->addButton(greenAiButton);
    aiGroup->addButton(blueAiButton);
    aiSelectionLabel->hide();
    greenAiButton->hide();
    blueAiButton->hide();
    greenAiButton->setChecked(true); // 默认选择绿方AI

    rightLayout->addWidget(aiSelectionLabel);
    rightLayout->addWidget(greenAiButton);
    rightLayout->addWidget(blueAiButton);

    // 连接模式选择事件
    connect(pvpButton, &QRadioButton::toggled, this, [=](bool checked) {
        if (checked) {
            gameMode = GameMode::PVP;
            aiSelectionLabel->hide();
            greenAiButton->hide();
            blueAiButton->hide();
            QMessageBox::information(this, "模式切换", "已切换到 PVP 模式");
        }
    });

    connect(pveButton, &QRadioButton::toggled, this, [=](bool checked) {
        if (checked) {
            gameMode = GameMode::PVE;
            aiSelectionLabel->show();
            greenAiButton->show();
            blueAiButton->show();
            QMessageBox::information(this, "模式切换", "已切换到 PVE 模式");
        }
    });

    connect(greenAiButton, &QRadioButton::toggled, this, [=](bool checked) {
        if (checked) {
            currentAISide = AISide::Green;
            qDebug() << "AI选择为：绿方";
        }
    });
    connect(blueAiButton, &QRadioButton::toggled, this, [=](bool checked) {
        if (checked) {
            currentAISide = AISide::Blue;
            qDebug() << "AI选择为：蓝方";
        }
    });

    // 先手选择
    QLabel *selectFirstPlayerLabel = new QLabel("选择先手方：", this);
    QRadioButton *greenFirstButton = new QRadioButton("绿方先手", this);
    QRadioButton *blueFirstButton = new QRadioButton("蓝方先手", this);
    QButtonGroup *firstPlayerGroup = new QButtonGroup(this);
    firstPlayerGroup->addButton(greenFirstButton);
    firstPlayerGroup->addButton(blueFirstButton);
    greenFirstButton->setChecked(true);

    connect(greenFirstButton, &QRadioButton::toggled, this, [=](bool checked) {
        if (checked && !gameEngine.isLock()) {
            gameEngine.setFirstPlayer(1);
        }
    });
    connect(blueFirstButton, &QRadioButton::toggled, this, [=](bool checked) {
        if (checked && !gameEngine.isLock()) {
            gameEngine.setFirstPlayer(2);
        }
    });

    rightLayout->addWidget(selectFirstPlayerLabel);
    rightLayout->addWidget(greenFirstButton);
    rightLayout->addWidget(blueFirstButton);

    // 开始游戏按钮
    QPushButton *startGameButton = new QPushButton("开始游戏", this);
    startGameButton->setFixedSize(100, 40);
    rightLayout->addWidget(startGameButton, 0, Qt::AlignHCenter);
    connect(startGameButton, &QPushButton::clicked, this, &Widget::startGame);

    // 重置按钮
    QPushButton *resetButton = new QPushButton("重置棋盘", this);
    resetButton->setFixedSize(100, 40);
    rightLayout->addWidget(resetButton, 0, Qt::AlignHCenter);
    connect(resetButton, &QPushButton::clicked, this, &Widget::resetBoard);

    // 添加随机数显示标签
    QLabel *randomNumberLabel = new QLabel("随机数：-", this);
    randomNumberLabel->setAlignment(Qt::AlignCenter);
    rightLayout->addWidget(randomNumberLabel);

    // 添加随机数按钮
    QPushButton *randomButton = new QPushButton("生成随机数", this);
    randomButton->setFixedSize(100, 40);
    rightLayout->addWidget(randomButton, 0, Qt::AlignHCenter);
    connect(randomButton, &QPushButton::clicked, this, [this, randomNumberLabel]() {
        int randomNumber = QRandomGenerator::global()->bounded(1, 7); // 随机生成 1 到 6 的整数
        randomNumberLabel->setText(QString("随机数：%1").arg(randomNumber));
    });

    rightLayout->addStretch();

    // 主布局
    QHBoxLayout *mainLayout = new QHBoxLayout;
    mainLayout->addLayout(gridLayout);
    mainLayout->addLayout(rightLayout);
    setLayout(mainLayout);
}





void Widget::startGame()
{

    //如果棋子还没放完
    if(gameEngine.gamePhase==0)
    {
        QMessageBox::information(this, "开始游戏", "棋子未放置成功！");
        return;
    }

    if (!gameEngine.isLock()) {
        return; // 如果游戏已经解锁
    }

    gameEngine.unlock();       //解锁
    gameEngine.gamePhase=1;      //进入移动棋子的状态


    // 这里可以添加额外的逻辑，比如初始化棋子的位置或重置状态
    QMessageBox::information(this, "游戏开始",
    QString("游戏开始！%1先手").arg(gameEngine.getFirstPlayer() == 1 ? "绿方" : "蓝方"));
}

void Widget::makeAIMove() {


}



