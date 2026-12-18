#pragma once
// Session page: the saved runs, the notes, the `.sigmos` files on disk and the plain-text
// report preview that the print dialog renders.
#include "Session.h"
#include "SessionStore.h"

#include <QString>
#include <QWidget>

#include <vector>

QT_BEGIN_NAMESPACE
namespace Ui {
class SessionPage;
}
QT_END_NAMESPACE

namespace sigmos::ui {

class SessionPage : public QWidget {
    Q_OBJECT

public:
    explicit SessionPage(QWidget* parent = nullptr);
    ~SessionPage() override;

    void attachSession(sigmos::Session* session);

    void refreshRuns();
    void refreshFileList();
    /// Rebuilds the empty-list hint after the workbench language changes.
    void retranslateEmptyState();
    void refreshReport();

    void removeSelectedRun();
    void clearRuns();
    void saveSessionFile();
    /// Save to a chosen path; the menu action and headless exercise use the same writer.
    bool saveSessionTo(const QString& path);
    void openSelectedSession();
    /// Load from a chosen path; the list action and headless exercise use the same loader.
    bool openSessionFrom(const QString& path);
    void deleteSelectedSession();
    void exportCurrentSession();
    /// Write the Markdown report to a chosen path without opening a save dialog.
    bool exportCurrentSessionTo(const QString& path);

    /// The session report as Markdown, for the save button and for a test that has no dialog to
    /// answer: empty without a session.
    QString exportDocument();
    void exportRunsCsv();
    /// Write the activity log to a chosen path; shared by the menu action and the headless exercise.
    bool exportRunsCsvTo(const QString& path);
    /// The activity log, a summary and the report as one `.xlsx` workbook.
    void exportWorkbook();
    /// Write the workbook to a chosen path; shared by the menu action and the headless exercise.
    bool exportWorkbookTo(const QString& path);
    void printReport();

signals:
    void statusChanged(const QString& text, const QString& state);
    void noticeRequested(const QString& text);
    void sessionLoaded();
    void sessionChanged();

private:
    void connectSignals();
    QString timestamp() const;
    QString selectedSessionPath() const;
    void setStatusLine(const QString& text);

    Ui::SessionPage* ui_ = nullptr;
    sigmos::Session* session_ = nullptr;
    // Kept by value: sigmos::data returns it, and refreshFileList() rewrites the widget list.
    std::vector<data::SessionFile> files_;
};

} // namespace sigmos::ui
