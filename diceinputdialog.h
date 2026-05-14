#ifndef DICEINPUTDIALOG_H
#define DICEINPUTDIALOG_H

#include <QDialog>
#include <QPushButton>
#include <QLineEdit>
#include <QVBoxLayout>
#include <QLabel>
#include <QHBoxLayout>
#include <QRandomGenerator>
#include <QIntValidator>

class DiceInputDialog : public QDialog
{
    Q_OBJECT

public:
    explicit DiceInputDialog(QWidget *parent = nullptr);
    int getDiceNumber() const;

private slots:
    void generateRandomNumber();

private:
    QLineEdit *inputField;
    QPushButton *randomButton;
    QPushButton *okButton;
    QPushButton *cancelButton;
    int diceNumber;
};

#endif // DICEINPUTDIALOG_H



