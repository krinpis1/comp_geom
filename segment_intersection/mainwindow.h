#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class DrawWidget;
class QPushButton;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void updateControls();

private:
    DrawWidget *drawWidget = nullptr;
    QPushButton *calculateButton = nullptr;
    QPushButton *clearButton = nullptr;
};

#endif // MAINWINDOW_H
