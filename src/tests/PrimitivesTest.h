#pragma once

#include "../DrawingTest.h"
#include <QtMath>

// Ordered grid of stroked shapes (no fill) -- clean comparison of
// stroke rendering throughput. GPU batches draw calls far more
// efficiently than CPU rasterization.

class PrimitivesTest : public DrawingTest {
public:
    QString name() const override { return QStringLiteral("Primitives"); }
    QString description() const override {
        return QStringLiteral("Grid-organized stroked shapes: lines, rects, ellipses");
    }

    void paint(QPainter *p, const QSize &sz, const DrawParams &dp,
               qint64 /*elapsedMs*/) override
    {
        p->setRenderHint(QPainter::Antialiasing, dp.antialiasing);

        const int n = dp.objectCount;
        const int cols = qMax(1, static_cast<int>(qSqrt(n * sz.width() / (qreal)sz.height())));
        const int rows = (n + cols - 1) / cols;
        const qreal cellW = sz.width() / (qreal)cols;
        const qreal cellH = sz.height() / (qreal)rows;
        const qreal pad = 0.08;

        p->setBrush(Qt::NoBrush);

        for (int i = 0; i < n; ++i) {
            const int col = i % cols;
            const int row = i / cols;
            const qreal cx = (col + 0.5) * cellW;
            const qreal cy = (row + 0.5) * cellH;
            const qreal r = qMin(cellW, cellH) * (0.42 * dp.complexity);
            const qreal rr = r * (1.0 - pad);

            // Color cycles through a structured hue
            const qreal hue = fmod(i * 0.03 + 0.0, 1.0);
            const QColor c = QColor::fromHsvF(hue, 0.7, 0.9);

            QPen pen(c, 1.2);
            p->setPen(pen);

            switch (i % 4) {
            case 0:
                // Cross-hair
                p->drawLine(QPointF(cx - rr, cy), QPointF(cx + rr, cy));
                p->drawLine(QPointF(cx, cy - rr), QPointF(cx, cy + rr));
                break;
            case 1:
                p->drawRect(QRectF(cx - rr, cy - rr * 0.7, rr * 2, rr * 1.4));
                break;
            case 2:
                p->drawEllipse(QPointF(cx, cy), rr, rr * 0.7);
                break;
            case 3:
                // Diamond
                {
                    QPainterPath path;
                    path.moveTo(cx, cy - rr);
                    path.lineTo(cx + rr, cy);
                    path.lineTo(cx, cy + rr);
                    path.lineTo(cx - rr, cy);
                    path.closeSubpath();
                    p->drawPath(path);
                }
                break;
            }
        }
    }
};
