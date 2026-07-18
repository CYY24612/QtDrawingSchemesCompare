#pragma once

#include "../DrawingTest.h"
#include <QtMath>

// Radial flower / mandala made of cubic Bezier petals.
// GPU wins on tessellating complex paths into triangles.

class PathTest : public DrawingTest {
public:
    QString name() const override { return QStringLiteral("Bezier Paths"); }
    QString description() const override {
        return QStringLiteral("Radial mandala: cubic bezier petals around center");
    }

    void paint(QPainter *p, const QSize &sz, const DrawParams &dp,
               qint64 /*elapsedMs*/) override
    {
        p->setRenderHint(QPainter::Antialiasing, dp.antialiasing);

        const int petals = dp.objectCount;
        const qreal cx = sz.width() / 2.0;
        const qreal cy = sz.height() / 2.0;
        const qreal maxR = qMin(cx, cy) * 0.85;

        for (int i = 0; i < petals; ++i) {
            const qreal angle = 2.0 * M_PI * i / petals;
            const qreal cosA = qCos(angle);
            const qreal sinA = qSin(angle);

            // Each petal is a bezier from center outward, with
            // control points offset to create a curved teardrop shape
            const qreal innerR = maxR * 0.08;
            const qreal midR   = maxR * 0.55;
            const qreal outerR = maxR * (0.85 + 0.10 * dp.complexity);

            // Perpendicular direction for control-point bulge
            const qreal bulge = maxR * 0.18 * (1.0 + 0.3 * dp.complexity);
            const int sign = (i % 2 == 0) ? 1 : -1;
            const qreal bx = -sinA * bulge * sign;
            const qreal by =  cosA * bulge * sign;

            const QPointF p0(cx + cosA * innerR, cy + sinA * innerR);
            const QPointF c1(cx + cosA * midR   + bx, cy + sinA * midR   + by);
            const QPointF c2(cx + cosA * midR   - bx, cy + sinA * midR   - by);
            const QPointF p1(cx + cosA * outerR,       cy + sinA * outerR);

            QPainterPath path;
            path.moveTo(p0);
            path.cubicTo(c1, c2, p1);

            const qreal hue = fmod(angle / (2.0 * M_PI) + 0.6, 1.0);
            const QColor c = QColor::fromHsvF(hue, 0.75, 0.9, 180);

            QPen pen(c, 1.0 + dp.complexity * 0.5);
            p->setPen(pen);
            p->setBrush(Qt::NoBrush);
            p->drawPath(path);
        }
    }
};
