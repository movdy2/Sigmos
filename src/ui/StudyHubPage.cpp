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
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QListWidgetItem>
#include <QSignalBlocker>
#include <QStyle>
#include <QStringList>
#include <QTextStream>
#include <QVBoxLayout>

#include <algorithm>
#include <array>
#include <cmath>

namespace sigmos::ui {
namespace {

struct PracticeQuestion {
    int chapter;
    const char* prompt;
    const char* equation;
    std::array<const char*, 4> choices;
    int correct;
    const char* explanation;
};

const std::array<PracticeQuestion, 6>& practiceQuestions() {
    static const std::array<PracticeQuestion, 6> questions = {{
        {3, "For a continuous random variable X, what is P(X = x)?", "P(X = x) = 0",
         {"0", "f(x)", "1", "Not enough information"}, 0,
         "A single point has probability zero for a continuous variable; density is not point probability."},
        {8, "If the population standard deviation is σ, what is the standard error of the sample mean?",
         "SE_{\\bar{x}} = \\frac{\\sigma}{\\sqrt{n}}",
         {"σ / √n", "σ / n", "σ · √n", "√n / σ"}, 0,
         "The standard deviation of x-bar decreases with the square root of the sample size."},
        {1, "Which denominator makes the usual sample variance unbiased for population variance?",
         "s^2 = \\frac{\\sum (x_i - \\bar{x})^2}{n - 1}",
         {"n", "n − 1", "n + 1", "n²"}, 1,
         "The Bessel correction uses n − 1 degrees of freedom when estimating variance from a sample."},
        {9, "What does a p-value mean when the null hypothesis is assumed true?",
         "p = P(\\text{result this extreme or more} \\mid H_0)",
         {"Probability that H₀ is true", "Probability of this result or a more extreme one", "The significance level α", "The power of the test"}, 1,
         "A p-value is conditional on H₀; it is not the probability that H₀ itself is true."},
        {9, "A Type I error occurs when we…", "\\alpha = P(\\text{reject } H_0 \\mid H_0 \\text{ true})",
         {"Reject a true H₀", "Fail to reject a false H₀", "Reject a false H₀", "Accept a true H₀"}, 0,
         "The Type I error rate is α: rejecting H₀ even though it is true."},
        {9, "In one-way ANOVA, what does the F statistic compare?",
         "F = \\frac{MS_{\\text{between}}}{MS_{\\text{within}}}",
         {"Between-group variance to within-group variance", "The largest group mean to the smallest", "Observed counts to expected counts", "Total variance to sample size"}, 0,
         "A large F suggests variation between group means is large relative to within-group variation."},
    }};
    return questions;
}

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

    solverWorkingContainer_ = new QWidget(ui_->solverLcd);
    solverWorkingContainer_->setObjectName(QStringLiteral("solverWorkingContainer"));
    solverWorkingLayout_ = new QVBoxLayout(solverWorkingContainer_);
    solverWorkingLayout_->setContentsMargins(0, 0, 0, 0);
    solverWorkingLayout_->setSpacing(2);
    if (auto* layout = qobject_cast<QVBoxLayout*>(ui_->solverLcd->layout())) {
        layout->insertWidget(4, solverWorkingContainer_);
    }
    solverWorkingContainer_->hide();
    ui_->solverSubstitution->hide();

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

