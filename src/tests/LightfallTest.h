#pragma once

#include "../DrawingTest.h"
#include <QtMath>

class LightfallTest : public DrawingTest {
public:
    QString name() const override {
        return QStringLiteral("Lightfall");
    }

    QString description() const override {
        return QStringLiteral("光团由无数发光点组成，从上向下缓慢移动");
    }

    void paint(QPainter *p, const QSize &sz, const DrawParams &dp,
        qint64 elapsedMs) override
    {
        p->setRenderHint(QPainter::Antialiasing, dp.antialiasing);
        p->setPen(Qt::NoPen);

        const int n = dp.objectCount;
        const qreal w = sz.width();
        const qreal h = sz.height();
        const qreal maxR = qMin(w, h) * 0.15;

        const qreal cycleMs = 6000.0;
        const qreal t = fmod(elapsedMs / cycleMs, 1.0);

        auto ease = [](qreal x) {
            return x < 0.5 ? 2 * x * x : 1 - qPow(-2 * x + 2, 2) / 2;
        };
        const qreal et = ease(t);

        const qreal centerX = w * 0.5;
        const qreal centerY = -maxR + et * (h + 2 * maxR);

        constexpr qreal GOLDEN = 2.399963;

        for (int i = 0; i < n; ++i) {
            qreal t_norm = i / (qreal)n;
            qreal r = maxR * qSqrt(t_norm);
            qreal angle = i * GOLDEN;

            qreal dx = r * qCos(angle);
            qreal dy = r * qSin(angle);

            qreal radius = 2.5 * (1.0 - r / maxR) + 0.8;
            radius *= dp.complexity;

            qreal distRatio = r / maxR;
            int alpha = qBound(0,
            (int)(255 * (1.0 - distRatio) * (1.0 - distRatio) * 0.75),
            255);

            qreal hue = 0.10 - distRatio * 0.04;
            QColor c = QColor::fromHsvF(hue, 0.6, 1.0);
            c.setAlpha(alpha);

            p->setBrush(c);
            p->drawEllipse(QPointF(centerX + dx, centerY + dy), radius, radius);
        }
    }
};