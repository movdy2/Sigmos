#pragma once
// Workbench shell: hosts the four Designer pages inside the MainWindow.ui chrome and owns the
// session that the pages fill.
#include "Localization.h"
#include "Session.h"

#include <QMainWindow>

#include <memory>

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class QButtonGroup;
class QLabel;

namespace sigmos::data {
class Database;
}

namespace sigmos::ui {

class AnalysisPage;
class HypothesisPage;
class StudyHubPage;
class ProbabilityLabPage;
class NotesPage;
class SessionPage;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

    /// Headless check (`Sigmos --smoke`): visits every page, runs each page's reset, switches the
    /// interface to Arabic and back, and asserts that the painted canvases carry accessible names.
    /// Returns false (and names the first missing widget) when the window is not whole.
    bool smokeVisitPages();

    /// Builds the formula-sheet document and its reading pane in both languages, without a window.
    bool checkFormulaSheet();

    /// Presses the buttons on every page, with the values the forms start with (`--exercise`).
    /// `--smoke` opens the pages; this makes them do the work, which is what a student's first
    /// minute actually is.
    bool exercisePages();

    /// `Sigmos --screenshots <dir>`: writes one PNG per page in English and in Arabic, at a fixed
    /// size, so a review can see every screen and `--check-screenshots` has something to compare.
    bool captureScreens(const QString& directory);

    /// `Sigmos --check-screenshots <dir>`: renders the same screens in memory and compares them
    /// with the baselines in `directory`. False when a screen is missing or has moved.
    bool compareScreens(const QString& directory);

protected:
    /// Closing writes down where the user left off, so the next start lands in the same place.
    void closeEvent(QCloseEvent* event) override;

private:
    void buildPages();
    void connectSignals();
    void connectActions();
    void showPage(int index);
    void showStatus(const QString& text, const QString& state);
    void showNotice(const QString& text);
    void showAbout();
    /// Builds and checks the configured About dialog without entering its modal event loop.
    bool checkAboutDialog();

    /// The about box's text: the versions, the references and what the workbench does, without a
    /// dialog to show it in.
    QString aboutText() const;
    void showFormulaSheet();
    /// The Figma screens, converted to Qt Designer forms, in a dialog of their own.
    void showDesignPreview();
    void openDatabase();
    /// The page and window size the last session ended on, when the database remembers them.
    void restoreUiState();
    void saveUiState();
    void persistSession();
    void setLanguage(sigmos::Language language);
    void toggleLanguage();
    void refreshSidebar();
    void refreshWorkspace();
    void exportActivePage();

    /// Opens the page that recorded `area` and fills it from `payload`. False when the page cannot
    /// restore those inputs; a run that cannot be reopened is a bug worth naming.
    bool replayRun(const QString& area, const QString& payload);
    void resetActivePage();

    Ui::MainWindow* ui_ = nullptr;
    QButtonGroup* navGroup_ = nullptr;

    StudyHubPage* studyHubPage_ = nullptr;
    HypothesisPage* hypothesisPage_ = nullptr;
    AnalysisPage* analysisPage_ = nullptr;
    ProbabilityLabPage* probabilityPage_ = nullptr;
    NotesPage* notesPage_ = nullptr;
    SessionPage* sessionPage_ = nullptr;

    sigmos::Session session_;
    QString engineCaption_;
    std::unique_ptr<sigmos::data::Database> database_;
    sigmos::Language language_ = sigmos::Language::English;
};

} // namespace sigmos::ui
