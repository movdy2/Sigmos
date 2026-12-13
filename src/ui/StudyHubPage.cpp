#include "StudyHubPage.h"

#include "ui_StudyHubPage.h"

#include "Calculator.h"
#include "Format.h"
#include "Theme.h"
#include "UiSupport.h"

#include <QComboBox>
#include <QFormLayout>
#include <QLabel>
#include <QLineEdit>
#include <QListWidgetItem>
#include <QHBoxLayout>
#include <QSignalBlocker>
#include <QStringList>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>

namespace sigmos::ui {
namespace {

QString fmt(const std::string& text) {
    return QString::fromStdString(text);
}

/// `t = (xbar - mu0)/(s/sqrt(n))` -> `t = (x̄ − μ₀)/(s/√n)` for the panel.
QString prettyExpression(const std::string& expression) {
    QString text = fmt(expression);
    text.replace(QStringLiteral("sqrt"), QStringLiteral("\u221a"));
    text.replace(QStringLiteral("xbar"), QStringLiteral("x\u0304"));
    text.replace(QStringLiteral("mu0"), QStringLiteral("\u03bc\u2080"));
    text.replace(QStringLiteral("mu"), QStringLiteral("\u03bc"));
    text.replace(QStringLiteral("sigma"), QStringLiteral("\u03c3"));
    text.replace(QStringLiteral("lambda"), QStringLiteral("\u03bb"));
    text.replace(QStringLiteral("crit"), QStringLiteral("crit"));
    text.replace(QStringLiteral(" * "), QStringLiteral(" \u00b7 "));
    text.replace(QStringLiteral("*"), QStringLiteral("\u00b7"));
    text.replace(QStringLiteral(" - "), QStringLiteral(" \u2212 "));
    return text;
}

QString prettySymbol(const std::string& symbol) {
    return prettyExpression(symbol);
}

int pageForArea(const std::string& area) {
    if (area == "Hypothesis test") {
        return 1;
    }
    if (area == "Probability Lab" || area == "Sampling / CLT") {
        return 2;
    }
    if (area == "Calculator" || area == "Formula solver") {
        return 3;
    }
    return 4;
}

} // namespace

StudyHubPage::StudyHubPage(QWidget* parent) : QWidget(parent), ui_(new Ui::StudyHubPage) {
    ui_->setupUi(this);
    formulas_ = formulaSheet();

    setBadge(ui_->statusBadge, QStringLiteral("READY"), QStringLiteral("ready"));
    ui_->tileFormulasValue->setText(QString::number(static_cast<int>(formulas_.size())));
    ui_->hubChip->setText(QStringLiteral("FORMULAS %1").arg(formulas_.size()));
    ui_->solverResult->setText(QStringLiteral("\u2014"));
    ui_->solverSubstitution->clear();
    ui_->activityList->setAlternatingRowColors(true);

    connectSignals();
    refreshChapters();
    refreshInputDefaults();
}

StudyHubPage::~StudyHubPage() {
    delete ui_;
}

void StudyHubPage::attachSession(sigmos::Session* session) {
    session_ = session;
    refresh();
}

void StudyHubPage::connectSignals() {
    connect(ui_->chapterCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            [this](int) { refreshFormulas(); });
    connect(ui_->formulaCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            [this](int) {
                refreshUnknowns();
                showFormulaText();
            });
    connect(ui_->unknownCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            [this](int) { rebuildInputs(); });
    connect(ui_->btnSolve, &QPushButton::clicked, this, &StudyHubPage::solve);
    connect(ui_->btnResetSolver, &QPushButton::clicked, this, &StudyHubPage::resetSolver);
    connect(ui_->btnClearActivity, &QPushButton::clicked, this, &StudyHubPage::clearActivity);
    connect(ui_->activityList, &QListWidget::itemDoubleClicked, this,
            [this](QListWidgetItem*) { openSelectedActivity(); });

    connect(ui_->btnOpenHypothesis, &QPushButton::clicked, this,
            [this] { emit navigateRequested(1); });
    connect(ui_->btnOpenProbability, &QPushButton::clicked, this,
            [this] { emit navigateRequested(2); });
    connect(ui_->btnOpenNotes, &QPushButton::clicked, this, [this] { emit navigateRequested(3); });
    connect(ui_->btnOpenSession, &QPushButton::clicked, this, [this] { emit navigateRequested(4); });
    connect(ui_->btnOpenArchive, &QPushButton::clicked, this, [this] { emit navigateRequested(4); });
}

void StudyHubPage::refresh() {
    const int runs = session_ == nullptr ? 0 : static_cast<int>(session_->runCount());
    const int equations = session_ == nullptr ? 0 : static_cast<int>(session_->equations().size());

    ui_->tileRunsValue->setText(QString::number(runs));
    ui_->tileEquationsValue->setText(QString::number(equations));
    ui_->tileFormulasValue->setText(QString::number(static_cast<int>(formulas_.size())));
    ui_->tileAreasValue->setText(QStringLiteral("4"));

    ui_->activityList->clear();
    if (session_ != nullptr) {
        for (const RunRecord& run : session_->recent(14)) {
            const QString text = QStringLiteral("%1  \u00b7  %2   \u2192   %3")
                                     .arg(fmt(run.area), fmt(run.description), fmt(run.result));
            auto* item = new QListWidgetItem(text);
            item->setData(Qt::UserRole, static_cast<int>(run.id));
            if (!run.valid) {
                item->setForeground(Palette::red());
            }
            ui_->activityList->addItem(item);
        }
    }
    if (ui_->activityList->count() == 0) {
        auto* item = new QListWidgetItem(
            QStringLiteral("No activity yet \u2014 run a test, a probability or a calculation."));
        item->setFlags(Qt::NoItemFlags);
        ui_->activityList->addItem(item);
    }
}

void StudyHubPage::openSelectedActivity() {
    const QListWidgetItem* item = ui_->activityList->currentItem();
    if (item == nullptr || session_ == nullptr) {
        return;
    }
    const QVariant id = item->data(Qt::UserRole);
    if (!id.isValid()) {
        return;
    }
    for (const RunRecord& run : session_->runs()) {
        if (run.id == id.toInt()) {
            emit navigateRequested(pageForArea(run.area));
            return;
        }
    }
}

void StudyHubPage::clearActivity() {
    if (session_ == nullptr || session_->runCount() == 0) {
        return;
    }
    session_->clearRuns();
    refresh();
    emit sessionChanged();
    emit noticeRequested(QStringLiteral("Activity log cleared."));
}

void StudyHubPage::refreshChapters() {
    const QSignalBlocker blocker(ui_->chapterCombo);
    ui_->chapterCombo->clear();
    ui_->chapterCombo->addItem(QStringLiteral("All chapters"));
    for (const std::string& chapter : formulaChapters(formulas_)) {
        ui_->chapterCombo->addItem(fmt(chapter));
    }
    ui_->chapterCombo->setCurrentIndex(0);
    refreshFormulas();
}

void StudyHubPage::refreshFormulas() {
    const QSignalBlocker blocker(ui_->formulaCombo);
    ui_->formulaCombo->clear();
    formulaIds_.clear();

    const QString wanted = ui_->chapterCombo->currentIndex() <= 0
                               ? QString()
                               : ui_->chapterCombo->currentText();
    for (const Formula& formula : formulas_) {
        if (!wanted.isEmpty() && fmt(formula.chapter) != wanted) {
            continue;
        }
        ui_->formulaCombo->addItem(fmt(formula.title));
        formulaIds_.push_back(formula.id);
    }
    if (ui_->formulaCombo->count() > 0) {
        ui_->formulaCombo->setCurrentIndex(0);
    }
    refreshUnknowns();
    showFormulaText();
}

const Formula* StudyHubPage::currentFormula() const {
    const int row = ui_->formulaCombo->currentIndex();
    if (row < 0 || row >= static_cast<int>(formulaIds_.size())) {
        return nullptr;
    }
    return findFormula(formulas_, formulaIds_[static_cast<std::size_t>(row)]);
}

std::string StudyHubPage::currentUnknown() const {
    const QString text = ui_->unknownCombo->currentData().toString();
    return text.toStdString();
}

void StudyHubPage::refreshUnknowns() {
    const QSignalBlocker blocker(ui_->unknownCombo);
    ui_->unknownCombo->clear();
    const Formula* formula = currentFormula();
    if (formula == nullptr) {
        rebuildInputs();
        return;
    }
    for (const FormulaForm& form : formula->forms) {
        ui_->unknownCombo->addItem(prettySymbol(form.symbol), fmt(form.symbol));
    }
    ui_->unknownCombo->setCurrentIndex(0);
    rebuildInputs();
}

void StudyHubPage::rebuildInputs() {
    inputs_.clear();
    auto* layout = qobject_cast<QVBoxLayout*>(ui_->knownHost->layout());
    if (layout == nullptr) {
        layout = new QVBoxLayout(ui_->knownHost);
        layout->setContentsMargins(0, 0, 0, 0);
        layout->setSpacing(6);
    }
    while (QLayoutItem* item = layout->takeAt(0)) {
        if (QWidget* widget = item->widget()) {
            widget->deleteLater();
        }
        delete item;
    }

    const Formula* formula = currentFormula();
    if (formula == nullptr) {
        return;
    }
    const std::string unknown = currentUnknown();
    for (const FormulaVariable& variable : requiredInputs(*formula, unknown)) {
        auto* row = new QWidget(ui_->knownHost);
        auto* rowLayout = new QHBoxLayout(row);
        rowLayout->setContentsMargins(0, 0, 0, 0);
        rowLayout->setSpacing(8);

        auto* caption = new QLabel(QStringLiteral("%1").arg(prettySymbol(variable.symbol)), row);
        caption->setMinimumWidth(46);
        caption->setObjectName(QStringLiteral("solverInputCaption"));

        auto* edit = new QLineEdit(row);
        edit->setObjectName(QStringLiteral("fieldInput"));
        edit->setText(QString::fromStdString(sigmos::Calculator::formatResult(variable.value)));
        edit->setPlaceholderText(fmt(variable.name));

        auto* hint = new QLabel(fmt(variable.unit), row);
        hint->setObjectName(QStringLiteral("hintText"));
        hint->setMinimumWidth(44);

        rowLayout->addWidget(caption);
        rowLayout->addWidget(edit, 1);
        rowLayout->addWidget(hint);
        layout->addWidget(row);
        inputs_.emplace_back(variable.symbol, edit);
    }
}

void StudyHubPage::refreshInputDefaults() {
    rebuildInputs();
}

void StudyHubPage::showFormulaText() {
    const Formula* formula = currentFormula();
    if (formula == nullptr) {
        ui_->formulaText->clear();
        ui_->noteText->clear();
        return;
    }
    QStringList lines;
    for (const FormulaForm& form : formula->forms) {
        lines << prettyExpression(form.symbol + " = " + form.expression);
    }
    ui_->formulaText->setText(lines.join(QStringLiteral("\n")));
    ui_->noteText->setText(fmt(formula->note));
}

void StudyHubPage::solve() {
    const Formula* formula = currentFormula();
    if (formula == nullptr) {
        emit noticeRequested(QStringLiteral("Pick a formula first."));
        return;
    }
    const std::string unknown = currentUnknown();

    std::map<std::string, double> known;
    for (const auto& [symbol, edit] : inputs_) {
        const QString text = edit->text().trimmed();
        if (text.isEmpty()) {
            continue;   // reported as a missing value by the solver
        }
        bool ok = false;
        const double value = text.toDouble(&ok);
        markField(edit, !ok);
        if (ok) {
            known[symbol] = value;
        }
    }

    const SolveResult result = solveFormula(*formula, unknown, known);
    if (!result.ok) {
        ui_->solverResult->setText(QStringLiteral("INPUT ERROR"));
        ui_->solverSubstitution->setText(fmt(result.error));
        setBadge(ui_->statusBadge, QStringLiteral("INPUT ERROR"), QStringLiteral("error"));
        emit statusChanged(QStringLiteral("INPUT ERROR \u00b7 %1").arg(fmt(result.error)),
                           QStringLiteral("error"));
        return;
    }

    ui_->solverResult->setText(fmt(result.formatted));
    ui_->solverSubstitution->setText(prettyExpression(result.substitution));
    setBadge(ui_->statusBadge, QStringLiteral("CALCULATED"), QStringLiteral("calculated"));
    emit statusChanged(QStringLiteral("%1 = %2 \u00b7 %3")
                           .arg(prettySymbol(unknown), fmt(result.formatted), fmt(formula->title)),
                       QStringLiteral("calculated"));

    if (session_ != nullptr) {
        session_->addRun("Formula solver",
                         formula->title + " \u00b7 solve for " + unknown,
                         unknown + " = " + result.formatted, true);
        refresh();
        emit sessionChanged();
    }
}

void StudyHubPage::resetSolver() {
    ui_->solverResult->setText(QStringLiteral("\u2014"));
    ui_->solverSubstitution->clear();
    setBadge(ui_->statusBadge, QStringLiteral("READY"), QStringLiteral("ready"));
    rebuildInputs();
    emit statusChanged(QStringLiteral("formula solver reset"), QStringLiteral("ready"));
}

} // namespace sigmos::ui
