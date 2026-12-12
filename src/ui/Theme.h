#pragma once
// Shared palette + stylesheet loader for the dark scientific workbench (MATH 105 / lab_04).
#include <QColor>
#include <QString>

class QApplication;

namespace math105::ui {

struct Palette {
    static QColor canvas() { return QColor(QStringLiteral("#282828")); }
    static QColor panel() { return QColor(QStringLiteral("#3c3836")); }
    static QColor panelDeep() { return QColor(QStringLiteral("#32302f")); }
    static QColor border() { return QColor(QStringLiteral("#504945")); }
    static QColor accent() { return QColor(QStringLiteral("#458588")); }
    static QColor accentSoft() { return QColor(QStringLiteral("#83a598")); }
    static QColor amber() { return QColor(QStringLiteral("#d79921")); }
    static QColor amberSoft() { return QColor(QStringLiteral("#fabd2f")); }
    static QColor red() { return QColor(QStringLiteral("#fb4934")); }
    static QColor green() { return QColor(QStringLiteral("#b8bb26")); }
    static QColor text() { return QColor(QStringLiteral("#ebdbb2")); }
    static QColor dim() { return QColor(QStringLiteral("#a89984")); }
    static QColor muted() { return QColor(QStringLiteral("#928374")); }
    static QColor lcd() { return QColor(QStringLiteral("#28333b")); }
    static QColor lcdText() { return QColor(QStringLiteral("#83a598")); }
};

/// Sets the Fusion style, dark palette and the compiled-in QSS (`:/styles/math105.qss`).
void applyTheme(QApplication& app);

} // namespace math105::ui
