#include "WorkbenchPage.h"

#include "Components.h"
#include "DistributionChart.h"
#include "Format.h"
#include "Report.h"
#include "Theme.h"

#include <QButtonGroup>
#include <QComboBox>
#include <QCoreApplication>
#include <QDir>
#include <QDoubleValidator>
#include <QFile>
#include <QFileDialog>
#include <QFileInfo>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QIntValidator>
#include <QLabel>
#include <QLineEdit>
#include <QLocale>
#include <QPushButton>
#include <QSignalBlocker>
#include <QSizePolicy>
#include <QStackedWidget>
#include <QStandardPaths>
#include <QStringList>
#include <QVBoxLayout>
#include <QValidator>

#include <algorithm>
#include <cmath>
#include <utility>

#ifndef MATH105_SOURCE_DIR
#define MATH105_SOURCE_DIR "."
#endif

namespace math105::ui {
namespace {

QString number(double value, int decimals) {
    return QString::fromStdString(Format::fixed(value, decimals));
}

QString signedNumber(double value, int decimals) {
    return QString::fromStdString(Format::signedFixed(value, decimals));
}

QString pText(double value) {
    return QString::fromStdString(Format::pValue(value));
}

QWidget* makeSectionHeader(const QString& title, const QString& tag, QWidget* parent,
                           QLabel** tagOut = nullptr) {
    auto* row = new QWidget(parent);
    auto* layout = new QHBoxLayout(row);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(8);
    layout->addWidget(makeLabel(title, QStringLiteral("panelTitle"), row));
    layout->addStretch();
    auto* chip = makeChip(tag, row);
    layout->addWidget(chip);
    if (tagOut != nullptr) {
        *tagOut = chip;
    }
    return row;
}

QDoubleValidator* makeNumberValidator(QWidget* parent) {
    auto* validator = new QDoubleValidator(parent);
    validator->setLocale(QLocale::c());
    validator->setNotation(QDoubleValidator::StandardNotation);
    validator->setRange(-1.0e12, 1.0e12, 6);
    return validator;
}

QWidget* makeFieldBlock(const QString& caption, QLineEdit*& edit, const QString& value,
                        QWidget* parent, QValidator* validator, QLabel** captionOut = nullptr) {
    auto* block = new QWidget(parent);
    auto* layout = new QVBoxLayout(block);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(4);

    auto* label = makeLabel(caption, QStringLiteral("fieldLabel"), block);
    edit = new QLineEdit(value, block);
    edit->setObjectName(QStringLiteral("fieldInput"));
    edit->setAlignment(Qt::AlignRight);
    edit->setMinimumHeight(30);
    edit->setClearButtonEnabled(false);
    if (validator != nullptr) {
        validator->setParent(edit);
        edit->setValidator(validator);
    }

    layout->addWidget(label);
    layout->addWidget(edit);
    if (captionOut != nullptr) {
        *captionOut = label;
    }
    return block;
}

QLabel* addMetricRow(QGridLayout* grid, int row, const QString& caption, QWidget* parent,
                     QLabel** keyOut = nullptr, const QString& initial = QStringLiteral("\u2014")) {
    auto* key = makeLabel(caption, QStringLiteral("metricLabel"), parent);
    auto* value = new QLabel(initial, parent);
    value->setObjectName(QStringLiteral("metricValue"));
    value->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    value->setTextInteractionFlags(Qt::TextSelectableByMouse);
    grid->addWidget(key, row, 0);
    grid->addWidget(value, row, 1);
    if (keyOut != nullptr) {
        *keyOut = key;
    }
    return value;
}

QLabel* addLcdRow(QVBoxLayout* layout, const QString& caption, QWidget* parent) {
    auto* row = new QWidget(parent);
    auto* rowLayout = new QHBoxLayout(row);
    rowLayout->setContentsMargins(0, 2, 0, 2);
    rowLayout->setSpacing(8);

    rowLayout->addWidget(makeLabel(caption, QStringLiteral("lcdKey"), row));
    rowLayout->addStretch();
    auto* value = new QLabel(QStringLiteral("\u2014"), row);
    value->setObjectName(QStringLiteral("lcdValue"));
    value->setAlignment(Qt::AlignRight | Qt::AlignVCenter);
    value->setTextInteractionFlags(Qt::TextSelectableByMouse);
    rowLayout->addWidget(value);

    layout->addWidget(row);
    return value;
}

} // namespace

WorkbenchPage::WorkbenchPage(QWidget* parent) : QWidget(parent) {
    setObjectName(QStringLiteral("workbench"));
    buildUi();
    connectSignals();
}

void WorkbenchPage::buildUi() {
    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    root->addWidget(buildToolbar());

    auto* body = new QWidget(this);
    auto* layout = new QHBoxLayout(body);
    layout->setContentsMargins(16, 12, 16, 12);
    layout->setSpacing(12);
    layout->addWidget(buildSourcePanel(), 0);
    layout->addWidget(buildChartColumn(), 1);
    layout->addWidget(buildReadoutPanel(), 0);
    root->addWidget(body, 1);
}

// ----------------------------------------------------------------------------- toolbar

QWidget* WorkbenchPage::buildToolbar() {
    auto* bar = new QFrame(this);
    bar->setObjectName(QStringLiteral("analysisToolbar"));
    bar->setFixedHeight(78);

    auto* layout = new QHBoxLayout(bar);
    layout->setContentsMargins(16, 0, 16, 0);
    layout->setSpacing(12);

    auto* titleBlock = new QWidget(bar);
    auto* titleLayout = new QVBoxLayout(titleBlock);
    titleLayout->setContentsMargins(0, 0, 0, 0);
    titleLayout->setSpacing(2);
    titleLayout->addWidget(makeLabel(tr("ONE-SAMPLE HYPOTHESIS TEST"),
                                     QStringLiteral("toolbarTitle"), titleBlock));
    toolbarSubtitle_ = makeLabel(tr("t-test \u00b7 sample s"), QStringLiteral("toolbarSubtitle"),
                                 titleBlock);
    titleLayout->addWidget(toolbarSubtitle_);
    layout->addWidget(titleBlock);

    layout->addSpacing(4);
    datasetChip_ = makeChip(QStringLiteral("MANUAL INPUT"), bar);
    datasetChip_->setObjectName(QStringLiteral("datasetChip"));
    layout->addWidget(datasetChip_);
    layout->addStretch();

    statusBadge_ = new QLabel(tr("READY"), bar);
    statusBadge_->setObjectName(QStringLiteral("statusBadge"));
    statusBadge_->setProperty("state", QStringLiteral("ready"));
    statusBadge_->setAlignment(Qt::AlignCenter);
    statusBadge_->setMinimumHeight(24);
    layout->addWidget(statusBadge_);

    auto* runButton = new QPushButton(tr("RUN TEST"), bar);
    runButton->setObjectName(QStringLiteral("primaryButton"));
    runButton->setCursor(Qt::PointingHandCursor);
    runButton->setMinimumHeight(34);
    runButton->setMinimumWidth(112);
    layout->addWidget(runButton);

    auto* resetButton = new QPushButton(tr("RESET"), bar);
    resetButton->setObjectName(QStringLiteral("ghostButton"));
    resetButton->setCursor(Qt::PointingHandCursor);
    resetButton->setMinimumHeight(34);
    resetButton->setFixedWidth(76);
    layout->addWidget(resetButton);

    connect(runButton, &QPushButton::clicked, this, [this] { runCalculation(); });
    connect(resetButton, &QPushButton::clicked, this, [this] { resetInputs(); });

    return bar;
}

void WorkbenchPage::focusManualSummary() {
    if (sourceStack_ == nullptr) {
        return;
    }
    sourceStack_->setCurrentIndex(0);
    manualButton_->setChecked(true);
    csvButton_->setChecked(false);
    nEdit_->setFocus();
    nEdit_->selectAll();
    showNotice(tr("Manual summary \u00b7 edit n, x\u0304, s and \u03bc\u2080"));
}

void WorkbenchPage::focusCsvSummary() {
    if (sourceStack_ == nullptr) {
        return;
    }
    sourceStack_->setCurrentIndex(1);
    csvButton_->setChecked(true);
    manualButton_->setChecked(false);
    showNotice(tr("CSV summaries feed n, x\u0304 and s automatically"));
}

void WorkbenchPage::runCalculation() {
    if (!ready_) {
        return;
    }
    recalculate();
    showNotice(tr("Test recalculated \u00b7 %1").arg(QString::fromStdString(datasetLabel_)));
}

// ----------------------------------------------------------------------------- source panel

QWidget* WorkbenchPage::buildSourcePanel() {
    auto* panel = makeCard(this);
    panel->setObjectName(QStringLiteral("sourcePanel"));
    panel->setFixedWidth(244);
    panel->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);

