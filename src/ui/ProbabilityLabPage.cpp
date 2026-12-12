#include "ProbabilityLabPage.h"

#include "ui_ProbabilityLabPage.h"

#include "Format.h"
#include "ProbabilityChart.h"
#include "Report.h"
#include "UiSupport.h"

#include <QComboBox>
#include <QFile>
#include <QFileInfo>
#include <QLineEdit>
#include <QStringList>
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

bool readField(QLineEdit* edit, double& value) {
    bool ok = false;
    value = edit->text().trimmed().toDouble(&ok);
    return ok;
}

} // namespace

ProbabilityLabPage::ProbabilityLabPage(QWidget* parent)
    : QWidget(parent), ui_(new Ui::ProbabilityLabPage) {
    ui_->setupUi(this);

    ui_->distCombo->clear();
    ui_->distCombo->addItem(QStringLiteral("Normal  \u00b7  N(\u03bc, \u03c3)"));
    ui_->distCombo->addItem(QStringLiteral("Binomial  \u00b7  B(n, p)"));
    ui_->distCombo->addItem(QStringLiteral("Poisson  \u00b7  P(\u03bb)"));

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
                            ui_->queryEdit}) {
        connect(edit, &QLineEdit::returnPressed, this, &ProbabilityLabPage::calculate);
    }
}

void ProbabilityLabPage::switchDistribution(int index) {
    ui_->paramStack->setCurrentIndex(index);
    ui_->queryCaption->setText(index == 0 ? QStringLiteral("x  query") : QStringLiteral("k  query"));
    ui_->chart->setCaptions(index == 0 ? QStringLiteral("X  \u00b7  outcome")
                                       : QStringLiteral("k  \u00b7  successes"),
                            index == 0 ? QStringLiteral("DENSITY") : QStringLiteral("PROBABILITY"),
                            index == 0 ? QStringLiteral("PDF") : QStringLiteral("PMF"));
    ui_->legendDensity->setText(index == 0 ? QStringLiteral("\u25cf pdf f(x)")
                                           : QStringLiteral("\u25a0 pmf P(X = k)"));
    setBadge(ui_->statusBadge, QStringLiteral("READY"), QStringLiteral("ready"));
}

void ProbabilityLabPage::resetInputs() {
    ui_->muEdit->setText(QStringLiteral("100"));
    ui_->sigmaEdit->setText(QStringLiteral("15"));
    ui_->trialsEdit->setText(QStringLiteral("10"));
    ui_->pEdit->setText(QStringLiteral("0.5"));
    ui_->rateEdit->setText(QStringLiteral("3"));
    ui_->queryEdit->setText(QStringLiteral("115"));
    ui_->cltNEdit->setText(QStringLiteral("30"));
    ui_->cltTrialsEdit->setText(QStringLiteral("400"));
    ui_->errorLabel->clear();
    ui_->errorLabel->setVisible(false);
    calculate();
}

