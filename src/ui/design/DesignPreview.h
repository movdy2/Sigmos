#pragma once
// The screens exported from Figma, converted to Qt Designer forms by `tools/qml_to_ui.lua` and shown
// side by side with the workbench. The forms are fixed-size reproductions of the design: no layout
// management, no logic, one widget per drawn box, and the design's own stylesheets.
#include <QDialog>
#include <QStringList>

class QComboBox;
class QLabel;
class QScrollArea;

namespace sigmos::ui {

class DesignPreview : public QDialog {
    Q_OBJECT

public:
    explicit DesignPreview(QWidget* parent = nullptr);

    /// The names the selector offers, in the order of the design project file.
    static QStringList screenNames();

private:
    void showScreen(int index);

    QComboBox* screenBox_ = nullptr;
    QScrollArea* scroll_ = nullptr;
    QLabel* sizeLabel_ = nullptr;
};

} // namespace sigmos::ui