    auto* layout = new QVBoxLayout(panel);
    layout->setContentsMargins(14, 14, 14, 14);
    layout->setSpacing(12);

    layout->addWidget(makeSectionHeader(tr("DATA SOURCE"), tr("LAB 04"), panel));

    auto* modeRow = new QWidget(panel);
    auto* modeLayout = new QHBoxLayout(modeRow);
    modeLayout->setContentsMargins(0, 0, 0, 0);
    modeLayout->setSpacing(0);
    manualButton_ = new QPushButton(tr("MANUAL"), modeRow);
    csvButton_ = new QPushButton(tr("CSV"), modeRow);
    for (auto* button : {manualButton_, csvButton_}) {
        button->setCheckable(true);
        button->setObjectName(QStringLiteral("segmentButton"));
        button->setProperty("segment", true);
        button->setCursor(Qt::PointingHandCursor);
        button->setMinimumHeight(30);
        modeLayout->addWidget(button);
    }
    manualButton_->setChecked(true);
    auto* modeGroup = new QButtonGroup(this);
    modeGroup->setExclusive(true);
    modeGroup->addButton(manualButton_, 0);
    modeGroup->addButton(csvButton_, 1);
    layout->addWidget(modeRow);

    sourceStack_ = new QStackedWidget(panel);
    sourceStack_->addWidget(buildManualPage());
    sourceStack_->addWidget(buildCsvPage());
    layout->addWidget(sourceStack_);

    errorBanner_ = new QLabel(panel);
    errorBanner_->setObjectName(QStringLiteral("errorBanner"));
    errorBanner_->setWordWrap(true);
    errorBanner_->setVisible(false);
    layout->addWidget(errorBanner_);

    layout->addStretch();
    layout->addWidget(makeDivider(panel));

    formulaText_ = makeLabel(QString(), QStringLiteral("formulaText"), panel);
    formulaText_->setWordWrap(true);
    formulaText_->setTextInteractionFlags(Qt::TextSelectableByMouse);
    layout->addWidget(formulaText_);

    connect(manualButton_, &QPushButton::clicked, this, [this] {
        sourceStack_->setCurrentIndex(0);
        errorBanner_->setVisible(false);
    });
    connect(csvButton_, &QPushButton::clicked, this, [this] {
        sourceStack_->setCurrentIndex(1);
        errorBanner_->setVisible(false);
    });

    return panel;
}

