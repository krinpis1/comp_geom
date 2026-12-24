#include "mainwindow.h"
#include "canvas.h"

#include <QTabWidget>
#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent)
{
    auto* tabs = new QTabWidget(this);

    auto* hullPage = new QWidget;
    auto* hullLayout = new QVBoxLayout(hullPage);
    hullLayout->setContentsMargins(8, 8, 8, 8);
    singleCanvas_ = new Canvas(Canvas::Mode::SingleHull);
    auto* hullButton = new QPushButton(QStringLiteral("convex hull"));
    hullLayout->addWidget(singleCanvas_, 1);
    hullLayout->addWidget(hullButton);
    connect(hullButton, &QPushButton::clicked, singleCanvas_, &Canvas::buildSingleHull);
    tabs->addTab(hullPage, QStringLiteral("convex hull"));

    auto* operationsPage = new QWidget;
    auto* operationsLayout = new QVBoxLayout(operationsPage);
    operationsLayout->setContentsMargins(8, 8, 8, 8);
    operationsCanvas_ = new Canvas(Canvas::Mode::Operations);
    auto* buttonsLayout = new QHBoxLayout;
    const QStringList buttonNames = {
        QStringLiteral("convex hull for figure A"),
        QStringLiteral("A ∩ B"),
        QStringLiteral("A ∪ B"),
        QStringLiteral("A \\ B")
    };
    for (int i = 0; i < buttonNames.size(); ++i) {
        auto* button = new QPushButton(buttonNames[i]);
        buttonsLayout->addWidget(button);
        if (i == 0) {
            connect(button, &QPushButton::clicked, operationsCanvas_, &Canvas::buildHullA);
        } else {
            connect(button, &QPushButton::clicked, this, [this, i] {
                operationsCanvas_->applyOperation(i - 1);
            });
        }
    }
    operationsLayout->addWidget(operationsCanvas_, 1);
    operationsLayout->addLayout(buttonsLayout);
    tabs->addTab(operationsPage, QStringLiteral("operations"));

    auto* pointTestPage = new QWidget;
    auto* pointTestLayout = new QVBoxLayout(pointTestPage);
    pointTestLayout->setContentsMargins(8, 8, 8, 8);
    auto* pointTestCanvas = new Canvas(Canvas::Mode::PointTest);
    auto* pointTestButton = new QPushButton(QStringLiteral("convex hull"));
    pointTestLayout->addWidget(pointTestCanvas, 1);
    pointTestLayout->addWidget(pointTestButton);
    connect(pointTestButton, &QPushButton::clicked,
            pointTestCanvas, &Canvas::buildPointTestHull);
    tabs->addTab(pointTestPage, QStringLiteral("point test"));

    setCentralWidget(tabs);
    setWindowTitle(QStringLiteral("Convex Hull"));
    resize(1000, 700);
}
