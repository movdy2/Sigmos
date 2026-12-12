#include "MainWindow.h"

#include "Components.h"
#include "Theme.h"
#include "WorkbenchPage.h"
#include "version.h"

#include <QAction>
#include <QKeySequence>
#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QMenu>
#include <QMenuBar>
#include <QMessageBox>
#include <QPushButton>
#include <QSizePolicy>
#include <QTimer>
#include <QVBoxLayout>
#include <QWidget>

#include <functional>

namespace math105::ui {
namespace {

QPushButton* makeNavItem(const QString& text, bool active, QWidget* parent) {
    auto* button = new QPushButton(text, parent);
    button->setObjectName(QStringLiteral("navItem"));
    button->setProperty("active", active);
    button->setCursor(Qt::PointingHandCursor);
    button->setCheckable(false);
    button->setMinimumHeight(40);
    button->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);
    button->setFocusPolicy(Qt::NoFocus);
    return button;
}

QLabel* makeNavSection(const QString& text, QWidget* parent) {
    auto* label = makeLabel(text.toUpper(), QStringLiteral("navSection"), parent);
    return label;
}

void addNavSpacing(QVBoxLayout* layout) {
    layout->addSpacing(6);
}

} // namespace

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle(QStringLiteral("MATH 105 Stats \u00b7 Workbench"));
    resize(1280, 800);
    setMinimumSize(1280, 760);

    auto* central = new QWidget(this);
    central->setObjectName(QStringLiteral("appRoot"));
    central->setAttribute(Qt::WA_StyledBackground, true);

    auto* layout = new QVBoxLayout(central);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(buildTitleBar());
    layout->addWidget(buildMenuRow());

    auto* workspace = new QWidget(central);
    workspace->setObjectName(QStringLiteral("workspace"));
    workspace->setAttribute(Qt::WA_StyledBackground, true);
    auto* workspaceLayout = new QHBoxLayout(workspace);
    workspaceLayout->setContentsMargins(0, 0, 0, 0);
    workspaceLayout->setSpacing(0);
    workspaceLayout->addWidget(buildSidebar());

    workbench_ = new WorkbenchPage(workspace);
    workspaceLayout->addWidget(workbench_, 1);
    layout->addWidget(workspace, 1);
    layout->addWidget(buildFooter());
    setCentralWidget(central);

    connect(workbench_, &WorkbenchPage::statusChanged, this,
            [this](const QString& text, const QString&) {
                statusLeft_->setText(QStringLiteral("ENGINE \u00b7 %1").arg(text));
            });
    connect(workbench_, &WorkbenchPage::datasetChanged, this, [this](const QString& label) {
        statusDataset_->setText(label.toUpper());
    });
    connect(workbench_, &WorkbenchPage::noticeRequested, this,
            [this](const QString& text) { showStatusNotice(text); });

    workbench_->initialize();
}

QWidget* MainWindow::buildTitleBar() {
    auto* bar = new QFrame(this);
    bar->setObjectName(QStringLiteral("titleBar"));
    bar->setFixedHeight(34);

    auto* layout = new QHBoxLayout(bar);
    layout->setContentsMargins(12, 0, 6, 0);
    layout->setSpacing(10);

    auto* mark = makeLabel(QStringLiteral("\u03a3"), QStringLiteral("appMark"), bar);
    mark->setAlignment(Qt::AlignCenter);
    layout->addWidget(mark);

    layout->addWidget(makeLabel(QStringLiteral("MATH 105 Stats"), QStringLiteral("appTitle"), bar));
    layout->addWidget(makeLabel(QStringLiteral("\u2014 lab_04.math105"),
                                QStringLiteral("appDocument"), bar));
    layout->addStretch();

    auto* minimize = new QPushButton(QStringLiteral("\u2013"), bar);
    auto* maximize = new QPushButton(QStringLiteral("\u25a1"), bar);
    auto* close = new QPushButton(QStringLiteral("\u2715"), bar);
    minimize->setObjectName(QStringLiteral("windowControl"));
    maximize->setObjectName(QStringLiteral("windowControl"));
    close->setObjectName(QStringLiteral("windowControlClose"));
    const auto controls = {minimize, maximize, close};
    for (auto* button : controls) {
        button->setFixedSize(24, 24);
        button->setCursor(Qt::ArrowCursor);
        button->setFocusPolicy(Qt::NoFocus);
        layout->addWidget(button);
    }

    connect(minimize, &QPushButton::clicked, this, [this] { showMinimized(); });
    connect(maximize, &QPushButton::clicked, this, [this] {
        setWindowState(isMaximized() ? Qt::WindowNoState : Qt::WindowMaximized);
    });
    connect(close, &QPushButton::clicked, this, [this] { close(); });

    return bar;
}

