#include "NotesPage.h"

#include "ui_NotesPage.h"

#include "Latex.h"
#include "LatexPreview.h"
#include "UiSupport.h"

#include <map>

#include <QListWidgetItem>
#include <QStringList>

#include <exception>

namespace sigmos::ui {

NotesPage::NotesPage(QWidget* parent) : QWidget(parent), ui_(new Ui::NotesPage) {
    ui_->setupUi(this);
    connectSignals();
    refreshEquationList();
    refreshHistory();
    validateLatex();
    setBadge(ui_->notesChip, QStringLiteral("READY"), QStringLiteral("ready"));
    setBadge(ui_->previewChip, QStringLiteral("PREVIEW"), QStringLiteral("ready"));
    ui_->calcResult->setText(QStringLiteral("0"));
    ui_->calculatorAns->setText(QStringLiteral("ans = 0"));
    ui_->equationStatus->setText(QStringLiteral("write LaTeX to preview it"));
}

NotesPage::~NotesPage() {
    delete ui_;
}

void NotesPage::attachSession(sigmos::Session* session) {
    session_ = session;
    refreshFromSession();
}

void NotesPage::connectSignals() {
    connect(ui_->latexEdit, &QLineEdit::textChanged, this, [this] { validateLatex(); });
    connect(ui_->latexEdit, &QLineEdit::returnPressed, this, &NotesPage::appendEquation);
    connect(ui_->btnAddEquation, &QPushButton::clicked, this, &NotesPage::appendEquation);
    connect(ui_->btnRemoveEquation, &QPushButton::clicked, this,
            &NotesPage::removeSelectedEquation);
    connect(ui_->btnSendToNotes, &QPushButton::clicked, this, &NotesPage::sendEquationToNotes);
    connect(ui_->notesEdit, &QPlainTextEdit::textChanged, this, [this] {
        if (session_ != nullptr) {
            session_->setNotes(ui_->notesEdit->toPlainText().toStdString());
        }
        emit sessionChanged();
    });
    connect(ui_->calcInput, &QLineEdit::returnPressed, this, &NotesPage::evaluateCalculator);

    const auto bind = [this](QPushButton* button, const QString& token) {
        connect(button, &QPushButton::clicked, this, [this, token] { insertKey(token); });
    };
    bind(ui_->btnKey0, QStringLiteral("0"));
    bind(ui_->btnKey1, QStringLiteral("1"));
    bind(ui_->btnKey2, QStringLiteral("2"));
    bind(ui_->btnKey3, QStringLiteral("3"));
    bind(ui_->btnKey4, QStringLiteral("4"));
    bind(ui_->btnKey5, QStringLiteral("5"));
    bind(ui_->btnKey6, QStringLiteral("6"));
    bind(ui_->btnKey7, QStringLiteral("7"));
    bind(ui_->btnKey8, QStringLiteral("8"));
    bind(ui_->btnKey9, QStringLiteral("9"));
    bind(ui_->btnKeyDot, QStringLiteral("."));
    bind(ui_->btnKeyPi, QStringLiteral("pi"));
    bind(ui_->btnKeyPlus, QStringLiteral("+"));
    bind(ui_->btnKeyMinus, QStringLiteral("-"));
    bind(ui_->btnKeyMultiply, QStringLiteral("*"));
    bind(ui_->btnKeyDivide, QStringLiteral("/"));
    bind(ui_->btnKeyPower, QStringLiteral("^"));
    bind(ui_->btnKeySqrt, QStringLiteral("sqrt("));
    bind(ui_->btnKeySin, QStringLiteral("sin("));
    bind(ui_->btnKeyCos, QStringLiteral("cos("));
    bind(ui_->btnKeyParen, QStringLiteral("("));
    bind(ui_->btnKeyAns, QStringLiteral("ans"));

    connect(ui_->btnKeyClear, &QPushButton::clicked, this, &NotesPage::clearCalculator);
    connect(ui_->btnKeyBack, &QPushButton::clicked, this, [this] {
        QString text = ui_->calcInput->text();
        if (!text.isEmpty()) {
            text.chop(1);
            ui_->calcInput->setText(text);
        }
    });
    connect(ui_->btnKeyEquals, &QPushButton::clicked, this, &NotesPage::evaluateCalculator);
}

void NotesPage::refreshFromSession() {
    if (session_ == nullptr) {
        return;
    }
    const QString notes = QString::fromStdString(session_->notes());
    if (ui_->notesEdit->toPlainText() != notes) {
        ui_->notesEdit->setPlainText(notes);
    }
    refreshEquationList();
}

void NotesPage::flushToSession() {
    if (session_ == nullptr) {
        return;
    }
    session_->setNotes(ui_->notesEdit->toPlainText().toStdString());
}

void NotesPage::refreshEquationList() {
    ui_->equationList->clear();
    if (session_ == nullptr) {
        return;
    }
    for (const EquationNote& note : session_->equations()) {
        const QString title = QString::fromStdString(note.title);
        const QString latex = QString::fromStdString(note.latex);
        auto* item = new QListWidgetItem(QStringLiteral("%1  \u00b7  %2").arg(title, latex));
        item->setData(Qt::UserRole, latex);
        ui_->equationList->addItem(item);
    }
    ui_->equationStatus->setText(
        ui_->equationList->count() == 0
            ? QStringLiteral("no equations saved yet")
            : QStringLiteral("%1 equation(s) in this session").arg(ui_->equationList->count()));
}

void NotesPage::validateLatex() {
    const QString latex = ui_->latexEdit->text().trimmed();
    if (latex.isEmpty()) {
        ui_->latexPreview->setLatex(QString());
        ui_->latexPreview->setErrorText(QString());
        ui_->equationStatus->setText(QStringLiteral("write LaTeX to preview it"));
        return;
    }
    std::string error;
    const bool ok = Latex::validate(latex.toStdString(), &error);
    if (ok) {
        ui_->latexPreview->setErrorText(QString());
        ui_->latexPreview->setLatex(latex);
        ui_->equationStatus->setText(QStringLiteral("valid LaTeX \u00b7 %1 characters")
                                         .arg(latex.size()));
    } else {
        ui_->latexPreview->setErrorText(QString::fromStdString(error));
        ui_->equationStatus->setText(QStringLiteral("error \u00b7 %1").arg(QString::fromStdString(error)));
    }
}

void NotesPage::appendEquation() {
    const QString latex = ui_->latexEdit->text().trimmed();
    if (latex.isEmpty()) {
        emit noticeRequested(QStringLiteral("Write an equation first."));
        return;
    }
    std::string error;
    if (!Latex::validate(latex.toStdString(), &error)) {
        emit noticeRequested(QStringLiteral("Fix the LaTeX first: %1").arg(QString::fromStdString(error)));
        return;
    }
    if (session_ == nullptr) {
        return;
    }
    EquationNote note;
    note.title = latex.toStdString();
    note.latex = latex.toStdString();
    session_->addEquation(note);
    refreshEquationList();
    emit sessionChanged();
    emit statusChanged(QStringLiteral("equation added \u00b7 %1").arg(latex),
                       QStringLiteral("calculated"));
}

void NotesPage::removeSelectedEquation() {
    if (session_ == nullptr) {
        return;
    }
    const int row = ui_->equationList->currentRow();
    if (row < 0) {
        emit noticeRequested(QStringLiteral("Select an equation to remove."));
        return;
    }
    std::vector<EquationNote> notes = session_->equations();
    if (row >= static_cast<int>(notes.size())) {
        return;
    }
    notes.erase(notes.begin() + row);
    session_->setEquations(std::move(notes));
    refreshEquationList();
    emit sessionChanged();
}

void NotesPage::sendEquationToNotes() {
    QString latex = ui_->latexEdit->text().trimmed();
    if (latex.isEmpty()) {
        const QListWidgetItem* item = ui_->equationList->currentItem();
        if (item == nullptr) {
            emit noticeRequested(QStringLiteral("Write or select an equation first."));
            return;
        }
        latex = item->data(Qt::UserRole).toString();
    }
    const QString block = QStringLiteral("\n%1\n").arg(QString::fromStdString(
        Latex::displayMath(latex.toStdString())));
    ui_->notesEdit->moveCursor(QTextCursor::End);
    ui_->notesEdit->insertPlainText(block);
    flushToSession();
    emit sessionChanged();
}

bool NotesPage::loadPayload(const std::string& payload) {
    std::map<std::string, std::string> fields;
    if (!sigmos::decodePayload(payload, fields)) {
        return false;
    }
    const std::string expression = sigmos::payloadValue(fields, "expr");
    if (expression.empty()) {
        return false;
    }
    ui_->calcInput->setText(QString::fromStdString(expression));
    replaying_ = true;
    evaluateCalculator();
    replaying_ = false;
    return true;
}

void NotesPage::insertKey(const QString& token) {
    ui_->calcInput->insert(token);
    ui_->calcInput->setFocus();
}

void NotesPage::evaluateCalculator() {
    const QString expression = ui_->calcInput->text().trimmed();
    if (expression.isEmpty()) {
        return;
    }
    const Calculator::Entry entry = calculator_.calculate(expression.toStdString());
    if (entry.ok) {
        ui_->calcResult->setText(QString::fromStdString(entry.result));
        setBadge(ui_->calculatorBadge, QStringLiteral("CALCULATED"), QStringLiteral("calculated"));
        ui_->calculatorAns->setText(QStringLiteral("ans = %1").arg(QString::fromStdString(
            Calculator::formatResult(calculator_.ans()))));
        if (session_ != nullptr && !replaying_) {
            session_->addRun("Calculator", expression.toStdString(),
                             entry.result + QStringLiteral("  \u00b7  %1").arg(expression).toStdString(),
                             true, sigmos::encodePayload({{"expr", expression.toStdString()}}));
            emit sessionChanged();
        }
        emit statusChanged(QStringLiteral("%1 = %2").arg(expression, QString::fromStdString(entry.result)),
                           QStringLiteral("calculated"));
    } else {
        ui_->calcResult->setText(QStringLiteral("ERROR"));
        setBadge(ui_->calculatorBadge, QStringLiteral("INPUT ERROR"), QStringLiteral("error"));
        emit statusChanged(QStringLiteral("INPUT ERROR \u00b7 %1").arg(QString::fromStdString(entry.error)),
                           QStringLiteral("error"));
    }
    refreshHistory();
    ui_->calcInput->selectAll();
}

void NotesPage::clearCalculator() {
    ui_->calcInput->clear();
    ui_->calcResult->setText(QStringLiteral("0"));
    ui_->calcHistory->clear();
}

void NotesPage::refreshHistory() {
    ui_->calcHistory->clear();
    for (const Calculator::Entry& entry : calculator_.history()) {
        const QString line =
            entry.ok ? QStringLiteral("%1 = %2")
                           .arg(QString::fromStdString(entry.expression),
                                QString::fromStdString(entry.result))
                     : QStringLiteral("%1  \u2192  %2")
                           .arg(QString::fromStdString(entry.expression),
                                QString::fromStdString(entry.error));
        ui_->calcHistory->addItem(line);
    }
}

} // namespace sigmos::ui
