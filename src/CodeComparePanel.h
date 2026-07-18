#pragma once

#include <QPlainTextEdit>

// Displays the *actual source code* of CanvasImpl.h with syntax
// highlighting, so the user can see that the only difference
// between the two rendering schemes is one base-class name.

class CodeComparePanel : public QPlainTextEdit {
    Q_OBJECT
public:
    explicit CodeComparePanel(QWidget *parent = nullptr);

private:
    void buildContent();
    void appendLine(const QString &text,
                    const QColor &bg = Qt::transparent,
                    const QColor &fg = QColor(220, 220, 220),
                    bool bold = false);
};
