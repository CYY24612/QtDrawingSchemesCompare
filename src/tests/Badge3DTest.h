#pragma once

#include "../DrawingTest.h"
#include <QtMath>

// 3D Metallic Rotating Badge / Emblem
// ====================================
// objectCount controls COMPLEXITY:
//   objects  < 1000  → simple badge, 6-point star, few details
//   objects ~ 5000  → medium badge, 12-point star
//   objects > 20000 → intricate badge, 32-point star, many rings
//
// This test is heavy on gradients + paths — a workload where the CPU
// raster engine's analytic AA often outperforms GL tessellation.
// It's an *honest* data point: not everything is faster on GPU.

class Badge3DTest : public DrawingTest {
public:
    QString name() const override { return QStringLiteral("3D Badge"); }
    QString description() const override {
        return QStringLiteral("Metallic emblem: gradients + paths (CPU-advantage workload)");
    }

    void paint(QPainter *p, const QSize &sz, const DrawParams &dp,
               qint64 elapsedMs) override
    {
        p->setRenderHint(QPainter::Antialiasing, dp.antialiasing);
        p->setRenderHint(QPainter::SmoothPixmapTransform, true);

        const qreal cx = sz.width() / 2.0;
        const qreal cy = sz.height() / 2.0;
        const qreal R = qMin(cx, cy) * 0.44;

        // objectCount → complexity
        const int level = qBound(1, dp.objectCount / 1000, 40);
        const int starPoints = 4 + level;          // 5..44 points
        const int numRings = qBound(0, level / 3, 8);

        const qreal seconds = elapsedMs / 1000.0;
        const qreal angle = seconds * 40.0;

        // ---- Drop shadow (drawn once) ----
        QRadialGradient shadowGrad(cx + R * 0.06, cy + R * 0.08, R, cx + R * 0.05, cy + R * 0.07);
        shadowGrad.setColorAt(0.0, QColor(0, 0, 0, 100));
        shadowGrad.setColorAt(1.0, QColor(0, 0, 0, 0));
        p->setPen(Qt::NoPen);
        p->setBrush(shadowGrad);
        p->drawEllipse(QRectF(cx - R - 5, cy - R - 5, (R + 5) * 2, (R + 5) * 2));

        // ---- Main badge ----
        p->save();
        p->translate(cx, cy);
        p->rotate(angle);
        drawBadge(p, R, starPoints, numRings);
        p->restore();
    }

private:
    void drawBadge(QPainter *p, qreal R, int starPoints, int numRings) const {
        const QRectF outerRect(-R, -R, R * 2, R * 2);

        // ---- Layer 1: Outer rim (conical gradient = metallic) ----
        {
            QConicalGradient rim(0, 0, 0);
            rim.setColorAt(0.00, QColor(200, 180, 100));
            rim.setColorAt(0.15, QColor(255, 240, 180));
            rim.setColorAt(0.30, QColor(140, 120, 60));
            rim.setColorAt(0.45, QColor(255, 230, 160));
            rim.setColorAt(0.55, QColor(255, 250, 210));
            rim.setColorAt(0.70, QColor(160, 130, 70));
            rim.setColorAt(0.85, QColor(255, 235, 170));
            rim.setColorAt(1.00, QColor(200, 180, 100));
            p->setPen(QPen(QColor(80, 60, 20), 1.5));
            p->setBrush(rim);
            p->drawEllipse(outerRect);
        }

        // ---- Extra decorative rings (scales with objectCount) ----
        for (int ring = 0; ring < numRings; ++ring) {
            const qreal r = R * (0.78 - ring * 0.08);
            const qreal w = 1.0 + ring * 0.3;
            const QColor rc = QColor::fromHsvF(fmod(ring * 0.1, 1.0), 0.3, 0.7);
            p->setPen(QPen(rc, w));
            p->setBrush(Qt::NoBrush);
            p->drawEllipse(QPointF(0, 0), r, r);
        }

        // ---- Layer 2: Inner dark band ----
        const qreal inner1 = R * 0.80;
        {
            QRadialGradient innerGrad(0, 0, inner1);
            innerGrad.setColorAt(0.6, QColor(30, 25, 15));
            innerGrad.setColorAt(0.88, QColor(60, 45, 25));
            innerGrad.setColorAt(1.0, QColor(200, 180, 120));
            p->setPen(QPen(QColor(60, 40, 15), 1.0));
            p->setBrush(innerGrad);
            p->drawEllipse(QPointF(0, 0), inner1, inner1);
        }

        // ---- Layer 3: Star gear ----
        const qreal starOuter = inner1 * 0.86;
        const qreal starInner = inner1 * 0.40;
        {
            QPainterPath star;
            for (int i = 0; i < starPoints * 2; ++i) {
                const qreal a = M_PI / 2.0 + M_PI * i / starPoints;
                const qreal r = (i % 2 == 0) ? starOuter : starInner;
                const qreal sx = qCos(a) * r;
                const qreal sy = -qSin(a) * r;
                if (i == 0) star.moveTo(sx, sy);
                else        star.lineTo(sx, sy);
            }
            star.closeSubpath();

            QConicalGradient starGrad(0, 0, 45);
            starGrad.setColorAt(0.00, QColor(255, 230, 140));
            starGrad.setColorAt(0.25, QColor(200, 160, 60));
            starGrad.setColorAt(0.50, QColor(255, 245, 200));
            starGrad.setColorAt(0.75, QColor(180, 140, 50));
            starGrad.setColorAt(1.00, QColor(255, 230, 140));
            p->setPen(QPen(QColor(100, 70, 20), 0.8));
            p->setBrush(starGrad);
            p->drawPath(star);
        }

        // ---- Layer 4: Center boss ----
        const qreal bossR = inner1 * 0.20;
        {
            QRadialGradient bossGrad(-bossR * 0.25, -bossR * 0.3, bossR);
            bossGrad.setColorAt(0.0, QColor(255, 255, 240));
            bossGrad.setColorAt(0.3, QColor(240, 200, 120));
            bossGrad.setColorAt(0.7, QColor(160, 120, 50));
            bossGrad.setColorAt(1.0, QColor(80, 50, 15));
            p->setPen(QPen(QColor(100, 70, 20), 0.8));
            p->setBrush(bossGrad);
            p->drawEllipse(QPointF(0, 0), bossR, bossR);
        }

        // ---- Layer 5: Specular highlight arc ----
        {
            const qreal ho = R * 0.90;
            const qreal hi = R * 0.70;
            QPainterPath hl;
            hl.moveTo(-hi, -hi * 0.4);
            hl.arcTo(QRectF(-ho, -ho, ho * 2, ho * 2), 90, 120);
            hl.arcTo(QRectF(-hi, -hi, hi * 2, hi * 2), 90 + 120, -120);
            hl.closeSubpath();
            QLinearGradient hlGrad(-R * 0.7, -R * 0.7, R * 0.3, R * 0.3);
            hlGrad.setColorAt(0.0, QColor(255, 255, 255, 150));
            hlGrad.setColorAt(0.4, QColor(255, 255, 255, 50));
            hlGrad.setColorAt(1.0, QColor(255, 255, 255, 0));
            p->setPen(Qt::NoPen);
            p->setBrush(hlGrad);
            p->drawPath(hl);
        }
    }
};
