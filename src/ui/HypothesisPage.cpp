#include "HypothesisPage.h"

#include <map>

#include "ui_HypothesisPage.h"

#include "DistributionChart.h"
#include "Format.h"
#include "Latex.h"
#include "LatexPreview.h"
#include "I18n.h"
#include "Report.h"
#include "XlsxImport.h"
#include "Theme.h"
#include "UiSupport.h"

#include <QButtonGroup>
#include <QDate>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QLineEdit>
#include <QSignalBlocker>
#include <QStringList>
#include <QTextStream>
#include <QVBoxLayout>

#include <algorithm>
#include <cmath>
#include <vector>

namespace sigmos::ui {
namespace {

QString fmt(const std::string& text) {
    return QString::fromStdString(text);
}

QString number(double value, int decimals = 4) {
    return QString::fromStdString(Format::fixed(value, decimals));
}

double parseField(QLineEdit* edit, bool& ok) {
    const QString text = edit->text().trimmed();
    bool localOk = false;
    const double value = text.toDouble(&localOk);
    ok = localOk;
    return value;
}

QString statisticSymbol(TestKind kind) {
    return QString::fromLatin1(statisticName(kind));
}

QString tailSymbol(Tail tail) {
    switch (tail) {
    case Tail::LeftTailed:
        return QStringLiteral("<");
    case Tail::RightTailed:
        return QStringLiteral(">");
    case Tail::TwoTailed:
        break;
    }
    return QStringLiteral("\u2260");
}

} // namespace

HypothesisPage::HypothesisPage(QWidget* parent) : QWidget(parent), ui_(new Ui::HypothesisPage) {
    ui_->setupUi(this);

    testEquationPreview_ = new LatexPreview(ui_->interpretationCard);
    testEquationPreview_->setObjectName(QStringLiteral("testEquationPreview"));
    testEquationPreview_->setCompact(true);
    testEquationPreview_->setPointSize(15.0);
    testEquationPreview_->setAccessibleName(QStringLiteral("Rendered one-sample test statistic"));
    testEquationPreview_->setAccessibleDescription(QStringLiteral("Run a test to see its equation."));
    if (auto* layout = qobject_cast<QVBoxLayout*>(ui_->interpretationCard->layout())) {
        layout->insertWidget(3, testEquationPreview_);
    }

    ui_->kindCombo->clear();
    ui_->kindCombo->addItem(QStringLiteral("t-test  \u00b7  sample s"));
    ui_->kindCombo->addItem(QStringLiteral("Z-test  \u00b7  known \u03c3"));

    auto* tailGroup = new QButtonGroup(this);
    tailGroup->setExclusive(true);
    tailGroup->addButton(ui_->btnTwo);
    tailGroup->addButton(ui_->btnLeft);
    tailGroup->addButton(ui_->btnRight);
    ui_->btnTwo->setChecked(true);

    ui_->btnManual->setCheckable(true);
    ui_->btnCsv->setCheckable(true);
    ui_->btnManual->setChecked(true);

    ui_->columnCombo->setEnabled(false);
    ui_->csvInset->setEnabled(false);
    ui_->chart->setEmptyMessage(QStringLiteral("AWAITING INPUT"));
    setBadge(ui_->statusBadge, QStringLiteral("READY"), QStringLiteral("ready"));
    setDecision(ui_->decisionBadge, QStringLiteral("READY"), QStringLiteral("idle"));
    setDecision(ui_->decisionOutcome, QStringLiteral("READY"), QStringLiteral("idle"));
    ui_->errorLabel->clear();
    ui_->errorLabel->setVisible(false);

    connectSignals();
    clearReadout();
    resetInputs();
}

HypothesisPage::~HypothesisPage() {
    delete ui_;
}

void HypothesisPage::attachSession(sigmos::Session* session) {
    session_ = session;
}

void HypothesisPage::connectSignals() {
    connect(ui_->btnRun, &QPushButton::clicked, this, &HypothesisPage::runCalculation);
    connect(ui_->btnReset, &QPushButton::clicked, this, &HypothesisPage::resetInputs);
    connect(ui_->btnManual, &QPushButton::clicked, this, [this] { switchSource(0); });
    connect(ui_->btnCsv, &QPushButton::clicked, this, [this] { switchSource(1); });
    connect(ui_->btnImport, &QPushButton::clicked, this, &HypothesisPage::importCsv);
    connect(ui_->btnSample, &QPushButton::clicked, this, &HypothesisPage::loadSampleDataset);
    connect(ui_->btnIris, &QPushButton::clicked, this, &HypothesisPage::loadIrisDataset);
    connect(ui_->btnPenguins, &QPushButton::clicked, this, &HypothesisPage::loadPenguinsDataset);
    connect(ui_->btnExportMd, &QPushButton::clicked, this, &HypothesisPage::exportMarkdown);
    connect(ui_->btnExportCsv, &QPushButton::clicked, this, &HypothesisPage::exportCsv);
    connect(ui_->columnCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this,
            [this](int) { refreshCsvSummary(); });
    connect(ui_->kindCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int) {
        const bool zTest = ui_->kindCombo->currentIndex() == 1;
        ui_->spreadCaption->setText(zTest ? QStringLiteral("\u03c3  known")
                                          : QStringLiteral("s  sample SD"));
        ui_->manualHint->setText(
            zTest ? QStringLiteral("Z-test: \u03c3 must be the known population standard deviation.")
                  : QStringLiteral("t-test: s is the sample standard deviation, df = n \u2212 1."));
        setBadge(ui_->statusBadge, QStringLiteral("READY"), QStringLiteral("ready"));
    });
    for (QLineEdit* edit : {ui_->nEdit, ui_->meanEdit, ui_->spreadEdit, ui_->nullEdit,
                            ui_->confidenceEdit, ui_->alphaEdit}) {
        connect(edit, &QLineEdit::returnPressed, this, &HypothesisPage::runCalculation);
    }
}