QWidget* MainWindow::buildMenuRow() {
    auto* row = new QFrame(this);
    row->setObjectName(QStringLiteral("appMenuBar"));
    row->setFixedHeight(26);

    auto* layout = new QHBoxLayout(row);
    layout->setContentsMargins(6, 0, 12, 0);
    layout->setSpacing(0);

    auto* bar = new QMenuBar(row);
    bar->setObjectName(QStringLiteral("appMenuBarWidget"));
    bar->setNativeMenuBar(false);
    bar->setSizePolicy(QSizePolicy::Preferred, QSizePolicy::Fixed);

    const auto addMenuAction = [this](QMenu* menu, const QString& text,
                                      const QKeySequence& shortcut,
                                      const std::function<void()>& handler) {
        auto* action = new QAction(text, this);
        if (!shortcut.isEmpty()) {
            action->setShortcut(shortcut);
        }
        connect(action, &QAction::triggered, this, handler);
        menu->addAction(action);
    };

    auto* fileMenu = bar->addMenu(tr("File"));
    addMenuAction(fileMenu, tr("Import score CSV\u2026"), QKeySequence(QKeySequence::Open),
                  [this] { workbench_->importCsv(); });
    addMenuAction(fileMenu, tr("Load lab04_scores.csv"), QKeySequence(QStringLiteral("Ctrl+L")),
                  [this] { workbench_->loadSampleDataset(); });
    fileMenu->addSeparator();
    addMenuAction(fileMenu, tr("Export report .md\u2026"), QKeySequence(QStringLiteral("Ctrl+E")),
                  [this] { workbench_->exportMarkdown(); });
    addMenuAction(fileMenu, tr("Export results .csv\u2026"),
                  QKeySequence(QStringLiteral("Ctrl+Shift+E")),
                  [this] { workbench_->exportCsv(); });
    fileMenu->addSeparator();
    addMenuAction(fileMenu, tr("Quit"), QKeySequence(QKeySequence::Quit), [this] { close(); });

    auto* editMenu = bar->addMenu(tr("Edit"));
    addMenuAction(editMenu, tr("Recalculate"), QKeySequence(QStringLiteral("F5")),
                  [this] { workbench_->runCalculation(); });
    addMenuAction(editMenu, tr("Reset inputs"), QKeySequence(QStringLiteral("Ctrl+R")),
                  [this] { workbench_->resetInputs(); });

    auto* dataMenu = bar->addMenu(tr("Data"));
    addMenuAction(dataMenu, tr("Use manual summary"), QKeySequence(),
                  [this] { workbench_->focusManualSummary(); });
    addMenuAction(dataMenu, tr("Score column summary"), QKeySequence(),
                  [this] { workbench_->focusCsvSummary(); });

    auto* helpMenu = bar->addMenu(tr("Help"));
    addMenuAction(helpMenu, tr("About MATH 105 Stats"), QKeySequence(),
                  [this] { showAbout(); });

    layout->addWidget(bar);
    layout->addStretch();

    layout->addWidget(makeLabel(QStringLiteral("lab_04 \u00b7 one-sample inference"),
                                QStringLiteral("menuHint"), row));

    return row;
}

