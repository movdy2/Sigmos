#include "MainWindow.h"

#include "DistributionChart.h"
#include "LatexPreview.h"
#include "ProbabilityChart.h"

#include "ui_MainWindow.h"

#include "AnalysisPage.h"
#include "HypothesisPage.h"
#include "StudyHubPage.h"
#include "NotesPage.h"
#include "ProbabilityLabPage.h"
#include "SessionPage.h"
#include "Database.h"
#include "FormulaSheet.h"
#include "I18n.h"
#include "SessionStore.h"
#include "StudyContent.h"
#include "Theme.h"
#include "UiSupport.h"
#include "version.h"

#include <QAbstractButton>
#include <QButtonGroup>
#include <QMessageBox>
#include <QPushButton>
#include <QPushButton>
#include <QCoreApplication>
#include <QKeySequence>
#include <QShortcut>
#include <QStringList>

#include <iostream>
#include <QTimer>
#include <QtGlobal>

namespace sigmos::ui {

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent), ui_(new Ui::MainWindow) {
    ui_->setupUi(this);
    setWindowTitle(QStringLiteral("Sigmos \u00b7 Math 105 Probability & Statistics"));
    engineCaption_ = ui_->statusLeft->text();
    language_ = loadLanguage();

    openDatabase();
    buildPages();
    connectSignals();
    connectActions();
    refreshSidebar();

    showPage(0);
    ui_->btnNavStudyHub->setChecked(true);
    showStatus(engineCaption_, QStringLiteral("ready"));
    ui_->appDocument->setText(QStringLiteral("\u2014 %1").arg(QString::fromStdString(session_.title())));
    ui_->statusRight->setText(QStringLiteral("%1 %2")
                                  .arg(QString::fromLatin1(kAppName),
                                       QString::fromLatin1(kVersion)));
    setLanguage(language_);
}

bool MainWindow::smokeVisitPages() {
    const sigmos::Language saved = language_;
    const int pages = static_cast<int>(navGroup_->buttons().size());
    for (int index = 0; index < pages; ++index) {
        showPage(index);
        QCoreApplication::processEvents();
        if (index != 5) {
            resetActivePage();
            QCoreApplication::processEvents();
        }
    }

    setLanguage(sigmos::Language::Arabic);
    QCoreApplication::processEvents();
    setLanguage(sigmos::Language::English);
    QCoreApplication::processEvents();
    setLanguage(saved);

    showPage(0);
    QCoreApplication::processEvents();

    // The widgets the last few batches added: a renamed field or a dropped form shows up here.
    const QStringList widgets = {
        QStringLiteral("expRateEdit"),   QStringLiteral("fDf2Edit"),
        QStringLiteral("estKindCombo"),  QStringLiteral("estMarginEdit"),
        QStringLiteral("residualTable"), QStringLiteral("tablesText"),
        QStringLiteral("btnExportChapter"), QStringLiteral("btnExportRunsCsv")};
    for (const QString& name : widgets) {
        if (findChild<QWidget*>(name) == nullptr) {
            std::cerr << "sigmos smoke: missing widget " << name.toStdString() << '\n';
            return false;
        }
    }

    // Painted canvases expose nothing on their own, so they must carry a description. They are
    // found by type: the Designer names the instances `chart`, not the names the classes set.
    const QList<QWidget*> canvases = {findChild<ProbabilityChart*>(),
                                      findChild<DistributionChart*>(),
                                      findChild<LatexPreview*>()};
    const QStringList labels = {QStringLiteral("ProbabilityChart"),
                                QStringLiteral("DistributionChart"),
                                QStringLiteral("LatexPreview")};
    for (int index = 0; index < canvases.size(); ++index) {
        const QWidget* canvas = canvases.at(index);
        if (canvas == nullptr || canvas->accessibleName().isEmpty() ||
            canvas->accessibleDescription().isEmpty()) {
            std::cerr << "sigmos smoke: " << labels.at(index).toStdString()
                      << " has no accessible name or description\n";
            return false;
        }
    }
    return true;
}