void HypothesisPage::switchSource(int index) {
    ui_->sourceStack->setCurrentIndex(index);
    ui_->btnManual->setChecked(index == 0);
    ui_->btnCsv->setChecked(index == 1);
    if (index == 1 && csvColumn_ < 0) {
        ui_->fileLabel->setText(QStringLiteral("no file loaded"));
        ui_->chart->setEmptyMessage(QStringLiteral("IMPORT A SCORE COLUMN"));
    }
    setBadge(ui_->statusBadge, QStringLiteral("READY"), QStringLiteral("ready"));
}

void HypothesisPage::focusManualSource() {
    switchSource(0);
    ui_->nEdit->setFocus();
    ui_->nEdit->selectAll();
}

void HypothesisPage::focusCsvSource() {
    switchSource(1);
}

void HypothesisPage::resetInputs() {
    ui_->nEdit->setText(QStringLiteral("36"));
    ui_->meanEdit->setText(QStringLiteral("82.4167"));
    ui_->spreadEdit->setText(QStringLiteral("9.6522"));
    ui_->nullEdit->setText(QStringLiteral("78"));
    ui_->confidenceEdit->setText(QStringLiteral("95"));
    ui_->alphaEdit->setText(QStringLiteral("0.05"));
    ui_->btnTwo->setChecked(true);
    markField(ui_->nEdit, false);
    markField(ui_->meanEdit, false);
    markField(ui_->spreadEdit, false);
    markField(ui_->nullEdit, false);
    markField(ui_->confidenceEdit, false);
    markField(ui_->alphaEdit, false);
    ui_->errorLabel->clear();
    ui_->errorLabel->setVisible(false);
    runCalculation();
}

// --------------------------------------------------------------------------- CSV --------

void HypothesisPage::importCsv() {
    const sigmos::Language language = loadLanguage();
    const QString path = askOpenPath(
        this, localized(QStringLiteral("Import data"), language),
        localized(QStringLiteral("Data files (*.csv *.txt *.tsv *.xlsx);;CSV files (*.csv *.txt *.tsv);;Excel workbooks (*.xlsx)"), language),
        dataDirectory());
    if (path.isEmpty()) {
        return;
    }
    if (!loadCsvFile(path)) {
        switchSource(1);
    }
}

