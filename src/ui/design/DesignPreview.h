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

    /// Builds every form and checks it against the size and name the design states. `--check-design-forms`
    /// runs this so ctest proves the screens come up, not only that they compile.
    static int checkAllForms();

    /// Writes one PNG per form, named `design_<root>.png`, so `--screenshots` hands a reviewer the
    /// converted screens beside the pages of the workbench.
    static bool captureForms(const QString& directory);

private:
    void showScreen(int index);

    QComboBox* screenBox_ = nullptr;
    QScrollArea* scroll_ = nullptr;
    QLabel* sizeLabel_ = nullptr;
};

} // namespace sigmos::ui