QWidget* WorkbenchPage::buildManualPage() {
    auto* page = new QWidget(this);
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(10);

    auto* gridWidget = new QWidget(page);
    auto* grid = new QGridLayout(gridWidget);
    grid->setContentsMargins(0, 0, 0, 0);
    grid->setHorizontalSpacing(8);
    grid->setVerticalSpacing(8);

    grid->addWidget(makeFieldBlock(tr("SAMPLE n"), nEdit_, QStringLiteral("36"), gridWidget,
                                   new QIntValidator(0, 1000000000, gridWidget)),
                    0, 0);
    grid->addWidget(makeFieldBlock(tr("MEAN x\u0304"), meanEdit_, QStringLiteral("82.42"),
                                   gridWidget, makeNumberValidator(gridWidget)),
                    0, 1);
    grid->addWidget(makeFieldBlock(tr("SAMPLE s"), spreadEdit_, QStringLiteral("9.65"), gridWidget,
                                   makeNumberValidator(gridWidget), &spreadFieldLabel_),
                    1, 0);
    grid->addWidget(makeFieldBlock(tr("NULL \u03bc\u2080"), nullEdit_, QStringLiteral("78"),
                                   gridWidget, makeNumberValidator(gridWidget)),
                    1, 1);
    grid->addWidget(makeFieldBlock(tr("CONFIDENCE %"), confidenceEdit_, QStringLiteral("95"),
                                   gridWidget, makeNumberValidator(gridWidget)),
                    2, 0);
    grid->addWidget(makeFieldBlock(tr("SIGNIFICANCE \u03b1"), alphaEdit_, QStringLiteral("0.05"),
                                   gridWidget, makeNumberValidator(gridWidget)),
                    2, 1);
    layout->addWidget(gridWidget);

    auto* kindBlock = new QWidget(page);
    auto* kindLayout = new QVBoxLayout(kindBlock);
    kindLayout->setContentsMargins(0, 0, 0, 0);
    kindLayout->setSpacing(4);
    kindLayout->addWidget(makeLabel(tr("TEST MODEL"), QStringLiteral("fieldLabel"), kindBlock));
    kindCombo_ = new QComboBox(kindBlock);
    kindCombo_->setObjectName(QStringLiteral("fieldInput"));
    kindCombo_->addItem(tr("Z-test \u00b7 known \u03c3"));
    kindCombo_->addItem(tr("t-test \u00b7 sample s"));
    kindCombo_->setCurrentIndex(1);
    kindCombo_->setMinimumHeight(30);
    kindCombo_->setCursor(Qt::PointingHandCursor);
    kindLayout->addWidget(kindCombo_);
    layout->addWidget(kindBlock);

    auto* tailBlock = new QWidget(page);
    auto* tailLayout = new QVBoxLayout(tailBlock);
    tailLayout->setContentsMargins(0, 0, 0, 0);
    tailLayout->setSpacing(4);
    tailLayout->addWidget(
        makeLabel(tr("ALTERNATIVE HYPOTHESIS"), QStringLiteral("fieldLabel"), tailBlock));
    auto* tailRow = new QWidget(tailBlock);
    auto* tailRowLayout = new QHBoxLayout(tailRow);
    tailRowLayout->setContentsMargins(0, 0, 0, 0);
    tailRowLayout->setSpacing(6);
    auto* tailGroup = new QButtonGroup(this);
    tailGroup->setExclusive(true);
    const QStringList tailNames{tr("2-TAIL"), tr("LEFT"), tr("RIGHT")};
    for (int index = 0; index < 3; ++index) {
        auto* button = new QPushButton(tailNames.at(index), tailRow);
        button->setObjectName(QStringLiteral("tailButton"));
        button->setCheckable(true);
        button->setCursor(Qt::PointingHandCursor);
        button->setMinimumHeight(30);
        tailGroup->addButton(button, index);
        tailButtons_[static_cast<std::size_t>(index)] = button;
        tailRowLayout->addWidget(button);
        if (index == 0) {
            button->setChecked(true);
        }
    }
    tailLayout->addWidget(tailRow);
    layout->addWidget(tailBlock);

    auto* hint = makeLabel(tr("Every edit recalculates the test immediately."),
                           QStringLiteral("hintText"), page);
    hint->setWordWrap(true);
    layout->addWidget(hint);
    layout->addStretch();

    return page;
}

QWidget* WorkbenchPage::buildCsvPage() {
    auto* page = new QWidget(this);
    auto* layout = new QVBoxLayout(page);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(9);

    auto* importButton = new QPushButton(tr("IMPORT CSV\u2026"), page);
    importButton->setObjectName(QStringLiteral("secondaryButton"));
    importButton->setCursor(Qt::PointingHandCursor);
    importButton->setMinimumHeight(34);
    layout->addWidget(importButton);

    auto* sampleButton = new QPushButton(tr("LOAD lab04_scores.csv"), page);
    sampleButton->setObjectName(QStringLiteral("ghostButton"));
    sampleButton->setCursor(Qt::PointingHandCursor);
    sampleButton->setMinimumHeight(30);
    layout->addWidget(sampleButton);

    datasetName_ = makeLabel(tr("No dataset loaded"), QStringLiteral("fileName"), page);
    datasetName_->setWordWrap(true);
    layout->addWidget(datasetName_);

    auto* columnBlock = new QWidget(page);
    auto* columnLayout = new QVBoxLayout(columnBlock);
    columnLayout->setContentsMargins(0, 0, 0, 0);
    columnLayout->setSpacing(4);
    columnLayout->addWidget(makeLabel(tr("SCORE COLUMN"), QStringLiteral("fieldLabel"), columnBlock));
    columnCombo_ = new QComboBox(columnBlock);
    columnCombo_->setObjectName(QStringLiteral("fieldInput"));
    columnCombo_->setMinimumHeight(30);
    columnCombo_->addItem(tr("\u2014"));
    columnCombo_->setEnabled(false);
    columnLayout->addWidget(columnCombo_);
    layout->addWidget(columnBlock);

    auto* inset = makeInsetPanel(page);
    auto* grid = new QGridLayout(inset);
    grid->setContentsMargins(12, 10, 12, 10);
    grid->setHorizontalSpacing(10);
    grid->setVerticalSpacing(6);
    grid->setColumnStretch(1, 1);
    csvN_ = addMetricRow(grid, 0, tr("OBSERVATIONS n"), inset);
    csvMean_ = addMetricRow(grid, 1, tr("MEAN x\u0304"), inset);
    csvSd_ = addMetricRow(grid, 2, tr("SAMPLE s"), inset);
    csvMin_ = addMetricRow(grid, 3, tr("MINIMUM"), inset);
    csvMax_ = addMetricRow(grid, 4, tr("MAXIMUM"), inset);
    layout->addWidget(inset);

    auto* hint = makeLabel(tr("Numeric cells are summarised with s (n \u2212 1). "
                              "Missing or text cells are skipped."),
                           QStringLiteral("hintText"), page);
    hint->setWordWrap(true);
    layout->addWidget(hint);
    layout->addStretch();

    connect(importButton, &QPushButton::clicked, this, [this] { importCsv(); });
    connect(sampleButton, &QPushButton::clicked, this, [this] { loadSampleDataset(); });

    return page;
}

// ----------------------------------------------------------------------------- centre column

