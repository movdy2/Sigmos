#pragma once
// Small helpers shared by the Qt pages: string conversion, badge/state styling, file dialogs.
#include <QComboBox>
#include <QImage>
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

#include <algorithm>
#include <cstdlib>
#include <map>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

namespace sigmos::ui {

/// A channel may move by this much before the pixel counts as changed: anti-aliasing and hinting move
/// a great many single pixels by a little.
inline constexpr int kScreenshotChannelTolerance = 12;
/// Screens are allowed to differ only by paint noise: a real move touches far more than this.
inline constexpr double kScreenshotMaxMovedPercent = 0.05;

/// What moved between a freshly grabbed screen and its baseline.
struct ScreenDifference {
    qint64 moved = 0;
    int left = 0;
    int right = -1;
    int top = 0;
    int bottom = -1;

    /// The share of the pixels that moved, in percent.
    [[nodiscard]] double share(int width, int height) const {
        if (width <= 0 || height <= 0) {
            return 100.0;
        }
        return 100.0 * static_cast<double>(moved) /
               (static_cast<double>(width) * static_cast<double>(height));
    }
};

/// Compares two images of the same size. The rectangle matters as much as the count: a caret, a
/// scrollbar and a redrawn chart look the same in a count and nothing alike in extent.
inline ScreenDifference compareScreen(const QImage& fresh, const QImage& baseline, int tolerance) {
    ScreenDifference difference;
    difference.left = fresh.width();
    difference.top = fresh.height();
    for (int y = 0; y < fresh.height(); ++y) {
        const auto* left = reinterpret_cast<const QRgb*>(fresh.constScanLine(y));
        const auto* right = reinterpret_cast<const QRgb*>(baseline.constScanLine(y));
        for (int x = 0; x < fresh.width(); ++x) {
            const QRgb a = left[x];
            const QRgb b = right[x];
            const int distance = std::max({std::abs(qRed(a) - qRed(b)),
                                           std::abs(qGreen(a) - qGreen(b)),
                                           std::abs(qBlue(a) - qBlue(b))});
            if (distance > tolerance) {
                ++difference.moved;
                difference.left = std::min(difference.left, x);
                difference.right = std::max(difference.right, x);
                difference.top = std::min(difference.top, y);
                difference.bottom = std::max(difference.bottom, y);
            }
        }
    }
    return difference;
}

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

/// Downloaded, attributed datasets ship separately from the app's own lab data.
inline QString sourcesDirectory() {
    const QString beside = QCoreApplication::applicationDirPath() + QStringLiteral("/sources");
    if (QFileInfo::exists(beside + QStringLiteral("/iris.csv"))) {
        return beside;
    }
#ifdef SIGMOS_SOURCE_DIR
    const QString source = QStringLiteral(SIGMOS_SOURCE_DIR) + QStringLiteral("/sources");
    if (QFileInfo::exists(source + QStringLiteral("/iris.csv"))) {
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
            if (!ok || index < 0 || index >= combo->count()) {
                return false;
            }
            combos.emplace_back(combo, index);
        } else if (auto* edit = root->findChild<QLineEdit*>(name)) {
            edits.emplace_back(edit, qstr(value));
        } else {
            // Naming the widget turns "this run cannot be reopened" into a line a reviewer can act on:
            // the form changed under the run, and this is the field that moved.
            std::cerr << "restoreForm: no widget named " << key.substr(2) << '\n';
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
