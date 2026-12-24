#include "mainwindow.h"
#include "drawwidget.h"

#include <QHBoxLayout>
#include <QPushButton>
#include <QSize>
#include <QStyle>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setWindowTitle(QStringLiteral("Пересечение двух отрезков"));
    resize(1000, 720);
    setMinimumSize(700, 540);

    auto *centralWidget = new QWidget(this);
    auto *mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(10, 10, 10, 10);
    mainLayout->setSpacing(8);

    auto *buttonLayout = new QHBoxLayout;

    // Кнопки без надписей: назначение доступно через подсказки и accessibility name.
    calculateButton = new QPushButton(centralWidget);
    calculateButton->setIcon(style()->standardIcon(QStyle::SP_DialogApplyButton));
    calculateButton->setIconSize(QSize(20, 20));
    calculateButton->setFixedSize(42, 38);
    calculateButton->setToolTip(QStringLiteral("Показать пересечение"));
    calculateButton->setAccessibleName(QStringLiteral("Показать пересечение"));
    calculateButton->setEnabled(false);

    clearButton = new QPushButton(centralWidget);
    clearButton->setIcon(style()->standardIcon(QStyle::SP_DialogResetButton));
    clearButton->setIconSize(QSize(20, 20));
    clearButton->setFixedSize(42, 38);
    clearButton->setToolTip(QStringLiteral("Сбросить точки"));
    clearButton->setAccessibleName(QStringLiteral("Сбросить точки"));
    clearButton->setEnabled(false);

    buttonLayout->addWidget(calculateButton);
    buttonLayout->addWidget(clearButton);
    buttonLayout->addStretch();

    drawWidget = new DrawWidget(centralWidget);

    mainLayout->addLayout(buttonLayout);
    mainLayout->addWidget(drawWidget, 1);
    setCentralWidget(centralWidget);

    connect(calculateButton, &QPushButton::clicked,
            drawWidget, &DrawWidget::calculateIntersection);
    connect(clearButton, &QPushButton::clicked,
            drawWidget, &DrawWidget::clearPoints);
    connect(drawWidget, &DrawWidget::stateChanged,
            this, &MainWindow::updateControls);

    updateControls();
}

void MainWindow::updateControls()
{
    calculateButton->setEnabled(drawWidget->hasAllPoints());
    clearButton->setEnabled(drawWidget->pointCount() > 0);
}