QWidget* MainWindow::buildSidebar() {
    auto* sidebar = new QFrame(this);
    sidebar->setObjectName(QStringLiteral("sidebar"));
    sidebar->setFixedWidth(218);
    sidebar->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);

    auto* layout = new QVBoxLayout(sidebar);
    layout->setContentsMargins(12, 12, 12, 12);
    layout->setSpacing(4);

    auto* brand = new QWidget(sidebar);
    auto* brandLayout = new QHBoxLayout(brand);
    brandLayout->setContentsMargins(0, 0, 0, 0);
    brandLayout->setSpacing(10);

    auto* mark = makeLabel(QStringLiteral("\u03a3"), QStringLiteral("brandMark"), brand);
    mark->setAlignment(Qt::AlignCenter);
    mark->setFixedSize(28, 32);
    brandLayout->addWidget(mark);

    auto* brandText = new QWidget(brand);
    auto* brandTextLayout = new QVBoxLayout(brandText);
    brandTextLayout->setContentsMargins(0, 0, 0, 0);
    brandTextLayout->setSpacing(0);
    brandTextLayout->addWidget(
        makeLabel(QStringLiteral("MATH 105"), QStringLiteral("brandPrimary"), brandText));
    brandTextLayout->addWidget(
        makeLabel(QStringLiteral("STATS WORKBENCH"), QStringLiteral("brandSecondary"), brandText));
    brandLayout->addWidget(brandText);
    brandLayout->addStretch();
    layout->addWidget(brand);
    layout->addSpacing(14);

    layout->addWidget(makeNavSection(tr("Analysis"), sidebar));
    layout->addWidget(makeNavItem(tr("Workbench"), true, sidebar));
    layout->addWidget(makeNavItem(tr("Two-sample test \u00b7 soon"), false, sidebar));
    layout->addWidget(makeNavItem(tr("Distribution explorer"), false, sidebar));
    addNavSpacing(layout);

    layout->addWidget(makeNavSection(tr("Data"), sidebar));
    layout->addWidget(makeNavItem(tr("lab04_scores.csv"), false, sidebar));
    layout->addWidget(makeNavItem(tr("Import CSV\u2026"), false, sidebar));
    addNavSpacing(layout);

    layout->addStretch();

    layout->addWidget(makeDivider(sidebar));
    layout->addSpacing(4);
    layout->addWidget(makeLabel(QStringLiteral("v%1 \u00b7 %2")
                                    .arg(QString::fromLatin1(kVersion),
                                         QString::fromLatin1(kBuildCommit)),
                                QStringLiteral("sidebarMeta"), sidebar));
    layout->addWidget(makeLabel(QStringLiteral("normal CDF + Student t"),
                                QStringLiteral("sidebarMeta"), sidebar));

    // Navigation is intentionally honest about scope: only the workbench is live in lab 04.
    const auto navItems = sidebar->findChildren<QPushButton*>(QStringLiteral("navItem"));
    for (auto* item : navItems) {
        const QString text = item->text();
        connect(item, &QPushButton::clicked, this, [this, text] {
            if (text.startsWith(QStringLiteral("Workbench"))) {
                showStatusNotice(tr("Workbench \u00b7 one-sample hypothesis test"));
            } else if (text.startsWith(QStringLiteral("lab04_scores"))) {
                workbench_->loadSampleDataset();
            } else if (text.startsWith(QStringLiteral("Import CSV"))) {
                workbench_->importCsv();
            } else {
                showStatusNotice(
                    tr("%1 \u00b7 planned for the next lab, not part of lab_04").arg(text));
            }
        });
    }

    return sidebar;
}

QWidget* MainWindow::buildFooter() {
    auto* footer = new QFrame(this);
    footer->setObjectName(QStringLiteral("statusBar"));
    footer->setFixedHeight(26);

    auto* layout = new QHBoxLayout(footer);
    layout->setContentsMargins(16, 0, 16, 0);
    layout->setSpacing(12);

    engineCaption_ = QStringLiteral("ENGINE \u00b7 one-sample Z / t \u00b7 normal CDF + Student t");
    statusLeft_ = makeLabel(engineCaption_, QStringLiteral("statusText"), footer);
    layout->addWidget(statusLeft_);

    layout->addWidget(makeLabel(QStringLiteral("\u00b7"), QStringLiteral("statusText"), footer));

    statusDataset_ = makeLabel(QStringLiteral("MANUAL INPUT"), QStringLiteral("statusTextStrong"),
                               footer);
    layout->addWidget(statusDataset_);
    layout->addStretch();

    statusRight_ = makeLabel(
        QStringLiteral("MATH 105 Stats %1  \u00b7  build %2  \u00b7  %3")
            .arg(QString::fromLatin1(kVersion), QString::fromLatin1(kBuildCommit),
                 QString::fromLatin1(kBuildDate)),
        QStringLiteral("statusText"), footer);
    layout->addWidget(statusRight_);

    return footer;
}

void MainWindow::showStatusNotice(const QString& text) {
    statusLeft_->setText(text);
    QTimer::singleShot(6000, this, [this] {
        if (statusLeft_ != nullptr) {
            statusLeft_->setText(engineCaption_);
        }
    });
}

void MainWindow::showAbout() {
    QMessageBox::about(
        this, tr("About MATH 105 Stats"),
        tr("<b>MATH 105 Stats</b> %1<br/>"
           "Probability &amp; statistics workbench \u00b7 one-sample inference.<br/><br/>"
           "build %2 \u00b7 %3<br/>"
           "Qt-free core (math, CSV, report) + Qt 6 widgets.")
            .arg(QString::fromLatin1(kVersion), QString::fromLatin1(kBuildCommit),
                 QString::fromLatin1(kBuildDate)));
}

} // namespace math105::ui
