#include "mainwindow.h"

#include "bigint.h"

#include <QGridLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>

#include <cmath>
#include <stdexcept>
#include <string>
#include <vector>

namespace {

struct ParsedDecimal
{
    BigInt scaledValue;
    std::size_t fractionalDigits = 0;
};

QLineEdit *createCoordinateField(const QString &value = QString())
{
    auto *field = new QLineEdit(value);
    field->setMinimumWidth(180);
    field->setMaxLength(10000);
    field->setPlaceholderText("integer or decimal");
    return field;
}

ParsedDecimal parseDecimal(const QString &input)
{
    const std::string text = input.trimmed().toStdString();
    if (text.empty()) {
        throw std::invalid_argument("empty coordinate");
    }

    std::string digits;
    digits.reserve(text.size());

    std::size_t fractionalDigits = 0;
    bool separatorSeen = false;
    bool digitSeen = false;

    for (std::size_t i = 0; i < text.size(); ++i) {
        const char ch = text[i];

        if ((ch == '+' || ch == '-') && i == 0) {
            digits.push_back(ch);
            continue;
        }

        if (ch == '.' || ch == ',') {
            if (separatorSeen) {
                throw std::invalid_argument("multiple decimal separators");
            }
            separatorSeen = true;
            continue;
        }

        if (ch < '0' || ch > '9') {
            throw std::invalid_argument("invalid character in coordinate");
        }

        digitSeen = true;
        digits.push_back(ch);
        if (separatorSeen) {
            ++fractionalDigits;
        }
    }

    if (!digitSeen) {
        throw std::invalid_argument("coordinate contains no digits");
    }

    // BigInt accepts a sign followed by digits; the decimal separator is
    // removed, so the value is represented exactly as an integer coefficient.
    return {BigInt(digits), fractionalDigits};
}

QString doubleOrientationText(double determinant)
{
    if (determinant > 0.0) {
        return QStringLiteral("counterclockwise");
    }
    if (determinant < 0.0) {
        return QStringLiteral("clockwise");
    }
    return QStringLiteral("collinear");
}

bool readDouble(const QLineEdit *field, double &value)
{
    QString text = field->text().trimmed();
    text.replace(',', '.');

    bool ok = false;
    value = text.toDouble(&ok);
    return ok && std::isfinite(value);
}

QString exactDeterminantText(const BigInt &determinant,
                             std::size_t coordinateScale)
{
    if (coordinateScale == 0 || determinant.sign() == 0) {
        return QString::fromStdString(determinant.toString());
    }

    const std::size_t determinantScale = 2 * coordinateScale;
    return QStringLiteral("%1 × 10^(-%2)")
        .arg(QString::fromStdString(determinant.toString()),
             QString::number(static_cast<qulonglong>(determinantScale)));
}

} // namespace

MainWindow::MainWindow(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle(QStringLiteral("Orientation Predicate"));
    setMinimumWidth(820);

    // A compact example: exact determinant is -10^16, while double rounds
    // Px to Bx and incorrectly reports the points as collinear.
    const QString n = QStringLiteral("10000000000000000");
    const QString n1 = QStringLiteral("10000000000000001");

    ax_ = createCoordinateField("0");
    ay_ = createCoordinateField("0");
    bx_ = createCoordinateField(n);
    by_ = createCoordinateField(n);
    px_ = createCoordinateField(n1);
    py_ = createCoordinateField(n);

    auto *grid = new QGridLayout;
    grid->setHorizontalSpacing(10);
    grid->setVerticalSpacing(8);

    const auto addPointRow = [grid](int row, const QString &name,
                                    QLineEdit *x, QLineEdit *y) {
        auto *pointLabel = new QLabel(name);
        auto *xLabel = new QLabel(QStringLiteral("x"));
        auto *yLabel = new QLabel(QStringLiteral("y"));
        grid->addWidget(pointLabel, row, 0);
        grid->addWidget(xLabel, row, 1);
        grid->addWidget(x, row, 2);
        grid->addWidget(yLabel, row, 3);
        grid->addWidget(y, row, 4);
    };

    addPointRow(0, QStringLiteral("A"), ax_, ay_);
    addPointRow(1, QStringLiteral("B"), bx_, by_);
    addPointRow(2, QStringLiteral("P"), px_, py_);

    auto *calculateButton = new QPushButton(QStringLiteral("Calculate"));
    calculateButton->setMinimumHeight(34);
    connect(calculateButton, &QPushButton::clicked,
            this, &MainWindow::calculate);

    exactResult_ = new QLabel;
    exactResult_->setWordWrap(true);
    doubleResult_ = new QLabel;
    doubleResult_->setWordWrap(true);

    auto *layout = new QVBoxLayout(this);
    layout->addLayout(grid);
    layout->addWidget(calculateButton);
    layout->addSpacing(8);
    layout->addWidget(exactResult_);
    layout->addWidget(doubleResult_);
    layout->addStretch();

    // Show the double-precision counterexample immediately on startup.
    calculate();
}

