#include <QApplication>
#include <QSurfaceFormat>
#include <QStyleFactory>

#include "MainWindow.h"

int main(int argc, char *argv[])
{
    // High-DPI support (Qt 5.12 way)
#if QT_VERSION < QT_VERSION_CHECK(6, 0, 0)
    QApplication::setAttribute(Qt::AA_EnableHighDpiScaling);
    QApplication::setAttribute(Qt::AA_UseHighDpiPixmaps);
#endif

    QApplication app(argc, argv);

    // Force Fusion style on Windows — per core principle #5
    // Fusion ensures consistent QSS rendering regardless of OS theme
    app.setStyle(QStyleFactory::create(QStringLiteral("Fusion")));

    // Request an OpenGL 2.0 surface for QOpenGLWidget
    // with multisampling — required for smooth AA in the GL paint engine.
    // (CPU raster engine has built-in analytic AA; GL engine relies on MSAA.)
    QSurfaceFormat fmt;
    fmt.setVersion(2, 0);
    fmt.setSwapInterval(0);   // no vsync — let FPS show the real diff
    fmt.setSamples(8);        // 8x MSAA — smooth edges on OpenGL canvas
    QSurfaceFormat::setDefaultFormat(fmt);

    MainWindow w;
    w.show();

    return app.exec();
}
