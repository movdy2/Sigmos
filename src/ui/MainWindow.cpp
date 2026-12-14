#include "MainWindow.h"

#include "design/DesignPreview.h"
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
#include <QCloseEvent>
#include <QButtonGroup>
#include <QIcon>
#include <QColor>
#include <QPainter>
#include <QMessageBox>
#include <QPushButton>
#include <QCoreApplication>
#include <QCryptographicHash>
#include <QFile>
#include <QFileDialog>
#include <QPlainTextEdit>
#include <QVBoxLayout>
#include <QDialogButtonBox>
#include <QDialog>
#include <QHash>
#include <QDir>
#include <QImage>
#include <QPixmap>
#include <QKeySequence>
#include <QShortcut>
#include <QStringList>

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <QTimer>
#include <QtGlobal>

namespace sigmos::ui {

namespace {

/// The glyph drawn twice: the guide's primary text for the resting button, and the canvas colour for
/// the checked one, where the accent plate sits behind it and #ebdbb2 on #458588 is thin.
QIcon navGlyph(const QString& path) {
    const QPixmap base(path);
    if (base.isNull()) {
        return QIcon(path);   // a null icon is what --smoke reports, and it should stay reportable
    }
    const QPixmap scaled = base.scaled(16, 16, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    QIcon icon(scaled);
    QPixmap on(scaled.size());
    on.fill(Qt::transparent);
    QPainter painter(&on);
    painter.drawPixmap(0, 0, scaled);
    painter.setCompositionMode(QPainter::CompositionMode_SourceIn);
    painter.fillRect(on.rect(), QColor(0x28, 0x28, 0x28));
    painter.end();
    icon.addPixmap(on, QIcon::Normal, QIcon::On);
    return icon;
}

}  // namespace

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