void HypothesisPage::loadSampleDataset() {
    const QString path = dataDirectory() + QStringLiteral("/lab04_scores.csv");
    if (!loadCsvFile(path, QStringLiteral("score"))) {
        emit noticeRequested(QStringLiteral("Could not read %1").arg(path));
        return;
    }
    emit noticeRequested(QStringLiteral("Loaded lab04_scores.csv"));
}

void HypothesisPage::loadIrisDataset() {
    const QString path = sourcesDirectory() + QStringLiteral("/iris.csv");
    if (!loadCsvFile(path, QStringLiteral("sepal_length"))) {
        emit noticeRequested(QStringLiteral("Could not read the Iris dataset: %1").arg(path));
        return;
    }
    emit noticeRequested(localized(QStringLiteral("Loaded Iris dataset"), loadLanguage()));
}

void HypothesisPage::loadPenguinsDataset() {
    const QString path = sourcesDirectory() + QStringLiteral("/penguins.csv");
    if (!loadCsvFile(path, QStringLiteral("body_mass_g"))) {
        emit noticeRequested(QStringLiteral("Could not read the Palmer Penguins dataset: %1").arg(path));
        return;
    }
    emit noticeRequested(localized(QStringLiteral("Loaded Palmer Penguins dataset"), loadLanguage()));
}

bool HypothesisPage::loadCsvFile(const QString& path, const QString& preferredNumericColumn) {
    CsvParseResult parsed;
    if (QFileInfo(path).suffix().compare(QStringLiteral("xlsx"), Qt::CaseInsensitive) == 0) {
        parsed = parseXlsxFile(path);
    } else {
        std::string text;
        std::string error;
        if (!readTextFile(path.toStdString(), text, error)) {
            ui_->errorLabel->setText(fmt(error));
            ui_->errorLabel->setVisible(true);
            setBadge(ui_->statusBadge, QStringLiteral("INPUT ERROR"), QStringLiteral("error"));
            emit statusChanged(QStringLiteral("INPUT ERROR \u00b7 %1").arg(fmt(error)),
                              QStringLiteral("error"));
            return false;
        }
        parsed = parseCsv(text);
    }
    if (!parsed.ok) {
        ui_->errorLabel->setText(parsed.errorLine > 0
                                     ? QStringLiteral("line %1: %2").arg(parsed.errorLine).arg(fmt(parsed.error))
                                     : fmt(parsed.error));
        ui_->errorLabel->setVisible(true);
        setBadge(ui_->statusBadge, QStringLiteral("INPUT ERROR"), QStringLiteral("error"));
        return false;
    }

    csv_ = std::move(parsed);
    preferredNumericColumn_ = preferredNumericColumn;
    csvFileName_ = QFileInfo(path).fileName();
    ui_->fileLabel->setText(QStringLiteral("%1  \u00b7  %2 rows")
                                .arg(csvFileName_)
                                .arg(csv_.dataRows));
    ui_->errorLabel->clear();
    ui_->errorLabel->setVisible(false);
    ui_->columnCombo->setEnabled(true);
    ui_->csvInset->setEnabled(true);
    refreshColumnChoices();
    switchSource(1);
    return true;
}

