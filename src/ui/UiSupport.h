#pragma once
// Small helpers shared by the Qt pages: string conversion, badge/state styling, file dialogs.
#include <QComboBox>
#include <QCoreApplication>
#include <QFileDialog>
#include <QFileInfo>
#include <QFontMetricsF>
#include <QPainter>
#include <QPrintDialog>
#include <QPrinter>
#include <QLabel>
#include <QLineEdit>
#include <QString>
#include <QStyle>
#include <QWidget>

#include <map>
#include <string>
#include <utility>
#include <vector>

namespace sigmos::ui {

/// The folder that holds the sample datasets: `data/` beside the executable, which is where the
/// installer puts it, falling back to the source tree so a build-tree run still finds its CSV.
/// Without this an installed or portable build keeps looking at the machine that compiled it.
inline QString dataDirectory() {
    const QString beside = QCoreApplication::applicationDirPath() + QStringLiteral("/data");
    if (QFileInfo::exists(beside + QStringLiteral("/lab04_scores.csv"))) {
        return beside;
    }
#ifdef SIGMOS_SOURCE_DIR
    const QString source = QStringLiteral(SIGMOS_SOURCE_DIR) + QStringLiteral("/data");
    if (QFileInfo::exists(source + QStringLiteral("/lab04_scores.csv"))) {
        return source;
    }
#endif
    return beside;
}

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

/// Marks a page as replaying for the length of a scope. Pages refill their form inside one of
/// these, so the signals those widgets emit do not log the run into the activity log again.
class ReplayGuard {
public:
    explicit ReplayGuard(bool& flag) : flag_(flag) { flag_ = true; }
    ~ReplayGuard() { flag_ = false; }
    ReplayGuard(const ReplayGuard&) = delete;
    ReplayGuard& operator=(const ReplayGuard&) = delete;

private:
    bool& flag_;
};

/// Every named line edit and combo box under `root`, as payload fields under an `f.` prefix.
/// Widgets without an object name are skipped: the solver builds its rows at run time.
inline std::vector<std::pair<std::string, std::string>> captureForm(const QWidget* root) {
    std::vector<std::pair<std::string, std::string>> fields;
    if (root == nullptr) {
        return fields;
    }
    for (const QComboBox* combo : root->findChildren<QComboBox*>()) {
        const QString name = combo->objectName();
        if (!name.isEmpty()) {
            fields.emplace_back("f." + sstr(name), std::to_string(combo->currentIndex()));
        }
    }
    for (const QLineEdit* edit : root->findChildren<QLineEdit*>()) {
        const QString name = edit->objectName();
        if (!name.isEmpty()) {
            fields.emplace_back("f." + sstr(name), sstr(edit->text()));
        }
    }
    return fields;
}

/// Writes captureForm() fields back into `root`. Combo boxes go first, so a page's own mode
/// handler has already run by the time the edits are refilled. False when a stored field has no
/// widget any more: the form changed under the run, so the page is left alone rather than half
/// filled.
inline bool restoreForm(QWidget* root, const std::map<std::string, std::string>& fields) {
    if (root == nullptr) {
        return false;
    }
    std::vector<std::pair<QComboBox*, int>> combos;
    std::vector<std::pair<QLineEdit*, QString>> edits;
    for (const auto& [key, value] : fields) {
        if (key.rfind("f.", 0) != 0) {
            continue;
        }
        const QString name = qstr(key.substr(2));
        if (auto* combo = root->findChild<QComboBox*>(name)) {
            bool ok = false;
            const int index = qstr(value).toInt(&ok);
            if (!ok) {
                return false;
            }
            combos.emplace_back(combo, index);
        } else if (auto* edit = root->findChild<QLineEdit*>(name)) {
            edits.emplace_back(edit, qstr(value));
        } else {
            return false;
        }
    }
    for (const auto& [combo, index] : combos) {
        if (index >= 0 && index < combo->count()) {
            combo->setCurrentIndex(index);
        }
    }
    for (const auto& [edit, text] : edits) {
        edit->setText(text);
    }
    return true;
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