QWidget* WorkbenchPage::buildChartColumn() {
    auto* column = new QWidget(this);
    column->setMinimumWidth(454);
    auto* layout = new QVBoxLayout(column);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(12);

    auto* chartCard = makeCard(column);
    auto* chartLayout = new QVBoxLayout(chartCard);
    chartLayout->setContentsMargins(18, 16, 18, 14);
    chartLayout->setSpacing(8);

    auto* headerRow = new QWidget(chartCard);
    auto* headerLayout = new QHBoxLayout(headerRow);
    headerLayout->setContentsMargins(0, 0, 0, 0);
    headerLayout->setSpacing(8);
    headerLayout->addWidget(makeLabel(tr("SAMPLING DISTRIBUTION"), QStringLiteral("panelTitle"),
                                      headerRow));
    headerLayout->addStretch();
    distributionTag_ = makeChip(tr("t \u00b7 df 35"), headerRow);
    headerLayout->addWidget(distributionTag_);
    chartLayout->addWidget(headerRow);

    chartSubtitle_ = makeLabel(QString(), QStringLiteral("chartSubtitle"), chartCard);
    chartLayout->addWidget(chartSubtitle_);

    chart_ = new DistributionChart(chartCard);
    chart_->setPlot(plot_);
    chartLayout->addWidget(chart_, 1);

    auto* legend = new QWidget(chartCard);
    auto* legendLayout = new QHBoxLayout(legend);
    legendLayout->setContentsMargins(0, 0, 0, 0);
    legendLayout->setSpacing(6);
    const auto addLegend = [&legend, &legendLayout](const QString& color, const QString& text) {
        legendLayout->addWidget(makeLegendSwatch(color, legend));
        legendLayout->addWidget(makeLabel(text, QStringLiteral("legendText"), legend));
        legendLayout->addSpacing(8);
    };
    addLegend(QStringLiteral("#458588"), tr("p-VALUE AREA"));
    addLegend(QStringLiteral("#cc241d"), tr("REJECTION REGION"));
    addLegend(QStringLiteral("#d79921"), tr("CRITICAL BOUND"));
    addLegend(QStringLiteral("#fabd2f"), tr("OBSERVED STATISTIC"));
    legendLayout->addStretch();
    chartLayout->addWidget(legend);

    layout->addWidget(chartCard, 1);

    auto* cards = new QWidget(column);
    auto* cardsLayout = new QHBoxLayout(cards);
    cardsLayout->setContentsMargins(0, 0, 0, 0);
    cardsLayout->setSpacing(12);
    cardsLayout->addWidget(buildSummaryCard(), 1);
    cardsLayout->addWidget(buildInterpretationCard(), 1);
    layout->addWidget(cards, 0);

    return column;
}

QWidget* WorkbenchPage::buildSummaryCard() {
    auto* card = makeCard(this);
    auto* layout = new QVBoxLayout(card);
    layout->setContentsMargins(14, 12, 14, 12);
    layout->setSpacing(7);

    layout->addWidget(makeSectionHeader(tr("SAMPLE SUMMARY"), tr("x\u0304 \u00b1 t \u00b7 SE"), card));

    auto* gridWidget = new QWidget(card);
    auto* grid = new QGridLayout(gridWidget);
    grid->setContentsMargins(0, 0, 0, 0);
    grid->setHorizontalSpacing(12);
    grid->setVerticalSpacing(5);
    grid->setColumnStretch(1, 1);

    summaryN_ = addMetricRow(grid, 0, tr("OBSERVATIONS n"), gridWidget);
    summaryMean_ = addMetricRow(grid, 1, tr("SAMPLE MEAN x\u0304"), gridWidget);
    summarySpread_ = addMetricRow(grid, 2, tr("SAMPLE s"), gridWidget, &summarySpreadCaption_);
    summaryNull_ = addMetricRow(grid, 3, tr("NULL MEAN \u03bc\u2080"), gridWidget);
    summarySe_ = addMetricRow(grid, 4, tr("STANDARD ERROR SE"), gridWidget);
    summaryCi_ = addMetricRow(grid, 5, tr("CONFIDENCE INTERVAL"), gridWidget);

    layout->addWidget(gridWidget);
    return card;
}

QWidget* WorkbenchPage::buildInterpretationCard() {
    auto* card = makeCard(this);
    auto* layout = new QVBoxLayout(card);
    layout->setContentsMargins(14, 12, 14, 12);
    layout->setSpacing(7);

    layout->addWidget(makeSectionHeader(tr("MODEL INTERPRETATION"), tr("H\u2080 : \u03bc = \u03bc\u2080"),
                                        card));

    decisionBadge_ = new QLabel(tr("AWAITING INPUT"), card);
    decisionBadge_->setObjectName(QStringLiteral("decisionBadge"));
    decisionBadge_->setProperty("decision", QStringLiteral("idle"));
    layout->addWidget(decisionBadge_);

    effectLabel_ = makeLabel(tr("d = \u2014"), QStringLiteral("effectLabel"), card);
    layout->addWidget(effectLabel_);

    interpretationText_ = makeLabel(
        tr("Enter a sample summary or import a CSV to calculate the model."),
        QStringLiteral("interpretationText"), card);
    interpretationText_->setWordWrap(true);
    interpretationText_->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    interpretationText_->setTextInteractionFlags(Qt::TextSelectableByMouse);
    layout->addWidget(interpretationText_, 1);

    return card;
}

// ----------------------------------------------------------------------------- LCD readout