void HypothesisPage::refreshColumnChoices() {
    const QSignalBlocker blocker(ui_->columnCombo);
    ui_->columnCombo->clear();
    csvNumericColumns_.clear();
    csvColumn_ = preferredNumericColumn_.isEmpty()
                     ? scoreColumnIndex(csv_)
                     : findColumn(csv_, preferredNumericColumn_.toStdString());
    if (csvColumn_ < 0 || csvColumn_ >= static_cast<int>(csv_.numericCounts.size()) ||
        csv_.numericCounts[static_cast<std::size_t>(csvColumn_)] <= 0) {
        csvColumn_ = scoreColumnIndex(csv_);
    }
    for (std::size_t index = 0; index < csv_.columns.size(); ++index) {
        if (index >= csv_.numericCounts.size() || csv_.numericCounts[index] <= 0) {
            continue;
        }
        const QString name = index < csv_.columnNames.size()
                                 ? fmt(csv_.columnNames[index])
                                 : QStringLiteral("column %1").arg(index + 1);
        ui_->columnCombo->addItem(QStringLiteral("%1  (%2 values)")
                                      .arg(name)
                                      .arg(csv_.numericCounts[index]));
        csvNumericColumns_.push_back(static_cast<int>(index));
    }
    if (csvNumericColumns_.empty()) {
        ui_->columnCombo->addItem(QStringLiteral("no numeric column"));
        ui_->columnCombo->setEnabled(false);
        ui_->csvInset->setEnabled(false);
        refreshCsvSummary();
        return;
    }
    ui_->columnCombo->setEnabled(true);
    ui_->csvInset->setEnabled(true);
    const auto selected = std::find(csvNumericColumns_.begin(), csvNumericColumns_.end(), csvColumn_);
    ui_->columnCombo->setCurrentIndex(
        selected == csvNumericColumns_.end() ? 0 : static_cast<int>(selected - csvNumericColumns_.begin()));
    refreshCsvSummary();
}

void HypothesisPage::refreshCsvSummary() {
    const int choice = ui_->columnCombo->currentIndex();
    const int column = choice >= 0 && choice < static_cast<int>(csvNumericColumns_.size())
                           ? csvNumericColumns_[static_cast<std::size_t>(choice)]
                           : -1;
    if (column < 0 || column >= static_cast<int>(csv_.columns.size())) {
        csvColumn_ = -1;
        ui_->csvN->setText(QStringLiteral("\u2014"));
        ui_->csvMean->setText(QStringLiteral("\u2014"));
        ui_->csvSd->setText(QStringLiteral("\u2014"));
        ui_->csvMin->setText(QStringLiteral("\u2014"));
        ui_->csvMax->setText(QStringLiteral("\u2014"));
        datasetLabel_ = QStringLiteral("NO NUMERIC COLUMN");
        emit datasetChanged(datasetLabel_);
        return;
    }

    csvColumn_ = column;
    const SampleSummary summary = summarize(csv_.columns[static_cast<std::size_t>(column)]);
    if (!summary.ok) {
        return;
    }
    ui_->csvN->setText(QString::number(summary.count));
    ui_->csvMean->setText(number(summary.mean));
    ui_->csvSd->setText(number(summary.standardDeviation));
    ui_->csvMin->setText(number(summary.minimum, 2));
    ui_->csvMax->setText(number(summary.maximum, 2));

    const QString columnName = column < static_cast<int>(csv_.columnNames.size())
                                   ? fmt(csv_.columnNames[static_cast<std::size_t>(column)])
                                   : QStringLiteral("column %1").arg(column + 1);
    datasetLabel_ = QStringLiteral("%1  \u00b7  %2 (n = %3)")
                        .arg(csvFileName_, columnName)
                        .arg(summary.count);
    emit datasetChanged(datasetLabel_);
}

// --------------------------------------------------------------------- calculation ------

