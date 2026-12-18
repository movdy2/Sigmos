#include "StudyHubPage.h"
#include "I18n.h"

#include "ui_StudyHubPage.h"

#include "Calculator.h"
#include "Format.h"
#include "Latex.h"
#include "LatexPreview.h"
#include "Report.h"
#include "Theme.h"
#include "UiSupport.h"

#include <map>
#include <utility>
#include <vector>

#include <QComboBox>
#include <QFile>
#include <QFileInfo>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QListWidgetItem>
#include <QSignalBlocker>
#include <QStringList>
#include <QTextStream>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>

namespace sigmos::ui {
namespace {

QString fmt(const std::string& text) {
    return QString::fromStdString(text);
}

/// A fixed-width column for the sampling table, which is drawn in a monospaced edit.
QString column(double value, int width) {
    return QString::fromStdString(Format::fixed(value, 4)).rightJustified(width);
}

/// `t = (xbar - mu0)/(s/sqrt(n))` -> `t = (x̄ − μ₀)/(s/√n)` for the panels.
QString prettyExpression(const std::string& expression) {
    QString text = fmt(expression);
    text.replace(QStringLiteral("sqrt"), QStringLiteral("\u221a"));
    text.replace(QStringLiteral("xbar"), QStringLiteral("x\u0304"));
    text.replace(QStringLiteral("mu0"), QStringLiteral("\u03bc\u2080"));
    text.replace(QStringLiteral("mu"), QStringLiteral("\u03bc"));
    text.replace(QStringLiteral("sigma"), QStringLiteral("\u03c3"));
    text.replace(QStringLiteral("lambda"), QStringLiteral("\u03bb"));
    text.replace(QStringLiteral(" * "), QStringLiteral(" \u00b7 "));
    text.replace(QStringLiteral("*"), QStringLiteral("\u00b7"));
    text.replace(QStringLiteral(" - "), QStringLiteral(" \u2212 "));
    return text;
}

QString latexExpression(const QString& expression) {
    return fmt(Latex::fromPlainMath(expression.toStdString()));
}

/// Page indexes in MainWindow: 0 hub, 1 hypothesis, 2 analysis, 3 probability, 4 notes, 5 session.
int pageForArea(const std::string& area) {
    if (area == "Hypothesis test") {
        return 1;
    }
    if (area == "Analysis" || area == "Two-sample t-test" || area == "Chi-square test" ||
        area == "Linear regression") {
        return 2;
    }
    if (area == "Probability Lab" || area == "Sampling / CLT") {
        return 3;
    }
    if (area == "Calculator" || area == "Formula solver") {
        return 4;
    }
    return 5;
}

QString chapterRowLabel(const StudyChapter& chapter) {
    return QStringLiteral("%1  %2")
        .arg(chapter.number, 2, 10, QChar('0'))
        .arg(fmt(chapter.title));
}

} // namespace

StudyHubPage::StudyHubPage(QWidget* parent) : QWidget(parent), ui_(new Ui::StudyHubPage) {
    ui_->setupUi(this);
    ui_->chapterList->setTextElideMode(Qt::ElideRight);
    ui_->chapterList->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    solverEquationPreview_ = new LatexPreview(ui_->solverPanel);
    solverEquationPreview_->setObjectName(QStringLiteral("solverEquationPreview"));
    solverEquationPreview_->setCompact(true);
    solverEquationPreview_->setPointSize(15.0);
    solverEquationPreview_->setAccessibleName(QStringLiteral("Selected formula rendered as mathematics"));
    solverEquationPreview_->setAccessibleDescription(QStringLiteral("Choose a formula to preview it."));
    if (auto* layout = qobject_cast<QVBoxLayout*>(ui_->solverPanel->layout())) {
        layout->insertWidget(5, solverEquationPreview_);
    }

    solverResultPreview_ = new LatexPreview(ui_->solverLcd);
    solverResultPreview_->setObjectName(QStringLiteral("solverResultPreview"));
    solverResultPreview_->setCompact(true);
    solverResultPreview_->setPointSize(18.0);
    solverResultPreview_->setAccessibleName(QStringLiteral("Formula solver result"));
    solverResultPreview_->setAccessibleDescription(QStringLiteral("No solved value yet."));
    if (auto* layout = qobject_cast<QVBoxLayout*>(ui_->solverLcd->layout())) {
        layout->insertWidget(2, solverResultPreview_);
    }

    chapters_ = studyChapters();
    formulas_ = allFormulas();

    setBadge(ui_->statusBadge, QStringLiteral("READY"), QStringLiteral("ready"));
    ui_->tileFormulasValue->setText(QString::number(static_cast<int>(formulas_.size())));
    ui_->tileAreasValue->setText(QString::number(static_cast<int>(chapters_.size())));
    ui_->hubChip->setText(QStringLiteral("MATH 105 \u00b7 %1 CH").arg(chapters_.size()));
    ui_->solverResult->setText(QStringLiteral("\u2014"));
    ui_->solverSubstitution->clear();
    ui_->activityList->setAlternatingRowColors(true);
    ui_->hubTabs->setCurrentIndex(0);

    connectSignals();
    populateChapters();
    refreshFormulaChapters();
    ui_->tablesAlphaCombo->setCurrentIndex(1);
    refreshTables();
}

StudyHubPage::~StudyHubPage() {
    delete ui_;
}

void StudyHubPage::attachSession(sigmos::Session* session) {
    session_ = session;
    refresh();
}

void StudyHubPage::setCatalogue(std::vector<Formula> formulas,
                                std::vector<StudyChapter> chapters) {
    if (formulas.empty() || chapters.empty()) {
        return;
    }
    formulas_ = std::move(formulas);
    chapters_ = std::move(chapters);
    ui_->tileFormulasValue->setText(QString::number(static_cast<int>(formulas_.size())));
    ui_->tileAreasValue->setText(QString::number(static_cast<int>(chapters_.size())));
    ui_->hubChip->setText(QStringLiteral("MATH 105 \u00b7 %1 CH").arg(chapters_.size()));
    refreshFormulaChapters();
    populateChapters();
    refresh();
}

void StudyHubPage::selectFormula(const std::string& id) {
    const Formula* formula = findFormula(formulas_, id);
    if (formula == nullptr) {
        return;
    }
    ui_->hubTabs->setCurrentIndex(2);
    ui_->formulaChapterCombo->setCurrentIndex(0);
    refreshFormulas();
    for (std::size_t row = 0; row < formulaIds_.size(); ++row) {
        if (formulaIds_[row] != id) {
            continue;
        }
        ui_->formulaCombo->setCurrentIndex(static_cast<int>(row));
        ui_->unknownCombo->setFocus();
        emit statusChanged(QStringLiteral("%1 \u00b7 %2").arg(fmt(formula->title),
                                                              fmt(formula->chapter)),
                           QStringLiteral("ready"));
        return;
    }
}

void StudyHubPage::connectSignals() {
    connect(ui_->searchEdit, &QLineEdit::textChanged, this, [this] { filterChapters(); });
    connect(ui_->chapterList, &QListWidget::currentRowChanged, this,
            [this](int row) { showChapter(row); });

    connect(ui_->formulaChapterCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            [this](int) { refreshFormulas(); });
    connect(ui_->formulaCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            [this](int) {
                refreshUnknowns();
                showFormulaText();
            });
    connect(ui_->unknownCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            [this](int) {
                rebuildInputs();
                showFormulaText();
            });
    connect(ui_->btnSolve, &QPushButton::clicked, this, &StudyHubPage::solve);
    connect(ui_->btnResetSolver, &QPushButton::clicked, this, &StudyHubPage::resetSolver);

    connect(ui_->btnExportChapter, &QPushButton::clicked, this, &StudyHubPage::exportChapter);
    connect(ui_->btnPrintChapter, &QPushButton::clicked, this, &StudyHubPage::printChapter);

    connect(ui_->tablesAlphaCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            [this](int) { refreshTables(); });
    connect(ui_->tablesDf2Edit, &QLineEdit::returnPressed, this, &StudyHubPage::refreshTables);
    connect(ui_->tablesRowsEdit, &QLineEdit::returnPressed, this, &StudyHubPage::refreshTables);

    connect(ui_->btnClearActivity, &QPushButton::clicked, this, &StudyHubPage::clearActivity);
    connect(ui_->activityList, &QListWidget::itemDoubleClicked, this,
            [this](QListWidgetItem*) { openSelectedActivity(); });

    connect(ui_->btnOpenHypothesis, &QPushButton::clicked, this,
            [this] { emit navigateRequested(1); });
    connect(ui_->btnOpenProbability, &QPushButton::clicked, this,
            [this] { emit navigateRequested(3); });
    connect(ui_->btnOpenNotes, &QPushButton::clicked, this, [this] { emit navigateRequested(4); });
    connect(ui_->btnOpenSession, &QPushButton::clicked, this, [this] { emit navigateRequested(5); });
    connect(ui_->btnOpenArchive, &QPushButton::clicked, this, [this] { emit navigateRequested(5); });
}

void StudyHubPage::refresh() {
    const int runs = session_ == nullptr ? 0 : static_cast<int>(session_->runCount());
    const int equations = session_ == nullptr ? 0 : static_cast<int>(session_->equations().size());

    ui_->tileRunsValue->setText(QString::number(runs));
    ui_->tileEquationsValue->setText(QString::number(equations));
    ui_->tileFormulasValue->setText(QString::number(static_cast<int>(formulas_.size())));
    ui_->tileAreasValue->setText(QString::number(static_cast<int>(chapters_.size())));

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

void StudyHubPage::refreshTables() {
    // The alpha combo carries the literal levels, so the table and the readout cannot disagree.
    const QStringList levels = {QStringLiteral("0.10"), QStringLiteral("0.05"),
                                QStringLiteral("0.01")};
    const int lastLevel = static_cast<int>(levels.size()) - 1;
    const int index = std::clamp(ui_->tablesAlphaCombo->currentIndex(), 0, lastLevel);
    bool df2Ok = false;
    bool rowsOk = false;
    const double df2 = ui_->tablesDf2Edit->text().trimmed().toDouble(&df2Ok);
    const double rows = ui_->tablesRowsEdit->text().trimmed().toDouble(&rowsOk);
    markField(ui_->tablesDf2Edit, !df2Ok);
    markField(ui_->tablesRowsEdit, !rowsOk);
    if (!df2Ok || !rowsOk || rows < 1.0 || rows > 60.0) {
        ui_->tablesText->setPlainText(
            QStringLiteral("F df2 must be a positive number and ROWS must be between 1 and 60."));
        return;
    }

    const sigmos::SamplingTable table =
        sigmos::samplingTable(levels.at(index).toDouble(), df2, static_cast<int>(std::lround(rows)));
    if (!table.ok) {
        ui_->tablesText->setPlainText(
            fmt(table.issues.empty() ? std::string("The table was refused.") : table.issues.front()));
        return;
    }

    // Fixed-width columns so a monospaced edit reads like the printed pages in the book.
    QString text = QStringLiteral("%1%2%3%4%5")
                       .arg(QStringLiteral("df").rightJustified(5),
                            QStringLiteral("t 1-a/2").rightJustified(12),
                            QStringLiteral("z 1-a/2").rightJustified(12),
                            QStringLiteral("chi2 1-a").rightJustified(13),
                            QStringLiteral("F 1-a").rightJustified(12));
    for (const sigmos::SamplingRow& row : table.rows) {
        text += QStringLiteral("\n%1%2%3%4%5")
                    .arg(QString::fromStdString(Format::integer(row.df)).rightJustified(5),
                         column(row.tCritical, 12), column(row.zCritical, 12),
                         column(row.chiCritical, 13), column(row.fCritical, 12));
    }
    text += QStringLiteral("\n\nalpha = %1, F denominator df = %2")
                .arg(levels.at(index), QString::number(df2));
    ui_->tablesText->setPlainText(text);
}

void StudyHubPage::openSelectedActivity() {
    QListWidgetItem* item = ui_->activityList->currentItem();
    if (session_ == nullptr || item == nullptr) {
        return;
    }
    const int id = item->data(Qt::UserRole).toInt();
    for (const RunRecord& run : session_->runs()) {
        if (run.id != id) {
            continue;
        }
        const int page = pageForArea(run.area);
        emit navigateRequested(page);
        if (!run.payload.empty()) {
            emit runRecallRequested(fmt(run.area), fmt(run.payload));
        } else {
            emit noticeRequested(
                QStringLiteral("opened %1 from the activity log").arg(fmt(run.area)));
        }
        return;
    }
}

void StudyHubPage::clearActivity() {
    if (session_ == nullptr || session_->runCount() == 0) {
        emit noticeRequested(QStringLiteral("the activity log is already empty"));
        return;
    }
    session_->clearRuns();
    refresh();
    emit sessionChanged();
    emit statusChanged(QStringLiteral("activity log cleared"), QStringLiteral("ready"));
}

void StudyHubPage::focusSearch() {
    ui_->hubTabs->setCurrentIndex(0);
    ui_->searchEdit->setFocus(Qt::ShortcutFocusReason);
    ui_->searchEdit->selectAll();
}

QString StudyHubPage::exportDocument() {
    if (currentChapter_ < 0 || currentChapter_ >= static_cast<int>(visibleChapters_.size())) {
        return QString();
    }
    return fmt(chapterMarkdown(*visibleChapters_[static_cast<std::size_t>(currentChapter_)]));
}

void StudyHubPage::exportChapter() {
    const QString document = exportDocument();
    if (document.isEmpty()) {
        emit noticeRequested(QStringLiteral("Pick a chapter first."));
        return;
    }
    const StudyChapter& chapter = *visibleChapters_[static_cast<std::size_t>(currentChapter_)];
    const QString suggested = QStringLiteral("sigmos-chapter-%1.md").arg(chapter.number);
    const QString path = askSavePath(this, QStringLiteral("Export the chapter sheet"),
                                     QStringLiteral("Markdown (*.md);;All files (*)"), suggested);
    if (path.isEmpty()) {
        return;
    }
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        emit noticeRequested(QStringLiteral("Could not write %1").arg(path));
        return;
    }
    QTextStream stream(&file);
    stream << document;
    file.close();
    emit noticeRequested(
        QStringLiteral("Chapter %1 exported to %2").arg(chapter.number).arg(QFileInfo(path).fileName()));
    emit statusChanged(QStringLiteral("chapter sheet exported"), QStringLiteral("calculated"));
}

void StudyHubPage::printChapter() {
    if (currentChapter_ < 0 || currentChapter_ >= static_cast<int>(visibleChapters_.size())) {
        emit noticeRequested(QStringLiteral("Pick a chapter first."));
        return;
    }
    const StudyChapter& chapter = *visibleChapters_[static_cast<std::size_t>(currentChapter_)];
    printPlainText(this, QStringLiteral("Sigmos chapter %1").arg(chapter.number),
                   fmt(chapterPlainText(chapter)));
}

// ------------------------------------------------------------------ chapters -------

void StudyHubPage::populateChapters() {
    const QSignalBlocker blocker(ui_->chapterList);
    ui_->chapterList->clear();
    visibleChapters_ = searchChapters(chapters_, ui_->searchEdit->text().toStdString());
    for (const StudyChapter* chapter : visibleChapters_) {
        const QString title = chapterRowLabel(*chapter);
        auto* item = new QListWidgetItem(title, ui_->chapterList);
        item->setToolTip(title);
    }
    ui_->chapterCount->setText(
        QStringLiteral("%1 of %2 chapters")
            .arg(visibleChapters_.size())
            .arg(chapters_.size()));
    if (!visibleChapters_.empty()) {
        ui_->chapterList->setCurrentRow(0);
        showChapter(0);
    } else {
        clearChapterContent();
        ui_->chapterPlaceholder->setVisible(false);
        ui_->chapterTitle->setText(QStringLiteral("No chapter matches the search"));
        ui_->chapterMeta->clear();
        ui_->chapterSummary->clear();
        addChapterLabel(QStringLiteral("Clear the search field to show the course again."),
                        "chapterPlaceholder", true);
    }
}

void StudyHubPage::filterChapters() {
    populateChapters();
}

void StudyHubPage::clearChapterContent() {
    auto* layout = ui_->chapterContentLayout;
    while (QLayoutItem* item = layout->takeAt(0)) {
        if (QWidget* widget = item->widget()) {
            widget->deleteLater();
        }
        delete item;
    }
}

void StudyHubPage::addChapterLabel(const QString& text, const char* objectName, bool wrap) {
    auto* label = new QLabel(text, ui_->chapterScrollContents);
    label->setObjectName(QString::fromLatin1(objectName));
    label->setWordWrap(wrap);
    label->setTextInteractionFlags(Qt::TextSelectableByMouse);
    ui_->chapterContentLayout->addWidget(label);
}

void StudyHubPage::addChapterFormula(const StudyFormula& formula) {
    auto* row = new QWidget(ui_->chapterScrollContents);
    auto* layout = new QHBoxLayout(row);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(8);

    auto* content = new QWidget(row);
    auto* contentLayout = new QVBoxLayout(content);
    contentLayout->setContentsMargins(0, 0, 0, 0);
    contentLayout->setSpacing(3);

    const QString readable = prettyExpression(formula.display);
    auto* equation = new LatexPreview(content);
    equation->setObjectName(QStringLiteral("chapterEquationPreview"));
    equation->setCompact(true);
    equation->setPointSize(14.0);
    equation->setLatex(latexExpression(readable));
    equation->setAccessibleName(QStringLiteral("Rendered chapter formula"));
    equation->setAccessibleDescription(readable);
    equation->setToolTip(readable);
    contentLayout->addWidget(equation);

    auto* label = new QLabel(readable, content);
    label->setObjectName(QStringLiteral("chapterFormula"));
    label->setWordWrap(true);
    label->setTextInteractionFlags(Qt::TextSelectableByMouse);
    contentLayout->addWidget(label);
    layout->addWidget(content, 1);

    if (!formula.formulaId.empty()) {
        const std::string id = formula.formulaId;
        auto* solve = new QPushButton(QStringLiteral("SOLVE \u2192"), row);
        solve->setObjectName(QStringLiteral("btnChapterSolve"));
        solve->setCursor(Qt::PointingHandCursor);
        solve->setToolTip(QStringLiteral("Open this formula in the solver"));
        connect(solve, &QPushButton::clicked, this, [this, id] { selectFormula(id); });
        layout->addWidget(solve, 0, Qt::AlignTop);
    } else if (!formula.displayOnly.empty()) {
        // A reference row says why it cannot be solved instead of offering a dead button.
        auto* chip = new QLabel(QStringLiteral("REFERENCE"), row);
        chip->setObjectName(QStringLiteral("chapterReference"));
        chip->setToolTip(fmt(formula.displayOnly));
        layout->addWidget(chip, 0, Qt::AlignTop);

        auto* reason = new QLabel(fmt(formula.displayOnly), row);
        reason->setObjectName(QStringLiteral("chapterFormulaCondition"));
        reason->setWordWrap(true);
        ui_->chapterContentLayout->addWidget(row);
        ui_->chapterContentLayout->addWidget(reason);
        return;
    }
    ui_->chapterContentLayout->addWidget(row);
}

void StudyHubPage::addChapterStretch() {
    ui_->chapterContentLayout->addStretch(1);
}

bool StudyHubPage::placeholderHidden() const {
    return ui_->chapterPlaceholder->isHidden();
}

void StudyHubPage::showChapter(int row) {
    clearChapterContent();
    currentChapter_ = row;
    if (row < 0 || row >= static_cast<int>(visibleChapters_.size())) {
        currentChapter_ = -1;
        ui_->chapterPlaceholder->setVisible(true);
        addChapterStretch();
        return;
    }
    ui_->chapterPlaceholder->setVisible(false);
    const StudyChapter& chapter = *visibleChapters_[static_cast<std::size_t>(row)];

    ui_->chapterTitle->setText(fmt(chapterHeading(chapter)));
    const QString reference = chapter.notesRef.empty()
                                  ? fmt(chapter.reference)
                                  : QStringLiteral("%1  \u00b7  %2").arg(fmt(chapter.reference),
                                                                          fmt(chapter.notesRef));
    ui_->chapterMeta->setText(QStringLiteral("%1  \u00b7  %2 sections  \u00b7  %3 formulas")
                                  .arg(reference)
                                  .arg(chapter.sections.size())
                                  .arg(chapterFormulas(chapter).size()));
    ui_->chapterSummary->setText(fmt(chapter.summary));

    if (!chapter.objectives.empty()) {
        addChapterLabel(QStringLiteral("OBJECTIVES"), "chapterSectionTitle");
        for (const std::string& objective : chapter.objectives) {
            addChapterLabel(QStringLiteral("\u2022  %1").arg(fmt(objective)), "chapterPoint");
        }
    }

    for (const StudySection& section : chapter.sections) {
        addChapterLabel(fmt(section.title), "chapterSectionTitle");
        for (const std::string& point : section.points) {
            addChapterLabel(QStringLiteral("\u2022  %1").arg(fmt(point)), "chapterPoint");
        }
        for (const StudyFormula& formula : section.formulas) {
            addChapterFormula(formula);
            if (!formula.condition.empty()) {
                addChapterLabel(fmt(formula.condition), "chapterFormulaCondition");
            }
        }
    }
    addChapterStretch();
}

// ------------------------------------------------------------- formula solver ------

void StudyHubPage::refreshFormulaChapters() {
    const QSignalBlocker blocker(ui_->formulaChapterCombo);
    ui_->formulaChapterCombo->clear();
    ui_->formulaChapterCombo->addItem(QStringLiteral("All chapters"));
    for (const std::string& chapter : formulaChapters(formulas_)) {
        ui_->formulaChapterCombo->addItem(localized(chapter.c_str(), loadLanguage()), fmt(chapter));
    }
    ui_->formulaChapterCombo->setCurrentIndex(0);
    refreshFormulas();
}

void StudyHubPage::refreshFormulas() {
    const QSignalBlocker blocker(ui_->formulaCombo);
    ui_->formulaCombo->clear();
    formulaIds_.clear();

    const QString wanted = ui_->formulaChapterCombo->currentIndex() <= 0
                               ? QString()
                               : ui_->formulaChapterCombo->currentData().toString();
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
    return ui_->unknownCombo->currentData().toString().toStdString();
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
        ui_->unknownCombo->addItem(prettyExpression(form.symbol), fmt(form.symbol));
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

        auto* caption = new QLabel(prettyExpression(variable.symbol), row);
        caption->setMinimumWidth(46);
        caption->setObjectName(QStringLiteral("solverInputCaption"));

        auto* edit = new QLineEdit(row);
        edit->setObjectName(QStringLiteral("fieldInput"));
        edit->setText(QString::fromStdString(Calculator::formatResult(variable.value)));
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

std::string StudyHubPage::solverPayload() const {
    const Formula* formula = currentFormula();
    if (formula == nullptr) {
        return std::string();
    }
    std::vector<std::pair<std::string, std::string>> fields = {{"formula", formula->id},
                                                               {"unknown", currentUnknown()}};
    for (const auto& [symbol, edit] : inputs_) {
        const QString text = edit->text().trimmed();
        if (!text.isEmpty()) {
            fields.emplace_back("v." + symbol, sstr(text));
        }
    }
    return sigmos::encodePayload(fields);
}

bool StudyHubPage::loadPayload(const std::string& payload) {
    std::map<std::string, std::string> fields;
    if (!sigmos::decodePayload(payload, fields)) {
        return false;
    }
    const ReplayGuard guard(replaying_);
    const std::string id = sigmos::payloadValue(fields, "formula");
    if (id.empty() || findFormula(formulas_, id) == nullptr) {
        return false;
    }
    selectFormula(id);   // also clears the chapter filter, so the row is in the combo

    const std::string unknown = sigmos::payloadValue(fields, "unknown");
    if (!unknown.empty()) {
        for (int row = 0; row < ui_->unknownCombo->count(); ++row) {
            if (sstr(ui_->unknownCombo->itemData(row).toString()) == unknown) {
                ui_->unknownCombo->setCurrentIndex(row);
                break;
            }
        }
    }
    rebuildInputs();   // one rebuild after the combo moved, so the rows match the unknown
    for (auto& [symbol, edit] : inputs_) {
        const std::string value = sigmos::payloadValue(fields, "v." + symbol);
        if (!value.empty()) {
            edit->setText(fmt(value));
        }
    }

    solve();
    return true;
}

void StudyHubPage::showFormulaText() {
    const Formula* formula = currentFormula();
    if (formula == nullptr) {
        ui_->formulaText->clear();
        ui_->noteText->clear();
        solverEquationPreview_->setLatex(QString());
        solverEquationPreview_->setAccessibleDescription(QStringLiteral("Choose a formula to preview it."));
        return;
    }
    QStringList lines;
    const FormulaForm* selected = nullptr;
    for (const FormulaForm& form : formula->forms) {
        lines << prettyExpression(form.symbol + " = " + form.expression);
        if (selected == nullptr && form.symbol == currentUnknown()) {
            selected = &form;
        }
    }
    ui_->formulaText->setText(lines.join(QStringLiteral("\n")));
    if (selected == nullptr && !formula->forms.empty()) {
        selected = &formula->forms.front();
    }
    if (selected != nullptr) {
        const QString readable = prettyExpression(selected->symbol + " = " + selected->expression);
        solverEquationPreview_->setLatex(latexExpression(readable));
        solverEquationPreview_->setAccessibleDescription(readable);
        solverEquationPreview_->setToolTip(readable);
    }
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
            continue;   // the solver reports the missing symbol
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
        solverResultPreview_->setLatex(QString());
        solverResultPreview_->setErrorText(fmt(result.error));
        ui_->solverSubstitution->setText(fmt(result.error));
        setBadge(ui_->statusBadge, QStringLiteral("INPUT ERROR"), QStringLiteral("error"));
        emit statusChanged(QStringLiteral("INPUT ERROR \u00b7 %1").arg(fmt(result.error)),
                           QStringLiteral("error"));
        return;
    }

    ui_->solverResult->setText(fmt(result.formatted));
    solverResultPreview_->setErrorText(QString());
    const QString solvedEquation = prettyExpression(unknown + " = " + result.formatted);
    solverResultPreview_->setLatex(latexExpression(solvedEquation));
    solverResultPreview_->setAccessibleDescription(solvedEquation);
    // The working, not just the substitution: the formula, the same formula with the numbers in,
    // the answer, and the answer put back through another form of it (`✓ s = 9.65216`).
    QStringList working;
    for (const std::string& step : result.steps) {
        working << prettyExpression(step);
    }
    if (!result.check.empty()) {
        working << prettyExpression(result.check);
    }
    ui_->solverSubstitution->setText(working.isEmpty() ? prettyExpression(result.substitution)
                                                       : working.join(QStringLiteral("\n")));
    setBadge(ui_->statusBadge, QStringLiteral("CALCULATED"), QStringLiteral("calculated"));
    emit statusChanged(QStringLiteral("%1 = %2 \u00b7 %3")
                           .arg(prettyExpression(unknown), fmt(result.formatted),
                                fmt(formula->title)),
                       QStringLiteral("calculated"));

    if (session_ != nullptr && !replaying_) {
        session_->addRun("Formula solver", formula->title + " \u00b7 solve for " + unknown,
                         unknown + " = " + result.formatted, true, solverPayload());
        refresh();
        emit sessionChanged();
    }
}

void StudyHubPage::resetSolver() {
    ui_->solverResult->setText(QStringLiteral("\u2014"));
    solverResultPreview_->setErrorText(QString());
    solverResultPreview_->setLatex(QString());
    solverResultPreview_->setAccessibleDescription(QStringLiteral("No solved value yet."));
    ui_->solverSubstitution->clear();
    setBadge(ui_->statusBadge, QStringLiteral("READY"), QStringLiteral("ready"));
    rebuildInputs();
    emit statusChanged(QStringLiteral("formula solver reset"), QStringLiteral("ready"));
}

} // namespace sigmos::ui
