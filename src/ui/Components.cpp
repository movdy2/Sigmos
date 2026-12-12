#include "Components.h"

#include <QFrame>
#include <QLabel>
#include <QStyle>

namespace math105::ui {

QLabel* makeLabel(const QString& text, const QString& objectName, QWidget* parent) {
    auto* label = new QLabel(text, parent);
    label->setObjectName(objectName);
    return label;
}

QFrame* makeCard(QWidget* parent) {
    auto* frame = new QFrame(parent);
    frame->setObjectName(QStringLiteral("card"));
    frame->setFrameShape(QFrame::NoFrame);
    return frame;
}

QFrame* makeInsetPanel(QWidget* parent) {
    auto* frame = new QFrame(parent);
    frame->setObjectName(QStringLiteral("insetPanel"));
    frame->setFrameShape(QFrame::NoFrame);
    return frame;
}

QFrame* makeDivider(QWidget* parent) {
    auto* line = new QFrame(parent);
    line->setObjectName(QStringLiteral("divider"));
    line->setFrameShape(QFrame::HLine);
    line->setFixedHeight(1);
    return line;
}

QLabel* makeChip(const QString& text, QWidget* parent) {
    auto* chip = new QLabel(text, parent);
    chip->setObjectName(QStringLiteral("chip"));
    chip->setAlignment(Qt::AlignCenter);
    return chip;
}

QLabel* makeLegendSwatch(const QString& color, QWidget* parent) {
    auto* swatch = new QLabel(parent);
    swatch->setObjectName(QStringLiteral("legendSwatch"));
    swatch->setFixedSize(12, 12);
    swatch->setStyleSheet(QStringLiteral("background:%1;border-radius:2px;").arg(color));
    return swatch;
}

void repolish(QWidget* widget) {
    if (widget == nullptr) {
        return;
    }
    widget->style()->unpolish(widget);
    widget->style()->polish(widget);
    widget->update();
}

} // namespace math105::ui
