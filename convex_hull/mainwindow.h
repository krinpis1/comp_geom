#pragma once

#include <QMainWindow>

class Canvas;
class QTabWidget;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

private:
    Canvas* singleCanvas_ = nullptr;
    Canvas* operationsCanvas_ = nullptr;
};
