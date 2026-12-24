#include "mainwindow.h"
#include "polygon_canvas.h"

#include <QHBoxLayout>
#include <QPushButton>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent)
{
    auto* central = new QWidget(this);
    auto* layout = new QVBoxLayout(central);
    layout->setContentsMargins(8, 8, 8, 8);
    layout->setSpacing(6);

    canvas_ = new PolygonCanvas(central);

    auto* buttons = new QHBoxLayout;
    buttons->setSpacing(6);

    auto* closeContourButton = new QPushButton(QStringLiteral("close contour"), central);
    auto* secondFigureButton = new QPushButton(QStringLiteral("second figure"), central);
    auto* intersectionButton = new QPushButton(QStringLiteral("A ∩ B"), central);
    auto* unionButton = new QPushButton(QStringLiteral("A ∪ B"), central);
    auto* differenceButton = new QPushButton(QStringLiteral("A \\ B"), central);

    buttons->addWidget(closeContourButton);
    buttons->addWidget(secondFigureButton);
    buttons->addStretch(1);
    buttons->addWidget(intersectionButton);
    buttons->addWidget(unionButton);
    buttons->addWidget(differenceButton);

    connect(closeContourButton, &QPushButton::clicked,
            canvas_, &PolygonCanvas::closeCurrentContour);
    connect(secondFigureButton, &QPushButton::clicked,
            canvas_, &PolygonCanvas::startSecondFigure);
    connect(intersectionButton, &QPushButton::clicked,
            this, [this] { canvas_->applyOperation(0); });
    connect(unionButton, &QPushButton::clicked,
            this, [this] { canvas_->applyOperation(1); });
    connect(differenceButton, &QPushButton::clicked,
            this, [this] { canvas_->applyOperation(2); });

    layout->addWidget(canvas_, 1);
    layout->addLayout(buttons);

    setCentralWidget(central);
    setWindowTitle(QStringLiteral("Polygon Operations"));
    resize(1000, 700);
}