void MainWindow::openDatabase() {
    database_ = std::make_unique<sigmos::data::Database>();
    std::string error;
    if (!database_->open(sigmos::data::Database::defaultPath(), &error)) {
        database_.reset();
        return;
    }
    if (!database_->prepare(sigmos::formulaSheet(), sigmos::studyChapters(), &error)) {
        database_.reset();
    }
}

void MainWindow::persistSession() {
    if (database_ == nullptr || !database_->isOpen()) {
        return;
    }
    database_->saveSession(session_);
}

void MainWindow::setLanguage(sigmos::Language language) {
    language_ = language;
    applyLanguage(*this, language_);
    saveLanguage(language_);

    // The action always names the language it switches to, so it is set after the walk.
    const sigmos::Language other = language_ == sigmos::Language::Arabic
                                       ? sigmos::Language::English
                                       : sigmos::Language::Arabic;
    ui_->actionLanguage->setText(
        QString::fromStdString(sigmos::languageName(other)));
    showStatus(engineCaption_, QStringLiteral("ready"));
}

void MainWindow::toggleLanguage() {
    setLanguage(language_ == sigmos::Language::Arabic ? sigmos::Language::English
                                                      : sigmos::Language::Arabic);
}

MainWindow::~MainWindow() {
    delete ui_;
}

void MainWindow::buildPages() {
    studyHubPage_ = new StudyHubPage(this);
    hypothesisPage_ = new HypothesisPage(this);
    analysisPage_ = new AnalysisPage(this);
    probabilityPage_ = new ProbabilityLabPage(this);
    notesPage_ = new NotesPage(this);
    sessionPage_ = new SessionPage(this);

    studyHubPage_->attachSession(&session_);
    if (database_ != nullptr) {
        // The database is the runtime source of truth; the compiled catalogue only seeded it.
        studyHubPage_->setCatalogue(database_->formulas(), database_->chapters());
    }
    hypothesisPage_->attachSession(&session_);
    analysisPage_->attachSession(&session_);
    probabilityPage_->attachSession(&session_);
    notesPage_->attachSession(&session_);
    sessionPage_->attachSession(&session_);
    notesPage_->refreshFromSession();

    ui_->pages->addWidget(studyHubPage_);
    ui_->pages->addWidget(hypothesisPage_);
    ui_->pages->addWidget(analysisPage_);
    ui_->pages->addWidget(probabilityPage_);
    ui_->pages->addWidget(notesPage_);
    ui_->pages->addWidget(sessionPage_);

    navGroup_ = new QButtonGroup(this);
    navGroup_->setExclusive(true);
    navGroup_->addButton(ui_->btnNavStudyHub, 0);
    navGroup_->addButton(ui_->btnNavHypothesis, 1);
    navGroup_->addButton(ui_->btnNavAnalysis, 2);
    navGroup_->addButton(ui_->btnNavProbability, 3);
    navGroup_->addButton(ui_->btnNavNotes, 4);
    navGroup_->addButton(ui_->btnNavSession, 5);
    for (QPushButton* button : {ui_->btnNavStudyHub, ui_->btnNavHypothesis,
                               ui_->btnNavProbability, ui_->btnNavNotes, ui_->btnNavSession}) {
        button->setCheckable(true);
        button->setProperty("active", QStringLiteral("false"));
    }
}