QWidget* WorkbenchPage::buildReadoutPanel() {
    auto* panel = makeCard(this);
    panel->setObjectName(QStringLiteral("lcdPanel"));
    panel->setFixedWidth(308);
    panel->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);

    auto* layout = new QVBoxLayout(panel);
    layout->setContentsMargins(14, 14, 14, 12);
    layout->setSpacing(5);

    auto* headerRow = new QWidget(panel);
    auto* headerLayout = new QHBoxLayout(headerRow);
    headerLayout->setContentsMargins(0, 0, 0, 0);
    headerLayout->setSpacing(8);
    headerLayout->addWidget(makeLabel(tr("CALCULATION READOUT"), QStringLiteral("lcdTitle"),
                                      headerRow));
    headerLayout->addStretch();
    headerLayout->addWidget(makeChip(tr("LCD-04"), headerRow));
    layout->addWidget(headerRow);

    layout->addWidget(makeLabel(tr("ONE-SAMPLE TEST \u00b7 LIVE"), QStringLiteral("lcdCaption"),
                                panel));
    layout->addWidget(makeDivider(panel));
    layout->addSpacing(2);

    layout->addWidget(makeLabel(tr("p-VALUE"), QStringLiteral("lcdCaption"), panel));
    pValueBig_ = new QLabel(QStringLiteral("\u2014"), panel);
    pValueBig_->setObjectName(QStringLiteral("lcdHero"));
    pValueBig_->setTextInteractionFlags(Qt::TextSelectableByMouse);
    layout->addWidget(pValueBig_);
    pValueCaption_ = makeLabel(tr("WAITING FOR VALID INPUT"), QStringLiteral("lcdCaption"), panel);
    layout->addWidget(pValueCaption_);

    layout->addWidget(makeDivider(panel));

    nValue_ = addLcdRow(layout, tr("SAMPLE n"), panel);
    testValue_ = addLcdRow(layout, tr("TEST"), panel);
    statisticValue_ = addLcdRow(layout, tr("STATISTIC"), panel);
    dfValue_ = addLcdRow(layout, tr("DEGREES OF FREEDOM"), panel);
    seValue_ = addLcdRow(layout, tr("STANDARD ERROR"), panel);
    criticalValue_ = addLcdRow(layout, tr("CRITICAL VALUE"), panel);

    layout->addWidget(makeDivider(panel));

    ciLowValue_ = addLcdRow(layout, tr("CI LOWER"), panel);
    ciHighValue_ = addLcdRow(layout, tr("CI UPPER"), panel);
    marginValue_ = addLcdRow(layout, tr("MARGIN OF ERROR"), panel);
    differenceValue_ = addLcdRow(layout, tr("DIFFERENCE x\u0304 \u2212 \u03bc\u2080"), panel);
    effectValue_ = addLcdRow(layout, tr("EFFECT SIZE d"), panel);

    layout->addStretch();
    layout->addWidget(makeDivider(panel));

    decisionOutcome_ = new QLabel(tr("AWAITING INPUT"), panel);
    decisionOutcome_->setObjectName(QStringLiteral("lcdDecision"));
    decisionOutcome_->setProperty("decision", QStringLiteral("idle"));
    decisionOutcome_->setAlignment(Qt::AlignCenter);
    decisionOutcome_->setMinimumHeight(34);
    layout->addWidget(decisionOutcome_);

    auto* exportRow = new QWidget(panel);
    auto* exportLayout = new QHBoxLayout(exportRow);
    exportLayout->setContentsMargins(0, 2, 0, 0);
    exportLayout->setSpacing(8);
    exportMarkdownButton_ = new QPushButton(tr("EXPORT .MD"), exportRow);
    exportCsvButton_ = new QPushButton(tr("EXPORT .CSV"), exportRow);
    for (auto* button : {exportMarkdownButton_, exportCsvButton_}) {
        button->setObjectName(QStringLiteral("secondaryButton"));
        button->setCursor(Qt::PointingHandCursor);
        button->setMinimumHeight(30);
        button->setEnabled(false);
        exportLayout->addWidget(button);
    }
    layout->addWidget(exportRow);

    connect(exportMarkdownButton_, &QPushButton::clicked, this, [this] { exportMarkdown(); });
    connect(exportCsvButton_, &QPushButton::clicked, this, [this] { exportCsv(); });

    return panel;
}

// ----------------------------------------------------------------------------- wiring

void WorkbenchPage::connectSignals() {
    connect(kindCombo_, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int) {
        if (!ready_ || syncing_) {
            return;
        }
        updateSpreadLabels();
        recalculate();
    });

    for (auto* button : tailButtons_) {
        connect(button, &QPushButton::clicked, this, [this] {
            if (ready_ && !syncing_) {
                recalculate();
            }
        });
    }

    for (QLineEdit* edit : {nEdit_, meanEdit_, spreadEdit_, nullEdit_, confidenceEdit_, alphaEdit_}) {
        connect(edit, &QLineEdit::textChanged, this, [this](const QString&) {
            if (ready_ && !syncing_) {
                recalculate();
            }
        });
        connect(edit, &QLineEdit::returnPressed, this, [this] {
            if (ready_) {
                recalculate();
            }
        });
    }

    connect(columnCombo_, QOverload<int>::of(&QComboBox::currentIndexChanged), this, [this](int) {
        if (ready_ && !syncing_) {
            applyCsvColumn();
        }
    });
}

void WorkbenchPage::initialize() {
    ready_ = true;
    updateSpreadLabels();
    updateCsvSummary();
    recalculate();
    emit datasetChanged(QString::fromStdString(datasetLabel_));
}

// ----------------------------------------------------------------------------- calculation

bool WorkbenchPage::collectSettings() {
    parseIssues_.clear();
    clearFieldErrors();

    settings_.kind = kindCombo_->currentIndex() == 0 ? TestKind::ZTest : TestKind::TTest;
    if (tailButtons_[0]->isChecked()) {
        settings_.tail = Tail::TwoTailed;
    } else if (tailButtons_[1]->isChecked()) {
        settings_.tail = Tail::LeftTailed;
    } else {
        settings_.tail = Tail::RightTailed;
    }

    bool ok = true;
    const auto read = [this, &ok](QLineEdit* edit, double& target, const QString& caption,
                                  const QString& field) {
        QString text = edit->text().trimmed();
        text.replace(QLatin1Char(','), QLatin1Char('.'));
        bool parsed = false;
        const double value = text.toDouble(&parsed);
        if (!parsed || !std::isfinite(value)) {
            markField(edit, true);
            parseIssues_.push_back(
                {field.toStdString(), caption.toStdString() + " must be a number."});
            ok = false;
            return;
        }
        target = value;
    };

    read(nEdit_, settings_.n, tr("Sample size n"), QStringLiteral("n"));
    read(meanEdit_, settings_.mean, tr("Sample mean x\u0304"), QStringLiteral("mean"));
    read(spreadEdit_, settings_.spread,
         settings_.kind == TestKind::ZTest ? tr("Known \u03c3") : tr("Sample s"),
         QStringLiteral("spread"));
    read(nullEdit_, settings_.nullMean, tr("Null mean \u03bc\u2080"), QStringLiteral("nullMean"));
    double confidence = settings_.confidence * 100.0;
    read(confidenceEdit_, confidence, tr("Confidence level"), QStringLiteral("confidence"));
    settings_.confidence = confidence > 1.0 ? confidence / 100.0 : confidence;
    read(alphaEdit_, settings_.alpha, tr("Significance \u03b1"), QStringLiteral("alpha"));
    return ok;
}

