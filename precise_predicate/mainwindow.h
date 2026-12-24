#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>

class QLineEdit;
class QLabel;

class MainWindow : public QWidget
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void calculate();

private:
    QLineEdit *ax_ = nullptr;
    QLineEdit *ay_ = nullptr;
    QLineEdit *bx_ = nullptr;
    QLineEdit *by_ = nullptr;
    QLineEdit *px_ = nullptr;
    QLineEdit *py_ = nullptr;

    QLabel *exactResult_ = nullptr;
    QLabel *doubleResult_ = nullptr;

    static QString orientationText(int sign);
};

#endif // MAINWINDOW_H
