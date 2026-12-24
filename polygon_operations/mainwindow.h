#pragma once

#include <QMainWindow>

class PolygonCanvas;

class MainWindow : public QMainWindow
{
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);

private:
    PolygonCanvas* canvas_ = nullptr;
};
