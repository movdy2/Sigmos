#include "SessionPage.h"

#include "ui_SessionPage.h"

#include "I18n.h"
#include "Report.h"
#include "Theme.h"
#include "UiSupport.h"

#include <QDate>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QAbstractItemView>
#include <QFontMetricsF>
#include <QHeaderView>
#include <QPainter>
#include <QListWidgetItem>
#include <QMessageBox>
#include <QPrintDialog>
#include <QPrinter>
#include <QTableWidgetItem>
#include <QTextStream>
#include <QTime>

namespace sigmos::ui {
namespace {

QString fmt(const std::string& text) {
    return QString::fromStdString(text);
}

} // namespace

SessionPage::SessionPage(QWidget* parent) : QWidget(parent), ui_(new Ui::SessionPage) {
    ui_->setupUi(this);

    ui_->runsTable->setColumnCount(4);
    ui_->runsTable->setHorizontalHeaderLabels({QStringLiteral("AREA"), QStringLiteral("DESCRIPTION"),
                                               QStringLiteral("RESULT"), QStringLiteral("STATE")});
    ui_->runsTable->horizontalHeader()->setStretchLastSection(false);
    ui_->runsTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    ui_->runsTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);
    ui_->runsTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);
    ui_->runsTable->horizontalHeader()->setSectionResizeMode(3, QHeaderView::ResizeToContents);
    ui_->runsTable->verticalHeader()->setVisible(false);
    ui_->runsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui_->runsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    connectSignals();
    refreshRuns();
    refreshFileList();
    refreshReport();
    setStatusLine(QStringLiteral("no session saved"));
}

SessionPage::~SessionPage() {
    delete ui_;
}

void SessionPage::attachSession(sigmos::Session* session) {
    session_ = session;
    refreshRuns();
    refreshReport();
}

void SessionPage::connectSignals() {
    connect(ui_->btnRemoveRun, &QPushButton::clicked, this, &SessionPage::removeSelectedRun);
    connect(ui_->btnClearRuns, &QPushButton::clicked, this, &SessionPage::clearRuns);
    connect(ui_->btnSaveSession, &QPushButton::clicked, this, &SessionPage::saveSessionFile);
    connect(ui_->btnRefreshSessions, &QPushButton::clicked, this, [this] { refreshFileList(); });
    connect(ui_->btnOpenSession, &QPushButton::clicked, this, &SessionPage::openSelectedSession);
    connect(ui_->btnDeleteSession, &QPushButton::clicked, this, &SessionPage::deleteSelectedSession);
    connect(ui_->btnExportSession, &QPushButton::clicked, this, &SessionPage::exportCurrentSession);
    connect(ui_->btnExportRunsCsv, &QPushButton::clicked, this, &SessionPage::exportRunsCsv);
    connect(ui_->btnExportWorkbook, &QPushButton::clicked, this, &SessionPage::exportWorkbook);
    connect(ui_->btnPrintSession, &QPushButton::clicked, this, &SessionPage::printReport);
    connect(ui_->sessionList, &QListWidget::itemDoubleClicked, this,
            [this](QListWidgetItem*) { openSelectedSession(); });
}

QString SessionPage::timestamp() const {
    // A screen that prints the current minute can never match a baseline, so the headless modes pin
    // the clock before the window is built (`SIGMOS_TIMESTAMP`).
    const QByteArray pinned = qgetenv("SIGMOS_TIMESTAMP");
    if (!pinned.isEmpty()) {
        return QString::fromUtf8(pinned);
    }
    return QDate::currentDate().toString(QStringLiteral("yyyy-MM-dd")) + QStringLiteral(" ") +
           QTime::currentTime().toString(QStringLiteral("HH:mm"));
}

void SessionPage::setStatusLine(const QString& text) {
    ui_->statusLabel->setText(text);
}

void SessionPage::refreshRuns() {
    const int previousRow = ui_->runsTable->currentRow();
    ui_->runsTable->setRowCount(0);
    if (session_ == nullptr) {
        return;
    }
    int row = 0;
    for (const RunRecord& run : session_->runs()) {
        ui_->runsTable->insertRow(row);
        auto* area = new QTableWidgetItem(fmt(run.area));
        auto* description = new QTableWidgetItem(fmt(run.description));
        auto* result = new QTableWidgetItem(fmt(run.result));
        auto* state = new QTableWidgetItem(run.valid ? QStringLiteral("OK") : QStringLiteral("ERROR"));
        area->setData(Qt::UserRole, run.id);
        if (!run.valid) {
            state->setForeground(Palette::red());
        } else {
            state->setForeground(Palette::green());
        }
        ui_->runsTable->setItem(row, 0, area);
        ui_->runsTable->setItem(row, 1, description);
        ui_->runsTable->setItem(row, 2, result);
        ui_->runsTable->setItem(row, 3, state);
        ++row;
    }
    if (previousRow >= 0 && previousRow < ui_->runsTable->rowCount()) {
        ui_->runsTable->selectRow(previousRow);
    }
    setStatusLine(QStringLiteral("%1 saved run(s)").arg(ui_->runsTable->rowCount()));
}