bool HypothesisPage::collectSettings(TestSettings& settings) {
    const bool csvSource = ui_->sourceStack->currentIndex() == 1;

    settings.kind = ui_->kindCombo->currentIndex() == 1 ? TestKind::ZTest : TestKind::TTest;
    if (ui_->btnLeft->isChecked()) {
        settings.tail = Tail::LeftTailed;
    } else if (ui_->btnRight->isChecked()) {
        settings.tail = Tail::RightTailed;
    } else {
        settings.tail = Tail::TwoTailed;
    }

    bool ok = true;
    QStringList problems;

    if (csvSource) {
        if (csvColumn_ < 0) {
            problems << QStringLiteral("Import a CSV file and pick a numeric column first.");
        } else {
            const SampleSummary summary =
                summarize(csv_.columns[static_cast<std::size_t>(csvColumn_)]);
            if (!summary.ok) {
                problems << QStringLiteral("The selected column has no usable numbers.");
            } else {
                settings.n = static_cast<double>(summary.count);
                settings.mean = summary.mean;
                settings.spread = summary.standardDeviation;
            }
        }
    } else {
        bool nOk = false;
        bool meanOk = false;
        bool spreadOk = false;
        const double n = parseField(ui_->nEdit, nOk);
        const double mean = parseField(ui_->meanEdit, meanOk);
        const double spread = parseField(ui_->spreadEdit, spreadOk);
        markField(ui_->nEdit, !nOk);
        markField(ui_->meanEdit, !meanOk);
        markField(ui_->spreadEdit, !spreadOk);
        if (!nOk) {
            problems << QStringLiteral("n must be a number.");
        }
        if (!meanOk) {
            problems << QStringLiteral("x\u0304 must be a number.");
        }
        if (!spreadOk) {
            problems << QStringLiteral("the standard deviation must be a number.");
        }
        settings.n = n;
        settings.mean = mean;
        settings.spread = spread;
    }

    bool nullOk = false;
    bool confidenceOk = false;
    bool alphaOk = false;
    const double nullMean = parseField(ui_->nullEdit, nullOk);
    double confidence = parseField(ui_->confidenceEdit, confidenceOk);
    const double alpha = parseField(ui_->alphaEdit, alphaOk);
    markField(ui_->nullEdit, !nullOk);
    markField(ui_->confidenceEdit, !confidenceOk);
    markField(ui_->alphaEdit, !alphaOk);
    if (!nullOk) {
        problems << QStringLiteral("\u03bc0 must be a number.");
    }
    if (!confidenceOk) {
        problems << QStringLiteral("the confidence level must be a number.");
    }
    if (!alphaOk) {
        problems << QStringLiteral("\u03b1 must be a number.");
    }
    if (confidenceOk && confidence > 1.0) {
        confidence /= 100.0;
    }

    settings.nullMean = nullMean;
    settings.confidence = confidence;
    settings.alpha = alpha;

    ok = problems.isEmpty();
    if (!ok) {
        ui_->errorLabel->setText(problems.join(QStringLiteral("  \u00b7  ")));
        ui_->errorLabel->setVisible(true);
    }
    return ok;
}

void HypothesisPage::clearReadout() {
    const QString dash = QStringLiteral("\u2014");
    testEquationPreview_->setLatex(QString());
    testEquationPreview_->setAccessibleDescription(QStringLiteral("Run a test to see its equation."));
    for (QLabel* label : {ui_->lcdN, ui_->lcdTest, ui_->lcdStat, ui_->lcdDf, ui_->lcdSe, ui_->lcdCrit,
                          ui_->lcdCiLow, ui_->lcdCiHigh, ui_->lcdMargin, ui_->lcdDiff,
                          ui_->lcdEffect, ui_->summaryN, ui_->summaryMean, ui_->summarySpread,
                          ui_->summaryNull, ui_->summarySe, ui_->summaryCi, ui_->effectLabel}) {
        label->setText(dash);
    }
    ui_->pValue->setText(dash);
    ui_->pCaption->setText(QStringLiteral("run the test to fill the register"));
    ui_->interpretationText->clear();
    ui_->distTag->setText(QStringLiteral("STUDENT t"));
}

void HypothesisPage::publishInvalid(const TestResult& result) {
    lastResult_ = result;
    lastValid_ = false;
    clearReadout();
    setBadge(ui_->statusBadge, QStringLiteral("INPUT ERROR"), QStringLiteral("error"));
    setDecision(ui_->decisionBadge, QStringLiteral("INPUT ERROR"), QStringLiteral("idle"));
    setDecision(ui_->decisionOutcome, QStringLiteral("INPUT ERROR"), QStringLiteral("idle"));

    QStringList lines;
    for (const ValidationIssue& issue : result.issues) {
        lines << QString::fromStdString(issue.message);
    }
    ui_->errorLabel->setText(lines.join(QStringLiteral("  \u00b7  ")));
    ui_->errorLabel->setVisible(!lines.isEmpty());
    ui_->chart->setPlot(CurvePlot{});
    ui_->chart->setEmptyMessage(QStringLiteral("INPUT ERROR"));
    emit statusChanged(QStringLiteral("INPUT ERROR \u00b7 %1").arg(lines.value(0)), QStringLiteral("error"));
}

