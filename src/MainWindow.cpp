#include "MainWindow.h"

#include <QHBoxLayout>
#include <QSplitter>
#include <QStatusBar>
#include <QVBoxLayout>

#include "tests/PrimitivesTest.h"
#include "tests/AnimationTest.h"
#include "tests/PathTest.h"
#include "tests/TextTest.h"
#include "tests/TransformTest.h"
#include "tests/Badge3DTest.h"
#include "tests/MosaicTest.h"
#include "tests/LightfallTest.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , m_rasterCanvas(nullptr)
    , m_openGLCanvas(nullptr)
    , m_codePanel(nullptr)
    , m_controlPanel(nullptr)
    , m_statusLabel(nullptr)
{
    setWindowTitle(QStringLiteral("Qt Drawing Schemes Compare — Raster vs OpenGL"));
    resize(1440, 820);

    registerTests();
    setupUI();
}

MainWindow::~MainWindow()
{
    for (auto *t : m_tests)
        delete t;
}

// ── test registry ─────────────────────────────────────────────────
void MainWindow::registerTests()
{
    m_tests.push_back(new LightfallTest);
    m_tests.push_back(new PrimitivesTest);
    m_tests.push_back(new AnimationTest);
    m_tests.push_back(new PathTest);
    m_tests.push_back(new TextTest);
    m_tests.push_back(new TransformTest);
    m_tests.push_back(new Badge3DTest);
    m_tests.push_back(new MosaicTest);
}

// ── UI ────────────────────────────────────────────────────────────
void MainWindow::setupUI()
{
    auto *central = new QWidget;
    setCentralWidget(central);

    auto *mainVBox = new QVBoxLayout(central);
    mainVBox->setContentsMargins(4, 4, 4, 4);
    mainVBox->setSpacing(4);

    // ── top area: three columns ───────────────────────────────────
    auto *splitter = new QSplitter(Qt::Horizontal);

    // Left: Raster canvas
    auto *leftFrame = new QFrame;
    leftFrame->setFrameStyle(QFrame::StyledPanel | QFrame::Sunken);
    auto *leftLay = new QVBoxLayout(leftFrame);
    leftLay->setContentsMargins(1, 1, 1, 1);
    auto *leftTitle = new QLabel(QStringLiteral("  QPainter — Raster (CPU)"));
    leftTitle->setStyleSheet(QStringLiteral(
        "QLabel{background:#333;color:#f80;padding:4px;font-weight:bold;font-size:13px;}"));
    leftLay->addWidget(leftTitle);
    m_rasterCanvas = new RasterCanvas;
    m_rasterCanvas->setMinimumSize(400, 450);
    leftLay->addWidget(m_rasterCanvas, 1);
    splitter->addWidget(leftFrame);

    // Center: OpenGL canvas
    auto *centerFrame = new QFrame;
    centerFrame->setFrameStyle(QFrame::StyledPanel | QFrame::Sunken);
    auto *centerLay = new QVBoxLayout(centerFrame);
    centerLay->setContentsMargins(1, 1, 1, 1);
    auto *centerTitle = new QLabel(QStringLiteral("  QPainter — OpenGL (GPU)"));
    centerTitle->setStyleSheet(QStringLiteral(
        "QLabel{background:#333;color:#0af;padding:4px;font-weight:bold;font-size:13px;}"));
    centerLay->addWidget(centerTitle);
    m_openGLCanvas = new OpenGLCanvas;
    m_openGLCanvas->setMinimumSize(400, 450);
    centerLay->addWidget(m_openGLCanvas, 1);
    splitter->addWidget(centerFrame);

    // Right: Code compare panel
    auto *rightFrame = new QFrame;
    rightFrame->setFrameStyle(QFrame::StyledPanel | QFrame::Sunken);
    auto *rightLay = new QVBoxLayout(rightFrame);
    rightLay->setContentsMargins(1, 1, 1, 1);
    auto *rightTitle = new QLabel(QStringLiteral("  Code Compare"));
    rightTitle->setStyleSheet(QStringLiteral(
        "QLabel{background:#222;color:#fa0;padding:4px;font-weight:bold;font-size:13px;}"));
    rightLay->addWidget(rightTitle);
    m_codePanel = new CodeComparePanel;
    m_codePanel->setMinimumWidth(380);
    rightLay->addWidget(m_codePanel, 1);
    splitter->addWidget(rightFrame);

    // Set initial splitter proportions: 2 : 2 : 3
    splitter->setStretchFactor(0, 2);
    splitter->setStretchFactor(1, 2);
    splitter->setStretchFactor(2, 3);

    mainVBox->addWidget(splitter, 1);

    // ── bottom: control panel ─────────────────────────────────────
    m_controlPanel = new ControlPanel;
    // Populate test combo
    auto *combo = m_controlPanel->findChild<QComboBox *>();
    // We reach into the panel via a safer approach: re-set the combo items here
    // (Combo was created in ControlPanel, find it generically)
    {
        auto *cb = m_controlPanel->findChild<QComboBox *>();
        if (cb) {
            for (auto *t : m_tests)
                cb->addItem(t->name(), t->description());
            cb->setCurrentIndex(0);
        }
    }
    mainVBox->addWidget(m_controlPanel);

    // ── status bar ─────────────────────────────────────────────────
    m_statusLabel = new QLabel(QStringLiteral("Ready. Press Start to benchmark."));
    statusBar()->addWidget(m_statusLabel);

    // ── connect control signals ────────────────────────────────────
    connect(m_controlPanel, &ControlPanel::startClicked,
            this, &MainWindow::onStart);
    connect(m_controlPanel, &ControlPanel::stopClicked,
            this, &MainWindow::onStop);
    connect(m_controlPanel, &ControlPanel::paramsChanged,
            this, &MainWindow::onParamsChanged);
    connect(m_controlPanel, &ControlPanel::testChanged,
            this, &MainWindow::onTestChanged);

    // Initial: pick the first test
    if (!m_tests.empty()) {
        m_rasterCanvas->setTest(m_tests[0]);
        m_openGLCanvas->setTest(m_tests[0]);
        applyParams();
    }
}

