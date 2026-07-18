#pragma once

#include <QMainWindow>
#include <QLabel>
#include <vector>

#include "CanvasImpl.h"
#include "CodeComparePanel.h"
#include "ControlPanel.h"
#include "DrawingTest.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onStart();
    void onStop();
    void onParamsChanged();
    void onTestChanged(int index);

private:
    void setupUI();
    void registerTests();
    void applyParams();

    // Tests
    std::vector<DrawingTest *> m_tests;

    // Canvases
    RasterCanvas  *m_rasterCanvas;
    OpenGLCanvas  *m_openGLCanvas;

    // Panels
    CodeComparePanel *m_codePanel;
    ControlPanel     *m_controlPanel;

    // Status
    QLabel *m_statusLabel;
};