void SessionPage::refreshFileList() {
    std::string error;
    files_ = data::listSessions(&error);
    ui_->sessionList->clear();
    for (const data::SessionFile& file : files_) {
        auto* item = new QListWidgetItem(
            QStringLiteral("%1  \u00b7  %2 run(s)  \u00b7  %3")
                .arg(fmt(file.name))
                .arg(file.runs)
                .arg(fmt(file.modified)));
        item->setData(Qt::UserRole, fmt(file.path));
        ui_->sessionList->addItem(item);
    }
    if (files_.empty()) {
        const sigmos::Language language = loadLanguage();
        QString message;
        if (error.empty()) {
            message = localized(
                QStringLiteral("No saved session files yet. Use SAVE SESSION to create one."), language);
        } else {
            message = localized(QStringLiteral("Could not list saved sessions: %1"), language)
                          .arg(fmt(error));
        }
        auto* emptyItem = new QListWidgetItem(message);
        emptyItem->setFlags(Qt::NoItemFlags);
        emptyItem->setForeground(Palette::dim());
        emptyItem->setToolTip(message);
        ui_->sessionList->addItem(emptyItem);
    }
    if (!error.empty()) {
        setStatusLine(fmt(error));
    } else if (files_.empty()) {
        setStatusLine(QStringLiteral("no .sigmos files in %1").arg(fmt(data::sessionsDirectory())));
    }
}

void SessionPage::retranslateEmptyState() {
    if (files_.empty()) {
        refreshFileList();
    }
}

void SessionPage::refreshReport() {
    if (session_ == nullptr) {
        ui_->reportPreview->clear();
        return;
    }
    const std::string text = sessionPlainText(*session_, timestamp().toStdString());
    ui_->reportPreview->setPlainText(fmt(text));
}

QString SessionPage::selectedSessionPath() const {
    const QListWidgetItem* item = ui_->sessionList->currentItem();
    if (item == nullptr) {
        return QString();
    }
    return item->data(Qt::UserRole).toString();
}

void SessionPage::removeSelectedRun() {
    if (session_ == nullptr) {
        return;
    }
    const int row = ui_->runsTable->currentRow();
    if (row < 0) {
        emit noticeRequested(QStringLiteral("Select a run to remove."));
        return;
    }
    const QTableWidgetItem* item = ui_->runsTable->item(row, 0);
    if (item == nullptr) {
        return;
    }
    const int id = item->data(Qt::UserRole).toInt();
    if (session_->removeRun(id)) {
        refreshRuns();
        refreshReport();
        emit sessionChanged();
    }
}

void SessionPage::clearRuns() {
    if (session_ == nullptr || session_->runCount() == 0) {
        return;
    }
    session_->clearRuns();
    refreshRuns();
    refreshReport();
    emit sessionChanged();
}

void SessionPage::saveSessionFile() {
    if (session_ == nullptr) {
        return;
    }
    const QString suggested =
        fmt(data::sessionPath(session_->slug(session_->title())));
    const QString path = askSavePath(this, QStringLiteral("Save session"),
                                     QStringLiteral("Sigmos session (*.sigmos);;All files (*)"),
                                     suggested);
    if (!path.isEmpty()) {
        saveSessionTo(path);
    }
}

bool SessionPage::saveSessionTo(const QString& path) {
    if (session_ == nullptr || path.isEmpty()) {
        return false;
    }
    std::string error;
    if (!data::saveSession(path.toStdString(), *session_, &error)) {
        emit noticeRequested(QStringLiteral("Could not save: %1").arg(fmt(error)));
        return false;
    }
    session_->setLastExport(path.toStdString());
    refreshFileList();
    setStatusLine(QStringLiteral("saved %1 \u00b7 %2 run(s)")
                      .arg(QFileInfo(path).fileName())
                      .arg(session_->runCount()));
    emit statusChanged(QStringLiteral("session saved \u00b7 %1").arg(QFileInfo(path).fileName()),
                       QStringLiteral("calculated"));
    return true;
}

void SessionPage::openSelectedSession() {
    const QString path = selectedSessionPath();
    if (path.isEmpty()) {
        emit noticeRequested(QStringLiteral("Select a session in the list first."));
        return;
    }
    openSessionFrom(path);
}

