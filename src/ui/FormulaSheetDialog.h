#pragma once

#include "Localization.h"

#include <QDialog>

class QPlainTextEdit;

namespace sigmos::ui {

/// Native, plain-text view of the generated solver catalogue.
class FormulaSheetDialog : public QDialog {
public:
    explicit FormulaSheetDialog(sigmos::Language language, QWidget* parent = nullptr);
    bool saveMarkdown(const QString& path, QString* error = nullptr) const;
    static int checkHeadless();

private:
    QPlainTextEdit* view_ = nullptr;
};

} // namespace sigmos::ui
