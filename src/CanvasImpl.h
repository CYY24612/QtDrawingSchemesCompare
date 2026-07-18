#pragma once

#include <QElapsedTimer>
#include <QPainter>
#include <QResizeEvent>
#include <QTimer>
#include <memory>

#include "DrawingTest.h"
#include "StatsOverlay.h"

// Forward-declare QOpenGLWidget for engineLabelImpl dispatch
class QOpenGLWidget;

// ===================================================================
// * Core design: all drawing logic, FPS stats, test dispatch in ONE
//   template class. The only difference between the two "schemes" is
//   the template parameter: <QWidget> vs <QOpenGLWidget>.
//
//   QWidget          -> QPainter -> QRasterPaintEngine   (CPU)
//   QOpenGLWidget    -> QPainter -> QOpenGL2PaintEngine  (GPU)
//
//   Using repaint() (synchronous) NOT update() (coalesced),
//   so FPS directly reflects actual per-frame rendering cost.
// ===================================================================
static const QColor kBackgroundColor(30, 30, 30); // uniform dark bg

template <typename BaseWidget>
class CanvasImpl : public BaseWidget {
public:
    explicit CanvasImpl(QWidget *parent = nullptr)
        : BaseWidget(parent)
        , m_test(nullptr)
        , m_params{20000, 1.0, true}
        , m_running(false)
        , m_frameCount(0)
        , m_accumFrames(0)
        , m_currentFPS(0.0)
        , m_lastPaintTimeUs(0)
    {
        m_timer.setTimerType(Qt::PreciseTimer);
        connect(&m_timer, &QTimer::timeout, this,
                QOverload<>::of(&CanvasImpl::repaint));
    }

    // -- test & params --
    void setTest(DrawingTest *test) { m_test = test; }
    void setParams(const DrawParams &p) { m_params = p; }

    // -- start / stop --
    void start() {
        if (m_running) return;
        m_running = true;
        m_elapsed.start();
        m_frameCount = 0;
        m_accumFrames = 0;
        m_accumTimer.start();
        m_currentFPS = 0.0;
        m_lastPaintTimeUs = 0;
        m_timer.start(0);
    }

    void stop() {
        m_running = false;
        m_timer.stop();
    }

    bool isRunning() const { return m_running; }
    double currentFPS() const { return m_currentFPS; }
    qint64 frameCount() const { return m_frameCount; }

    // -- allow setting a fixed bg via stylesheet while keeping engine bg --
    //    (QOpenGLWidget needs special treatment for bg)
protected:
    void resizeEvent(QResizeEvent *e) override {
        BaseWidget::resizeEvent(e);
        // Trigger a repaint on resize so background stays consistent
        if (!m_running)
            BaseWidget::update();
    }

private:
    // -- paint -------------------------------------------------------
    void paintEvent(QPaintEvent *) override {
        // Measure actual time spent inside this function
        QElapsedTimer paintTimer;
        paintTimer.start();

        QPainter painter(this);

        // ============================================================
        // 1) Uniform background fill -- both canvases start from the
        //    same dark-grey canvas, eliminating the white-vs-black
        //    visual artifact.
        // ============================================================
        painter.fillRect(this->rect(), kBackgroundColor);

        if (m_test) {
            // ============================================================
            // 2) Delegate to test -- identical QPainter API in both engines
            // ============================================================
            m_test->paint(&painter, this->size(), m_params, m_elapsed.elapsed());
        }

        // ============================================================
        // 3) FPS stats (same logic for both engines)
        // ============================================================
        if (m_running) {
            ++m_frameCount;
            ++m_accumFrames;
            if (m_accumTimer.elapsed() >= 1000) {
                m_currentFPS =
                    m_accumFrames * 1000.0 / m_accumTimer.elapsed();
                m_accumFrames = 0;
                m_accumTimer.restart();
            }
        }

        m_lastPaintTimeUs = paintTimer.nsecsElapsed() / 1000;

        // ============================================================
        // 4) Stats overlay (same logic for both engines)
        // ============================================================
        StatsOverlay overlay;
        overlay.fps = m_currentFPS;
        overlay.frameCount = m_frameCount;
        overlay.paintTimeUs = m_lastPaintTimeUs;
        overlay.engineName = engineLabel();
        overlay.paint(&painter, this->size());
    }

    // -- helpers -----------------------------------------------------
    static QString engineLabel() {
        return engineLabelImpl(static_cast<BaseWidget *>(nullptr));
    }

    static QString engineLabelImpl(QOpenGLWidget *) {
        return QStringLiteral("OpenGL (GPU)");
    }
    static QString engineLabelImpl(...) {
        return QStringLiteral("Raster (CPU)");
    }

    // -- data --------------------------------------------------------
    DrawingTest *m_test;
    DrawParams m_params;
    bool m_running;

    QTimer m_timer;
    QElapsedTimer m_elapsed;      // wall-clock since start, passed to test
    QElapsedTimer m_accumTimer;   // 1-second FPS accumulation window
    qint64 m_frameCount;
    qint64 m_accumFrames;
    double m_currentFPS;
    qint64 m_lastPaintTimeUs;     // microseconds of last paintEvent
};

// ===================================================================
// The "two classes" below -- the ONLY difference is the base class.
// ===================================================================

#include <QOpenGLWidget>

using RasterCanvas = CanvasImpl<QWidget>;
using OpenGLCanvas = CanvasImpl<QOpenGLWidget>;
