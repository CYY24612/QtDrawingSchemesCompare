#pragma once

#include "../DrawingTest.h"
#include <QtMath>

// Mosaic / Pixel Grid — pure fill-rate benchmark
// ===============================================
// Draws a dense grid of tiny colored rectangles covering the entire
// canvas. No paths, no gradients, no transforms — just solid fills.
//
// THIS is where GPU dominates:
//   - GPU: massive parallel pixel fill, each rect = a few GPU primitives
//   - CPU: must iterate and fill every pixel row-by-row
//
// objectCount = total number of cells in the mosaic.
// At 100k+, CPU raster chokes while GPU barely notices.

class MosaicTest : public DrawingTest {
public:
    QString name() const override { return QStringLiteral("Mosaic"); }
    QString description() const override {
        return QStringLiteral("Dense colored grid: pure fill-rate stress (GPU wins big)");
    }

    void paint(QPainter *p, const QSize &sz, const DrawParams &dp,
               qint64 elapsedMs) override
    {
        // No antialiasing needed — these are axis-aligned rects.
        // AA would add overhead without visual benefit here.
        p->setRenderHint(QPainter::Antialiasing, false);

        const int total = dp.objectCount;
        const qreal w = sz.width();
        const qreal h = sz.height();

        // Arrange cells in a grid that matches canvas aspect ratio
        const int cols = qMax(1, static_cast<int>(qSqrt(total * w / h)));
        const int rows = qMax(1, (total + cols - 1) / cols);
        const qreal cellW = w / cols;
        const qreal cellH = h / rows;

        // Animate hue over time for a nice visual
        const qreal seconds = elapsedMs / 1000.0;
        const qreal hueShift = fmod(seconds * 0.02, 1.0);

        p->setPen(Qt::NoPen);

        int idx = 0;
        for (int row = 0; row < rows && idx < total; ++row) {
            const qreal y = row * cellH;
            // Slightly oversized to avoid gaps from float rounding
            const qreal drawH = cellH + 0.5;
            for (int col = 0; col < cols && idx < total; ++col, ++idx) {
                const qreal x = col * cellW;
                const qreal drawW = cellW + 0.5;

                // Hue varies by position + time
                const qreal hue = fmod((col * 0.7 + row * 0.3) / 60.0 + hueShift, 1.0);
                const qreal val = 0.4 + 0.6 * fmod((col * 0.13 + row * 0.17), 1.0);

                p->setBrush(QColor::fromHsvF(hue, 0.8, val));
                p->drawRect(QRectF(x, y, drawW, drawH));
            }
        }
    }
};