bool SessionPage::openSessionFrom(const QString& path) {
    if (path.isEmpty() || session_ == nullptr) {
        return false;
    }
    sigmos::Session loaded;
    std::string error;
    if (!data::loadSession(path.toStdString(), loaded, &error)) {
        emit noticeRequested(QStringLiteral("Could not open: %1").arg(fmt(error)));
        return false;
    }
    *session_ = loaded;
    refreshRuns();
    refreshReport();
    emit sessionLoaded();
    emit statusChanged(QStringLiteral("session opened \u00b7 %1").arg(QFileInfo(path).fileName()),
                       QStringLiteral("calculated"));
    return true;
}

void SessionPage::deleteSelectedSession() {
    const QString path = selectedSessionPath();
    if (path.isEmpty()) {
        emit noticeRequested(QStringLiteral("Select a session in the list first."));
        return;
    }
    const auto answer = QMessageBox::question(
        this, QStringLiteral("Delete session"),
        QStringLiteral("Delete %1? This cannot be undone.").arg(QFileInfo(path).fileName()));
    if (answer != QMessageBox::Yes) {
        return;
    }
    std::string error;
    if (!data::removeSession(path.toStdString(), &error)) {
        emit noticeRequested(QStringLiteral("Could not delete: %1").arg(fmt(error)));
        return;
    }
    refreshFileList();
    setStatusLine(QStringLiteral("deleted %1").arg(QFileInfo(path).fileName()));
}

QString SessionPage::exportDocument() {
    if (session_ == nullptr) {
        return QString();
    }
    return fmt(sessionMarkdown(*session_, timestamp().toStdString()));
}

void SessionPage::exportCurrentSession() {
    const QString document = exportDocument();
    if (document.isEmpty()) {
        return;
    }
    const QString path = askSavePath(this, QStringLiteral("Export session report"),
                                     QStringLiteral("Markdown (*.md);;All files (*)"),
                                     QStringLiteral("sigmos-session.md"));
    if (!path.isEmpty()) {
        exportCurrentSessionTo(path);
    }
}

bool SessionPage::exportCurrentSessionTo(const QString& path) {
    const QString document = exportDocument();
    if (document.isEmpty() || path.isEmpty()) {
        return false;
    }
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        emit noticeRequested(QStringLiteral("Could not write %1").arg(path));
        return false;
    }
    QTextStream stream(&file);
    stream << document;
    file.close();
    session_->setLastExport(path.toStdString());
    setStatusLine(QStringLiteral("exported %1").arg(QFileInfo(path).fileName()));
    return true;
}

void SessionPage::exportRunsCsv() {
    if (session_ == nullptr) {
        return;
    }
    if (session_->runCount() == 0) {
        emit noticeRequested(QStringLiteral("There is no run to export yet."));
        return;
    }
    const QString path = askSavePath(this, QStringLiteral("Export the activity log"),
                                     QStringLiteral("CSV (*.csv);;All files (*)"),
                                     QStringLiteral("sigmos-runs.csv"));
    if (!path.isEmpty()) {
        exportRunsCsvTo(path);
    }
}

bool SessionPage::exportRunsCsvTo(const QString& path) {
    if (session_ == nullptr || session_->runCount() == 0 || path.isEmpty()) {
        return false;
    }
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        emit noticeRequested(QStringLiteral("Could not write %1").arg(path));
        return false;
    }
    QTextStream stream(&file);
    stream << fmt(runsCsv(*session_));
    file.close();
    session_->setLastExport(path.toStdString());
    setStatusLine(QStringLiteral("exported %1").arg(QFileInfo(path).fileName()));
    emit statusChanged(QStringLiteral("activity log exported"), QStringLiteral("calculation"));
    return true;
}

void SessionPage::exportWorkbook() {
    if (session_ == nullptr) {
        return;
    }
    const QString path = askSavePath(this, QStringLiteral("Export the workbook"),
                                     QStringLiteral("Excel workbook (*.xlsx);;All files (*)"),
                                     QStringLiteral("sigmos-session.xlsx"));
    if (!path.isEmpty()) {
        exportWorkbookTo(path);
    }
}

bool SessionPage::exportWorkbookTo(const QString& path) {
    if (session_ == nullptr || path.isEmpty()) {
        return false;
    }
    std::string error;
    if (!writeWorkbook(path.toStdString(), sessionWorkbook(*session_, timestamp().toStdString()),
                       error)) {
        emit noticeRequested(QStringLiteral("Could not write %1: %2")
                                 .arg(path, fmt(error)));
        return false;
    }
    session_->setLastExport(path.toStdString());
    setStatusLine(QStringLiteral("exported %1").arg(QFileInfo(path).fileName()));
    emit statusChanged(QStringLiteral("workbook exported"), QStringLiteral("calculation"));
    return true;
}

void SessionPage::printReport() {
    if (session_ == nullptr) {
        return;
    }
    printPlainText(this, QStringLiteral("Sigmos session"),
                   fmt(sessionPlainText(*session_, timestamp().toStdString())));
}

} // namespace sigmos::ui