void MainWindow::connectSignals() {
    connect(navGroup_, &QButtonGroup::idClicked, this, [this](int id) { showPage(id); });

    connect(ui_->btnMinimize, &QPushButton::clicked, this, &QWidget::showMinimized);
    connect(ui_->btnMaximize, &QPushButton::clicked, this, [this] {
        isMaximized() ? showNormal() : showMaximized();
    });
    connect(ui_->btnClose, &QPushButton::clicked, this, &QWidget::close);

    connect(studyHubPage_, &StudyHubPage::navigateRequested, this, [this](int index) { showPage(index); });
    connect(studyHubPage_, &StudyHubPage::statusChanged, this, &MainWindow::showStatus);
    connect(studyHubPage_, &StudyHubPage::noticeRequested, this, &MainWindow::showNotice);

    connect(hypothesisPage_, &HypothesisPage::statusChanged, this, &MainWindow::showStatus);
    connect(hypothesisPage_, &HypothesisPage::datasetChanged, this, [this](const QString& label) {
        ui_->statusDataset->setText(label);
    });
    connect(hypothesisPage_, &HypothesisPage::noticeRequested, this, &MainWindow::showNotice);
    connect(analysisPage_, &AnalysisPage::statusChanged, this, &MainWindow::showStatus);
    connect(analysisPage_, &AnalysisPage::noticeRequested, this, &MainWindow::showNotice);
    connect(analysisPage_, &AnalysisPage::runRecorded, this, &MainWindow::refreshWorkspace);
    connect(probabilityPage_, &ProbabilityLabPage::statusChanged, this, &MainWindow::showStatus);
    connect(probabilityPage_, &ProbabilityLabPage::noticeRequested, this, &MainWindow::showNotice);
    connect(notesPage_, &NotesPage::statusChanged, this, &MainWindow::showStatus);
    connect(notesPage_, &NotesPage::noticeRequested, this, &MainWindow::showNotice);
    connect(sessionPage_, &SessionPage::statusChanged, this, &MainWindow::showStatus);
    connect(sessionPage_, &SessionPage::noticeRequested, this, &MainWindow::showNotice);

    // Any page that writes to the session refreshes the sidebar counters and the Session page.
    connect(studyHubPage_, &StudyHubPage::runRecorded, this, &MainWindow::refreshWorkspace);
    connect(studyHubPage_, &StudyHubPage::sessionChanged, this, &MainWindow::refreshWorkspace);
    connect(hypothesisPage_, &HypothesisPage::runRecorded, this, &MainWindow::refreshWorkspace);
    connect(probabilityPage_, &ProbabilityLabPage::runRecorded, this,
            &MainWindow::refreshWorkspace);
    connect(notesPage_, &NotesPage::sessionChanged, this, &MainWindow::refreshWorkspace);
    connect(sessionPage_, &SessionPage::sessionChanged, this, &MainWindow::refreshWorkspace);
    connect(sessionPage_, &SessionPage::sessionLoaded, this, [this] {
        notesPage_->refreshFromSession();
        studyHubPage_->refresh();
        refreshWorkspace();
        ui_->appDocument->setText(
            QStringLiteral("\u2014 %1").arg(QString::fromStdString(session_.title())));
    });
}

void MainWindow::connectActions() {
    connect(ui_->actionImportCsv, &QAction::triggered, this, [this] {
        showPage(1);
        hypothesisPage_->importCsv();
    });
    connect(ui_->actionLoadSample, &QAction::triggered, this, [this] {
        showPage(1);
        hypothesisPage_->loadSampleDataset();
    });
    connect(ui_->actionSaveSession, &QAction::triggered, this, [this] {
        notesPage_->flushToSession();
        showPage(4);
        sessionPage_->saveSessionFile();
    });
    connect(ui_->actionOpenSession, &QAction::triggered, this, [this] {
        showPage(4);
        sessionPage_->refreshFileList();
        sessionPage_->openSelectedSession();
    });
    connect(ui_->actionExportMarkdown, &QAction::triggered, this, &MainWindow::exportActivePage);
    connect(ui_->actionPrintReport, &QAction::triggered, this, [this] {
        notesPage_->flushToSession();
        sessionPage_->refreshReport();
        showPage(4);
        sessionPage_->printReport();
    });
    connect(ui_->actionQuit, &QAction::triggered, this, &QWidget::close);
    connect(ui_->actionRecalculate, &QAction::triggered, this, [this] {
        if (ui_->pages->currentIndex() == 1) {
            hypothesisPage_->runCalculation();
        } else if (ui_->pages->currentIndex() == 2) {
            analysisPage_->run();
        } else if (ui_->pages->currentIndex() == 3) {
            probabilityPage_->calculate();
        } else {
            showPage(0);
            studyHubPage_->solve();
        }
    });
    connect(ui_->actionResetInputs, &QAction::triggered, this, &MainWindow::resetActivePage);
    // Keyboard: Ctrl+F reaches the hub search from any page, Ctrl+Shift+E exports the active page.
    auto* find = new QShortcut(QKeySequence::Find, this);
    connect(find, &QShortcut::activated, this, [this] {
        showPage(0);
        studyHubPage_->focusSearch();
    });
    auto* exportShortcut = new QShortcut(QKeySequence(QStringLiteral("Ctrl+Shift+E")), this);
    connect(exportShortcut, &QShortcut::activated, this, &MainWindow::exportActivePage);
    connect(ui_->actionShowStudyHub, &QAction::triggered, this, [this] { showPage(0); });
    connect(ui_->actionShowHypothesis, &QAction::triggered, this, [this] { showPage(1); });
    connect(ui_->actionShowAnalysis, &QAction::triggered, this, [this] { showPage(2); });
    connect(ui_->actionShowProbability, &QAction::triggered, this, [this] { showPage(3); });
    connect(ui_->actionShowNotes, &QAction::triggered, this, [this] { showPage(4); });
    connect(ui_->actionShowSession, &QAction::triggered, this, [this] { showPage(5); });
    connect(ui_->actionAbout, &QAction::triggered, this, &MainWindow::showAbout);
    connect(ui_->actionLanguage, &QAction::triggered, this, &MainWindow::toggleLanguage);
}

