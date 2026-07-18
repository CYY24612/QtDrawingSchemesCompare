#pragma once

#include "../DrawingTest.h"
#include <QtMath>

// Organized text columns -- typography stress test.
// Both engines close; this shows where GPU provides no real advantage,
// a useful data point for honest comparison.

class TextTest : public DrawingTest {
public:
    QString name() const override { return QStringLiteral("Text"); }
    QString description() const override {
        return QStringLiteral("Columns of formatted text (glyph-cache dominated)");
    }

    void paint(QPainter *p, const QSize &sz, const DrawParams &dp,
               qint64 /*elapsedMs*/) override
    {
        p->setRenderHint(QPainter::Antialiasing, dp.antialiasing);

        const int n = dp.objectCount;
        const int cols = qMax(1, static_cast<int>(qSqrt(n / 20.0)));
        const int perCol = (n + cols - 1) / cols;
        const qreal colW = sz.width() / (qreal)cols;
        const qreal lineH = qMin(16.0, sz.height() / (qreal)qMax(1, perCol + 1));
        const qreal top = lineH;

        QFont font(QStringLiteral("Consolas"), qMax(7, static_cast<int>(lineH * 0.65)));
        p->setFont(font);

        for (int i = 0; i < n; ++i) {
            const int col = i / perCol;
            const int row = i % perCol;
            const qreal x = col * colW + 4;
            const qreal y = top + row * lineH;

            const qreal hue = fmod(col * 0.15, 1.0);
            const int lightness = 130 + (row % 3) * 40;
            const QColor c = QColor::fromHsvF(hue, 0.3, lightness / 255.0);

            p->setPen(c);
            p->drawText(QPointF(x, y),
                        QStringLiteral("Qt5 %1").arg(i, 5, 10, QChar('0')));
        }
    }
};