void HypothesisPage::publish(const TestResult& result) {
    lastResult_ = result;
    lastValid_ = true;
    ui_->errorLabel->clear();
    ui_->errorLabel->setVisible(false);

    const QString symbol = statisticSymbol(result.kind);
    const QString tails = QString::fromLatin1(tailName(result.tail));
    const QString spreadSymbol = result.kind == TestKind::TTest ? QStringLiteral("s")
                                                                 : QStringLiteral("\\sigma");
    const QString equation = symbol + QStringLiteral(" = \\frac{\\bar{x} - \\mu_0}{") +
                             spreadSymbol + QStringLiteral("/\\sqrt{n}} = ") +
                             number(result.statistic);
    testEquationPreview_->setLatex(equation);
    testEquationPreview_->setAccessibleDescription(
        QString::fromStdString(Latex::toPlainText(equation.toStdString())));
    testEquationPreview_->setToolTip(QString::fromStdString(Latex::toPlainText(equation.toStdString())));

    ui_->lcdN->setText(QString::fromStdString(Format::integer(result.n)));
    ui_->lcdTest->setText(QStringLiteral("%1-test \u00b7 %2")
                              .arg(symbol.toUpper(), tails));
    ui_->lcdStat->setText(QStringLiteral("%1 = %2").arg(symbol, number(result.statistic)));
    ui_->lcdDf->setText(result.kind == TestKind::TTest
                            ? QStringLiteral("df = %1").arg(number(result.df, 0))
                            : QStringLiteral("df = \u221e"));
    ui_->lcdSe->setText(QStringLiteral("SE = %1").arg(number(result.standardError)));
    ui_->lcdCrit->setText(QStringLiteral("\u00b1%1").arg(number(result.criticalValue)));
    ui_->lcdCiLow->setText(number(result.ciLower));
    ui_->lcdCiHigh->setText(number(result.ciUpper));
    ui_->lcdMargin->setText(number(result.marginOfError));
    ui_->lcdDiff->setText(QString::fromStdString(Format::signedFixed(result.difference)));
    ui_->lcdEffect->setText(QStringLiteral("d = %1").arg(number(result.effectSize)));

    ui_->pValue->setText(QString::fromStdString(Format::pValue(result.pValue)));
    ui_->pCaption->setText(QStringLiteral("P(%1 %2 %3) \u00b7 %4")
                               .arg(symbol, result.tail == Tail::TwoTailed ? QStringLiteral("\u2265")
                                                                           : QStringLiteral("as extreme as"),
                                    number(std::fabs(result.statistic)), tails));

    ui_->summaryN->setText(QStringLiteral("%1").arg(QString::fromStdString(Format::integer(result.n))));
    ui_->summaryMean->setText(number(result.mean));
    ui_->summarySpread->setText(number(result.spread));
    ui_->summaryNull->setText(number(result.nullMean));
    ui_->summarySe->setText(number(result.standardError));
    ui_->summaryCi->setText(QStringLiteral("[%1, %2]  \u00b7  %3")
                                .arg(number(result.ciLower), number(result.ciUpper),
                                     QString::fromStdString(Format::percent(result.confidence))));

    const bool reject = result.rejectNull;
    const QString verdict = QString::fromStdString(verdictLabel(result));
    setDecision(ui_->decisionBadge, verdict, reject ? QStringLiteral("reject") : QStringLiteral("keep"));
    setDecision(ui_->decisionOutcome, verdict, reject ? QStringLiteral("reject") : QStringLiteral("keep"));
    setBadge(ui_->statusBadge, QStringLiteral("CALCULATED"), QStringLiteral("calculated"));

    const QString effect = QString::fromStdString(effectSizeLabel(result.effectSize));
    ui_->effectLabel->setText(QStringLiteral("|d| = %1 \u00b7 %2 effect")
                                  .arg(number(std::fabs(result.effectSize)), effect));

    ui_->distTag->setText(result.kind == TestKind::TTest
                              ? QStringLiteral("STUDENT t (df = %1)")
                                    .arg(QString::fromStdString(Format::integer(result.df)))
                              : QStringLiteral("STANDARD NORMAL Z"));

    const QString nullHypothesis =
        QStringLiteral("H\u2080: \u03bc %1 %2").arg(tailSymbol(result.tail), number(result.nullMean, 2));
    const QString alphaText = number(result.alpha, 2);
    const QString pText = QString::fromStdString(Format::pValue(result.pValue));

    QString text;
    text += QStringLiteral("%1\n").arg(nullHypothesis);
    text += QStringLiteral("Test: %1-test (%2) on n = %3, x\u0304 = %4, %5 = %6\n")
                .arg(symbol, tails, QString::fromStdString(Format::integer(result.n)),
                     number(result.mean),
                     result.kind == TestKind::TTest ? QStringLiteral("s") : QStringLiteral("\u03c3"),
                     number(result.spread));
    text += QStringLiteral("Standard error SE = %1/%2%3 = %4\n")
                .arg(result.kind == TestKind::TTest ? QStringLiteral("s") : QStringLiteral("\u03c3"),
                     QStringLiteral("\u221a"), QString::number(result.n, 'g', 3),
                     number(result.standardError));
    text += QStringLiteral("Statistic %1 = (x\u0304 \u2212 \u03bc\u2080)/SE = %2; critical value %3\n")
                .arg(symbol, number(result.statistic), number(result.criticalValue));
    text += QStringLiteral("p = %1 %2 \u03b1 = %3 \u2192 %4\n")
                .arg(pText, reject ? QStringLiteral("<") : QStringLiteral("\u2265"), alphaText, verdict);
    text += QStringLiteral("Confidence interval: x\u0304 \u00b1 %1 \u00b7 SE = [%2, %3]\n")
                .arg(number(result.criticalValue), number(result.ciLower), number(result.ciUpper));
    text += reject
                ? QStringLiteral("The sample mean is far enough from \u03bc\u2080 = %1 to fall in the "
                                 "rejection region: the difference is statistically significant.")
                      .arg(number(result.nullMean, 2))
                : QStringLiteral("The sample mean stays inside the acceptance region around "
                                 "\u03bc\u2080 = %1: the data do not contradict H\u2080.")
                      .arg(number(result.nullMean, 2));
    ui_->interpretationText->setText(text);

    ui_->chart->setEmptyMessage(QStringLiteral("AWAITING INPUT"));
    ui_->chart->setPlot(buildCurvePlot(result));

    emit statusChanged(QStringLiteral("p = %1 \u00b7 %2").arg(pText, verdict),
                       QStringLiteral("calculated"));
    emit datasetChanged(ui_->sourceStack->currentIndex() == 1 ? datasetLabel_
                                                              : QStringLiteral("MANUAL INPUT"));
}

