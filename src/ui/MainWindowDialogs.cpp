// The dialogs the main window opens: the design preview, the about box and the formula sheet.
#include "MainWindow.h"

#include "design/DesignPreview.h"
#include "FormulaSheet.h"
#include "version.h"
#include "I18n.h"

#include <QDialog>
#include <QDialogButtonBox>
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

#include <memory>

#include <iostream>

namespace sigmos {
namespace ui {
namespace {

std::unique_ptr<QMessageBox> makeAboutDialog(QWidget* parent, const QString& text) {
    auto dialog = std::make_unique<QMessageBox>(parent);
    dialog->setWindowTitle(QStringLiteral("About Sigmos"));
    dialog->setIcon(QMessageBox::Information);
    dialog->setTextFormat(Qt::PlainText);
    dialog->setText(text);
    dialog->setStandardButtons(QMessageBox::Ok);
    return dialog;
}

bool writeFormulaSheet(const QString& path, const QString& markdown, QString* error = nullptr) {
    QSaveFile file(path);
    const QByteArray bytes = markdown.toUtf8();
    if (!file.open(QIODevice::WriteOnly) || file.write(bytes) != bytes.size() || !file.commit()) {
        if (error != nullptr) {
            *error = file.errorString();
        }
        return false;
    }
    return true;
}

/// Build the same formula-sheet window for the menu and the headless check. One path means the pane,
/// save action, language direction and size the check sees are the ones a student actually opens.
std::unique_ptr<QDialog> makeFormulaSheetDialog(QWidget* parent, sigmos::Language language,
                                                const QString& markdown) {
    auto dialog = std::make_unique<QDialog>(parent);
    dialog->setWindowTitle(QStringLiteral("Formula sheet"));
    auto* layout = new QVBoxLayout(dialog.get());
    layout->setContentsMargins(0, 0, 0, 0);
    auto* view = new QPlainTextEdit(dialog.get());
    view->setObjectName(QStringLiteral("formulaSheetText"));
    view->setPlainText(markdown);
    view->setReadOnly(true);
    view->setLineWrapMode(QPlainTextEdit::NoWrap);
    // The document is Markdown written left to right - formulas, symbols, chapter order. An Arabic
    // interface flips the whole layout, so the pane states the direction instead of inheriting it.
    view->setLayoutDirection(Qt::LeftToRight);
    QTextOption documentDirection = view->document()->defaultTextOption();
    documentDirection.setTextDirection(Qt::LeftToRight);
    view->document()->setDefaultTextOption(documentDirection);
    layout->addWidget(view);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Close, dialog.get());
    auto* save = buttons->addButton(QStringLiteral("SHEET .MD"), QDialogButtonBox::ActionRole);
    save->setObjectName(QStringLiteral("saveFormulaSheet"));
    QObject::connect(save, &QPushButton::clicked, parent, [parent, markdown] {
        const QString path = QFileDialog::getSaveFileName(parent, QStringLiteral("Formula sheet"),
                                                          QStringLiteral("sigmos-formulas.md"),
                                                          QStringLiteral("Markdown (*.md)"));
        if (path.isEmpty()) {
            return;
        }
        QString error;
        if (!writeFormulaSheet(path, markdown, &error)) {
            QMessageBox::warning(parent, QStringLiteral("Formula sheet"), error);
        }
    });
    layout->addWidget(buttons);
    QObject::connect(buttons, &QDialogButtonBox::rejected, dialog.get(), &QDialog::reject);

