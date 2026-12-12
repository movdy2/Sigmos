#include "Theme.h"

#include <QApplication>
#include <QFile>
#include <QFont>
#include <QPalette>
#include <QStyleFactory>

namespace math105::ui {

void applyTheme(QApplication& app) {
    if (QStyle* fusion = QStyleFactory::create(QStringLiteral("Fusion"))) {
        app.setStyle(fusion);
    }

    QPalette palette;
    palette.setColor(QPalette::Window, Palette::canvas());
    palette.setColor(QPalette::WindowText, Palette::text());
    palette.setColor(QPalette::Base, Palette::panelDeep());
    palette.setColor(QPalette::AlternateBase, Palette::panel());
    palette.setColor(QPalette::Text, Palette::text());
    palette.setColor(QPalette::Button, Palette::panel());
    palette.setColor(QPalette::ButtonText, Palette::text());
    palette.setColor(QPalette::BrightText, Palette::red());
    palette.setColor(QPalette::Highlight, Palette::accent());
    palette.setColor(QPalette::HighlightedText, QColor(QStringLiteral("#fbf1c7")));
    palette.setColor(QPalette::ToolTipBase, Palette::panel());
    palette.setColor(QPalette::ToolTipText, Palette::text());
    palette.setColor(QPalette::PlaceholderText, Palette::muted());
    palette.setColor(QPalette::Disabled, QPalette::Text, Palette::muted());
    palette.setColor(QPalette::Disabled, QPalette::ButtonText, Palette::muted());
    app.setPalette(palette);

    QFont base(QStringLiteral("Inter"));
    base.setStyleHint(QFont::SansSerif);
    base.setPointSizeF(9.8);
    app.setFont(base);

    QFile styleFile(QStringLiteral(":/styles/math105.qss"));
    if (styleFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        app.setStyleSheet(QString::fromUtf8(styleFile.readAll()));
    }
}

} // namespace math105::ui
