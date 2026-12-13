#include "MainWindow.h"

#include "ui_MainWindow.h"

#include "HypothesisPage.h"
#include "NotesPage.h"
#include "ProbabilityLabPage.h"
#include "SessionPage.h"
#include "SessionStore.h"
#include "Theme.h"
#include "UiSupport.h"
#include "version.h"

#include <QAbstractButton>
#include <QButtonGroup>
#include <QMessageBox>
#include <QPushButton>
#include <QTimer>
#include <QtGlobal>

namespace sigmos::ui {

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent), ui_(new Ui::MainWindow) {
    ui_->setupUi(this);
    setWindowTitle(QStringLiteral("Sigmos \u00b7 Math 105 Probability & Statistics"));
    engineCaption_ = ui_->statusLeft->text();

    buildPages();
    connectSignals();
    connectActions();
    refreshSidebar();

    showPage(0);
    ui_->btnNavHypothesis->setChecked(true);
    showStatus(engineCaption_, QStringLiteral("ready"));
    ui_->appDocument->setText(QStringLiteral("\u2014 %1").arg(QString::fromStdString(session_.title())));
    ui_->statusRight->setText(QStringLiteral("%1 %2")
                                  .arg(QString::fromLatin1(kAppName),
                                       QString::fromLatin1(kVersion)));
}

MainWindow::~MainWindow() {
    delete ui_;
}