void MainWindow::showPage(int index) {
    ui_->pages->setCurrentIndex(index);
    if (QAbstractButton* button = navGroup_->button(index)) {
        button->setChecked(true);
    }
    const int count = static_cast<int>(navGroup_->buttons().size());
    for (int position = 0; position < count; ++position) {
        QPushButton* button = qobject_cast<QPushButton*>(navGroup_->button(position));
        if (button == nullptr) {
            continue;
        }
        setState(button, "active", position == index ? QStringLiteral("true")
                                                     : QStringLiteral("false"));
    }
    if (index == 5) {
        notesPage_->flushToSession();
        sessionPage_->refreshRuns();
        sessionPage_->refreshReport();
    }
}

void MainWindow::showStatus(const QString& text, const QString& state) {
    ui_->statusLeft->setText(text);
    ui_->statusLeft->setProperty("state", state);
    repolish(ui_->statusLeft);
}

void MainWindow::showNotice(const QString& text) {
    ui_->statusRight->setText(text);
    QTimer::singleShot(6000, this, [this] {
        ui_->statusRight->setText(QStringLiteral("%1 %2")
                                      .arg(QString::fromLatin1(kAppName),
                                           QString::fromLatin1(kVersion)));
    });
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

void MainWindow::refreshSidebar() {
    ui_->sidebarMeta->setText(QStringLiteral("%1 run(s) \u00b7 %2 equation(s)")
                                  .arg(session_.runCount())
                                  .arg(session_.equations().size()));
    ui_->sessionTitle->setText(QString::fromStdString(session_.title()));
    ui_->sidebarBuild->setText(QStringLiteral("build %1 \u00b7 Qt %2")
                                   .arg(QString::fromLatin1(kBuildCommit),
                                        QString::fromLatin1(qVersion())));
    ui_->statusDataset->setText(QStringLiteral("%1 run(s) saved").arg(session_.runCount()));
}

void MainWindow::refreshWorkspace() {
    refreshSidebar();
    studyHubPage_->refresh();
    persistSession();
}

void MainWindow::exportActivePage() {
    switch (ui_->pages->currentIndex()) {
    case 2:
        analysisPage_->exportMarkdown();
        break;
    case 3:
        probabilityPage_->exportMarkdown();
        break;
    case 5:
        sessionPage_->exportCurrentSession();
        break;
    default:
        showPage(1);
        hypothesisPage_->exportMarkdown();
        break;
    }
}

void MainWindow::resetActivePage() {
    switch (ui_->pages->currentIndex()) {
    case 0:
        studyHubPage_->resetSolver();
        break;
    case 2:
        analysisPage_->reset();
        break;
    case 3:
        probabilityPage_->resetInputs();
        break;
    case 4:
        notesPage_->clearCalculator();
        break;
    default:
        showPage(1);
        hypothesisPage_->resetInputs();
        break;
    }
}

} // namespace sigmos::ui
