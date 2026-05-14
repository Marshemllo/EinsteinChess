#include "diceinputdialog.h"


DiceInputDialog::DiceInputDialog(QWidget *parent)
    : QDialog(parent), diceNumber(1)
{
    setWindowTitle("输入骰子数");

    // 创建布局
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // 添加提示标签
    QLabel *label = new QLabel("请输入骰子数 (1~6):", this);
    mainLayout->addWidget(label);

    // 输入框
    inputField = new QLineEdit(this);
    inputField->setValidator(new QIntValidator(1, 6, this)); // 限制输入范围
    inputField->setPlaceholderText("默认值为 1");
    mainLayout->addWidget(inputField);

    // 随机数按钮
    randomButton = new QPushButton("随机生成", this);
    mainLayout->addWidget(randomButton);

    // 按钮布局
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    okButton = new QPushButton("确定", this);
    cancelButton = new QPushButton("取消", this);
    buttonLayout->addWidget(okButton);
    buttonLayout->addWidget(cancelButton);
    mainLayout->addLayout(buttonLayout);

    // 连接信号与槽
    connect(randomButton, &QPushButton::clicked, this, &DiceInputDialog::generateRandomNumber);
    connect(okButton, &QPushButton::clicked, this, [this]() {
        diceNumber = inputField->text().toInt(); // 获取输入值
        accept(); // 关闭对话框并返回成功状态
    });
    connect(cancelButton, &QPushButton::clicked, this, &DiceInputDialog::reject);
}

void DiceInputDialog::generateRandomNumber()
{
    int randomNum = QRandomGenerator::global()->bounded(1, 7); // 生成 1~6 的随机数
    inputField->setText(QString::number(randomNum)); // 显示到输入框
}

int DiceInputDialog::getDiceNumber() const
{
    return diceNumber;
}
