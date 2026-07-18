#pragma once

#include <QPainter>
#include <QString>

// Lightweight utility: draws FPS, paint-time and engine name in the
// top-right corner of any canvas. Called from CanvasImpl::paintEvent.
struct StatsOverlay {
    double fps = 0.0;
    qint64 frameCount = 0;
    qint64 paintTimeUs = 0;      // microseconds spent in last paintEvent
    QString engineName;

    void paint(QPainter *p, const QSize &sz) {
        p->save();
        p->setRenderHint(QPainter::Antialiasing, true);

        // Semi-transparent backdrop
        const int boxW = 210;
        const int boxH = 68;
        const int margin = 8;
        const QRect box(sz.width() - boxW - margin, margin, boxW, boxH);
        p->setPen(Qt::NoPen);
        p->setBrush(QColor(0, 0, 0, 160));
        p->drawRoundedRect(box, 6, 6);

        // Engine name
        QFont font(QStringLiteral("Consolas"), 10);
        p->setFont(font);
        p->setPen(QColor(180, 180, 255));
        p->drawText(box.adjusted(8, 4, 0, 0), Qt::AlignLeft,
                    QStringLiteral("Engine: %1").arg(engineName));

        // FPS (large, color-coded)
        QFont fpsFont(QStringLiteral("Consolas"), 13, QFont::Bold);
        p->setFont(fpsFont);
        const QColor fpsColor =
            (fps >= 120.0) ? QColor(100, 255, 100) :
            (fps >= 50.0)  ? QColor(255, 255, 100) :
                             QColor(255, 100, 100);
        p->setPen(fpsColor);
        p->drawText(box.adjusted(100, 4, 0, 0), Qt::AlignLeft,
                    QStringLiteral("%1 FPS").arg(fps, 0, 'f', 1));

        // Frame count
        QFont cntFont(QStringLiteral("Consolas"), 8);
        p->setFont(cntFont);
        p->setPen(QColor(140, 140, 140));
        p->drawText(box.adjusted(8, 24, 0, 0), Qt::AlignLeft,
                    QStringLiteral("frame #%1").arg(frameCount));

        // Paint time (key metric!)
        p->setFont(cntFont);
        if (paintTimeUs < 1000) {
            p->setPen(QColor(100, 255, 100));
            p->drawText(box.adjusted(8, 42, 0, 0), Qt::AlignLeft,
                        QStringLiteral("paint: %1 us").arg(paintTimeUs));
        } else if (paintTimeUs < 10000) {
            p->setPen(QColor(255, 255, 100));
            p->drawText(box.adjusted(8, 42, 0, 0), Qt::AlignLeft,
                        QStringLiteral("paint: %1 ms").arg(paintTimeUs / 1000.0, 0, 'f', 2));
        } else {
            p->setPen(QColor(255, 100, 100));
            p->drawText(box.adjusted(8, 42, 0, 0), Qt::AlignLeft,
                        QStringLiteral("paint: %1 ms").arg(paintTimeUs / 1000.0, 0, 'f', 1));
        }

        p->restore();
    }
};