    restoreUiState();
    showStatus(engineCaption_, QStringLiteral("ready"));
    ui_->appDocument->setText(QStringLiteral("\u2014 %1").arg(QString::fromStdString(session_.title())));
    ui_->statusRight->setText(QStringLiteral("%1 %2")
                                  .arg(QString::fromLatin1(kAppName),
                                       QString::fromLatin1(kVersion)));
    setLanguage(language_);
}

namespace {

/// One fixed size for every screen: a grab of a resized window is what the baselines hold.
constexpr int kScreenWidth = 1360;
constexpr int kScreenHeight = 860;
/// The tolerance lives with the comparison in UiSupport.h, so the design screens are measured with
/// the same eye as the pages.
constexpr int kChannelTolerance = sigmos::ui::kScreenshotChannelTolerance;
constexpr double kMaxMovedPercent = sigmos::ui::kScreenshotMaxMovedPercent;

QString screenFileName(int page, sigmos::Language language) {
    return QStringLiteral("%1_%2.png")
        .arg(page, 2, 10, QLatin1Char('0'))
        .arg(language == sigmos::Language::Arabic ? QStringLiteral("ar") : QStringLiteral("en"));
}

} // namespace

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

void MainWindow::restoreUiState() {
    int page = 0;
    std::string value;
    if (database_ != nullptr && database_->isOpen() && database_->setting("ui.lastPage", value)) {
        bool ok = false;
        const int stored = QString::fromStdString(value).toInt(&ok);
        const int pages = static_cast<int>(navGroup_->buttons().size());
        if (ok && stored >= 0 && stored < pages) {
            page = stored;
        }
    }
    showPage(page);

    if (database_ != nullptr && database_->isOpen() && database_->setting("ui.geometry", value) &&
        !value.empty()) {
        restoreGeometry(QByteArray::fromBase64(QByteArray::fromStdString(value)));
    }
}

void MainWindow::saveUiState() {
    if (database_ == nullptr || !database_->isOpen()) {
        return;
    }
    database_->setSetting("ui.lastPage", std::to_string(ui_->pages->currentIndex()));
    database_->setSetting("ui.geometry", saveGeometry().toBase64().toStdString());
}

void MainWindow::closeEvent(QCloseEvent* event) {
    saveUiState();
    QMainWindow::closeEvent(event);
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

    // One glyph per entry, from the Lucide set in assets/icons/nav (ISC, recoloured to the
    // style guide's primary text), so the sidebar reads as a list of destinations and not as
    // six equal words.
    const QSize navIcon(16, 16);
    const struct { QPushButton* button; const char* icon; } navIcons[] = {
        {ui_->btnNavStudyHub, ":/icons/nav/study-hub.svg"},
        {ui_->btnNavHypothesis, ":/icons/nav/hypothesis.svg"},
        {ui_->btnNavAnalysis, ":/icons/nav/analysis.svg"},
        {ui_->btnNavProbability, ":/icons/nav/probability.svg"},
        {ui_->btnNavNotes, ":/icons/nav/notes.svg"},
        {ui_->btnNavSession, ":/icons/nav/session.svg"},
    };
    for (const auto& entry : navIcons) {
        entry.button->setIcon(navGlyph(QString::fromLatin1(entry.icon)));
        entry.button->setIconSize(navIcon);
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
    // A logged run that carries its inputs reopens the page that produced it and runs again.
    connect(studyHubPage_, &StudyHubPage::runRecallRequested, this,
            [this](const QString& area, const QString& payload) {
                const std::string text = sstr(payload);
                bool replayed = false;
                if (area == QStringLiteral("Formula solver")) {
                    showPage(0);
                    replayed = studyHubPage_->loadPayload(text);
                } else if (area == QStringLiteral("Hypothesis test")) {
                    showPage(1);
                    replayed = hypothesisPage_->loadPayload(text);
                } else if (area == QStringLiteral("Two-sample t-test") ||
                           area == QStringLiteral("Chi-square test") ||
                           area == QStringLiteral("Linear regression") ||
                           area == QStringLiteral("Estimation")) {
                    showPage(2);
                    replayed = analysisPage_->loadPayload(text);
                } else if (area == QStringLiteral("Probability Lab") ||
                           area == QStringLiteral("Sampling / CLT")) {
                    showPage(3);
                    replayed = probabilityPage_->loadPayload(text);
                } else if (area == QStringLiteral("Calculator")) {
                    showPage(4);
                    replayed = notesPage_->loadPayload(text);
                } else {
                    showNotice(QStringLiteral("%1 keeps no inputs to replay.").arg(area));
                    return;
                }
                if (!replayed) {
                    showNotice(QStringLiteral("This run's inputs could not be restored."));
                }
            });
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
    connect(ui_->actionFormulaSheet, &QAction::triggered, this, &MainWindow::showFormulaSheet);
    connect(ui_->actionDesignPreview, &QAction::triggered, this, &MainWindow::showDesignPreview);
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
    // Each page exports its own report. The Session page exports the whole session, the hub the
    // chapter on screen; the notes page has nothing to export, and says so instead of quietly
    // exporting whichever page the default branch used to jump to.
    switch (ui_->pages->currentIndex()) {
    case 0:
        studyHubPage_->exportChapter();
        break;
    case 1:
        hypothesisPage_->exportMarkdown();
        break;
    case 2:
        analysisPage_->exportMarkdown();
        break;
    case 3:
        probabilityPage_->exportMarkdown();
        break;
    case 4:
        showNotice(QStringLiteral("The notes have no export; the report and the log are on Session."));
        break;
    case 5:
        sessionPage_->exportCurrentSession();
        break;
    default:
        break;
    }
}

void MainWindow::resetActivePage() {
    switch (ui_->pages->currentIndex()) {
    case 0:
        studyHubPage_->resetSolver();
        break;
    case 1:
        hypothesisPage_->resetInputs();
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
    case 5:
        showNotice(QStringLiteral("The session page keeps no inputs to reset."));
        break;
    default:
        break;
    }
}

} // namespace sigmos::ui