    buildPracticePage();
    connectSignals();
    populateChapters();
    refreshFormulaChapters();
    ui_->tablesAlphaCombo->setCurrentIndex(1);
    refreshTables();
    retranslatePractice();
}

StudyHubPage::~StudyHubPage() {
    delete ui_;
}

void StudyHubPage::attachSession(sigmos::Session* session) {
    session_ = session;
    refresh();
}

void StudyHubPage::buildPracticePage() {
    practicePage_ = new QWidget(ui_->hubTabs);
    practicePage_->setObjectName(QStringLiteral("practicePage"));
    auto* pageLayout = new QVBoxLayout(practicePage_);
    pageLayout->setContentsMargins(12, 12, 12, 12);
    pageLayout->addStretch(1);

    auto* card = new QFrame(practicePage_);
    card->setObjectName(QStringLiteral("practiceCard"));
    card->setMinimumWidth(460);
    card->setMaximumWidth(860);
    auto* cardLayout = new QVBoxLayout(card);
    cardLayout->setContentsMargins(22, 20, 22, 20);
    cardLayout->setSpacing(12);

    auto* heading = new QLabel(card);
    heading->setObjectName(QStringLiteral("practiceHeading"));
    cardLayout->addWidget(heading);

    auto* meta = new QHBoxLayout;
    meta->setSpacing(12);
    practiceProgress_ = new QLabel(card);
    practiceProgress_->setObjectName(QStringLiteral("practiceProgress"));
    practiceScore_ = new QLabel(card);
    practiceScore_->setObjectName(QStringLiteral("practiceScore"));
    practiceScore_->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    meta->addWidget(practiceProgress_, 1);
    meta->addWidget(practiceScore_);
    cardLayout->addLayout(meta);

    practicePrompt_ = new QLabel(card);
    practicePrompt_->setObjectName(QStringLiteral("practicePrompt"));
    practicePrompt_->setWordWrap(true);
    practicePrompt_->setMinimumHeight(54);
    practicePrompt_->setTextFormat(Qt::PlainText);
    cardLayout->addWidget(practicePrompt_);

    practiceEquation_ = new LatexPreview(card);
    practiceEquation_->setObjectName(QStringLiteral("practiceEquation"));
    practiceEquation_->setCompact(true);
    practiceEquation_->setPointSize(18.0);
    practiceEquation_->setMinimumHeight(52);
    practiceEquation_->setAccessibleName(QStringLiteral("Practice question equation"));
    cardLayout->addWidget(practiceEquation_);

    auto* choices = new QGridLayout;
    choices->setHorizontalSpacing(10);
    choices->setVerticalSpacing(10);
    for (int index = 0; index < 4; ++index) {
        auto* choice = new QPushButton(card);
        choice->setObjectName(QStringLiteral("practiceChoice"));
        choice->setProperty("choiceIndex", index);
        choice->setMinimumHeight(48);
        choice->setCursor(Qt::PointingHandCursor);
        choice->setFocusPolicy(Qt::StrongFocus);
        practiceChoices_.push_back(choice);
        choices->addWidget(choice, index / 2, index % 2);
        connect(choice, &QPushButton::clicked, this,
                [this, index] { answerPractice(index); });
    }
    cardLayout->addLayout(choices);

    practiceFeedback_ = new QLabel(card);
    practiceFeedback_->setObjectName(QStringLiteral("practiceFeedback"));
    practiceFeedback_->setWordWrap(true);
    practiceFeedback_->setMinimumHeight(42);
    practiceFeedback_->setVisible(false);
    cardLayout->addWidget(practiceFeedback_);

    auto* actions = new QHBoxLayout;
    practiceReset_ = new QPushButton(card);
    practiceReset_->setObjectName(QStringLiteral("practiceReset"));
    practiceReset_->setMinimumHeight(40);
    practiceReset_->setCursor(Qt::PointingHandCursor);
    connect(practiceReset_, &QPushButton::clicked, this, [this] {
        practiceIndex_ = 0;
        practiceAnswered_ = 0;
        practiceCorrect_ = 0;
        showPracticeQuestion();
    });
    actions->addWidget(practiceReset_);
    actions->addStretch(1);
    practiceNext_ = new QPushButton(card);
    practiceNext_->setObjectName(QStringLiteral("practiceNext"));
    practiceNext_->setMinimumWidth(180);
    practiceNext_->setMinimumHeight(40);
    practiceNext_->setCursor(Qt::PointingHandCursor);
    practiceNext_->setEnabled(false);
    connect(practiceNext_, &QPushButton::clicked, this, [this] {
        if (practiceSelected_ >= 0) {
            practiceIndex_ = (practiceIndex_ + 1) %
                             static_cast<int>(practiceQuestions().size());
            showPracticeQuestion();
        }
    });
    actions->addWidget(practiceNext_);
    cardLayout->addLayout(actions);

    pageLayout->addWidget(card, 0, Qt::AlignHCenter);
    pageLayout->addStretch(2);
    ui_->hubTabs->addTab(practicePage_, QString());
    retranslatePractice();
}

void StudyHubPage::retranslatePractice() {
    if (practicePage_ == nullptr) {
        return;
    }
    const sigmos::Language language = loadLanguage();
    const auto& questions = practiceQuestions();
    const PracticeQuestion& question = questions[static_cast<std::size_t>(practiceIndex_)];
    const int tab = ui_->hubTabs->indexOf(practicePage_);
    if (tab >= 0) {
        ui_->hubTabs->setTabText(tab, localized(QStringLiteral("QUICK PRACTICE"), language));
    }
    if (auto* heading = practicePage_->findChild<QLabel*>(QStringLiteral("practiceHeading"))) {
        heading->setText(localized(QStringLiteral("MATH 105 QUICK CHECK"), language));
    }
    practiceProgress_->setText(
        localized(QStringLiteral("QUESTION %1 OF %2 · CHAPTER %3"), language)
            .arg(practiceIndex_ + 1)
            .arg(questions.size())
            .arg(question.chapter));
    practiceScore_->setText(localized(QStringLiteral("SCORE: %1 / %2"), language)
                                 .arg(practiceCorrect_)
                                 .arg(practiceAnswered_));
    practicePrompt_->setText(localized(QString::fromUtf8(question.prompt), language));
    practiceEquation_->setLatex(QString::fromUtf8(question.equation));
    practiceEquation_->setVisible(question.equation[0] != '\0');

    for (std::size_t index = 0; index < practiceChoices_.size(); ++index) {
        QPushButton* button = practiceChoices_[index];
        button->setText(localized(QString::fromUtf8(question.choices[index]), language));
        button->setEnabled(practiceSelected_ < 0);
        QString state;
        if (practiceSelected_ >= 0) {
            if (static_cast<int>(index) == question.correct) {
                state = QStringLiteral("correct");
            } else if (static_cast<int>(index) == practiceSelected_) {
                state = QStringLiteral("wrong");
            }
        }
        button->setProperty("answerState", state);
        button->style()->unpolish(button);
        button->style()->polish(button);
    }

    if (practiceSelected_ >= 0) {
        const bool correct = practiceSelected_ == question.correct;
        const QString prefix = localized(correct ? QStringLiteral("CORRECT")
                                                 : QStringLiteral("REVIEW"), language);
        const QString explanation = localized(QString::fromUtf8(question.explanation), language);
        practiceFeedback_->setText(QStringLiteral("%1 · %2").arg(prefix, explanation));
        practiceFeedback_->setProperty("answerState", correct ? QStringLiteral("correct")
                                                               : QStringLiteral("wrong"));
        practiceFeedback_->style()->unpolish(practiceFeedback_);
        practiceFeedback_->style()->polish(practiceFeedback_);
        practiceFeedback_->show();
        practiceNext_->setEnabled(true);
    } else {
        practiceFeedback_->clear();
        practiceFeedback_->hide();
        practiceNext_->setEnabled(false);
    }
    practiceNext_->setText(localized(QStringLiteral("NEXT QUESTION →"), language));
    practiceReset_->setText(localized(QStringLiteral("RESET PRACTICE"), language));
}

void StudyHubPage::showPracticeQuestion() {
    practiceSelected_ = -1;
    retranslatePractice();
}

void StudyHubPage::answerPractice(int choice) {
    if (practiceSelected_ >= 0 || choice < 0 || choice >= static_cast<int>(practiceChoices_.size())) {
        return;
    }
    practiceSelected_ = choice;
    ++practiceAnswered_;
    if (choice == practiceQuestions()[static_cast<std::size_t>(practiceIndex_)].correct) {
        ++practiceCorrect_;
    }
    retranslatePractice();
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
    const int selectedRun = ui_->activityList->currentItem() == nullptr
                                ? -1
                                : ui_->activityList->currentItem()->data(Qt::UserRole).toInt();
    const int runs = session_ == nullptr ? 0 : static_cast<int>(session_->runCount());
    const int equations = session_ == nullptr ? 0 : static_cast<int>(session_->equations().size());

    ui_->tileRunsValue->setText(QString::number(runs));
    ui_->tileEquationsValue->setText(QString::number(equations));
    ui_->tileFormulasValue->setText(QString::number(static_cast<int>(formulas_.size())));
    ui_->tileAreasValue->setText(QString::number(static_cast<int>(chapters_.size())));

    ui_->activityList->clear();
    if (session_ != nullptr) {
        for (const RunRecord& run : session_->recent(14)) {
            const sigmos::Language language = loadLanguage();
            const QString text = QStringLiteral("%1  \u00b7  %2   \u2192   %3")
                                     .arg(localized(fmt(run.area), language),
                                          localized(fmt(run.description), language),
                                          localized(fmt(run.result), language));
            auto* item = new QListWidgetItem(text);
            item->setData(Qt::UserRole, static_cast<int>(run.id));
            if (!run.valid) {
                item->setForeground(Palette::red());
            }
            ui_->activityList->addItem(item);
        }
    }
    if (ui_->activityList->count() == 0) {
        auto* item = new QListWidgetItem(localized(
            QStringLiteral("No activity yet \u2014 run a test, a probability or a calculation."),
            loadLanguage()));
        item->setFlags(Qt::NoItemFlags);
        ui_->activityList->addItem(item);
    }
    if (selectedRun >= 0) {
        for (int row = 0; row < ui_->activityList->count(); ++row) {
            QListWidgetItem* item = ui_->activityList->item(row);
            if (item->data(Qt::UserRole).toInt() == selectedRun) {
                ui_->activityList->setCurrentItem(item);
                break;
            }
        }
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
            emit noticeRequested(localized(QStringLiteral("Opened %1 from the activity log"),
                                            loadLanguage())
                                     .arg(localized(fmt(run.area), loadLanguage())));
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

void StudyHubPage::clearSolverWorking() {
    while (QLayoutItem* item = solverWorkingLayout_->takeAt(0)) {
        if (QWidget* widget = item->widget()) {
            widget->deleteLater();
        }
        delete item;
    }
    solverWorkingContainer_->hide();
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
        clearSolverWorking();
        ui_->solverResult->setText(QStringLiteral("INPUT ERROR"));
        solverResultPreview_->setLatex(QString());
        solverResultPreview_->setErrorText(fmt(result.error));
        ui_->solverSubstitution->setText(fmt(result.error));
        ui_->solverSubstitution->show();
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
    clearSolverWorking();
    ui_->solverSubstitution->hide();
    const QStringList steps = working.isEmpty() ? QStringList{prettyExpression(result.substitution)}
                                                 : working;
    for (const QString& step : steps) {
        auto* preview = new LatexPreview(solverWorkingContainer_);
        preview->setObjectName(QStringLiteral("solverStepPreview"));
        preview->setCompact(true);
        preview->setPointSize(12.0);
        preview->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
        preview->setLatex(latexExpression(step));
        preview->setAccessibleName(QStringLiteral("Formula solver step rendered as mathematics"));
        preview->setAccessibleDescription(step);
        preview->setToolTip(step);
        solverWorkingLayout_->addWidget(preview);
    }
    solverWorkingContainer_->show();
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
    clearSolverWorking();
    ui_->solverSubstitution->clear();
    ui_->solverSubstitution->hide();
    setBadge(ui_->statusBadge, QStringLiteral("READY"), QStringLiteral("ready"));
    rebuildInputs();
    emit statusChanged(QStringLiteral("formula solver reset"), QStringLiteral("ready"));
}

} // namespace sigmos::ui
