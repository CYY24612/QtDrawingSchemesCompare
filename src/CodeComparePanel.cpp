#include "CodeComparePanel.h"
#include <QFont>

CodeComparePanel::CodeComparePanel(QWidget *parent)
    : QPlainTextEdit(parent)
{
    setReadOnly(true);
    setLineWrapMode(QPlainTextEdit::NoWrap);

    QFont mono(QStringLiteral("Consolas"), 10);
    mono.setStyleHint(QFont::Monospace);
    setFont(mono);

    buildContent();
}

void CodeComparePanel::appendLine(const QString &text,
                                   const QColor &bg,
                                   const QColor &fg,
                                   bool bold)
{
    QTextCharFormat fmt;
    fmt.setForeground(fg);
    if (bg != Qt::transparent)
        fmt.setBackground(bg);
    if (bold) {
        fmt.setFontWeight(QFont::Bold);
        fmt.setFontUnderline(true);
    }

    QTextCursor c = textCursor();
    c.movePosition(QTextCursor::End);
    c.insertText(text + QStringLiteral("\n"), fmt);
}

void CodeComparePanel::buildContent()
{
    clear();

    // ============================================================
    // Title
    // ============================================================
    QColor titleFg(255, 200, 100);
    QColor commentFg(100, 180, 100);
    QColor keywordFg(120, 180, 255);
    QColor codeFg(220, 220, 220);
    QColor greenBg(30, 80, 30);
    QColor blueBg(30, 40, 100);

    appendLine(QStringLiteral("// === Core: template class CanvasImpl<T> ==="), commentFg, titleFg, true);
    appendLine(QString());
    appendLine(QStringLiteral("// All drawing logic, FPS stats, test dispatch live here"), commentFg);
    appendLine(QStringLiteral("// Both schemes share 100% identical code"), commentFg);
    appendLine(QString());
    appendLine(QStringLiteral("template <typename BaseWidget>"), keywordFg);
    appendLine(QStringLiteral("class CanvasImpl : public BaseWidget {"), codeFg);
    appendLine(QStringLiteral("    void paintEvent(QPaintEvent *) override {"), codeFg);
    appendLine(QStringLiteral("        QPainter painter(this);"), codeFg);
    appendLine(QStringLiteral("        //   QWidget      -> QRasterPaintEngine   (CPU)"), commentFg);
    appendLine(QStringLiteral("        //   QOpenGLWgt   -> QOpenGL2PaintEngine  (GPU)"), commentFg);
    appendLine(QStringLiteral(""), commentFg);
    appendLine(QStringLiteral("        m_test->paint(&painter, size(), params, elapsed);"), codeFg);
    appendLine(QStringLiteral("        // ... FPS stats, overlay, etc."), commentFg);
    appendLine(QStringLiteral("    }"), codeFg);
    appendLine(QStringLiteral("};"), codeFg);
    appendLine(QString());

    // ============================================================
    // The "diff" -- only two lines differ
    // ============================================================
    appendLine(QStringLiteral("// === THE ONLY DIFFERENCE ==="), commentFg, titleFg, true);
    appendLine(QString());

    appendLine(QStringLiteral("using RasterCanvas = CanvasImpl<QWidget>;"),
               greenBg, QColor(150, 255, 150), true);
    appendLine(QStringLiteral("    // CPU raster engine    QRasterPaintEngine"), commentFg);
    appendLine(QString());

    appendLine(QStringLiteral("using OpenGLCanvas = CanvasImpl<QOpenGLWidget>;"),
               blueBg, QColor(150, 200, 255), true);
    appendLine(QStringLiteral("    // GPU OpenGL engine    QOpenGL2PaintEngine"), commentFg);
    appendLine(QString());

    // ============================================================
    // Explanation
    // ============================================================
    appendLine(QStringLiteral("// === CONCLUSION ==="), commentFg, titleFg, true);
    appendLine(QString());
    appendLine(QStringLiteral("Drawing code is 100% identical.  The only variable is the base class name."), QColor(255, 255, 200));
    appendLine(QStringLiteral("FPS difference -> entirely determined by the underlying Paint Engine."), QColor(255, 255, 200));
    appendLine(QString());
    appendLine(QStringLiteral("QWidget          -> QPainter uses QRasterPaintEngine"), commentFg);
    appendLine(QStringLiteral("  - CPU rasterizes pixel by pixel"), commentFg);
    appendLine(QStringLiteral("  - Single-core bound with many primitives"), commentFg);
    appendLine(QStringLiteral("  - Transform/path geometry on main thread"), commentFg);
    appendLine(QString());
    appendLine(QStringLiteral("QOpenGLWidget     -> QPainter uses QOpenGL2PaintEngine"), commentFg);
    appendLine(QStringLiteral("  - GPU parallel vertex/pixel processing"), commentFg);
    appendLine(QStringLiteral("  - Batched drawCalls far faster than per-pixel"), commentFg);
    appendLine(QStringLiteral("  - Matrix transforms / tessellation GPU-accelerated"), commentFg);
}
