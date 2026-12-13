#pragma once
// Small helpers shared by the Qt pages: string conversion, badge/state styling, file dialogs.
#include <QFileDialog>
#include <QLabel>
#include <QString>
#include <QStyle>
#include <QWidget>

#include <string>

namespace sigmos::ui {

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