namespace {

/// The one-sample inputs, in the order the form reads them.
std::string encodeHypothesisPayload(const TestResult& result) {
    return sigmos::encodePayload({
        {"kind", result.kind == TestKind::ZTest ? "z" : "t"},
        {"tail", result.tail == Tail::LeftTailed   ? "left"
                 : result.tail == Tail::RightTailed ? "right"
                                                    : "two"},
        {"n", Format::integer(result.n)},
        {"mean", number(result.mean).toStdString()},
        {"spread", number(result.spread).toStdString()},
        {"mu0", number(result.nullMean).toStdString()},
        {"conf", number(result.confidence * 100.0, 2).toStdString()},
        {"alpha", number(result.alpha, 3).toStdString()},
    });
}

} // namespace

void HypothesisPage::recordRun(const TestResult& result, const QString& description) {
    if (session_ == nullptr || replaying_) {
        return;
    }
    const QString resultText =
        QStringLiteral("p = %1 \u00b7 %2")
            .arg(QString::fromStdString(Format::pValue(result.pValue)),
                 QString::fromStdString(verdictLabel(result)));
    session_->addRun("Hypothesis test", sstr(description), sstr(resultText), true,
                     encodeHypothesisPayload(result));
    emit runRecorded();
}

void HypothesisPage::runCalculation() {
    TestSettings settings;
    if (!collectSettings(settings)) {
        TestResult failed;
        failed.kind = settings.kind;
        failed.tail = settings.tail;
        failed.n = settings.n;
        failed.mean = settings.mean;
        failed.spread = settings.spread;
        failed.nullMean = settings.nullMean;
        // Parsing failures are collected before runTest() can populate structured validation issues.
        // Preserve their combined field-level message when publishInvalid() redraws the result.
        failed.issues.push_back({"inputs", ui_->errorLabel->text().toStdString()});
        publishInvalid(failed);
        return;
    }

    const TestResult result = runTest(settings);
    if (!result.ok) {
        publishInvalid(result);
        return;
    }

    publish(result);

    const QString description =
        QStringLiteral("n = %1 \u00b7 %2-test \u00b7 %3")
            .arg(QString::fromStdString(Format::integer(result.n)),
                 statisticSymbol(result.kind),
                 QString::fromLatin1(tailName(result.tail)));
    recordRun(result, description);
}