// ── slots ─────────────────────────────────────────────────────────
void MainWindow::onStart()
{
    applyParams();
    m_rasterCanvas->start();
    m_openGLCanvas->start();

    // Update button states
    auto *startBtn = m_controlPanel->findChild<QPushButton *>();
    auto *stopBtn  = m_controlPanel->findChildren<QPushButton *>().value(1);
    // More robust: find by text
    for (auto *btn : m_controlPanel->findChildren<QPushButton *>()) {
        if (btn->text().startsWith(QStringLiteral(">")))
            btn->setEnabled(false);
        if (btn->text().startsWith(QStringLiteral("[")))
            btn->setEnabled(true);
    }

    auto *testCombo = m_controlPanel->findChild<QComboBox *>();
    if (testCombo) testCombo->setEnabled(false);

    m_statusLabel->setText(
        QStringLiteral("Running: %1  |  左=CPU Raster  |  中=GPU OpenGL")
            .arg(m_tests[m_controlPanel->currentTestIndex()]->name()));
}

void MainWindow::onStop()
{
    m_rasterCanvas->stop();
    m_openGLCanvas->stop();

    for (auto *btn : m_controlPanel->findChildren<QPushButton *>()) {
        if (btn->text().startsWith(QStringLiteral(">")))
            btn->setEnabled(true);
        if (btn->text().startsWith(QStringLiteral("[")))
            btn->setEnabled(false);
    }

    auto *testCombo = m_controlPanel->findChild<QComboBox *>();
    if (testCombo) testCombo->setEnabled(true);

    m_statusLabel->setText(QStringLiteral(
        "Stopped.  Raster FPS: %1  |  OpenGL FPS: %2")
        .arg(m_rasterCanvas->currentFPS(), 0, 'f', 1)
        .arg(m_openGLCanvas->currentFPS(), 0, 'f', 1));
}

void MainWindow::onParamsChanged()
{
    if (!m_rasterCanvas->isRunning())
        applyParams();
}

void MainWindow::onTestChanged(int index)
{
    if (index < 0 || index >= static_cast<int>(m_tests.size()))
        return;
    m_rasterCanvas->setTest(m_tests[index]);
    m_openGLCanvas->setTest(m_tests[index]);
    if (!m_rasterCanvas->isRunning())
        applyParams();
}

void MainWindow::applyParams()
{
    DrawParams p;
    p.objectCount   = m_controlPanel->objectCount();
    p.antialiasing  = m_controlPanel->antialiasing();
    p.complexity    = 1.0;
    m_rasterCanvas->setParams(p);
    m_openGLCanvas->setParams(p);
}
