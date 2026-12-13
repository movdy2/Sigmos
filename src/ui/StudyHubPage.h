#pragma once
// Study Hub: the dashboard the workbench opens on — counters, the four areas, the activity log
// and the MATH 105 formula solver. All maths comes from sigmos::formulaSheet / solveFormula.
#include "FormulaSheet.h"
#include "Session.h"

#include <QString>
#include <QWidget>

#include <map>
#include <string>
#include <utility>
#include <vector>

class QLineEdit;

QT_BEGIN_NAMESPACE
namespace Ui {
class StudyHubPage;
}
QT_END_NAMESPACE

namespace sigmos::ui {

class StudyHubPage : public QWidget {
    Q_OBJECT

public:
    explicit StudyHubPage(QWidget* parent = nullptr);
    ~StudyHubPage() override;

    void attachSession(sigmos::Session* session);

    void refresh();
    void openSelectedActivity();
    void clearActivity();
    void solve();
    void resetSolver();

signals:
    void navigateRequested(int pageIndex);
    void statusChanged(const QString& text, const QString& state);
    void noticeRequested(const QString& text);
    void sessionChanged();
    void runRecorded();

private:
    void connectSignals();
    void refreshChapters();
    void refreshFormulas();
    void refreshUnknowns();
    void rebuildInputs();
    void refreshInputDefaults();
    void showFormulaText();

    const sigmos::Formula* currentFormula() const;
    std::string currentUnknown() const;

    Ui::StudyHubPage* ui_ = nullptr;
    sigmos::Session* session_ = nullptr;

    std::vector<sigmos::Formula> formulas_;
    std::vector<std::pair<std::string, QLineEdit*>> inputs_;
    std::vector<std::string> formulaIds_;   // parallel to formulaCombo rows
};

} // namespace sigmos::ui
