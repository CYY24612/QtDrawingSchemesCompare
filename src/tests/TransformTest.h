#pragma once

#include "../DrawingTest.h"
#include <QtMath>

// Concentric geometric "gear" rings -- each ring has N teeth rotated
// at a different speed. Heavy matrix math, GPU wins big.

class TransformTest : public DrawingTest {
public:
    QString name() const override { return QStringLiteral("Transforms"); }
    QString description() const override {
        return QStringLiteral("Concentric rotating gear rings: heavy on save/restore/rotate");
    }

    void paint(QPainter *p, const QSize &sz, const DrawParams &dp,
               qint64 elapsedMs) override
    {
        p->setRenderHint(QPainter::Antialiasing, dp.antialiasing);

        const int n = dp.objectCount;
        const qreal cx = sz.width() / 2.0;
        const qreal cy = sz.height() / 2.0;
        const qreal maxR = qMin(cx, cy);

        p->setPen(Qt::NoPen);

        const qreal seconds = elapsedMs / 1000.0;

        for (int i = 0; i < n; ++i) {
            const qreal t = i / (qreal)n; // 0..1
            const qreal ringR = maxR * (0.05 + t * 0.9);

            // Each ring rotates at a different speed & direction
            const int dir = (i % 2 == 0) ? 1 : -1;
            const qreal speed = (60.0 + i * 15.0) * dir;
            const qreal angle = seconds * speed * 0.01 * dp.complexity;

            // Number of teeth on this ring
            const int teeth = 6 + i * 2;
            const qreal toothLen = ringR * 0.25;

            const qreal hue = fmod(t * 0.8 + seconds * 0.03, 1.0);
            const QColor fill = QColor::fromHsvF(hue, 0.7, 0.8, 200);
            const QColor stroke = QColor::fromHsvF(hue, 0.9, 0.95, 220);

            p->save();
            p->translate(cx, cy);
            p->rotate(angle);

            // Draw teeth around the ring
            for (int k = 0; k < teeth; ++k) {
                const qreal ta = 2.0 * M_PI * k / teeth;
                const qreal bx = qCos(ta) * ringR;
                const qreal by = qSin(ta) * ringR;
                const qreal tx = qCos(ta) * (ringR + toothLen);
                const qreal ty = qSin(ta) * (ringR + toothLen);

                // Draw a small rect rotated to point outward
                p->save();
                p->translate(bx, by);
                p->rotate(ta * 180.0 / M_PI);
                p->setBrush(fill);
                p->setPen(QPen(stroke, 0.5));
                p->drawRoundedRect(QRectF(-3, 0, 6, toothLen), 2, 2);
                p->restore();
            }

            p->restore();
        }
    }
};
