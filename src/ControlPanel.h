#pragma once

#include <QCheckBox>
#include <QComboBox>
#include <QPushButton>
#include <QSlider>
#include <QWidget>

#include "DrawingTest.h"

class ControlPanel : public QWidget {
    Q_OBJECT
public:
    explicit ControlPanel(QWidget *parent = nullptr);

    int objectCount() const;
    bool antialiasing() const;
    int currentTestIndex() const;

signals:
    void startClicked();
    void stopClicked();
    void paramsChanged();
    void testChanged(int index);

private:
    QComboBox   *m_testCombo;
    QSlider     *m_countSlider;
    QCheckBox   *m_aaCheck;
    QPushButton *m_startBtn;
    QPushButton *m_stopBtn;
};
