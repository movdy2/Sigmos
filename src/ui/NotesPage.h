#pragma once
// Notes page: lab notes, a LaTeX equation writer with native preview, and the scientific
// calculator keypad. Uses sigmos::Latex and sigmos::Calculator; no web view anywhere.
#include "Calculator.h"
#include "Session.h"

#include <QString>
#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class NotesPage;
}
QT_END_NAMESPACE

namespace sigmos::ui {

class NotesPage : public QWidget {
    Q_OBJECT

public:
    explicit NotesPage(QWidget* parent = nullptr);
    ~NotesPage() override;

    void attachSession(sigmos::Session* session);

    /// Copies the session notes/equations into the editors (after a session is loaded).
    void refreshFromSession();
    /// Rebuilds dynamic empty states and equation rows for the active interface language.
    void retranslateDynamicContent();
    /// Pushes the editors back into the session (before a save or a report).
    void flushToSession();
    void appendEquation();
    void removeSelectedEquation();
    void sendEquationToNotes();
    void insertKey(const QString& token);
    void evaluateCalculator();
    void clearCalculator();
    /// Puts a stored expression back in the calculator and evaluates it. False when the payload
    /// is not a calculator run.
    bool loadPayload(const std::string& payload);

signals:
    void statusChanged(const QString& text, const QString& state);
    void noticeRequested(const QString& text);
    void sessionChanged();

private:
    void connectSignals();
    void refreshEquationList();
    void validateLatex();
    void refreshHistory();

    Ui::NotesPage* ui_ = nullptr;
    sigmos::Session* session_ = nullptr;
    sigmos::Calculator calculator_;
    /// Set while loadPayload() replays an expression, so the replay is not logged again.
    bool replaying_ = false;
};

} // namespace sigmos::ui
