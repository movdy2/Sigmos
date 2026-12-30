#pragma once
// Study Hub: the dashboard the workbench opens on. Four tabs — the course chapters in book order
// (Walpole 9e), the MATH 105 formula solver, the overview with the areas and the activity log, and
// the chapter 8 sampling tables (t beside z, chi-square, F) that the engine computes. All content
// and maths come from sigmos_core.
#include "FormulaSheet.h"
#include "Sampling.h"
#include "Session.h"
#include "StudyContent.h"

#include <QString>
#include <QWidget>

#include <map>
#include <string>
#include <utility>
#include <vector>

class QLabel;
class QLineEdit;
class QPushButton;
class QVBoxLayout;

QT_BEGIN_NAMESPACE
namespace Ui {
class StudyHubPage;
}
QT_END_NAMESPACE

namespace sigmos::ui {

class LatexPreview;

class StudyHubPage : public QWidget {
    Q_OBJECT

public:
    explicit StudyHubPage(QWidget* parent = nullptr);
    ~StudyHubPage() override;

    void attachSession(sigmos::Session* session);

    /// True when the "select a chapter" help text is out of the way. It sits beside the scroll area
    /// rather than inside the layout the chapter is built in, because clearing that layout once
    /// deleted the label and left it painted behind the objectives.
    bool placeholderHidden() const;

    /// Replaces the compiled catalogue with the copy stored in the database. An empty catalogue
    /// is ignored, so a failed read leaves the compiled content on screen.
    void setCatalogue(std::vector<Formula> formulas, std::vector<StudyChapter> chapters);

    /// Opens the solver tab on `id`; unknown ids are ignored.
    void selectFormula(const std::string& id);

    void refresh();
    /// Re-renders the dynamic Quick Practice strings when the interface language changes.
    void retranslatePractice();
    void openSelectedActivity();
    void clearActivity();
    void solve();
    void resetSolver();

    /// Recomputes the chapter 8 table from the alpha, the F denominator and the row count.
    void refreshTables();

    /// Puts the keyboard in the chapter search box (Ctrl+F from anywhere in the window).
    void focusSearch();

    /// Writes the selected chapter to a Markdown study sheet.
    void exportChapter();

    /// The chapter sheet as Markdown, for the save button and for a test that has no dialog to answer:
    /// empty when no chapter is on screen.
    QString exportDocument();
    /// Prints the selected chapter through QPainter (plain text, no HTML).
    void printChapter();

    /// Reopens a logged formula-solver run: the formula, the unknown and every value entered.
    bool loadPayload(const std::string& payload);

signals:
    void navigateRequested(int pageIndex);
    /// A logged run was opened and carries its inputs: the window fills that page and reruns it.
    void runRecallRequested(const QString& area, const QString& payload);
    void statusChanged(const QString& text, const QString& state);
    void noticeRequested(const QString& text);
    void sessionChanged();
    void runRecorded();

private:
    void connectSignals();
    void populateChapters();
    void filterChapters();
    void buildPracticePage();
    void showPracticeQuestion();
    void answerPractice(int choice);
    void showChapter(int row);
    void clearChapterContent();
    void addChapterFormula(const StudyFormula& formula);
    void addChapterLabel(const QString& text, const char* objectName, bool wrap = true);
    void addChapterStretch();

    void refreshFormulaChapters();
    void refreshFormulas();
    void refreshUnknowns();
    void rebuildInputs();
    void showFormulaText();
    void clearSolverWorking();

    const Formula* currentFormula() const;
    std::string currentUnknown() const;
    /// `formula=<id>;unknown=<symbol>;v.<symbol>=<value>` for the solver, empty without a formula.
    std::string solverPayload() const;

    Ui::StudyHubPage* ui_ = nullptr;
    sigmos::Session* session_ = nullptr;
    LatexPreview* solverEquationPreview_ = nullptr;
    LatexPreview* solverResultPreview_ = nullptr;
    QWidget* solverWorkingContainer_ = nullptr;
    QVBoxLayout* solverWorkingLayout_ = nullptr;
    QWidget* practicePage_ = nullptr;
    QLabel* practiceProgress_ = nullptr;
    QLabel* practiceScore_ = nullptr;
    QLabel* practicePrompt_ = nullptr;
    LatexPreview* practiceEquation_ = nullptr;
    QLabel* practiceFeedback_ = nullptr;
    QPushButton* practiceNext_ = nullptr;
    QPushButton* practiceReset_ = nullptr;
    std::vector<QPushButton*> practiceChoices_;
    int practiceIndex_ = 0;
    int practiceAnswered_ = 0;
    int practiceCorrect_ = 0;
    int practiceSelected_ = -1;

    std::vector<StudyChapter> chapters_;
    std::vector<const StudyChapter*> visibleChapters_;

    std::vector<Formula> formulas_;
    std::vector<std::pair<std::string, QLineEdit*>> inputs_;
    std::vector<std::string> formulaIds_;   // parallel to formulaCombo rows
    int currentChapter_ = -1;               // row in `visibleChapters_`, -1 when the list is empty
    /// Set while loadPayload() replays a solved formula, so the replay is not logged again.
    bool replaying_ = false;
};

} // namespace sigmos::ui
