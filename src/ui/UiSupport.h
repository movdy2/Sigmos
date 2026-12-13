#pragma once
// Small helpers shared by the Qt pages: string conversion, badge/state styling, file dialogs.
#include <QFileDialog>
#include <QFontMetricsF>
#include <QPainter>
#include <QPrintDialog>
#include <QPrinter>
#include <QLabel>
#include <QString>
#include <QStyle>
#include <QWidget>

#include <string>

namespace sigmos::ui {

/// Minimal plain-text print target: the report is drawn with QPainter, never HTML.
/// Returns false when the dialog was cancelled or the printer could not be opened.
inline bool printPlainText(QWidget* parent, const QString& title, const QString& text) {
    QPrinter printer;
    printer.setDocName(title);
    QPrintDialog dialog(&printer, parent);
    dialog.setWindowTitle(QStringLiteral("Print report"));
    if (dialog.exec() != QDialog::Accepted) {
        return false;
    }
    QPainter painter;
    if (!painter.begin(&printer)) {
        return false;
    }
    painter.setRenderHint(QPainter::TextAntialiasing, true);
    const QRectF page = printer.pageRect(QPrinter::DevicePixel);
    const QFont body(QStringLiteral("DejaVu Sans Mono"), 9);
    painter.setFont(body);
    QFontMetricsF metrics(body);
    const qreal lineHeight = metrics.lineSpacing();
    const qreal margin = 36.0;
    qreal y = margin;
    const QStringList lines = text.split(QChar('\n'));
    for (const QString& line : lines) {
        if (y + lineHeight > page.height() - margin) {
            printer.newPage();
            y = margin;
        }
        painter.drawText(QPointF(margin, y + metrics.ascent()), line);
        y += lineHeight;
    }
    painter.end();
    return true;
}

inline QString qstr(const std::string& text) {
    return QString::fromStdString(text);
}

inline std::string sstr(const QString& text) {
    return text.toStdString();
}

/// Re-applies the stylesheet after a dynamic property changed (QSS selectors such as
/// `[decision="reject"]` only re-evaluate on a style refresh).
inline void repolish(QWidget* widget) {
    if (widget == nullptr) {
        return;
    }
    widget->style()->unpolish(widget);
    widget->style()->polish(widget);
    widget->update();
}

/// Sets a dynamic property and refreshes the style.
inline void setState(QWidget* widget, const char* name, const QString& value) {
    widget->setProperty(name, value);
    repolish(widget);
}

/// Badge text plus its `state` property (`ready`, `calculated`, `error`).
inline void setBadge(QLabel* badge, const QString& text, const QString& state) {
    if (badge == nullptr) {
        return;
    }
    badge->setText(text);
    setState(badge, "state", state);
}

/// `decision` property drives the green/red verdict colours.
inline void setDecision(QLabel* label, const QString& text, const QString& decision) {
    if (label == nullptr) {
        return;
    }
    label->setText(text);
    setState(label, "decision", decision);
}

inline void markField(QWidget* field, bool error) {
    field->setProperty("fieldError", error ? QStringLiteral("true") : QStringLiteral("false"));
    repolish(field);
}

inline QString askSavePath(QWidget* parent, const QString& title, const QString& filter,
                           const QString& suggested) {
    return QFileDialog::getSaveFileName(parent, title, suggested, filter);
}

inline QString askOpenPath(QWidget* parent, const QString& title, const QString& filter,
                           const QString& startDirectory = QString()) {
    return QFileDialog::getOpenFileName(parent, title, startDirectory, filter);
}

} // namespace sigmos::ui