bool ProbabilityLabPage::collectSpec(DistributionSpec& spec, double& query) {
    QStringList problems;
    bool ok = true;

    const int index = ui_->distCombo->currentIndex();
    if (index == 1) {
        spec.kind = DistributionKind::Binomial;
        double trials = 0.0;
        double probability = 0.0;
        const bool trialsOk = readField(ui_->trialsEdit, trials);
        const bool pOk = readField(ui_->pEdit, probability);
        markField(ui_->trialsEdit, !trialsOk);
        markField(ui_->pEdit, !pOk);
        if (!trialsOk) {
            problems << QStringLiteral("n must be a whole number.");
        }
        if (!pOk) {
            problems << QStringLiteral("p must be a number between 0 and 1.");
        }
        spec.trials = static_cast<int>(std::lround(trials));
        spec.probability = probability;
    } else if (index == 2) {
        spec.kind = DistributionKind::Poisson;
        double rate = 0.0;
        const bool rateOk = readField(ui_->rateEdit, rate);
        markField(ui_->rateEdit, !rateOk);
        if (!rateOk) {
            problems << QStringLiteral("\u03bb must be a positive number.");
        }
        spec.rate = rate;
    } else {
        spec.kind = DistributionKind::Normal;
        double mean = 0.0;
        double spread = 0.0;
        const bool meanOk = readField(ui_->muEdit, mean);
        const bool spreadOk = readField(ui_->sigmaEdit, spread);
        markField(ui_->muEdit, !meanOk);
        markField(ui_->sigmaEdit, !spreadOk);
        if (!meanOk) {
            problems << QStringLiteral("\u03bc must be a number.");
        }
        if (!spreadOk) {
            problems << QStringLiteral("\u03c3 must be a positive number.");
        }
        spec.mean = mean;
        spec.spread = spread;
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
    for (QLabel* label : {ui_->probValue, ui_->lowerTail, ui_->strictLower, ui_->upperTail,
                          ui_->statMean, ui_->statVariance, ui_->statSd, ui_->queryPoint,
                          ui_->cltMeans, ui_->cltSd, ui_->cltSe}) {
        label->setText(dash);
    }
    ui_->probCaption->setText(QStringLiteral("calculate to fill the register"));
    ui_->densityCaption->setText(QStringLiteral("f(x)"));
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
    ui_->chart->clear();
    emit statusChanged(QStringLiteral("INPUT ERROR \u00b7 %1").arg(lines.value(0)),
                       QStringLiteral("error"));
}

void ProbabilityLabPage::updateChart(const ProbabilityResult& result) {
    const bool discrete = result.spec.kind != DistributionKind::Normal;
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

    const bool discrete = result.spec.kind != DistributionKind::Normal;
    ui_->densityCaption->setText(discrete ? QStringLiteral("P(X = k)") : QStringLiteral("f(x)"));
    ui_->probValue->setText(number(result.density, discrete ? 4 : 5));
    ui_->probCaption->setText(
        discrete ? QStringLiteral("P(X = %1) for %2")
                       .arg(QString::fromStdString(Format::integer(result.x)),
                            fmt(parameterSummary(result.spec)))
                 : QStringLiteral("f(%1) for %2")
                       .arg(number(result.x, 2), fmt(parameterSummary(result.spec))));

    ui_->lowerTail->setText(number(result.lowerTail));
    ui_->strictLower->setText(number(result.strictLower));
    ui_->upperTail->setText(number(result.upperTail));
    ui_->statMean->setText(number(result.stats.mean));
    ui_->statVariance->setText(number(result.stats.variance));
    ui_->statSd->setText(number(result.stats.sd));
    ui_->queryPoint->setText(number(result.x, discrete ? 0 : 2));

    setBadge(ui_->statusBadge, QStringLiteral("CALCULATED"), QStringLiteral("calculated"));
    updateChart(result);

    const QString label = fmt(distributionName(result.spec.kind)).toUpper();
    ui_->plotChip->setText(QStringLiteral("%1 \u00b7 %2")
                               .arg(label, fmt(parameterSummary(result.spec)).toUpper()));
    ui_->cltSummary->setText(
        QStringLiteral("CLT check: sample size %1, %2 means")
            .arg(ui_->cltNEdit->text(), ui_->cltTrialsEdit->text()));

    emit statusChanged(QStringLiteral("%1 \u00b7 P(X \u2264 %2) = %3")
                           .arg(fmt(distributionName(result.spec.kind)), number(result.x, 2),
                                number(result.lowerTail)),
                       QStringLiteral("calculated"));

    if (session_ != nullptr) {
        session_->addRun("Probability Lab", result.spec.kind == DistributionKind::Normal
                                                ? sstr(QStringLiteral("N(\u03bc = %1, \u03c3 = %2)")
                                                           .arg(number(result.spec.mean, 2),
                                                                number(result.spec.spread, 2)))
                                                : sstr(fmt(parameterSummary(result.spec))),
                         sstr(QStringLiteral("P(X \u2264 %1) = %2")
                                  .arg(number(result.x, 2), number(result.lowerTail))),
                         true);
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
    setBadge(ui_->statusBadge, QStringLiteral("CALCULATED"), QStringLiteral("calculated"));
    emit statusChanged(QStringLiteral("CLT \u00b7 %1 means \u00b7 sd = %2")
                           .arg(result.trials)
                           .arg(number(result.sdOfMeans)),
                       QStringLiteral("calculated"));

    if (session_ != nullptr) {
        session_->addRun("Sampling / CLT",
                         sstr(QStringLiteral("n = %1 \u00b7 %2 trials")
                                  .arg(result.sampleSize)
                                  .arg(result.trials)),
                         sstr(QStringLiteral("x\u0304\u0304 = %1 \u00b7 sd = %2")
                                  .arg(number(result.meanOfMeans), number(result.sdOfMeans))),
                         true);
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

void ProbabilityLabPage::exportMarkdown() {
    if (!lastValid_) {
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
    stream << fmt(probabilityMarkdown(lastSpec_, lastResult_));
    file.close();
    if (session_ != nullptr) {
        session_->setLastExport(path.toStdString());
    }
    emit noticeRequested(QStringLiteral("Probability report exported to %1")
                             .arg(QFileInfo(path).fileName()));
}

} // namespace sigmos::ui