void WorkbenchPage::recalculate() {
    if (!ready_ || syncing_) {
        return;
    }

    const bool parsed = collectSettings();
    std::vector<ValidationIssue> issues = parseIssues_;
    const std::vector<ValidationIssue> validation = validate(settings_);
    issues.insert(issues.end(), validation.begin(), validation.end());

    if (!parsed || !issues.empty()) {
        presentIssues(issues);
        return;
    }

    result_ = runTest(settings_);
    if (!result_.ok) {
        presentIssues(result_.issues);
        return;
    }

    plot_ = buildCurvePlot(result_);
    chart_->setPlot(plot_);
    chart_->setEmptyMessage(tr("AWAITING INPUT"));
    errorBanner_->setVisible(false);

    updateSpreadLabels();
    updateSummary();
    updateInterpretation();
    updateReadout();

    const double alpha = result_.alpha;
    const QString tail = QString::fromLatin1(tailName(result_.tail)).toUpper();
    chartSubtitle_->setText(QStringLiteral("H\u2080: \u03bc = %1  \u00b7  \u03b1 = %2  \u00b7  %3")
                                .arg(number(result_.nullMean, 4), number(alpha, 4), tail));
    distributionTag_->setText(
        result_.kind == TestKind::ZTest
            ? QStringLiteral("Z \u00b7 NORMAL")
            : QStringLiteral("t \u00b7 df %1").arg(number(result_.df, 0)));

    if (toolbarSubtitle_ != nullptr) {
        toolbarSubtitle_->setText(
            QStringLiteral("%1 \u00b7 n %2 \u00b7 x\u0304 %3 \u00b7 %4 %5 \u00b7 \u03bc\u2080 %6")
                .arg(QString::fromLatin1(testKindLabel(result_.kind)),
                     QString::fromStdString(Format::integer(result_.n)),
                     number(result_.mean, 4),
                     result_.kind == TestKind::ZTest ? QStringLiteral("\u03c3")
                                                     : QStringLiteral("s"),
                     number(result_.spread, 4),
                     number(result_.nullMean, 4)));
    }
    if (datasetChip_ != nullptr) {
        datasetChip_->setText(QString::fromStdString(datasetLabel_).toUpper());
    }

    setStatus(datasetLabel_ == "manual input" ? tr("CALCULATED") : tr("CALCULATED \u00b7 CSV"),
              QStringLiteral("calc"));
}

void WorkbenchPage::presentIssues(const std::vector<ValidationIssue>& issues) {
    std::vector<ValidationIssue> list = issues;
    if (list.empty()) {
        list.push_back({"input", "The input is incomplete."});
    }

    QString text = tr("INPUT ERROR \u00b7 %1").arg(QString::fromStdString(list.front().message));
    if (list.size() > 1) {
        text += tr("  (+%1 more)").arg(static_cast<int>(list.size() - 1));
    }
    errorBanner_->setText(text);
    errorBanner_->setVisible(true);

    result_ = TestResult{};
    plot_ = CurvePlot{};
    chart_->setPlot(plot_);
    chart_->setEmptyMessage(tr("INPUT ERROR"));
    chartSubtitle_->setText(tr("H\u2080 undefined \u00b7 correct the highlighted fields"));
    distributionTag_->setText(tr("NO MODEL"));

    updateSummary();
    updateInterpretation();
    updateReadout();
    setStatus(tr("INPUT ERROR"), QStringLiteral("error"));
}

void WorkbenchPage::resetInputs() {
    syncing_ = true;
    settings_ = TestSettings{};
    csvSummary_ = SampleSummary{};
    datasetLabel_ = "manual input";

    nEdit_->setText(QStringLiteral("36"));
    meanEdit_->setText(QStringLiteral("82.42"));
    spreadEdit_->setText(QStringLiteral("9.65"));
    nullEdit_->setText(QStringLiteral("78"));
    confidenceEdit_->setText(QStringLiteral("95"));
    alphaEdit_->setText(QStringLiteral("0.05"));
    kindCombo_->setCurrentIndex(1);
    tailButtons_[0]->setChecked(true);
    sourceStack_->setCurrentIndex(0);
    manualButton_->setChecked(true);
    csvButton_->setChecked(false);
    datasetName_->setText(tr("No dataset loaded"));
    columnCombo_->setEnabled(false);
    errorBanner_->setVisible(false);
    updateCsvSummary();

    syncing_ = false;
    emit datasetChanged(QString::fromStdString(datasetLabel_));
    updateSpreadLabels();
    recalculate();
}

void WorkbenchPage::updateSpreadLabels() {
    const bool zTest = settings_.kind == TestKind::ZTest;
    if (spreadFieldLabel_ != nullptr) {
        spreadFieldLabel_->setText(zTest ? tr("KNOWN \u03c3") : tr("SAMPLE s"));
    }
    if (summarySpreadCaption_ != nullptr) {
        summarySpreadCaption_->setText(zTest ? tr("KNOWN \u03c3") : tr("SAMPLE s"));
    }
    if (formulaText_ != nullptr) {
        formulaText_->setText(
            zTest ? tr("SE = \u03c3 / \u221an\n"
                       "z = (x\u0304 \u2212 \u03bc\u2080) / SE\n"
                       "CI = x\u0304 \u00b1 z(1 \u2212 \u03b1/2) \u00b7 SE")
                  : tr("SE = s / \u221an\n"
                       "t = (x\u0304 \u2212 \u03bc\u2080) / SE\n"
                       "CI = x\u0304 \u00b1 t(1 \u2212 \u03b1/2, n\u22121) \u00b7 SE"));
    }
}

// ----------------------------------------------------------------------------- CSV

QString WorkbenchPage::sampleDatasetPath() const {
    const QString source =
        QStringLiteral(MATH105_SOURCE_DIR) + QStringLiteral("/data/lab04_scores.csv");
    if (QFileInfo::exists(source)) {
        return source;
    }
    return QCoreApplication::applicationDirPath() + QStringLiteral("/data/lab04_scores.csv");
}

