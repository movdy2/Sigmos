#include "MainWindow.h"

#include "Components.h"
#include "Theme.h"
#include "WorkbenchPage.h"
#include "version.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QTimer>
#include <QVBoxLayout>

namespace math105::ui {

MainWindow::MainWindow(QWidget* parent) : QMainWindow(parent) {
    setWindowTitle(QStringLiteral("MATH 105 Stats \u00b7 Workbench"));
    resize(1440, 900);
    setMinimumSize(1180, 780);

    auto* central = new QWidget(this);
    central->setObjectName(QStringLiteral("appRoot"));
    central->setAttribute(Qt::WA_StyledBackground, true);

    auto* layout = new QVBoxLayout(central);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);
    layout->addWidget(buildHeader());

    workbench_ = new WorkbenchPage(central);
    layout->addWidget(workbench_, 1);
    layout->addWidget(buildFooter());
    setCentralWidget(central);

    connect(workbench_, &WorkbenchPage::statusChanged, this,
            [this](const QString& text, const QString& state) { setBadge(text, state); });
    connect(workbench_, &WorkbenchPage::datasetChanged, this, [this](const QString& label) {
        datasetChip_->setText(label.toUpper());
        statusDataset_->setText(label.toUpper());
    });
    connect(workbench_, &WorkbenchPage::noticeRequested, this, [this](const QString& text) {
        statusLeft_->setText(text);
        QTimer::singleShot(6000, this, [this] { statusLeft_->setText(engineCaption_); });
    });

    workbench_->initialize();
}

QWidget* MainWindow::buildHeader() {
    auto* header = new QFrame(this);
    header->setObjectName(QStringLiteral("appHeader"));
    header->setFixedHeight(64);

    auto* layout = new QHBoxLayout(header);
    layout->setContentsMargins(20, 0, 20, 0);
    layout->setSpacing(16);

    auto* brand = new QWidget(header);
    auto* brandLayout = new QVBoxLayout(brand);
    brandLayout->setContentsMargins(0, 0, 0, 0);
    brandLayout->setSpacing(0);
    brandLayout->addWidget(makeLabel(QStringLiteral("MATH 105"), QStringLiteral("brandPrimary"),
                                     brand));
    brandLayout->addWidget(makeLabel(QStringLiteral("STATS  WORKBENCH"),
                                     QStringLiteral("brandSecondary"), brand));
    layout->addWidget(brand);

    auto* divider = new QFrame(header);
    divider->setObjectName(QStringLiteral("headerDivider"));
    divider->setFixedSize(1, 34);
    layout->addWidget(divider);

    layout->addWidget(makeLabel(
        QStringLiteral("PROBABILITY & STATISTICS  /  LAB 04  /  NORMAL DISTRIBUTION & ONE-SAMPLE TEST"),
        QStringLiteral("breadcrumb"), header));
    layout->addStretch();

    datasetChip_ = makeChip(QStringLiteral("MANUAL INPUT"), header);
    datasetChip_->setObjectName(QStringLiteral("datasetChip"));
    layout->addWidget(datasetChip_);

    statusBadge_ = new QLabel(QStringLiteral("READY"), header);
    statusBadge_->setObjectName(QStringLiteral("statusBadge"));
    statusBadge_->setProperty("state", QStringLiteral("ready"));
    statusBadge_->setAlignment(Qt::AlignCenter);
    statusBadge_->setMinimumHeight(24);
    layout->addWidget(statusBadge_);

    layout->addWidget(makeLabel(QStringLiteral("v%1").arg(QString::fromLatin1(kVersion)),
                                QStringLiteral("versionTag"), header));

    return header;
}

QWidget* MainWindow::buildFooter() {
    auto* footer = new QFrame(this);
    footer->setObjectName(QStringLiteral("statusBar"));
    footer->setFixedHeight(30);

    auto* layout = new QHBoxLayout(footer);
    layout->setContentsMargins(18, 0, 18, 0);
    layout->setSpacing(12);

    engineCaption_ = QStringLiteral("ENGINE \u00b7 one-sample Z / t \u00b7 normal CDF + Student t");
    statusLeft_ = makeLabel(engineCaption_, QStringLiteral("statusText"), footer);
    layout->addWidget(statusLeft_);

    auto* dot = makeLabel(QStringLiteral("\u00b7"), QStringLiteral("statusText"), footer);
    layout->addWidget(dot);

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

void MainWindow::setBadge(const QString& text, const QString& state) {
    statusBadge_->setText(text);
    statusBadge_->setProperty("state", state);
    repolish(statusBadge_);
}

} // namespace math105::ui