QString MainWindow::orientationText(int sign)
{
    if (sign > 0) {
        return QStringLiteral("counterclockwise (left turn)");
    }
    if (sign < 0) {
        return QStringLiteral("clockwise (right turn)");
    }
    return QStringLiteral("collinear");
}

void MainWindow::calculate()
{
    try {
        const std::vector<ParsedDecimal> values = {
            parseDecimal(ax_->text()), parseDecimal(ay_->text()),
            parseDecimal(bx_->text()), parseDecimal(by_->text()),
            parseDecimal(px_->text()), parseDecimal(py_->text())
        };

        std::size_t commonScale = 0;
        for (const ParsedDecimal &value : values) {
            if (value.fractionalDigits > commonScale) {
                commonScale = value.fractionalDigits;
            }
        }

        // Convert every coordinate to an integer with the same decimal scale.
        // The determinant is then exact and its sign is unchanged.
        std::vector<BigInt> coordinates;
        coordinates.reserve(values.size());
        for (const ParsedDecimal &value : values) {
            coordinates.push_back(
                value.scaledValue.multiplyByPowerOfTen(
                    commonScale - value.fractionalDigits));
        }

        const BigInt &ax = coordinates[0];
        const BigInt &ay = coordinates[1];
        const BigInt &bx = coordinates[2];
        const BigInt &by = coordinates[3];
        const BigInt &px = coordinates[4];
        const BigInt &py = coordinates[5];

        // Exact orientation determinant:
        // (Bx - Ax) * (Py - Ay) - (By - Ay) * (Px - Ax).
        const BigInt determinant = (bx - ax) * (py - ay)
                                   - (by - ay) * (px - ax);

        exactResult_->setText(
            QStringLiteral("Exact: %1; determinant = %2")
                .arg(orientationText(determinant.sign()),
                     exactDeterminantText(determinant, commonScale)));

        double dax = 0.0;
        double day = 0.0;
        double dbx = 0.0;
        double dby = 0.0;
        double dpx = 0.0;
        double dpy = 0.0;

        if (!(readDouble(ax_, dax) && readDouble(ay_, day)
              && readDouble(bx_, dbx) && readDouble(by_, dby)
              && readDouble(px_, dpx) && readDouble(py_, dpy))) {
            doubleResult_->setText(
                QStringLiteral("double: unavailable (outside its numeric range)"));
            return;
        }

        const double doubleDeterminant = (dbx - dax) * (dpy - day)
                                         - (dby - day) * (dpx - dax);
        if (!std::isfinite(doubleDeterminant)) {
            doubleResult_->setText(
                QStringLiteral("double: overflow; exact result above is valid"));
            return;
        }

        const int doubleSign = (doubleDeterminant > 0.0)
                                   ? 1
                                   : ((doubleDeterminant < 0.0) ? -1 : 0);
        const bool sameSign = doubleSign == determinant.sign();
        const QString comparison = sameSign
                                       ? QStringLiteral("same orientation")
                                       : QStringLiteral("WRONG orientation");

        doubleResult_->setText(
            QStringLiteral("double: %1; determinant ≈ %2 — %3")
                .arg(doubleOrientationText(doubleDeterminant),
                     QString::number(doubleDeterminant, 'g', 17),
                     comparison));
    } catch (const std::exception &) {
        exactResult_->setText(
            QStringLiteral("Invalid input: use signed integers or finite decimals, e.g. -12 or 3.14."));
        doubleResult_->clear();
    }
}
