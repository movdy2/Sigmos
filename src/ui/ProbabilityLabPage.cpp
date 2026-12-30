#include "ProbabilityLabPage.h"

#include "ui_ProbabilityLabPage.h"

#include "Format.h"
#include "LatexPreview.h"
#include "ProbabilityChart.h"
#include "Report.h"
#include "UiSupport.h"

#include <QComboBox>

#include <map>
#include <utility>
#include <vector>
#include <QFile>
#include <QFileInfo>
#include <QLineEdit>
#include <QStringList>
#include <QVBoxLayout>
#include <QTextStream>

#include <algorithm>
#include <cmath>
#include <string>
#include <vector>

namespace sigmos::ui {
namespace {

QString fmt(const std::string& text) {
    return QString::fromStdString(text);
}

QString number(double value, int decimals = 4) {
    return QString::fromStdString(Format::fixed(value, decimals));
}

DistributionKind kindForIndex(int index) {
    static const DistributionKind order[] = {
        DistributionKind::Normal,    DistributionKind::Binomial, DistributionKind::Poisson,
        DistributionKind::Exponential, DistributionKind::Uniform, DistributionKind::Gamma,
        DistributionKind::StudentT,  DistributionKind::ChiSquare, DistributionKind::F};
    constexpr int count = static_cast<int>(sizeof(order) / sizeof(order[0]));
    if (index < 0 || index >= count) {
        return DistributionKind::Normal;
    }
    return order[index];
}

/// The distribution the page is showing, as `key=value` pairs the activity log can replay.
std::string encodeSpecPayload(const DistributionSpec& spec, double query) {
    std::vector<std::pair<std::string, std::string>> fields = {
        {"dist", distributionToken(spec.kind)}, {"x", Format::fixed(query, 6)}};
    switch (spec.kind) {
    case DistributionKind::Binomial:
        fields.emplace_back("trials", Format::integer(spec.trials));
        fields.emplace_back("p", Format::fixed(spec.probability, 6));
        break;
    case DistributionKind::Poisson:
        fields.emplace_back("rate", Format::fixed(spec.rate, 6));
        break;
    case DistributionKind::Exponential:
        fields.emplace_back("rate", Format::fixed(spec.rate, 6));
        break;
    case DistributionKind::Uniform:
        fields.emplace_back("a", Format::fixed(spec.lower, 6));
        fields.emplace_back("b", Format::fixed(spec.upper, 6));
        break;
    case DistributionKind::Gamma:
        fields.emplace_back("shape", Format::fixed(spec.shape, 6));
        fields.emplace_back("rate", Format::fixed(spec.rate, 6));
        break;
    case DistributionKind::StudentT:
    case DistributionKind::ChiSquare:
        fields.emplace_back("df", Format::fixed(spec.degrees, 6));
        break;
    case DistributionKind::F:
        fields.emplace_back("df", Format::fixed(spec.degrees, 6));
        fields.emplace_back("df2", Format::fixed(spec.degrees2, 6));
        break;
    case DistributionKind::Normal:
    default:
        fields.emplace_back("mu", Format::fixed(spec.mean, 6));
        fields.emplace_back("sigma", Format::fixed(spec.spread, 6));
        break;
    }
    return sigmos::encodePayload(fields);
}

bool readField(QLineEdit* edit, double& value) {
    bool ok = false;
    value = edit->text().trimmed().toDouble(&ok);
    return ok;
}

} // namespace

ProbabilityLabPage::ProbabilityLabPage(QWidget* parent)
    : QWidget(parent), ui_(new Ui::ProbabilityLabPage) {
    ui_->setupUi(this);

    probabilityEquationPreview_ = new LatexPreview(ui_->readoutPanel);
    probabilityEquationPreview_->setObjectName(QStringLiteral("probabilityEquationPreview"));
    probabilityEquationPreview_->setCompact(true);
    probabilityEquationPreview_->setPointSize(14.0);
    probabilityEquationPreview_->setAccessibleName(QStringLiteral("Probability result rendered as mathematics"));
    probabilityEquationPreview_->setAccessibleDescription(QStringLiteral("Calculate a distribution probability to see its equation."));
    if (auto* layout = qobject_cast<QVBoxLayout*>(ui_->readoutPanel->layout())) {
        layout->insertWidget(4, probabilityEquationPreview_);
        const std::array<QLabel*, 6> labels = {ui_->lowerTail, ui_->strictLower, ui_->upperTail,
                                               ui_->statMean, ui_->statVariance, ui_->statSd};
        const std::array<const char*, 6> names = {
            "probabilityLowerTailPreview", "probabilityStrictLowerPreview",
            "probabilityUpperTailPreview", "probabilityMeanPreview",
            "probabilityVariancePreview", "probabilitySdPreview"};
        for (std::size_t i = 0; i < labels.size(); ++i) {
            auto* preview = new LatexPreview(ui_->readoutPanel);
            preview->setObjectName(QString::fromLatin1(names[i]));
            preview->setCompact(true);
            preview->setPointSize(11.0);
            preview->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
            preview->setAccessibleName(QString::fromLatin1(names[i]));
            const int row = layout->indexOf(labels[i]);
            layout->insertWidget(row, preview);
            layout->removeWidget(labels[i]);
            labels[i]->hide();
            probabilityReadoutPreviews_[i] = preview;
        }
    }

    cltEquationPreview_ = new LatexPreview(ui_->cltCard);
    cltEquationPreview_->setObjectName(QStringLiteral("cltEquationPreview"));
    cltEquationPreview_->setCompact(true);
    cltEquationPreview_->setPointSize(13.0);
    cltEquationPreview_->setAccessibleName(QStringLiteral("Central limit theorem standard error rendered as mathematics"));
    cltEquationPreview_->setAccessibleDescription(QStringLiteral("Run the sampling simulation to see the standard error equation."));
    if (auto* layout = qobject_cast<QVBoxLayout*>(ui_->cltCard->layout())) {
        layout->insertWidget(3, cltEquationPreview_);
    }

    ui_->distCombo->clear();
    ui_->distCombo->addItem(QStringLiteral("Normal  \u00b7  N(\u03bc, \u03c3)"));
    ui_->distCombo->addItem(QStringLiteral("Binomial  \u00b7  B(n, p)"));
    ui_->distCombo->addItem(QStringLiteral("Poisson  \u00b7  P(\u03bb)"));
    ui_->distCombo->addItem(QStringLiteral("Exponential  \u00b7  Exp(\u03bb)"));
    ui_->distCombo->addItem(QStringLiteral("Uniform  \u00b7  U(a, b)"));
    ui_->distCombo->addItem(QStringLiteral("Gamma  \u00b7  \u0393(\u03b1, \u03b2)"));
    ui_->distCombo->addItem(QStringLiteral("Student t  \u00b7  t(df)"));
    ui_->distCombo->addItem(QStringLiteral("Chi-square  \u00b7  \u03c7\u00b2(df)"));
    ui_->distCombo->addItem(QStringLiteral("F  \u00b7  F(df1, df2)"));

    connectSignals();
    switchDistribution(0);
    clearReadout();
    resetInputs();
}

ProbabilityLabPage::~ProbabilityLabPage() {
    delete ui_;
}

void ProbabilityLabPage::attachSession(sigmos::Session* session) {
    session_ = session;
}

void ProbabilityLabPage::connectSignals() {
    connect(ui_->distCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            [this](int index) { switchDistribution(index); });
    connect(ui_->btnCalculate, &QPushButton::clicked, this, &ProbabilityLabPage::calculate);
    connect(ui_->btnSimulate, &QPushButton::clicked, this, &ProbabilityLabPage::simulateClt);
    connect(ui_->btnExportMd, &QPushButton::clicked, this, &ProbabilityLabPage::exportMarkdown);
    for (QLineEdit* edit : {ui_->muEdit, ui_->sigmaEdit, ui_->trialsEdit, ui_->pEdit, ui_->rateEdit,
                            ui_->queryEdit, ui_->expRateEdit, ui_->uniformLowerEdit,
                            ui_->uniformUpperEdit, ui_->gammaShapeEdit, ui_->gammaRateEdit,
                            ui_->tDfEdit, ui_->chiDfEdit, ui_->fDf1Edit, ui_->fDf2Edit}) {
        connect(edit, &QLineEdit::returnPressed, this, &ProbabilityLabPage::calculate);
    }
}

bool ProbabilityLabPage::loadPayload(const std::string& payload) {
    std::map<std::string, std::string> fields;
    if (!sigmos::decodePayload(payload, fields)) {
        return false;
    }
    // Set before the first widget moves: switchDistribution() recalculates, and that would log.
    const ReplayGuard guard(replaying_);

    // The page logs two kinds of run: a distribution query and a CLT simulation.
    if (sigmos::payloadValue(fields, "sim") == "clt") {
        const QString n = QString::fromStdString(sigmos::payloadValue(fields, "n"));
        const QString trials = QString::fromStdString(sigmos::payloadValue(fields, "trials"));
        if (n.isEmpty() || trials.isEmpty()) {
            return false;
        }
        ui_->cltNEdit->setText(n);
        ui_->cltTrialsEdit->setText(trials);
        simulateClt();
        return true;
    }

    DistributionKind kind = DistributionKind::Normal;
    if (!parseDistributionToken(sigmos::payloadValue(fields, "dist"), kind)) {
        return false;
    }

    // The combo order is the page's own: find the row that carries this kind.
    int row = 0;
    for (int index = 0; index < 9; ++index) {
        if (kindForIndex(index) == kind) {
            row = index;
            break;
        }
    }
    ui_->distCombo->setCurrentIndex(row);
    switchDistribution(row);

    const auto field = [&fields](const char* key) {
        return QString::fromStdString(sigmos::payloadValue(fields, key));
    };
    switch (kind) {
    case DistributionKind::Binomial:
        ui_->trialsEdit->setText(field("trials"));
        ui_->pEdit->setText(field("p"));
        break;
    case DistributionKind::Poisson:
    case DistributionKind::Exponential:
        ui_->expRateEdit->setText(field("rate"));
        ui_->rateEdit->setText(field("rate"));
        break;
    case DistributionKind::Uniform:
        ui_->uniformLowerEdit->setText(field("a"));
        ui_->uniformUpperEdit->setText(field("b"));
        break;
    case DistributionKind::Gamma:
        ui_->gammaShapeEdit->setText(field("shape"));
        ui_->gammaRateEdit->setText(field("rate"));
        break;
    case DistributionKind::StudentT:
        ui_->tDfEdit->setText(field("df"));
        break;
    case DistributionKind::ChiSquare:
        ui_->chiDfEdit->setText(field("df"));
        break;
    case DistributionKind::F:
        ui_->fDf1Edit->setText(field("df"));
        ui_->fDf2Edit->setText(field("df2"));
        break;
    case DistributionKind::Normal:
    default:
        ui_->muEdit->setText(field("mu"));
        ui_->sigmaEdit->setText(field("sigma"));
        break;
    }

    const QString query = field("x");
    if (!query.isEmpty()) {
        ui_->queryEdit->setText(query);
    }
    calculate();
    return true;
}

void ProbabilityLabPage::switchDistribution(int index) {
    ui_->paramStack->setCurrentIndex(index);
    const DistributionKind kind = kindForIndex(index);
    const bool discrete = isDiscrete(kind);

    ui_->queryCaption->setText(discrete ? QStringLiteral("QUERY POINT k")
                                        : QStringLiteral("QUERY POINT x"));
    ui_->chart->setCaptions(discrete ? QStringLiteral("k  \u00b7  successes")
                                     : QStringLiteral("X  \u00b7  outcome"),
                            discrete ? QStringLiteral("PROBABILITY") : QStringLiteral("DENSITY"),
                            discrete ? QStringLiteral("PMF") : QStringLiteral("PDF"));
    ui_->legendDensity->setText(discrete ? QStringLiteral("\u25a0 pmf P(X = k)")
                                         : QStringLiteral("\u25cf pdf f(x)"));
    ui_->plotChip->setText(fmt(distributionName(kind)).toUpper());
    ui_->plotSubtitle->setText(QStringLiteral("parameters update after calculation"));

    // A fresh kind gets a query point inside its own support, so COMPUTE always answers.
    switch (index) {
    case 1:
        ui_->queryEdit->setText(QStringLiteral("5"));
        break;
    case 2:
        ui_->queryEdit->setText(QStringLiteral("3"));
        break;
    case 3:
        ui_->queryEdit->setText(QStringLiteral("1"));
        break;
    case 4:
        ui_->queryEdit->setText(QStringLiteral("2"));
        break;
    case 5:
        ui_->queryEdit->setText(QStringLiteral("1"));
        break;
    case 6:
        ui_->queryEdit->setText(QStringLiteral("0"));
        break;
    case 7:
        ui_->queryEdit->setText(QStringLiteral("6"));
        break;
    case 8:
        ui_->queryEdit->setText(QStringLiteral("1"));
        break;
    case 0:
    default:
        ui_->queryEdit->setText(QStringLiteral("115"));
        break;
    }

    setBadge(ui_->statusBadge, QStringLiteral("READY"), QStringLiteral("ready"));
    calculate();
}

void ProbabilityLabPage::resetInputs() {
    ui_->muEdit->setText(QStringLiteral("100"));
    ui_->sigmaEdit->setText(QStringLiteral("15"));
    ui_->trialsEdit->setText(QStringLiteral("10"));
    ui_->pEdit->setText(QStringLiteral("0.5"));
    ui_->rateEdit->setText(QStringLiteral("3"));
    ui_->expRateEdit->setText(QStringLiteral("2"));
    ui_->uniformLowerEdit->setText(QStringLiteral("0"));
    ui_->uniformUpperEdit->setText(QStringLiteral("4"));
    ui_->gammaShapeEdit->setText(QStringLiteral("2"));
    ui_->gammaRateEdit->setText(QStringLiteral("3"));
    ui_->tDfEdit->setText(QStringLiteral("7"));
    ui_->chiDfEdit->setText(QStringLiteral("6"));
    ui_->fDf1Edit->setText(QStringLiteral("5"));
    ui_->fDf2Edit->setText(QStringLiteral("10"));
    ui_->queryEdit->setText(QStringLiteral("115"));
    ui_->cltNEdit->setText(QStringLiteral("30"));
    ui_->cltTrialsEdit->setText(QStringLiteral("400"));
    ui_->errorLabel->clear();
    ui_->errorLabel->setVisible(false);
    calculate();
}

bool ProbabilityLabPage::collectSpec(DistributionSpec& spec, double& query) {
    QStringList problems;

    // Reads a field, marks it and records one message when it is not a number.
    const auto readOr = [&](QLineEdit* edit, const QString& message, double& out) {
        const bool ok = readField(edit, out);
        markField(edit, !ok);
        if (!ok) {
            problems << message;
        }
    };

    switch (ui_->distCombo->currentIndex()) {
    case 1: {
        spec.kind = DistributionKind::Binomial;
        double trials = 0.0;
        double probability = 0.0;
        readOr(ui_->trialsEdit, QStringLiteral("n must be a whole number."), trials);
        readOr(ui_->pEdit, QStringLiteral("p must be a number between 0 and 1."), probability);
        spec.trials = static_cast<int>(std::lround(trials));
        spec.probability = probability;
        break;
    }
    case 2:
        spec.kind = DistributionKind::Poisson;
        readOr(ui_->rateEdit, QStringLiteral("\u03bb must be a positive number."), spec.rate);
        break;
    case 3:
        spec.kind = DistributionKind::Exponential;
        readOr(ui_->expRateEdit, QStringLiteral("\u03bb must be a positive number."), spec.rate);
        break;
    case 4:
        spec.kind = DistributionKind::Uniform;
        readOr(ui_->uniformLowerEdit, QStringLiteral("the lower bound a must be a number."),
               spec.lower);
        readOr(ui_->uniformUpperEdit, QStringLiteral("the upper bound b must be a number."),
               spec.upper);
        break;
    case 5:
        spec.kind = DistributionKind::Gamma;
        readOr(ui_->gammaShapeEdit, QStringLiteral("the shape \u03b1 must be positive."),
               spec.shape);
        readOr(ui_->gammaRateEdit, QStringLiteral("the rate \u03b2 must be positive."), spec.rate);
        break;
    case 6:
        spec.kind = DistributionKind::StudentT;
        readOr(ui_->tDfEdit, QStringLiteral("df must be a positive number."), spec.degrees);
        break;
    case 7:
        spec.kind = DistributionKind::ChiSquare;
        readOr(ui_->chiDfEdit, QStringLiteral("df must be a positive number."), spec.degrees);
        break;
    case 8:
        spec.kind = DistributionKind::F;
        readOr(ui_->fDf1Edit, QStringLiteral("df1 must be a positive number."), spec.degrees);
        readOr(ui_->fDf2Edit, QStringLiteral("df2 must be a positive number."), spec.degrees2);
        break;
    case 0:
    default:
        spec.kind = DistributionKind::Normal;
        readOr(ui_->muEdit, QStringLiteral("\u03bc must be a number."), spec.mean);
        readOr(ui_->sigmaEdit, QStringLiteral("\u03c3 must be a positive number."), spec.spread);
        break;
    }

    bool queryOk = false;
    query = ui_->queryEdit->text().trimmed().toDouble(&queryOk);
    markField(ui_->queryEdit, !queryOk);
    if (!queryOk) {
        problems << QStringLiteral("the query point must be a number.");
    }

    if (!problems.isEmpty()) {
        publishInvalid({problems.join(QStringLiteral("  \u00b7  ")).toStdString()});
        return false;
    }

    const std::vector<std::string> issues = validateDistribution(spec);
    if (!issues.empty()) {
        publishInvalid(issues);
        return false;
    }
    return true;
}

void ProbabilityLabPage::clearReadout() {
    const QString dash = QStringLiteral("\u2014");
    ui_->probValue->setText(dash);
    probabilityEquationPreview_->setLatex(QString());
    cltEquationPreview_->setLatex(QString());
    const bool discrete = isDiscrete(kindForIndex(ui_->distCombo->currentIndex()));
    const QString querySymbol = discrete ? QStringLiteral("k") : QStringLiteral("x");
    ui_->lowerTail->setText(QStringLiteral("P(X \u2264 %1) ").arg(querySymbol) + dash);
    ui_->strictLower->setText(QStringLiteral("P(X < %1) ").arg(querySymbol) + dash);
    ui_->upperTail->setText(QStringLiteral("P(X > %1) ").arg(querySymbol) + dash);
    ui_->statMean->setText(QStringLiteral("MEAN ") + dash);
    ui_->statVariance->setText(QStringLiteral("VARIANCE ") + dash);
    ui_->statSd->setText(QStringLiteral("STD DEV ") + dash);
    ui_->queryPoint->setText(QStringLiteral("QUERY %1 ").arg(querySymbol) + dash);
    const std::array<QString, 6> placeholders = {
        QStringLiteral("P(X \\leq %1) = \\text{—}").arg(querySymbol),
        QStringLiteral("P(X < %1) = \\text{—}").arg(querySymbol),
        QStringLiteral("P(X > %1) = \\text{—}").arg(querySymbol),
        QStringLiteral("\\mu = \\text{—}"), QStringLiteral("\\sigma^2 = \\text{—}"),
        QStringLiteral("\\sigma = \\text{—}")};
    for (std::size_t i = 0; i < probabilityReadoutPreviews_.size(); ++i) {
        probabilityReadoutPreviews_[i]->setLatex(placeholders[i]);
    }
    for (QLabel* label : {ui_->cltMeans, ui_->cltSd, ui_->cltSe}) {
        label->setText(dash);
    }
    ui_->probCaption->setText(QStringLiteral("calculate to fill the register"));
    ui_->densityCaption->setText(discrete ? QStringLiteral("P(X = k)") : QStringLiteral("f(x)"));
    ui_->cltSummary->clear();
}

void ProbabilityLabPage::publishInvalid(const std::vector<std::string>& issues) {
    lastValid_ = false;
    clearReadout();
    QStringList lines;
    for (const std::string& issue : issues) {
        lines << fmt(issue);
    }
    ui_->errorLabel->setText(lines.join(QStringLiteral("  \u00b7  ")));
    ui_->errorLabel->setVisible(true);
    setBadge(ui_->statusBadge, QStringLiteral("INPUT ERROR"), QStringLiteral("error"));
    ui_->plotSubtitle->setText(QStringLiteral("enter valid parameters"));
    ui_->chart->clear();
    emit statusChanged(QStringLiteral("INPUT ERROR \u00b7 %1").arg(lines.value(0)),
                       QStringLiteral("error"));
}

void ProbabilityLabPage::updateChart(const ProbabilityResult& result) {
    const bool discrete = isDiscrete(result.spec.kind);
    if (discrete) {
        ui_->chart->setStems(massStems(result.spec), static_cast<int>(std::lround(result.x)));
        return;
    }
    const std::vector<PlotPoint> curve = densityCurve(result.spec, 4, 181);
    double peak = 0.0;
    for (const PlotPoint& point : curve) {
        peak = std::max(peak, point.y);
    }
    // The shaded band is the left tail P(X <= x), which is what the readout reports first.
    const double from = curve.front().x;
    const double to = std::clamp(result.x, from, curve.back().x);
    ui_->chart->setCurve(curve, from, curve.back().x, peak > 0.0 ? peak : 1.0, true, from, to, true,
                         result.x);
}

void ProbabilityLabPage::publish(const ProbabilityResult& result) {
    lastResult_ = result;
    lastSpec_ = result.spec;
    lastValid_ = true;
    ui_->errorLabel->clear();
    ui_->errorLabel->setVisible(false);

    const bool discrete = isDiscrete(result.spec.kind);
    ui_->densityCaption->setText(discrete ? QStringLiteral("P(X = k)") : QStringLiteral("f(x)"));
    ui_->legendDensity->setText(discrete ? QStringLiteral("\u25a0 pmf P(X = k)")
                                         : QStringLiteral("\u25cf pdf f(x)"));
    ui_->probValue->setText(number(result.density, discrete ? 4 : 5));
    ui_->probCaption->setText(
        discrete ? QStringLiteral("P(X = %1) for %2")
                       .arg(QString::fromStdString(Format::integer(result.x)),
                            fmt(parameterSummary(result.spec)))
                 : QStringLiteral("f(%1) for %2")
                       .arg(number(result.x, 2), fmt(parameterSummary(result.spec))));
    const QString querySymbol = discrete ? QStringLiteral("k") : QStringLiteral("x");
    const QString probabilityLatex =
        (discrete ? QStringLiteral("P(X = ") : QStringLiteral("f(")) + querySymbol +
        QStringLiteral(") = ") + number(result.density, discrete ? 4 : 5);
    probabilityEquationPreview_->setLatex(probabilityLatex);
    probabilityEquationPreview_->setAccessibleDescription(probabilityLatex);
    probabilityEquationPreview_->setToolTip(probabilityLatex);

    ui_->lowerTail->setText(QStringLiteral("P(X \u2264 %1)  ").arg(querySymbol) +
                            number(result.lowerTail));
    ui_->strictLower->setText(QStringLiteral("P(X < %1)  ").arg(querySymbol) +
                              number(result.strictLower));
    ui_->upperTail->setText(QStringLiteral("P(X > %1)  ").arg(querySymbol) +
                            number(result.upperTail));
    ui_->statMean->setText(QStringLiteral("MEAN  ") + number(result.stats.mean));
    ui_->statVariance->setText(QStringLiteral("VARIANCE  ") + number(result.stats.variance));
    ui_->statSd->setText(QStringLiteral("STD DEV  ") + number(result.stats.sd));
    ui_->queryPoint->setText(QStringLiteral("QUERY %1  ").arg(querySymbol) +
                             number(result.x, discrete ? 0 : 2));
    const std::array<QString, 6> readoutLatex = {
        QStringLiteral("P(X \\leq %1) = %2").arg(querySymbol, number(result.lowerTail)),
        QStringLiteral("P(X < %1) = %2").arg(querySymbol, number(result.strictLower)),
        QStringLiteral("P(X > %1) = %2").arg(querySymbol, number(result.upperTail)),
        QStringLiteral("\\mu = %1").arg(number(result.stats.mean)),
        QStringLiteral("\\sigma^2 = %1").arg(number(result.stats.variance)),
        QStringLiteral("\\sigma = %1").arg(number(result.stats.sd))};
    for (std::size_t i = 0; i < probabilityReadoutPreviews_.size(); ++i) {
        probabilityReadoutPreviews_[i]->setLatex(readoutLatex[i]);
        probabilityReadoutPreviews_[i]->setAccessibleDescription(readoutLatex[i]);
    }

    setBadge(ui_->statusBadge, QStringLiteral("CALCULATED"), QStringLiteral("calculated"));
    updateChart(result);

    ui_->plotChip->setText(fmt(distributionName(result.spec.kind)).toUpper());
    ui_->plotSubtitle->setText(fmt(parameterSummary(result.spec)));
    ui_->cltSummary->setText(
        QStringLiteral("CLT check: sample size %1, %2 means")
            .arg(ui_->cltNEdit->text(), ui_->cltTrialsEdit->text()));

    emit statusChanged(QStringLiteral("%1 \u00b7 P(X \u2264 %2) = %3")
                           .arg(fmt(distributionName(result.spec.kind)), number(result.x, 2),
                                number(result.lowerTail)),
                       QStringLiteral("calculated"));

    if (session_ != nullptr && !replaying_) {
        session_->addRun("Probability Lab", result.spec.kind == DistributionKind::Normal
                                                ? sstr(QStringLiteral("N(\u03bc = %1, \u03c3 = %2)")
                                                           .arg(number(result.spec.mean, 2),
                                                                number(result.spec.spread, 2)))
                                                : sstr(fmt(parameterSummary(result.spec))),
                         sstr(QStringLiteral("P(X \u2264 %1) = %2")
                                  .arg(number(result.x, 2), number(result.lowerTail))),
                         true, encodeSpecPayload(result.spec, result.x));
        emit runRecorded();
    }
}

void ProbabilityLabPage::calculate() {
    DistributionSpec spec;
    double query = 0.0;
    if (!collectSpec(spec, query)) {
        return;
    }
    const ProbabilityResult result = evaluateProbability(spec, query);
    if (!result.ok) {
        publishInvalid(result.issues);
        return;
    }
    publish(result);
}

void ProbabilityLabPage::publishClt(const CltResult& result) {
    if (!result.ok) {
        publishInvalid(result.issues);
        return;
    }
    ui_->cltMeans->setText(number(result.meanOfMeans));
    ui_->cltSd->setText(number(result.sdOfMeans));
    ui_->cltSe->setText(number(result.expectedStandardError));
    ui_->cltSummary->setText(
        QStringLiteral("%1 samples of n = %2  \u00b7  \u03bc = %3  \u00b7  \u03c3/\u221an = %4\n"
                       "observed sd of x\u0304 = %5  \u00b7  ratio %6")
            .arg(result.trials)
            .arg(result.sampleSize)
            .arg(number(result.populationMean, 2), number(result.expectedStandardError),
                 number(result.sdOfMeans),
                 number(result.expectedStandardError > 0.0
                            ? result.sdOfMeans / result.expectedStandardError
                            : 0.0, 3)));
    const QString cltLatex = QStringLiteral("\\sigma_{\\bar{x}} = \\frac{\\sigma}{\\sqrt{n}} = %1")
                                  .arg(number(result.expectedStandardError));
    cltEquationPreview_->setLatex(cltLatex);
    cltEquationPreview_->setAccessibleDescription(cltLatex);
    cltEquationPreview_->setToolTip(cltLatex);
    setBadge(ui_->statusBadge, QStringLiteral("CALCULATED"), QStringLiteral("calculated"));
    emit statusChanged(QStringLiteral("CLT \u00b7 %1 means \u00b7 sd = %2")
                           .arg(result.trials)
                           .arg(number(result.sdOfMeans)),
                       QStringLiteral("calculated"));

    if (session_ != nullptr && !replaying_) {
        session_->addRun("Sampling / CLT",
                         sstr(QStringLiteral("n = %1 \u00b7 %2 trials")
                                  .arg(result.sampleSize)
                                  .arg(result.trials)),
                         sstr(QStringLiteral("x\u0304\u0304 = %1 \u00b7 sd = %2")
                                  .arg(number(result.meanOfMeans), number(result.sdOfMeans))),
                         true,
                         sigmos::encodePayload({{"sim", "clt"},
                                                {"n", number(result.sampleSize, 0).toStdString()},
                                                {"trials", number(result.trials, 0).toStdString()}}));
        emit runRecorded();
    }
}

void ProbabilityLabPage::simulateClt() {
    DistributionSpec spec;
    double query = 0.0;
    if (!collectSpec(spec, query)) {
        return;
    }
    bool nOk = false;
    bool trialsOk = false;
    const double sampleSize = ui_->cltNEdit->text().trimmed().toDouble(&nOk);
    const double trials = ui_->cltTrialsEdit->text().trimmed().toDouble(&trialsOk);
    markField(ui_->cltNEdit, !nOk);
    markField(ui_->cltTrialsEdit, !trialsOk);
    if (!nOk || !trialsOk) {
        publishInvalid({QStringLiteral("the CLT sample size and trial count must be numbers.")
                            .toStdString()});
        return;
    }
    if (sampleSize < 2.0 || sampleSize > 5000.0 || trials < 10.0 || trials > 20000.0) {
        publishInvalid({QStringLiteral("use n between 2 and 5000 and 10 to 20000 trials.")
                            .toStdString()});
        return;
    }
    const CltResult result = simulateSampling(spec, static_cast<int>(std::lround(sampleSize)),
                                              static_cast<int>(std::lround(trials)));
    publishClt(result);
}

QString ProbabilityLabPage::exportDocument() {
    if (!lastValid_) {
        return QString();
    }
    return fmt(probabilityMarkdown(lastSpec_, lastResult_));
}

void ProbabilityLabPage::exportMarkdown() {
    const QString document = exportDocument();
    if (document.isEmpty()) {
        emit noticeRequested(QStringLiteral("Calculate a probability before exporting."));
        return;
    }
    const QString path = askSavePath(this, QStringLiteral("Export probability report"),
                                     QStringLiteral("Markdown (*.md);;All files (*)"),
                                     QStringLiteral("sigmos-probability.md"));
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
    emit noticeRequested(QStringLiteral("Probability report exported to %1")
                             .arg(QFileInfo(path).fileName()));
}

} // namespace sigmos::ui