bool HypothesisPage::loadPayload(const std::string& payload) {
    std::map<std::string, std::string> fields;
    if (!sigmos::decodePayload(payload, fields)) {
        return false;
    }
    // Every widget below emits: the guard keeps the refill out of the activity log.
    const ReplayGuard guard(replaying_);
    const std::string kind = sigmos::payloadValue(fields, "kind");
    if (kind != "t" && kind != "z") {
        return false;
    }

    // The manual form is the only one that can be refilled: a CSV run depends on a file.
    ui_->btnManual->setChecked(true);
    ui_->sourceStack->setCurrentIndex(0);
    ui_->kindCombo->setCurrentIndex(kind == "z" ? 1 : 0);

    const std::string tail = sigmos::payloadValue(fields, "tail", "two");
    ui_->btnLeft->setChecked(tail == "left");
    ui_->btnRight->setChecked(tail == "right");
    ui_->btnTwo->setChecked(tail == "two");

    ui_->nEdit->setText(QString::fromStdString(sigmos::payloadValue(fields, "n")));
    ui_->meanEdit->setText(QString::fromStdString(sigmos::payloadValue(fields, "mean")));
    ui_->spreadEdit->setText(QString::fromStdString(sigmos::payloadValue(fields, "spread")));
    ui_->nullEdit->setText(QString::fromStdString(sigmos::payloadValue(fields, "mu0")));
    ui_->confidenceEdit->setText(QString::fromStdString(sigmos::payloadValue(fields, "conf", "95")));
    ui_->alphaEdit->setText(QString::fromStdString(sigmos::payloadValue(fields, "alpha", "0.05")));

    runCalculation();
    return true;
}

// ------------------------------------------------------------------------- export --------

QString HypothesisPage::exportDocument() {
    if (!lastValid_) {
        return QString();
    }
    TestSettings settings;
    collectSettings(settings);
    return QString::fromStdString(markdownReport(settings, lastResult_, sstr(datasetLabel_)));
}

void HypothesisPage::exportMarkdown() {
    const QString document = exportDocument();
    if (document.isEmpty()) {
        emit noticeRequested(QStringLiteral("Run a valid test before exporting."));
        return;
    }
    const QString path = askSavePath(this, QStringLiteral("Export report"),
                                     QStringLiteral("Markdown (*.md);;All files (*)"),
                                     QStringLiteral("sigmos-hypothesis.md"));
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
    emit noticeRequested(QStringLiteral("Report exported to %1").arg(QFileInfo(path).fileName()));
}

void HypothesisPage::exportCsv() {
    if (!lastValid_) {
        emit noticeRequested(QStringLiteral("Run a valid test before exporting."));
        return;
    }
    const QString path = askSavePath(this, QStringLiteral("Export result row"),
                                     QStringLiteral("CSV (*.csv);;All files (*)"),
                                     QStringLiteral("sigmos-result.csv"));
    if (path.isEmpty()) {
        return;
    }
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        emit noticeRequested(QStringLiteral("Could not write %1").arg(path));
        return;
    }
    QTextStream stream(&file);
    stream << QString::fromStdString(csvReport(lastResult_));
    file.close();
    emit noticeRequested(QStringLiteral("Result row exported to %1").arg(QFileInfo(path).fileName()));
}

} // namespace sigmos::ui
