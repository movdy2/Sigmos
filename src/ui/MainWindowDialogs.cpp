// The dialogs the main window opens: the design preview, the about box and the formula sheet.
#include "MainWindow.h"

#include "AnalysisPage.h"
#include "Database.h"
#include "DistributionChart.h"
#include "FormulaSheet.h"
#include "HypothesisPage.h"
#include "I18n.h"
#include "LatexPreview.h"
#include "MainWindow.h"
#include "NotesPage.h"
#include "ProbabilityChart.h"
#include "ProbabilityLabPage.h"
#include "SessionPage.h"
#include "SessionStore.h"
#include "StudyContent.h"
#include "StudyHubPage.h"
#include "Theme.h"
#include "UiSupport.h"
#include "design/DesignPreview.h"
#include "ui_MainWindow.h"
#include "version.h"
#include <QAbstractButton>
#include <QButtonGroup>
#include <QCloseEvent>
#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDialog>
#include <QDialogButtonBox>
#include <QDir>
#include <QFile>
#include <QFileDialog>
#include <QHash>
#include <QIcon>
#include <QImage>
#include <QKeySequence>
#include <QMessageBox>
#include <QPixmap>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QShortcut>
#include <QStringList>
#include <QTimer>
#include <QVBoxLayout>
#include <QtGlobal>
#include <algorithm>
#include <cstdlib>
#include <iostream>

#include "DesignPreview.h"
#include "FormulaSheet.h"
#include <QDialog>
#include <QDialogButtonBox>
#include <QFileDialog>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QVBoxLayout>

void MainWindow::showDesignPreview() {
    DesignPreview dialog(language_, this);
    dialog.exec();
}

void MainWindow::showAbout() {
    // Plain text only: the GUI carries no HTML, so the dialog is a fixed-font statement and the
    // two course references are part of it.
    const QString text =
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

    QMessageBox box(this);
    box.setWindowTitle(QStringLiteral("About Sigmos"));
    box.setIcon(QMessageBox::Information);
    box.setTextFormat(Qt::PlainText);
    box.setText(text);
    box.setStandardButtons(QMessageBox::Ok);
    box.exec();
}

void MainWindow::showFormulaSheet() {
    // The document is the catalogue, generated rather than transcribed: a formula the solver cannot
    // evaluate cannot appear here, which is the whole point of building the sheet in the engine.
    const QString markdown =
        QString::fromStdString(sigmos::formulaSheetMarkdown(sigmos::formulaSheet()));

    QDialog dialog(this);
    dialog.setWindowTitle(QStringLiteral("Formula sheet"));
    auto* layout = new QVBoxLayout(&dialog);
    layout->setContentsMargins(0, 0, 0, 0);
    auto* view = new QPlainTextEdit(&dialog);
    view->setPlainText(markdown);
    view->setReadOnly(true);
    view->setLineWrapMode(QPlainTextEdit::NoWrap);
    // The document is Markdown written left to right - formulas, symbols, chapter order. An Arabic
    // interface flips the whole layout, so the pane states the direction instead of inheriting it.
    view->setLayoutDirection(Qt::LeftToRight);
    layout->addWidget(view);

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Close, &dialog);
    QPushButton* save = buttons->addButton(QStringLiteral("SHEET .MD"), QDialogButtonBox::ActionRole);
    connect(save, &QPushButton::clicked, &dialog, [this, markdown] {
        const QString path = QFileDialog::getSaveFileName(this, QStringLiteral("Formula sheet"),
                                                          QStringLiteral("sigmos-formulas.md"),
                                                          QStringLiteral("Markdown (*.md)"));
        if (path.isEmpty()) {
            return;
        }
        QFile file(path);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QMessageBox::warning(this, QStringLiteral("Formula sheet"),
                                 QStringLiteral("Cannot write %1").arg(path));
            return;
        }
        file.write(markdown.toUtf8());
        file.close();
    });
    layout->addWidget(buttons);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    applyLanguage(dialog, language_);
    dialog.resize(kScreenWidth / 2, kScreenHeight * 2 / 3);
    dialog.exec();
}

bool MainWindow::checkFormulaSheet() {
    const QString markdown =
        QString::fromStdString(sigmos::formulaSheetMarkdown(sigmos::formulaSheet()));
    if (markdown.isEmpty() || !markdown.startsWith(QStringLiteral("# Formula sheet"))) {
        std::cerr << "sigmos formula sheet: the document is empty or untitled\n";
        return false;
    }

    int checked = 0;
    for (const sigmos::Language language : {sigmos::Language::English, sigmos::Language::Arabic}) {
        QDialog dialog(this);
        dialog.setWindowTitle(QStringLiteral("Formula sheet"));
        auto* layout = new QVBoxLayout(&dialog);
        auto* view = new QPlainTextEdit(&dialog);
        view->setPlainText(markdown);
        view->setReadOnly(true);
        view->setLayoutDirection(Qt::LeftToRight);
        layout->addWidget(view);
        auto* buttons = new QDialogButtonBox(QDialogButtonBox::Close, &dialog);
        buttons->addButton(QStringLiteral("SHEET .MD"), QDialogButtonBox::ActionRole);
        layout->addWidget(buttons);

        applyLanguage(dialog, language);
        if (view->toPlainText() != markdown) {
            std::cerr << "sigmos formula sheet: the pane did not keep the document\n";
            return false;
        }
        ++checked;
    }

    std::cout << "sigmos formula sheet: " << markdown.size() << " characters, "
              << checked << " languages, pane readable\n";
    return true;
}