void MainWindow::buildPages() {
    hypothesisPage_ = new HypothesisPage(this);
    probabilityPage_ = new ProbabilityLabPage(this);
    notesPage_ = new NotesPage(this);
    sessionPage_ = new SessionPage(this);

    hypothesisPage_->attachSession(&session_);
    probabilityPage_->attachSession(&session_);
    notesPage_->attachSession(&session_);
    sessionPage_->attachSession(&session_);
    notesPage_->refreshFromSession();

    ui_->pages->addWidget(hypothesisPage_);
    ui_->pages->addWidget(probabilityPage_);
    ui_->pages->addWidget(notesPage_);
    ui_->pages->addWidget(sessionPage_);

    navGroup_ = new QButtonGroup(this);
    navGroup_->setExclusive(true);
    navGroup_->addButton(ui_->btnNavHypothesis, 0);
    navGroup_->addButton(ui_->btnNavProbability, 1);
    navGroup_->addButton(ui_->btnNavNotes, 2);
    navGroup_->addButton(ui_->btnNavSession, 3);
    for (QPushButton* button : {ui_->btnNavHypothesis, ui_->btnNavProbability, ui_->btnNavNotes,
                               ui_->btnNavSession}) {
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

    connect(hypothesisPage_, &HypothesisPage::statusChanged, this, &MainWindow::showStatus);
    connect(hypothesisPage_, &HypothesisPage::datasetChanged, this, [this](const QString& label) {
        ui_->statusDataset->setText(label);
    });
    connect(hypothesisPage_, &HypothesisPage::noticeRequested, this, &MainWindow::showNotice);
    connect(probabilityPage_, &ProbabilityLabPage::statusChanged, this, &MainWindow::showStatus);
    connect(probabilityPage_, &ProbabilityLabPage::noticeRequested, this, &MainWindow::showNotice);
    connect(notesPage_, &NotesPage::statusChanged, this, &MainWindow::showStatus);
    connect(notesPage_, &NotesPage::noticeRequested, this, &MainWindow::showNotice);
    connect(sessionPage_, &SessionPage::statusChanged, this, &MainWindow::showStatus);
    connect(sessionPage_, &SessionPage::noticeRequested, this, &MainWindow::showNotice);

    // Any page that writes to the session refreshes the sidebar counters and the Session page.
    connect(hypothesisPage_, &HypothesisPage::runRecorded, this, &MainWindow::refreshWorkspace);
    connect(probabilityPage_, &ProbabilityLabPage::runRecorded, this,
            &MainWindow::refreshWorkspace);
    connect(notesPage_, &NotesPage::sessionChanged, this, &MainWindow::refreshWorkspace);
    connect(sessionPage_, &SessionPage::sessionChanged, this, &MainWindow::refreshWorkspace);
    connect(sessionPage_, &SessionPage::sessionLoaded, this, [this] {
        notesPage_->refreshFromSession();
        refreshWorkspace();
        ui_->appDocument->setText(
            QStringLiteral("\u2014 %1").arg(QString::fromStdString(session_.title())));
    });
}

void MainWindow::connectActions() {
    connect(ui_->actionImportCsv, &QAction::triggered, this, [this] {
        showPage(0);
        hypothesisPage_->importCsv();
    });
    connect(ui_->actionLoadSample, &QAction::triggered, this, [this] {
        showPage(0);
        hypothesisPage_->loadSampleDataset();
    });
    connect(ui_->actionSaveSession, &QAction::triggered, this, [this] {
        notesPage_->flushToSession();
        showPage(3);
        sessionPage_->saveSessionFile();
    });
    connect(ui_->actionOpenSession, &QAction::triggered, this, [this] {
        showPage(3);
        sessionPage_->refreshFileList();
        sessionPage_->openSelectedSession();
    });
    connect(ui_->actionExportMarkdown, &QAction::triggered, this, &MainWindow::exportActivePage);
    connect(ui_->actionPrintReport, &QAction::triggered, this, [this] {
        notesPage_->flushToSession();
        sessionPage_->refreshReport();
        showPage(3);
        sessionPage_->printReport();
    });
    connect(ui_->actionQuit, &QAction::triggered, this, &QWidget::close);
    connect(ui_->actionRecalculate, &QAction::triggered, this, [this] {
        if (ui_->pages->currentIndex() == 0) {
            showPage(0);
            hypothesisPage_->runCalculation();
        } else {
            showPage(1);
            probabilityPage_->calculate();
        }
    });
    connect(ui_->actionResetInputs, &QAction::triggered, this, &MainWindow::resetActivePage);
    connect(ui_->actionShowHypothesis, &QAction::triggered, this, [this] { showPage(0); });
    connect(ui_->actionShowProbability, &QAction::triggered, this, [this] { showPage(1); });
    connect(ui_->actionShowNotes, &QAction::triggered, this, [this] { showPage(2); });
    connect(ui_->actionShowSession, &QAction::triggered, this, [this] { showPage(3); });
    connect(ui_->actionAbout, &QAction::triggered, this, &MainWindow::showAbout);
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
    if (index == 3) {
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
    const QString text =
        QStringLiteral("<b>%1 %2</b><br>MATH 105 probability &amp; statistics workbench.<br><br>"
                       "One-sample Z / t tests, normal · binomial · Poisson probabilities, "
                       "sampling and CLT simulation, LaTeX notes, scientific calculator, "
                       "session files and Markdown / CSV / print export.<br><br>"
                       "Build %3 (%4) · Qt %5<br>Core engine tested with ctest, no GUI required.")
            .arg(QString::fromLatin1(kAppName), QString::fromLatin1(kVersion),
                 QString::fromLatin1(kBuildCommit), QString::fromLatin1(kBuildDate),
                 QString::fromLatin1(qVersion()));
    QMessageBox::about(this, QStringLiteral("About Sigmos"), text);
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
}

void MainWindow::exportActivePage() {
    switch (ui_->pages->currentIndex()) {
    case 1:
        probabilityPage_->exportMarkdown();
        break;
    case 3:
        sessionPage_->exportCurrentSession();
        break;
    default:
        showPage(0);
        hypothesisPage_->exportMarkdown();
        break;
    }
}

void MainWindow::resetActivePage() {
    switch (ui_->pages->currentIndex()) {
    case 1:
        probabilityPage_->resetInputs();
        break;
    case 2:
        notesPage_->clearCalculator();
        break;
    default:
        showPage(0);
        hypothesisPage_->resetInputs();
        break;
    }
}

} // namespace sigmos::ui
