#pragma once

#include "../DrawingTest.h"
#include <QtMath>

// Animated interference / ripple pattern -- clean, hypnotic, ordered.
// GPU excels at full-frame repaint bandwidth for smooth animation.

class AnimationTest : public DrawingTest {
public:
    QString name() const override { return QStringLiteral("Animation"); }
    QString description() const override {
        return QStringLiteral("Animated ripple / interference wave pattern");
    }

    void paint(QPainter *p, const QSize &sz, const DrawParams &dp,
               qint64 elapsedMs) override
    {
        p->setRenderHint(QPainter::Antialiasing, dp.antialiasing);

        const int n = dp.objectCount;
        const qreal w = sz.width();
        const qreal h = sz.height();
        const qreal cx = w / 2.0;
        const qreal cy = h / 2.0;
        const qreal maxR = qMin(w, h) * 0.48;

        const qreal seconds = elapsedMs / 1000.0;
        const int cols = qMax(1, static_cast<int>(qSqrt(n * w / h)));
        const int rows = (n + cols - 1) / cols;
        const qreal cellW = w / cols;
        const qreal cellH = h / rows;

        for (int i = 0; i < n; ++i) {
            const int col = i % cols;
            const int row = i / cols;
            const qreal gx = (col + 0.5) * cellW;
            const qreal gy = (row + 0.5) * cellH;
            const qreal dx = gx - cx;
            const qreal dy = gy - cy;
            const qreal dist = qSqrt(dx * dx + dy * dy);

            // Ripple: radius oscillates based on distance + time
            const qreal wave = qSin(dist * 0.02 - seconds * 3.0 + i * 0.1);
            const qreal radius = qMax(2.0, 8.0 + wave * 6.0 * dp.complexity);

            const qreal hue = fmod(dist * 0.006 + seconds * 0.1, 1.0);
            const QColor c = QColor::fromHsvF(hue, 0.5, 0.95, 180);

            p->setPen(Qt::NoPen);
            p->setBrush(c);
            p->drawEllipse(QPointF(gx, gy), radius, radius);
        }
    }
};
