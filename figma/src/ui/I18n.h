#pragma once
// Qt layer for the interface language: walks a widget tree and applies the Arabic table from
// sigmos_core, mirrors the layout for Arabic, and keeps numbers, formulas and charts left-to-right.
#include "Localization.h"

#include <QString>

class QWidget;

namespace sigmos::ui {

/// Reads the saved language; English when nothing (or something unknown) is stored.
sigmos::Language loadLanguage();

/// Stores the language for the next start.
void saveLanguage(sigmos::Language language);

/// Translates one label in either direction.
QString localized(const QString& text, sigmos::Language language);

/// Applies `language` to `root` and every child: labels, buttons, group boxes, tab titles, menu
/// titles and actions, placeholders and the window title. Arabic mirrors the layout; input fields,
/// read-outs and the painted canvases stay left-to-right. Safe to call repeatedly.
void applyLanguage(QWidget& root, sigmos::Language language);

} // namespace sigmos::ui
