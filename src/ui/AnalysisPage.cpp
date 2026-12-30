#include "AnalysisPage.h"

#include "ui_AnalysisPage.h"

#include "Format.h"
#include "LatexPreview.h"
#include "Theme.h"
#include "UiSupport.h"

#include <map>

#include <QCheckBox>
#include <QComboBox>
#include <QFile>
#include <QFileInfo>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QTextStream>
#include <QVBoxLayout>

#include <cmath>

namespace sigmos::ui {
namespace {

QString fmt(const std::string& text) {
    return QString::fromStdString(text);
}

QString number(double value, int decimals = 4) {
    return QString::fromStdString(Format::fixed(value, decimals));
}

QString pText(double p) {
    return QString::fromStdString(Format::pValue(p));
}

/// A right-aligned column of four decimals, so the residuals table lines up in a monospaced edit.
QString column(double value) {
    return QString::fromStdString(Format::fixed(value, 4)).rightJustified(10);
}

QString residualsText(const std::vector<sigmos::ResidualRow>& rows) {
    QString text = QStringLiteral("%1%2%3%4").arg(QStringLiteral("x").rightJustified(10),
                                                  QStringLiteral("y").rightJustified(10),
                                                  QStringLiteral("yhat").rightJustified(10),
                                                  QStringLiteral("e").rightJustified(10));
    for (const sigmos::ResidualRow& row : rows) {
        text += QStringLiteral("\n%1%2%3%4")
                    .arg(column(row.x), column(row.y), column(row.fitted), column(row.residual));
    }
    return text;
}

QString tailName(int index) {
    switch (index) {
    case 1:
        return QStringLiteral("LEFT");
    case 2:
        return QStringLiteral("RIGHT");
    case 0:
    default:
        return QStringLiteral("2-TAIL");
    }
}

} // namespace

AnalysisPage::AnalysisPage(QWidget* parent) : QWidget(parent), ui_(new Ui::AnalysisPage) {
    ui_->setupUi(this);

    resultEquationPreview_ = new LatexPreview(ui_->readoutPanel);
    resultEquationPreview_->setObjectName(QStringLiteral("analysisEquationPreview"));
    resultEquationPreview_->setCompact(true);
    resultEquationPreview_->setPointSize(14.0);
    resultEquationPreview_->setAccessibleName(QStringLiteral("Analysis result rendered as mathematics"));
    resultEquationPreview_->setAccessibleDescription(QStringLiteral("Run an analysis to see its result equation."));
    if (auto* layout = qobject_cast<QVBoxLayout*>(ui_->readoutPanel->layout())) {
        layout->insertWidget(6, resultEquationPreview_);
    }

    setBadge(ui_->statusBadge, QStringLiteral("READY"), QStringLiteral("ready"));
    connectSignals();
    showModel(0);
}

AnalysisPage::~AnalysisPage() {
    delete ui_;
}

void AnalysisPage::attachSession(sigmos::Session* session) {
    session_ = session;
    refresh();
}

void AnalysisPage::connectSignals() {
    connect(ui_->modeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            [this](int index) { showModel(index); });
    connect(ui_->chiKindCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            [this](int kind) {
                // Goodness of fit reads two lists; the contingency table and the ANOVA read rows.
                ui_->chiExpectedEdit->setEnabled(kind == 0);
                ui_->chiObservedCaption->setText(
                    kind == 2 ? QStringLiteral("GROUPS") : QStringLiteral("OBSERVED COUNTS"));
                ui_->readoutMainCaption->setText(kind == 2 ? QStringLiteral("F")
                                                           : QStringLiteral("CHI-SQUARE"));
                setBadge(ui_->statusBadge, QStringLiteral("READY"), QStringLiteral("ready"));
            });
    connect(ui_->estKindCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            [this](int kind) { showEstimateKind(kind); });
    connect(ui_->estSideCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            [this](int) {
                setBadge(ui_->statusBadge, QStringLiteral("READY"), QStringLiteral("ready"));
            });
    connect(ui_->btnRunAnalysis, &QPushButton::clicked, this, &AnalysisPage::run);
    connect(ui_->btnResetAnalysis, &QPushButton::clicked, this, &AnalysisPage::reset);
    for (QLineEdit* edit : {ui_->n1Edit, ui_->mean1Edit, ui_->sd1Edit, ui_->n2Edit, ui_->mean2Edit,
                            ui_->sd2Edit, ui_->alphaEdit, ui_->chiObservedEdit,
                            ui_->chiExpectedEdit, ui_->xEdit, ui_->yEdit, ui_->estNEdit,
                            ui_->estMeanEdit, ui_->estSdEdit, ui_->estGuessEdit,
                            ui_->estMarginEdit, ui_->estConfEdit}) {
        connect(edit, &QLineEdit::returnPressed, this, &AnalysisPage::run);
    }
}

void AnalysisPage::setModel(int index) {
    if (index < 0 || index >= ui_->modeCombo->count()) {
        return;
    }
    ui_->modeCombo->setCurrentIndex(index);   // the combo's own handler calls showModel()
    showModel(index);
}

void AnalysisPage::showModel(int index) {
    ui_->inputStack->setCurrentIndex(index);
    lastValid_ = false;
    report_.clear();
    markField(ui_->chiObservedEdit, false);
    markField(ui_->chiExpectedEdit, false);
    ui_->analysisError->clear();
    ui_->readoutMain->setText(QStringLiteral("\u2014"));
    resultEquationPreview_->setLatex(QString());
    ui_->pValue->setText(QStringLiteral("\u2014"));
    ui_->criticalValue->setText(QStringLiteral("\u2014"));
    ui_->dfValue->setText(QStringLiteral("\u2014"));
    ui_->intervalValue->setText(QStringLiteral("\u2014"));
    ui_->effectValue->setText(QStringLiteral("\u2014"));
    ui_->decisionBadge->setText(QStringLiteral("AWAITING INPUT"));
    ui_->interpretationText->setText(QStringLiteral("Pick a model, fill its inputs and run it."));
    ui_->residualCaption->setVisible(false);
    ui_->residualTable->setVisible(false);
    // Estimation reads a confidence level, not a significance level.
    ui_->alphaCaption->setVisible(index != 3);
    ui_->alphaEdit->setVisible(index != 3);

    switch (index) {
    case 1:
        modelName_ = QStringLiteral("Chi-square test");
        ui_->readoutModel->setText(QStringLiteral("Chi-square test"));
        ui_->readoutMainCaption->setText(QStringLiteral("CHI-SQUARE"));
        break;
    case 2:
        modelName_ = QStringLiteral("Linear regression");
        ui_->readoutModel->setText(QStringLiteral("Linear regression"));
        ui_->readoutMainCaption->setText(QStringLiteral("SLOPE"));
        break;
    case 3:
        modelName_ = QStringLiteral("Estimation");
        ui_->readoutModel->setText(QStringLiteral("Estimation"));
        ui_->readoutMainCaption->setText(QStringLiteral("INTERVAL"));
        showEstimateKind(ui_->estKindCombo->currentIndex());
        break;
    case 0:
    default:
        modelName_ = QStringLiteral("Two-sample t-test");
        ui_->readoutModel->setText(QStringLiteral("Two-sample t-test"));
        ui_->readoutMainCaption->setText(QStringLiteral("STATISTIC"));
        break;
    }
    setBadge(ui_->statusBadge, QStringLiteral("READY"), QStringLiteral("ready"));
    emit statusChanged(modelName_, QStringLiteral("ready"));
}

void AnalysisPage::showEstimateKind(int kind) {
    // 0 mean interval, 1 proportion interval, 2 size for a mean, 3 size for a proportion.
    const bool sizing = kind >= 2;
    const bool proportion = kind == 1 || kind == 3;

    ui_->estNCaption->setVisible(!sizing);
    ui_->estNEdit->setVisible(!sizing);
    ui_->estMeanCaption->setVisible(kind == 0 || kind == 1);
    ui_->estMeanEdit->setVisible(kind == 0 || kind == 1);
    ui_->estSdCaption->setVisible(!proportion);
    ui_->estSdEdit->setVisible(!proportion);
    ui_->estGuessCaption->setVisible(proportion);
    ui_->estGuessEdit->setVisible(proportion);
    ui_->estMarginCaption->setVisible(sizing);
    ui_->estMarginEdit->setVisible(sizing);
    ui_->estSideCaption->setVisible(!sizing);
    ui_->estSideCombo->setVisible(!sizing);
    ui_->estZBox->setVisible(kind == 0);

    ui_->estNCaption->setText(proportion ? QStringLiteral("TRIALS n")
                                         : QStringLiteral("SAMPLE SIZE n"));
    ui_->estMeanCaption->setText(proportion ? QStringLiteral("SUCCESSES k")
                                            : QStringLiteral("MEAN x-bar"));
    ui_->estSdCaption->setText(kind == 0 ? QStringLiteral("SPREAD s or sigma")
                                         : QStringLiteral("SPREAD sigma"));
    ui_->estGuessCaption->setText(QStringLiteral("GUESS p"));
    ui_->estMarginCaption->setText(proportion ? QStringLiteral("TARGET MARGIN e")
                                              : QStringLiteral("TARGET MARGIN e"));
    ui_->readoutMainCaption->setText(sizing ? QStringLiteral("SAMPLE SIZE")
                                            : QStringLiteral("INTERVAL"));
    ui_->estHint->setText(proportion
                              ? QStringLiteral("Trials and successes estimate p; a proportion size "
                                               "reads the planning guess and the margin.")
                              : QStringLiteral("A mean interval reads n, x-bar and the spread; "
                                               "sizing reads the target margin."));
}

/// A one-sided interval has an open end; print it as the number line writes it.
QString intervalBound(double value) {
    if (std::isinf(value)) {
        return value > 0.0 ? QStringLiteral("+\u221e") : QStringLiteral("\u2212\u221e");
    }
    return number(value);
}

void AnalysisPage::refresh() {
    setBadge(ui_->statusBadge, QStringLiteral("READY"), QStringLiteral("ready"));
}

void AnalysisPage::showError(const QString& text) {
    lastValid_ = false;
    resultEquationPreview_->setLatex(QString());
    ui_->residualTable->setVisible(false);
    ui_->residualCaption->setVisible(false);
    ui_->analysisError->setText(text);
    setBadge(ui_->statusBadge, QStringLiteral("INPUT ERROR"), QStringLiteral("error"));
    emit statusChanged(QStringLiteral("INPUT ERROR \u00b7 %1").arg(text), QStringLiteral("error"));
}

void AnalysisPage::showResult(const QString& model, const QString& statisticCaption,
                              const QString& statistic, const QString& pValue,
                              const QString& critical, const QString& df, const QString& interval,
                              const QString& effect, const QString& interpretation,
                              bool rejectNull) {
    lastValid_ = true;
    ui_->analysisError->clear();
    ui_->readoutModel->setText(model);
    ui_->readoutMainCaption->setText(statisticCaption);
    ui_->readoutMain->setText(statistic);
    ui_->pValue->setText(pValue);
    ui_->criticalValue->setText(critical);
    ui_->dfValue->setText(df);
    ui_->intervalValue->setText(interval);
    ui_->effectValue->setText(effect);
    ui_->decisionBadge->setText(
        QString::fromStdString(decisionLabel(rejectNull)));
    setBadge(ui_->statusBadge,
             rejectNull ? QStringLiteral("REJECT H0") : QStringLiteral("KEEP H0"),
             rejectNull ? QStringLiteral("error") : QStringLiteral("ready"));
    ui_->interpretationText->setText(interpretation);

    QString statisticSymbol = QStringLiteral("T");
    if (statisticCaption.contains(QStringLiteral("CHI"), Qt::CaseInsensitive)) {
        statisticSymbol = QStringLiteral("\\chi^{2}");
    } else if (statisticCaption == QStringLiteral("F")) {
        statisticSymbol = QStringLiteral("F");
    } else if (statisticCaption.contains(QStringLiteral("SLOPE"), Qt::CaseInsensitive)) {
        statisticSymbol = QStringLiteral("b_1");
    } else if (statisticCaption.contains(QStringLiteral("SAMPLE SIZE"), Qt::CaseInsensitive)) {
        statisticSymbol = QStringLiteral("n");
    } else if (statisticCaption.contains(QStringLiteral("INTERVAL"), Qt::CaseInsensitive)) {
        statisticSymbol = QStringLiteral("\\text{CI}");
    }
    const QString resultLatex = statisticSymbol + QStringLiteral(" = ") + statistic +
                                QStringLiteral(", p = ") + pValue +
                                QStringLiteral(", \\text{critical} = ") + critical;
    resultEquationPreview_->setLatex(resultLatex);
    resultEquationPreview_->setAccessibleDescription(resultLatex);
    resultEquationPreview_->setToolTip(resultLatex);
    decisionText_ = QString::fromStdString(decisionLabel(rejectNull));

    emit statusChanged(QStringLiteral("%1 \u00b7 %2 = %3 \u00b7 p = %4 \u00b7 %5")
                           .arg(model, statisticCaption, statistic, pValue, decisionText_),
                       QStringLiteral("calculated"));

    if (session_ != nullptr && !replaying_) {
        session_->addRun(model.toStdString(),
                         std::string(statisticCaption.toStdString()) + " = " +
                             statistic.toStdString(),
                         "p = " + pValue.toStdString() + " \u00b7 " +
                             decisionText_.toStdString(),
                         true, formPayload());
        emit runRecorded();
    }
}

std::string AnalysisPage::formPayload() const {
    std::vector<std::pair<std::string, std::string>> fields = captureForm(this);
    fields.insert(fields.begin(), {"mode", std::to_string(ui_->modeCombo->currentIndex())});
    return sigmos::encodePayload(fields);
}

bool AnalysisPage::loadPayload(const std::string& payload) {
    std::map<std::string, std::string> fields;
    if (!sigmos::decodePayload(payload, fields)) {
        return false;
    }
    const std::string mode = sigmos::payloadValue(fields, "mode");
    if (mode.size() != 1 || mode[0] < '0' || mode[0] > '3') {
        return false;
    }
    const int index = mode[0] - '0';

    const ReplayGuard guard(replaying_);
    showModel(index);
    if (!restoreForm(this, fields)) {
        return false;
    }
    run();
    return true;
}

bool AnalysisPage::readNumber(QLineEdit* edit, double& value) {
    const QString text = edit->text().trimmed();
    bool ok = false;
    const double parsed = text.toDouble(&ok);
    markField(edit, !ok);
    if (!ok) {
        showError(QStringLiteral("Every field needs a number; RESET restores the worked example."));
        return false;
    }
    value = parsed;
    return true;
}

bool AnalysisPage::readList(QLineEdit* edit, std::vector<double>& values) {
    values.clear();
    const QString text = edit->text();
    if (text.trimmed().isEmpty()) {
        markField(edit, true);
        showError(QStringLiteral("Fill the list first."));
        return false;
    }
    const QStringList parts = text.split(QLatin1Char(','), Qt::SkipEmptyParts);
    bool ok = true;
    for (const QString& part : parts) {
        bool parsed = false;
        const double value = part.trimmed().toDouble(&parsed);
        if (!parsed) {
            ok = false;
            break;
        }
        values.push_back(value);
    }
    markField(edit, !ok || values.empty());
    if (!ok || values.empty()) {
        showError(QStringLiteral("Every entry must be a number, separated by commas."));
        return false;
    }
    return true;
}

bool AnalysisPage::readTable(QLineEdit* edit, std::vector<std::vector<double>>& rows) {
    rows.clear();
    const QString text = edit->text();
    const QStringList lines = text.split(QLatin1Char(';'), Qt::SkipEmptyParts);
    bool ok = true;
    for (const QString& line : lines) {
        std::vector<double> row;
        const QStringList parts = line.split(QLatin1Char(','), Qt::SkipEmptyParts);
        for (const QString& part : parts) {
            bool parsed = false;
            const double value = part.trimmed().toDouble(&parsed);
            if (!parsed) {
                ok = false;
                break;
            }
            row.push_back(value);
        }
        if (!ok) {
            break;
        }
        if (!row.empty()) {
            rows.push_back(row);
        }
    }
    markField(edit, !ok || rows.size() < 2);
    if (!ok) {
        showError(QStringLiteral("Every cell must be a number."));
        return false;
    }
    if (rows.size() < 2) {
        showError(QStringLiteral("A table needs at least two rows, separated by semicolons."));
        return false;
    }
    return true;
}

bool AnalysisPage::readAlpha(double& alpha) {
    return readNumber(ui_->alphaEdit, alpha);
}

void AnalysisPage::run() {
    report_.clear();
    report_ << QStringLiteral("# Sigmos analysis") << QString();
    switch (ui_->modeCombo->currentIndex()) {
    case 1:
        runChiSquare();
        break;
    case 2:
        runRegression();
        break;
    case 3:
        runEstimation();
        break;
    case 0:
    default:
        runTwoSample();
        break;
    }
}

void AnalysisPage::runTwoSample() {
    sigmos::TwoSampleSettings settings;
    double alpha = 0.05;
    if (!readNumber(ui_->n1Edit, settings.n1) || !readNumber(ui_->mean1Edit, settings.mean1) ||
        !readNumber(ui_->sd1Edit, settings.spread1) || !readNumber(ui_->n2Edit, settings.n2) ||
        !readNumber(ui_->mean2Edit, settings.mean2) || !readNumber(ui_->sd2Edit, settings.spread2) ||
        !readAlpha(alpha)) {
        return;
    }
    settings.alpha = alpha;
    settings.pooled = ui_->pooledBox->isChecked();
    const int tail = ui_->tailCombo->currentIndex();
    settings.tail = tail == 1   ? sigmos::Tail::LeftTailed
                    : tail == 2 ? sigmos::Tail::RightTailed
                                : sigmos::Tail::TwoTailed;

    const sigmos::TwoSampleResult result = sigmos::runTwoSampleTest(settings);
    if (!result.ok) {
        showError(fmt(result.issues.empty() ? std::string("The inputs were refused.")
                                            : result.issues.front().message));
        return;
    }

    ui_->intervalCaption->setText(QStringLiteral("CI"));
    ui_->effectCaption->setText(QStringLiteral("EFFECT d"));

    const QString model = QStringLiteral("Two-sample t-test (%1, %2)")
                              .arg(result.pooled ? QStringLiteral("pooled")
                                                 : QStringLiteral("Welch"),
                                   tailName(ui_->tailCombo->currentIndex()));
    showResult(model, QStringLiteral("STATISTIC"), number(result.statistic), pText(result.pValue),
               number(result.criticalValue), number(result.df),
               QStringLiteral("[%1, %2]").arg(number(result.ciLower), number(result.ciUpper)),
               QStringLiteral("d = %1").arg(number(result.effectSize)),
               QStringLiteral("Difference %1 between the sample means, SE %2, df %3.")
                   .arg(number(result.difference), number(result.standardError),
                        number(result.df)),
               result.rejectNull);

    report_ << QStringLiteral("## %1").arg(model)
            << QStringLiteral("- t = %1").arg(number(result.statistic))
            << QStringLiteral("- p = %1").arg(pText(result.pValue))
            << QStringLiteral("- df = %1").arg(number(result.df))
            << QStringLiteral("- CI [%1, %2]").arg(number(result.ciLower), number(result.ciUpper))
            << QStringLiteral("- decision: %1").arg(decisionText_);
}

void AnalysisPage::runChiSquare() {
    sigmos::ChiSquareResult result;
    double alpha = 0.05;
    if (!readAlpha(alpha)) {
        return;
    }

    const int kind = ui_->chiKindCombo->currentIndex();

    if (kind == 2) {
        std::vector<std::vector<double>> groups;
        if (!readTable(ui_->chiObservedEdit, groups)) {
            return;
        }
        const sigmos::AnovaResult anova = sigmos::anovaOneWay(groups, alpha);
        if (!anova.ok) {
            showError(fmt(anova.issues.empty() ? std::string("The inputs were refused.")
                                               : anova.issues.front().message));
            return;
        }
        ui_->intervalCaption->setText(QStringLiteral("SUM OF SQUARES"));
        ui_->effectCaption->setText(QStringLiteral("MEAN SQUARES"));
        showResult(QStringLiteral("One-way ANOVA"), QStringLiteral("F"),
                   number(anova.f), pText(anova.pValue), number(anova.criticalValue),
                   QStringLiteral("%1, %2").arg(anova.dfBetween).arg(anova.dfWithin),
                   QStringLiteral("SS %1 / %2").arg(number(anova.ssBetween), number(anova.ssWithin)),
                   QStringLiteral("MS %1 / %2").arg(number(anova.msBetween), number(anova.msWithin)),
                   QStringLiteral("%1 groups, %2 observations: between MS %3 against within MS %4.")
                       .arg(anova.groups)
                       .arg(anova.observations)
                       .arg(number(anova.msBetween), number(anova.msWithin)),
                   anova.rejectNull);
        report_ << QStringLiteral("## One-way ANOVA")
                << QStringLiteral("- F = %1").arg(number(anova.f))
                << QStringLiteral("- df = %1, %2").arg(anova.dfBetween).arg(anova.dfWithin)
                << QStringLiteral("- p = %1").arg(pText(anova.pValue))
                << QStringLiteral("- decision: %1").arg(decisionText_);
        return;
    }

    if (kind == 1) {
        std::vector<std::vector<double>> table;
        if (!readTable(ui_->chiObservedEdit, table)) {
            return;
        }
        result = sigmos::chiSquareIndependence(table, alpha);
    } else {
        std::vector<double> observed;
        std::vector<double> expected;
        if (!readList(ui_->chiObservedEdit, observed) ||
            !readList(ui_->chiExpectedEdit, expected)) {
            return;
        }
        result = sigmos::chiSquareGoodnessOfFit(observed, expected, alpha);
    }

    if (!result.ok) {
        showError(fmt(result.issues.empty() ? std::string("The inputs were refused.")
                                            : result.issues.front().message));
        return;
    }

    const bool independence = kind == 1;
    const QString model = independence ? QStringLiteral("Chi-square test (independence)")
                                       : QStringLiteral("Chi-square test (goodness of fit)");
    // The cell with the largest standardised residual is the one that carries the dependence.
    double worst = 0.0;
    for (const sigmos::ChiSquareCell& cell : result.cells) {
        if (std::abs(cell.residual) > std::abs(worst)) {
            worst = cell.residual;
        }
    }

    ui_->intervalCaption->setText(QStringLiteral("CELLS"));
    ui_->effectCaption->setText(QStringLiteral("MAX R"));

    showResult(model, QStringLiteral("CHI-SQUARE"), number(result.statistic),
               pText(result.pValue), number(result.criticalValue),
               QString::number(result.df),
               QStringLiteral("%1 cells").arg(result.cells.size()),
               QStringLiteral("max r = %1").arg(number(worst)),
               QStringLiteral("%1 cells, largest standardised residual %2: that cell departs most "
                              "from the expected count.")
                   .arg(result.cells.size())
                   .arg(number(worst)),
               result.rejectNull);

    report_ << QStringLiteral("## %1").arg(model)
            << QStringLiteral("- chi2 = %1").arg(number(result.statistic))
            << QStringLiteral("- df = %1").arg(result.df)
            << QStringLiteral("- p = %1").arg(pText(result.pValue))
            << QStringLiteral("- decision: %1").arg(decisionText_);
}

void AnalysisPage::runRegression() {
    std::vector<double> xs;
    std::vector<double> ys;
    double alpha = 0.05;
    if (!readList(ui_->xEdit, xs) || !readList(ui_->yEdit, ys) || !readAlpha(alpha)) {
        return;
    }

    const sigmos::RegressionResult result = sigmos::linearRegression(xs, ys, alpha);
    if (!result.ok) {
        showError(fmt(result.issues.empty() ? std::string("The inputs were refused.")
                                            : result.issues.front().message));
        return;
    }

    ui_->intervalCaption->setText(QStringLiteral("SLOPE CI"));
    ui_->effectCaption->setText(QStringLiteral("R\u00b2"));

    showResult(QStringLiteral("Linear regression"), QStringLiteral("SLOPE"), number(result.slope),
               pText(result.pValue), number(result.criticalValue), number(result.df),
               QStringLiteral("[%1, %2]")
                   .arg(number(result.slopeCiLower), number(result.slopeCiUpper)),
               QStringLiteral("r\u00b2 = %1").arg(number(result.rSquared)),
               QStringLiteral("y = %1 + %2 x, r = %3, residual s = %4.")
                   .arg(number(result.intercept), number(result.slope), number(result.r),
                        number(result.standardError)),
               result.slopeSignificant);

    ui_->residualTable->setPlainText(residualsText(result.residuals));
    ui_->residualCaption->setVisible(true);
    ui_->residualTable->setVisible(true);

    report_ << QStringLiteral("## Linear regression")
            << QStringLiteral("- y = %1 + %2 x").arg(number(result.intercept),
                                                     number(result.slope))
            << QStringLiteral("- r = %1, r2 = %2").arg(number(result.r), number(result.rSquared))
            << QStringLiteral("- slope SE = %1, t = %2, p = %3")
                   .arg(number(result.slopeStandardError), number(result.tStatistic),
                        pText(result.pValue))
            << QStringLiteral("- CI for the slope [%1, %2]")
                   .arg(number(result.slopeCiLower), number(result.slopeCiUpper))
            << QStringLiteral("- residuals (x, y, yhat, e):");
    for (const sigmos::ResidualRow& row : result.residuals) {
        report_ << QStringLiteral("  - %1, %2, %3, %4")
                       .arg(number(row.x), number(row.y), number(row.fitted),
                            number(row.residual));
    }
}

void AnalysisPage::runEstimation() {
    const int kind = ui_->estKindCombo->currentIndex();
    const int sideIndex = ui_->estSideCombo->currentIndex();
    const sigmos::IntervalSide side = sideIndex == 1   ? sigmos::IntervalSide::LowerBound
                                      : sideIndex == 2 ? sigmos::IntervalSide::UpperBound
                                                       : sigmos::IntervalSide::TwoSided;

    bool confidenceOk = false;
    const double percent = ui_->estConfEdit->text().trimmed().toDouble(&confidenceOk);
    markField(ui_->estConfEdit, !confidenceOk || !(percent > 0.0 && percent < 100.0));
    if (!confidenceOk || !(percent > 0.0 && percent < 100.0)) {
        showError(QStringLiteral("The confidence is a percentage strictly between 0 and 100."));
        return;
    }
    const double confidence = percent / 100.0;

    // Sizing: the target margin and the spread (or the planning guess) are what matter.
    if (kind >= 2) {
        bool marginOk = false;
        const double margin = ui_->estMarginEdit->text().trimmed().toDouble(&marginOk);
        markField(ui_->estMarginEdit, !marginOk);
        if (!marginOk) {
            showError(QStringLiteral("The target margin must be a number."));
            return;
        }

        sigmos::SampleSizeResult result;
        if (kind == 2) {
            double spread = 0.0;
            if (!readNumber(ui_->estSdEdit, spread)) {
                return;
            }
            result = sigmos::sampleSizeForMean(spread, margin, confidence);
        } else {
            double guess = 0.0;
            if (!readNumber(ui_->estGuessEdit, guess)) {
                return;
            }
            result = sigmos::sampleSizeForProportion(guess, margin, confidence);
        }
        if (!result.ok) {
            showError(fmt(result.issues.empty() ? std::string("The inputs were refused.")
                                                : result.issues.front().message));
            return;
        }

        const QString model = kind == 2 ? QStringLiteral("Sample size for a mean")
                                        : QStringLiteral("Sample size for a proportion");
        const QString interpretation =
            kind == 2 ? QStringLiteral("Take at least %1 observations: (z %2 / %3)^2 = %4, rounded "
                                       "up from %5.")
                            .arg(number(result.n), number(result.guess), number(margin),
                                 number(result.n), number(result.raw))
                      : QStringLiteral("Take at least %1 trials: z^2 p (1 - p) / e^2 with p = %2 = "
                                       "%3, rounded up from %4.")
                            .arg(number(result.n), number(result.guess), number(result.n),
                                 number(result.raw));

        ui_->readoutModel->setText(model);
        markField(ui_->estMarginEdit, false);
        ui_->analysisError->clear();
        ui_->readoutMainCaption->setText(QStringLiteral("SAMPLE SIZE"));
        ui_->readoutMain->setText(number(result.n));
        ui_->pCaption->setText(QStringLiteral("CRITICAL z"));
        ui_->pValue->setText(number(result.criticalValue));
        ui_->criticalCaption->setText(QStringLiteral("MARGIN"));
        ui_->criticalValue->setText(number(margin));
        ui_->dfCaption->setText(QStringLiteral("CONFIDENCE"));
        ui_->dfValue->setText(QStringLiteral("%1%").arg(number(percent, 1)));
        ui_->intervalCaption->setText(QStringLiteral("n BEFORE ROUNDING"));
        ui_->intervalValue->setText(number(result.raw));
        ui_->effectCaption->setText(QStringLiteral("PLANNING VALUE"));
        ui_->effectValue->setText(number(result.guess));
        ui_->interpretationText->setText(interpretation);
        const QString sizeLatex = QStringLiteral("n = %1, n_{\\text{raw}} = %2, z = %3")
                                      .arg(number(result.n), number(result.raw),
                                           number(result.criticalValue));
        resultEquationPreview_->setLatex(sizeLatex);
        resultEquationPreview_->setAccessibleDescription(sizeLatex);
        resultEquationPreview_->setToolTip(sizeLatex);
        ui_->decisionBadge->setText(QStringLiteral("SIZED"));
        setBadge(ui_->statusBadge, QStringLiteral("ESTIMATED"), QStringLiteral("calculated"));
        lastValid_ = true;
        decisionText_ = QStringLiteral("sized");

        report_ << QStringLiteral("## %1").arg(model)
                << QStringLiteral("- n = %1 (raw %2)").arg(number(result.n), number(result.raw))
                << QStringLiteral("- z = %1, planning value %2, margin %3")
                       .arg(number(result.criticalValue), number(result.guess), number(margin));
        if (session_ != nullptr && !replaying_) {
            session_->addRun(model.toStdString(), "n = " + number(result.n).toStdString(),
                             "margin = " + number(margin).toStdString(), true, formPayload());
            emit runRecorded();
        }
        emit statusChanged(QStringLiteral("%1 \u00b7 n = %2 \u00b7 margin %3")
                               .arg(model, number(result.n), number(margin)),
                           QStringLiteral("calculated"));
        return;
    }

    // Intervals: a mean reads n, x-bar and the spread; a proportion reads trials and successes.
    sigmos::EstimationResult result;
    QString model;
    if (kind == 1) {
        double trials = 0.0;
        double successes = 0.0;
        if (!readNumber(ui_->estNEdit, trials) || !readNumber(ui_->estMeanEdit, successes)) {
            return;
        }
        model = QStringLiteral("Interval for a proportion");
        result = sigmos::proportionInterval(successes, trials, confidence, side);
    } else {
        double n = 0.0;
        double mean = 0.0;
        double spread = 0.0;
        if (!readNumber(ui_->estNEdit, n) || !readNumber(ui_->estMeanEdit, mean) ||
            !readNumber(ui_->estSdEdit, spread)) {
            return;
        }
        model = QStringLiteral("Interval for a mean");
        const sigmos::TestKind testKind =
            ui_->estZBox->isChecked() ? sigmos::TestKind::ZTest : sigmos::TestKind::TTest;
        result = sigmos::meanInterval(mean, spread, n, confidence, testKind, side);
    }
    if (!result.ok) {
        showError(fmt(result.issues.empty() ? std::string("The inputs were refused.")
                                            : result.issues.front().message));
        return;
    }

    const QString bounds = QStringLiteral("[%1, %2]")
                               .arg(intervalBound(result.lower), intervalBound(result.upper));
    const QString interpretation =
        result.side == sigmos::IntervalSide::TwoSided
            ? QStringLiteral("%1 %2 \u00b1 %3 gives %4 at %5 % confidence.")
                  .arg(kind == 1 ? QStringLiteral("p-hat") : QStringLiteral("x-bar"),
                       number(result.estimate), number(result.marginOfError), bounds,
                       number(percent, 1))
            : QStringLiteral("%1 %2 %3 %4 gives %5 at %6 % confidence.")
                  .arg(kind == 1 ? QStringLiteral("p-hat") : QStringLiteral("x-bar"),
                       number(result.estimate),
                       result.side == sigmos::IntervalSide::LowerBound ? QStringLiteral("\u2212")
                                                                       : QStringLiteral("+"),
                       number(result.marginOfError), bounds, number(percent, 1));

    ui_->readoutModel->setText(model);
    ui_->analysisError->clear();
    ui_->readoutMainCaption->setText(QStringLiteral("INTERVAL"));
    ui_->readoutMain->setText(bounds);
    ui_->pCaption->setText(QStringLiteral("STANDARD ERROR"));
    ui_->pValue->setText(number(result.standardError));
    ui_->criticalCaption->setText(QStringLiteral("CRITICAL"));
    ui_->criticalValue->setText(number(result.criticalValue));
    ui_->dfCaption->setText(kind == 1 ? QStringLiteral("ESTIMATE")
                                      : QStringLiteral("DEGREES OF FREEDOM"));
    ui_->dfValue->setText(kind == 1 ? number(result.estimate)
                                    : number(ui_->estNEdit->text().toDouble() - 1.0));
    ui_->intervalCaption->setText(QStringLiteral("MOE"));
    ui_->intervalValue->setText(number(result.marginOfError));
    ui_->effectCaption->setText(QStringLiteral("CONFIDENCE"));
    ui_->effectValue->setText(QStringLiteral("%1%").arg(number(percent, 1)));
    ui_->interpretationText->setText(interpretation);
    const QString intervalLatex = QStringLiteral("\\text{CI} = ") + bounds +
                                  QStringLiteral(", SE = ") + number(result.standardError) +
                                  QStringLiteral(", MOE = ") + number(result.marginOfError);
    resultEquationPreview_->setLatex(intervalLatex);
    resultEquationPreview_->setAccessibleDescription(intervalLatex);
    resultEquationPreview_->setToolTip(intervalLatex);
    ui_->decisionBadge->setText(fmt(sigmos::intervalSideName(result.side)).toUpper());
    setBadge(ui_->statusBadge, QStringLiteral("ESTIMATED"), QStringLiteral("calculated"));
    lastValid_ = true;
    decisionText_ = fmt(sigmos::intervalSideName(result.side));

    report_ << QStringLiteral("## %1").arg(model)
            << QStringLiteral("- %1 %2").arg(kind == 1 ? QStringLiteral("p-hat")
                                                       : QStringLiteral("x-bar"),
                                            number(result.estimate))
            << QStringLiteral("- SE = %1, critical = %2, MOE = %3")
                   .arg(number(result.standardError), number(result.criticalValue),
                        number(result.marginOfError))
            << QStringLiteral("- interval %1 (%2)").arg(bounds, decisionText_);
    if (session_ != nullptr && !replaying_) {
        session_->addRun(model.toStdString(), bounds.toStdString(),
                         decisionText_.toStdString(), true, formPayload());
        emit runRecorded();
    }
    emit statusChanged(QStringLiteral("%1 \u00b7 %2 \u00b7 %3").arg(model, bounds, decisionText_),
                       QStringLiteral("calculated"));
}

void AnalysisPage::reset() {
    ui_->n1Edit->setText(QStringLiteral("12"));
    ui_->mean1Edit->setText(QStringLiteral("85"));
    ui_->sd1Edit->setText(QStringLiteral("4"));
    ui_->n2Edit->setText(QStringLiteral("10"));
    ui_->mean2Edit->setText(QStringLiteral("81"));
    ui_->sd2Edit->setText(QStringLiteral("5"));
    ui_->alphaEdit->setText(QStringLiteral("0.05"));
    ui_->pooledBox->setChecked(true);
    ui_->tailCombo->setCurrentIndex(0);
    ui_->chiKindCombo->setCurrentIndex(0);
    ui_->chiExpectedEdit->setEnabled(true);
    ui_->chiObservedCaption->setText(QStringLiteral("OBSERVED COUNTS"));
    ui_->chiObservedEdit->setText(QStringLiteral("4,6,17,16,8,9"));
    ui_->chiExpectedEdit->setText(QStringLiteral("10,10,10,10,10,10"));
    ui_->xEdit->setText(QStringLiteral("1,2,3,4,5,6"));
    ui_->estKindCombo->setCurrentIndex(0);
    ui_->estNEdit->setText(QStringLiteral("36"));
    ui_->estMeanEdit->setText(QStringLiteral("82.4"));
    ui_->estSdEdit->setText(QStringLiteral("9.6"));
    ui_->estGuessEdit->setText(QStringLiteral("0.3"));
    ui_->estMarginEdit->setText(QStringLiteral("4.9"));
    ui_->estConfEdit->setText(QStringLiteral("95"));
    ui_->estSideCombo->setCurrentIndex(0);
    ui_->estZBox->setChecked(false);
    ui_->yEdit->setText(QStringLiteral("2.1,3.9,6.2,8.1,9.8,12.3"));
    showModel(ui_->modeCombo->currentIndex());
    emit statusChanged(QStringLiteral("analysis reset"), QStringLiteral("ready"));
}

QString AnalysisPage::exportDocument() {
    if (!lastValid_ || report_.isEmpty()) {
        return QString();
    }
    return report_.join(QLatin1Char('\n')) + QLatin1Char('\n');
}

void AnalysisPage::exportMarkdown() {
    const QString document = exportDocument();
    if (document.isEmpty()) {
        emit noticeRequested(QStringLiteral("Run a valid analysis before exporting."));
        return;
    }
    const QString path = askSavePath(this, QStringLiteral("Export analysis"),
                                     QStringLiteral("Markdown (*.md);;All files (*)"),
                                     QStringLiteral("sigmos-analysis.md"));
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
    if (session_ != nullptr) {
        session_->setLastExport(path.toStdString());
    }
    emit noticeRequested(
        QStringLiteral("Analysis exported to %1").arg(QFileInfo(path).fileName()));
}

} // namespace sigmos::ui
