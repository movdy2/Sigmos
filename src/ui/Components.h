#pragma once
// Small shared widgets used by the workbench. Kept deliberately thin: the visual language
// lives in assets/styles/math105.qss, these helpers only create and tag widgets.
#include <QString>

class QFrame;
class QLabel;
class QWidget;

namespace math105::ui {

QLabel* makeLabel(const QString& text, const QString& objectName, QWidget* parent = nullptr);
QFrame* makeCard(QWidget* parent = nullptr);
QFrame* makeInsetPanel(QWidget* parent = nullptr);
QFrame* makeDivider(QWidget* parent = nullptr);
QLabel* makeChip(const QString& text, QWidget* parent = nullptr);
/// A 3 x 12 px legend mark filled with `color`.
QLabel* makeLegendSwatch(const QString& color, QWidget* parent = nullptr);
/// Re-applies the stylesheet after a dynamic property changed.
void repolish(QWidget* widget);

} // namespace math105::ui