    applyLanguage(*dialog, language);
    dialog->resize(680, 572);   // two thirds of the 1360x860 window the pages are drawn at
    return dialog;
}

} // namespace

void MainWindow::showDesignPreview() {
    DesignPreview dialog(language_, this);
    dialog.exec();
}


QString MainWindow::aboutText() const {
    // Plain text only: the GUI carries no HTML, so the dialog is a fixed-font statement and the
    // two course references are part of it.
    return
        QStringLiteral("%1 %2 \u2014 MATH 105 probability & statistics workbench\n\n"
                       "Study hub with the course by chapter and a formula solver, one-sample "
                       "Z / t tests, two-sample, chi-square and regression, normal \u00b7 binomial "
                       "\u00b7 Poisson probabilities, sampling and CLT simulation, LaTeX notes, "
                       "scientific calculator, session files and Markdown / CSV / print export.\n\n"
                       "References\n"
                       "Walpole, Myers, Myers & Ye, Probability & Statistics for Engineers & "
                       "Scientists, 9th ed., Pearson/Prentice Hall, 2012.\n"
                       "Montgomery & Runger, Applied Statistics and Probability for Engineers, "
                       "6th ed., Wiley, 2013 (ISBN-13 978-1118539712).\n\n"
                       "Build %3 (%4) \u00b7 Qt %5\n"
                       "Core engine tested with ctest, no GUI required.")
            .arg(QString::fromLatin1(kAppName), QString::fromLatin1(kVersion),
                 QString::fromLatin1(kBuildCommit), QString::fromLatin1(kBuildDate),
                 QString::fromLatin1(qVersion()));
}

void MainWindow::showAbout() {
    auto dialog = makeAboutDialog(this, aboutText());
    dialog->exec();
}

bool MainWindow::checkAboutDialog() {
    const QString text = aboutText();
    const auto dialog = makeAboutDialog(this, text);
    return dialog->windowTitle() == QStringLiteral("About Sigmos") &&
           dialog->icon() == QMessageBox::Information && dialog->textFormat() == Qt::PlainText &&
           dialog->text() == text && dialog->button(QMessageBox::Ok) != nullptr &&
           dialog->button(QMessageBox::Cancel) == nullptr &&
           text.contains(QString::fromLatin1(kVersion)) && text.contains(QStringLiteral("Walpole"));
}


void MainWindow::showFormulaSheet() {
    // The document is generated from the formula catalogue, not transcribed into the dialog.
    const QString markdown =
        QString::fromStdString(sigmos::formulaSheetMarkdown(sigmos::allFormulas()));
    auto dialog = makeFormulaSheetDialog(this, language_, markdown);
    dialog->exec();
}

bool MainWindow::checkFormulaSheet() {
    const QString markdown = QString::fromStdString(sigmos::formulaSheetMarkdown(sigmos::allFormulas()));
    if (markdown.isEmpty() || !markdown.startsWith(QStringLiteral("# Formula sheet"))) {
        std::cerr << "sigmos formula sheet: the document is empty or untitled\n";
        return false;
    }

    QTemporaryDir directory;
    if (!directory.isValid()) {
        std::cerr << "sigmos formula sheet: cannot create a temporary directory\n";
        return false;
    }
    QString saveError;
    const QString invalidPath = directory.filePath(QStringLiteral("missing/subdirectory/sheet.md"));
    if (writeFormulaSheet(invalidPath, markdown, &saveError) || saveError.isEmpty()) {
        std::cerr << "sigmos formula sheet: an unwritable destination was reported as saved\n";
        return false;
    }

    int checked = 0;
    for (const sigmos::Language language : {sigmos::Language::English, sigmos::Language::Arabic}) {
        const auto dialog = makeFormulaSheetDialog(this, language, markdown);
        const auto* view = dialog->findChild<QPlainTextEdit*>(QStringLiteral("formulaSheetText"));
        const auto* save = dialog->findChild<QPushButton*>(QStringLiteral("saveFormulaSheet"));
        const auto* buttons = dialog->findChild<QDialogButtonBox*>();
        if (view == nullptr || view->toPlainText() != markdown || !view->isReadOnly() ||
            view->layoutDirection() != Qt::LeftToRight ||
            view->document()->defaultTextOption().textDirection() != Qt::LeftToRight ||
            save == nullptr || buttons == nullptr ||
            buttons->button(QDialogButtonBox::Close) == nullptr || dialog->size() != QSize(680, 572) ||
            dialog->layoutDirection() != (language == sigmos::Language::Arabic
                                               ? Qt::RightToLeft : Qt::LeftToRight)) {
            std::cerr << "sigmos formula sheet: dialog, pane or actions did not match the document\n";
            return false;
        }
        const QString path = directory.filePath(QStringLiteral("formula-sheet-%1.md").arg(checked));
        QString error;
        if (!writeFormulaSheet(path, markdown, &error)) {
            std::cerr << "sigmos formula sheet: UTF-8 save failed: " << error.toStdString() << '\n';
            return false;
        }
        QFile saved(path);
        if (!saved.open(QIODevice::ReadOnly) || saved.readAll() != markdown.toUtf8()) {
            std::cerr << "sigmos formula sheet: UTF-8 round trip failed\n";
            return false;
        }
        ++checked;
    }

    std::cout << "sigmos formula sheet: " << markdown.size() << " characters, " << checked
              << " languages, pane readable\n";
    return true;
}

} // namespace ui
} // namespace sigmos