void WorkbenchPage::importCsv() {
    QString start = QFileInfo(sampleDatasetPath()).absolutePath();
    if (start.isEmpty()) {
        start = QDir::homePath();
    }
    const QString path =
        QFileDialog::getOpenFileName(this, tr("Import score CSV"), start,
                                     tr("CSV files (*.csv *.txt);;All files (*)"));
    if (!path.isEmpty()) {
        loadCsvFile(path);
    }
}

void WorkbenchPage::loadSampleDataset() {
    const QString path = sampleDatasetPath();
    if (!QFileInfo::exists(path)) {
        errorBanner_->setText(tr("CSV ERROR \u00b7 sample dataset not found at %1").arg(path));
        errorBanner_->setVisible(true);
        setStatus(tr("INPUT ERROR"), QStringLiteral("error"));
        return;
    }
    loadCsvFile(path);
}

bool WorkbenchPage::loadCsvFile(const QString& path) {
    std::string text;
    std::string error;
    if (!readTextFile(path.toStdString(), text, error)) {
        errorBanner_->setText(tr("CSV ERROR \u00b7 %1").arg(QString::fromStdString(error)));
        errorBanner_->setVisible(true);
        setStatus(tr("INPUT ERROR"), QStringLiteral("error"));
        return false;
    }

    CsvParseResult data = parseCsv(text);
    if (!data.ok) {
        errorBanner_->setText(tr("CSV ERROR \u00b7 %1").arg(QString::fromStdString(data.error)));
        errorBanner_->setVisible(true);
        setStatus(tr("INPUT ERROR"), QStringLiteral("error"));
        return false;
    }

    csvData_ = data;
    datasetLabel_ = QFileInfo(path).fileName().toStdString();
    datasetName_->setText(QStringLiteral("%1\n%2 rows \u00b7 %3 columns \u00b7 delimiter '%4'")
                              .arg(QString::fromStdString(datasetLabel_))
                              .arg(data.dataRows)
                              .arg(static_cast<int>(data.columnNames.size()))
                              .arg(QString(QChar::fromLatin1(data.delimiter))));
    emit datasetChanged(QString::fromStdString(datasetLabel_));

    populateColumns();
    sourceStack_->setCurrentIndex(1);
    csvButton_->setChecked(true);
    applyCsvColumn();
    return true;
}

void WorkbenchPage::populateColumns() {
    const QSignalBlocker blocker(columnCombo_);
    columnCombo_->clear();
    for (std::size_t index = 0; index < csvData_.columnNames.size(); ++index) {
        const int count = csvData_.numericCounts[index];
        if (count <= 0) {
            continue;
        }
        columnCombo_->addItem(
            QStringLiteral("%1 \u00b7 %2 values")
                .arg(QString::fromStdString(csvData_.columnNames[index]))
                .arg(count),
            static_cast<int>(index));
    }
    columnCombo_->setEnabled(columnCombo_->count() > 0);

    const int best = scoreColumnIndex(csvData_);
    if (best >= 0) {
        const int comboIndex = columnCombo_->findData(best);
        if (comboIndex >= 0) {
            columnCombo_->setCurrentIndex(comboIndex);
        }
    }
}

void WorkbenchPage::applyCsvColumn() {
    if (!csvData_.ok || columnCombo_->count() == 0) {
        return;
    }
    const int column = columnCombo_->currentData().toInt();
    if (column < 0 || column >= static_cast<int>(csvData_.columns.size())) {
        return;
    }

    const SampleSummary summary = summarize(csvData_.columns[static_cast<std::size_t>(column)]);
    if (!summary.ok) {
        return;
    }
    csvSummary_ = summary;

    syncing_ = true;
    settings_.kind = TestKind::TTest;
    settings_.n = static_cast<double>(summary.count);
    settings_.mean = summary.mean;
    settings_.spread = summary.standardDeviation;
    kindCombo_->setCurrentIndex(1);
    nEdit_->setText(QString::number(summary.count));
    meanEdit_->setText(QString::number(summary.mean, 'f', 4));
    spreadEdit_->setText(QString::number(summary.standardDeviation, 'f', 4));
    syncing_ = false;

    updateCsvSummary();
    updateSpreadLabels();
    recalculate();
}

void WorkbenchPage::updateCsvSummary() {
    const bool ok = csvSummary_.ok;
    if (csvN_ != nullptr) {
        csvN_->setText(ok ? QString::number(csvSummary_.count) : QStringLiteral("\u2014"));
        csvMean_->setText(ok ? number(csvSummary_.mean, 4) : QStringLiteral("\u2014"));
        csvSd_->setText(ok ? number(csvSummary_.standardDeviation, 4) : QStringLiteral("\u2014"));
        csvMin_->setText(ok ? number(csvSummary_.minimum, 2) : QStringLiteral("\u2014"));
        csvMax_->setText(ok ? number(csvSummary_.maximum, 2) : QStringLiteral("\u2014"));
    }
}

// ----------------------------------------------------------------------------- readout

