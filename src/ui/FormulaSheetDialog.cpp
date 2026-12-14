#include "FormulaSheetDialog.h"

#include "FormulaSheet.h"
#include "I18n.h"

#include <QDialogButtonBox>
#include <QCoreApplication>
#include <QFile>
#include <QFileDialog>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QSaveFile>
#include <QTemporaryDir>
#include <QTextDocument>
#include <QTextOption>
#include <QVBoxLayout>

#include <iostream>

namespace sigmos::ui {

FormulaSheetDialog::FormulaSheetDialog(sigmos::Language language, QWidget* parent)
    : QDialog(parent) {
    setWindowTitle(QStringLiteral("Formula sheet"));
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    view_ = new QPlainTextEdit(this);
    view_->setObjectName(QStringLiteral("formulaSheetText"));
    view_->setPlainText(QString::fromStdString(formulaSheetMarkdown(allFormulas())));
    view_->setReadOnly(true);
    view_->setLineWrapMode(QPlainTextEdit::NoWrap);
    layout->addWidget(view_);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Close, this);
    auto* save = buttons->addButton(QStringLiteral("SHEET .MD"), QDialogButtonBox::ActionRole);
    connect(save, &QPushButton::clicked, this, [this] {
        const QString path = QFileDialog::getSaveFileName(this, windowTitle(),
            QStringLiteral("sigmos-formulas.md"), QStringLiteral("Markdown (*.md)"));
        if (path.isEmpty()) {
            return;
        }
        QString error;
        if (!saveMarkdown(path, &error)) {
            QMessageBox::warning(this, windowTitle(), error);
        }
    });
    layout->addWidget(buttons);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    applyLanguage(*this, language);
    // Apply after mirroring the surrounding chrome. Both widget and document must remain LTR.
    view_->setLayoutDirection(Qt::LeftToRight);
    QTextOption option = view_->document()->defaultTextOption();
    option.setTextDirection(Qt::LeftToRight);
    view_->document()->setDefaultTextOption(option);
    resize(680, 573);
}

bool FormulaSheetDialog::saveMarkdown(const QString& path, QString* error) const {
    QSaveFile file(path);
    const QByteArray bytes = view_->toPlainText().toUtf8();
    if (!file.open(QIODevice::WriteOnly) || file.write(bytes) != bytes.size() || !file.commit()) {
        if (error != nullptr) {
            *error = file.errorString();
        }
        return false;
    }
    return true;
}

int FormulaSheetDialog::checkHeadless() {
    QTemporaryDir directory;
    if (!directory.isValid()) {
        std::cerr << "formula sheet: cannot create temporary directory\n";
        return 1;
    }
    const QByteArray expected = QByteArray::fromStdString(formulaSheetMarkdown(allFormulas()));
    for (const auto language : {sigmos::Language::English, sigmos::Language::Arabic}) {
        FormulaSheetDialog dialog(language);
        dialog.show();
        QCoreApplication::processEvents();
        const auto* view = dialog.view_;
        if (!view->isReadOnly() || view->toPlainText().toUtf8() != expected
            || view->layoutDirection() != Qt::LeftToRight
            || view->document()->defaultTextOption().textDirection() != Qt::LeftToRight
            || dialog.layoutDirection() != (language == sigmos::Language::Arabic
                                               ? Qt::RightToLeft : Qt::LeftToRight)) {
            std::cerr << "formula sheet: document or direction mismatch\n";
            return 1;
        }
        const QString path = directory.filePath(QStringLiteral("sheet.md"));
        QString error;
        if (!dialog.saveMarkdown(path, &error)) {
            std::cerr << "formula sheet: save failed: " << error.toStdString() << '\n';
            return 1;
        }
        QFile saved(path);
        if (!saved.open(QIODevice::ReadOnly) || saved.readAll() != expected) {
            std::cerr << "formula sheet: UTF-8 round trip failed\n";
            return 1;
        }
        error.clear();
        if (dialog.saveMarkdown(directory.filePath(QStringLiteral("missing/sheet.md")), &error)
            || error.isEmpty()) {
            std::cerr << "formula sheet: invalid destination was not reported\n";
            return 1;
        }
    }
    std::cout << "formula sheet: both languages, LTR document, UTF-8 save and failure path checked\n";
    return 0;
}

} // namespace sigmos::ui
