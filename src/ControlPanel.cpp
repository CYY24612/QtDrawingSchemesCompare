#include "ControlPanel.h"
#include <QHBoxLayout>
#include <QLabel>

ControlPanel::ControlPanel(QWidget *parent)
    : QWidget(parent)
{
    auto *lay = new QHBoxLayout(this);
    lay->setContentsMargins(8, 4, 8, 4);
    lay->setSpacing(10);

    // -- test selector --
    lay->addWidget(new QLabel(QStringLiteral("Test:")));
    m_testCombo = new QComboBox;
    m_testCombo->setMinimumWidth(120);
    m_testCombo->setToolTip(QStringLiteral("Select drawing test scenario"));
    lay->addWidget(m_testCombo);

    lay->addSpacing(16);

    // -- object count slider --
    auto *objLabel = new QLabel(QStringLiteral("Objects:"));
    objLabel->setToolTip(QStringLiteral(
        "Workload multiplier per frame.\n"
        "Mosaic/Primitives: number of cells/shapes drawn.\n"
        "Animation/Transform: number of particles/gears.\n"
        "3D Badge: complexity level (star points, rings).\n"
        "Drag to 50000+ to see real CPU vs GPU gap."));
    lay->addWidget(objLabel);

    m_countSlider = new QSlider(Qt::Horizontal);
    m_countSlider->setRange(100, 200000);
    m_countSlider->setValue(20000);
    m_countSlider->setMinimumWidth(200);
    m_countSlider->setTickPosition(QSlider::TicksBelow);
    m_countSlider->setTickInterval(10000);
    m_countSlider->setToolTip(QStringLiteral(
        "More objects = heavier workload = bigger CPU vs GPU gap"));
    lay->addWidget(m_countSlider);

    auto *cntLabel = new QLabel(QStringLiteral("20000"));
    cntLabel->setMinimumWidth(60);
    cntLabel->setToolTip(QStringLiteral("Current object count"));
    connect(m_countSlider, &QSlider::valueChanged, this,
            [cntLabel](int v) { cntLabel->setText(QString::number(v)); });
    lay->addWidget(cntLabel);

    lay->addSpacing(16);

    // -- antialiasing --
    m_aaCheck = new QCheckBox(QStringLiteral("Antialiasing"));
    m_aaCheck->setChecked(true);
    m_aaCheck->setToolTip(QStringLiteral(
        "Enable anti-aliasing. GPU handles AA more efficiently."));
    lay->addWidget(m_aaCheck);

    lay->addSpacing(16);

    // -- buttons --
    m_startBtn = new QPushButton(QStringLiteral("> Start"));
    m_startBtn->setStyleSheet(
        QStringLiteral("QPushButton{background:#2a6;color:white;padding:4px 20px;"
                        "border-radius:4px;font-weight:bold;}"
                        "QPushButton:hover{background:#3b7;}"));
    lay->addWidget(m_startBtn);

    m_stopBtn = new QPushButton(QStringLiteral("[] Stop"));
    m_stopBtn->setStyleSheet(
        QStringLiteral("QPushButton{background:#a33;color:white;padding:4px 20px;"
                        "border-radius:4px;font-weight:bold;}"
                        "QPushButton:hover{background:#b44;}"));
    m_stopBtn->setEnabled(false);
    lay->addWidget(m_stopBtn);

    lay->addStretch();

    // -- connections --
    connect(m_startBtn, &QPushButton::clicked, this, &ControlPanel::startClicked);
    connect(m_stopBtn, &QPushButton::clicked, this, &ControlPanel::stopClicked);
    connect(m_testCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &ControlPanel::testChanged);
    connect(m_countSlider, &QSlider::valueChanged, this,
            &ControlPanel::paramsChanged);
    connect(m_aaCheck, &QCheckBox::toggled, this, &ControlPanel::paramsChanged);
}

int ControlPanel::objectCount() const     { return m_countSlider->value(); }
bool ControlPanel::antialiasing() const   { return m_aaCheck->isChecked(); }
int ControlPanel::currentTestIndex() const { return m_testCombo->currentIndex(); }
