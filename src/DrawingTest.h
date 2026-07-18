#pragma once

#include <QPainter>
#include <QSize>
#include <QString>

struct DrawParams {
    int objectCount = 1000;
    qreal complexity = 1.0;
    bool antialiasing = true;
};

class DrawingTest {
public:
    virtual ~DrawingTest() = default;

    virtual QString name() const = 0;
    virtual QString description() const = 0;

    virtual void paint(QPainter *painter,
                       const QSize &canvasSize,
                       const DrawParams &params,
                       qint64 elapsedMs) = 0;
};