void WorkbenchPage::updateReadout() {
    const bool valid = result_.ok;

    if (!valid) {
        pValueBig_->setText(QStringLiteral("\u2014"));
        pValueCaption_->setText(tr("WAITING FOR VALID INPUT"));
        const std::array<QLabel*, 11> values{nValue_,        testValue_,   statisticValue_,
                                             dfValue_,       seValue_,     criticalValue_,
                                             ciLowValue_,    ciHighValue_, marginValue_,
                                             differenceValue_, effectValue_};
        for (auto* label : values) {
            label->setText(QStringLiteral("\u2014"));
        }
        setDecision(tr("NO RESULT"), QStringLiteral("idle"));
        exportMarkdownButton_->setEnabled(false);
        exportCsvButton_->setEnabled(false);
        return;
    }

    pValueBig_->setText(pText(result_.pValue));
    pValueCaption_->setText(QStringLiteral("%1 \u00b7 \u03b1 = %2")
                                .arg(QString::fromLatin1(tailName(result_.tail)).toUpper(),
                                     number(result_.alpha, 4)));

    nValue_->setText(QString::fromStdString(Format::integer(result_.n)));
    testValue_->setText(QString::fromLatin1(testKindLabel(result_.kind)));
    statisticValue_->setText(QStringLiteral("%1 = %2")
                                 .arg(QString::fromLatin1(statisticName(result_.kind)),
                                      number(result_.statistic, 4)));
    dfValue_->setText(number(result_.df, 0));
    seValue_->setText(number(result_.standardError, 4));

    QString critical;
    if (result_.tail == Tail::TwoTailed) {
        critical = QStringLiteral("\u00b1%1").arg(number(result_.criticalValue, 4));
    } else if (result_.tail == Tail::RightTailed) {
        critical = QStringLiteral("+%1").arg(number(result_.criticalValue, 4));
    } else {
        critical = QStringLiteral("\u2212%1").arg(number(result_.criticalValue, 4));
    }
    criticalValue_->setText(critical);

    ciLowValue_->setText(number(result_.ciLower, 4));
    ciHighValue_->setText(number(result_.ciUpper, 4));
    marginValue_->setText(number(result_.marginOfError, 4));
    differenceValue_->setText(signedNumber(result_.difference, 4));
    effectValue_->setText(QStringLiteral("%1 \u00b7 %2")
                              .arg(number(result_.effectSize, 2),
                                   QString::fromStdString(effectSizeLabel(result_.effectSize))));

    QString decision = QString::fromStdString(verdictLabel(result_));
    decision.replace(QStringLiteral("H0"), QStringLiteral("H\u2080"));
    setDecision(decision, result_.rejectNull ? QStringLiteral("reject") : QStringLiteral("keep"));

    exportMarkdownButton_->setEnabled(true);
    exportCsvButton_->setEnabled(true);
}

void WorkbenchPage::updateSummary() {
    if (!result_.ok) {
        summaryN_->setText(QStringLiteral("\u2014"));
        summaryMean_->setText(QStringLiteral("\u2014"));
        summarySpread_->setText(QStringLiteral("\u2014"));
        summaryNull_->setText(QStringLiteral("\u2014"));
        summarySe_->setText(QStringLiteral("\u2014"));
        summaryCi_->setText(QStringLiteral("\u2014"));
        return;
    }

    summaryN_->setText(QString::fromStdString(Format::integer(result_.n)));
    summaryMean_->setText(number(result_.mean, 4));
    summarySpread_->setText(number(result_.spread, 4));
    summaryNull_->setText(number(result_.nullMean, 4));
    summarySe_->setText(number(result_.standardError, 4));
    summaryCi_->setText(QStringLiteral("[%1, %2]")
                            .arg(number(result_.ciLower, 4), number(result_.ciUpper, 4)));
}

void WorkbenchPage::updateInterpretation() {
    if (!result_.ok) {
        effectLabel_->setText(QStringLiteral("d = \u2014"));
        interpretationText_->setText(
            errorBanner_->isVisible()
                ? tr("Resolve the highlighted input to produce a decision.")
                : tr("Enter a sample summary or import a CSV to calculate the model."));
        return;
    }

    effectLabel_->setText(QStringLiteral("Cohen's d = %1 \u00b7 %2 effect")
                              .arg(number(result_.effectSize, 2),
                                   QString::fromStdString(effectSizeLabel(result_.effectSize))));
    interpretationText_->setText(QString::fromStdString(math105::interpretationText(result_)));
}

void WorkbenchPage::setDecision(const QString& text, const QString& state) {
    decisionBadge_->setText(text);
    decisionBadge_->setProperty("decision", state);
    repolish(decisionBadge_);

    decisionOutcome_->setText(text);
    decisionOutcome_->setProperty("decision", state);
    repolish(decisionOutcome_);
}

void WorkbenchPage::setStatus(const QString& text, const QString& state) {
    if (statusBadge_ != nullptr) {
        statusBadge_->setText(text);
        statusBadge_->setProperty("state", state);
        repolish(statusBadge_);
    }
    emit statusChanged(text, state);
}

void WorkbenchPage::showNotice(const QString& text) {
    emit noticeRequested(text);
}

// ----------------------------------------------------------------------------- export

void WorkbenchPage::exportMarkdown() {
    if (!result_.ok) {
        return;
    }
    QString directory = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    if (directory.isEmpty()) {
        directory = QDir::homePath();
    }
    const QString path = QFileDialog::getSaveFileName(
        this, tr("Export Markdown report"),
        QDir(directory).filePath(QStringLiteral("math105_report.md")),
        tr("Markdown (*.md)"));
    if (path.isEmpty()) {
        return;
    }

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        showNotice(tr("Could not write %1").arg(path));
        return;
    }
    const QByteArray content = QByteArray::fromStdString(markdownReport(settings_, result_, datasetLabel_));
    file.write(content);
    file.close();
    showNotice(tr("Report saved \u00b7 %1").arg(QFileInfo(path).fileName()));
}

void WorkbenchPage::exportCsv() {
    if (!result_.ok) {
        return;
    }
    QString directory = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
    if (directory.isEmpty()) {
        directory = QDir::homePath();
    }
    const QString path = QFileDialog::getSaveFileName(
        this, tr("Export results CSV"),
        QDir(directory).filePath(QStringLiteral("math105_results.csv")),
        tr("CSV (*.csv)"));
    if (path.isEmpty()) {
        return;
    }

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        showNotice(tr("Could not write %1").arg(path));
        return;
    }
    file.write(QByteArray::fromStdString(csvReport(result_)));
    file.close();
    showNotice(tr("Results saved \u00b7 %1").arg(QFileInfo(path).fileName()));
}

// ----------------------------------------------------------------------------- field errors

void WorkbenchPage::clearFieldErrors() {
    for (QLineEdit* edit : {nEdit_, meanEdit_, spreadEdit_, nullEdit_, confidenceEdit_, alphaEdit_}) {
        if (edit == nullptr) {
            continue;
        }
        edit->setProperty("fieldError", false);
        edit->setToolTip(QString());
        repolish(edit);
    }
}

void WorkbenchPage::markField(QLineEdit* edit, bool error) {
    if (edit == nullptr) {
        return;
    }
    edit->setProperty("fieldError", error);
    repolish(edit);
}

} // namespace math105::ui
