#pragma once
#include "CsvData.h"
#include "CurvePlot.h"
#include "Stats.h"

#include <QWidget>

#include <array>
#include <string>
#include <vector>

class QComboBox;
class QLabel;
class QLineEdit;
class QPushButton;
class QStackedWidget;

namespace math105::ui {

class DistributionChart;

class WorkbenchPage : public QWidget {
    Q_OBJECT

public:
    explicit WorkbenchPage(QWidget* parent = nullptr);

    /// Runs the first calculation and publishes the initial dataset label. Call after the
    /// window has connected to the signals (construction happens before those connections).
    void initialize();

    // Command surface used by the window menu bar and toolbar.
    void runCalculation();
    void importCsv();
    void loadSampleDataset();
    void resetInputs();
    void exportMarkdown();
    void exportCsv();
    void focusManualSummary();
    void focusCsvSummary();

signals:
    void statusChanged(const QString& text, const QString& state);
    void datasetChanged(const QString& label);
    void noticeRequested(const QString& text);

private:
    void buildUi();
    QWidget* buildToolbar();
    QWidget* buildSourcePanel();
    QWidget* buildManualPage();
    QWidget* buildCsvPage();
    QWidget* buildChartColumn();
    QWidget* buildSummaryCard();
    QWidget* buildInterpretationCard();
    QWidget* buildReadoutPanel();
    void connectSignals();

    bool collectSettings();
    void recalculate();
    void updateSpreadLabels();

    bool loadCsvFile(const QString& path);
    void populateColumns();
    void applyCsvColumn();
    void updateCsvSummary();
    QString sampleDatasetPath() const;

    void updateReadout();
    void updateSummary();
    void updateInterpretation();
    void presentIssues(const std::vector<ValidationIssue>& issues);
    void setDecision(const QString& text, const QString& state);
    void setStatus(const QString& text, const QString& state);
    void showNotice(const QString& text);

    void clearFieldErrors();
    void markField(QLineEdit* edit, bool error);

    TestSettings settings_;
    TestResult result_;
    CsvParseResult csvData_;
    SampleSummary csvSummary_;
    CurvePlot plot_;
    std::string datasetLabel_ = "manual input";
    std::vector<ValidationIssue> parseIssues_;
    bool ready_ = false;
    bool syncing_ = false;

    // Source panel
    QPushButton* manualButton_ = nullptr;
    QPushButton* csvButton_ = nullptr;
    QStackedWidget* sourceStack_ = nullptr;
    QLineEdit* nEdit_ = nullptr;
    QLineEdit* meanEdit_ = nullptr;
    QLineEdit* spreadEdit_ = nullptr;
    QLineEdit* nullEdit_ = nullptr;
    QLineEdit* confidenceEdit_ = nullptr;
    QLineEdit* alphaEdit_ = nullptr;
    QLabel* spreadFieldLabel_ = nullptr;
    QLabel* errorBanner_ = nullptr;
    QLabel* datasetName_ = nullptr;
    QLabel* formulaText_ = nullptr;
    QComboBox* kindCombo_ = nullptr;
    QComboBox* columnCombo_ = nullptr;
    std::array<QPushButton*, 3> tailButtons_{};
    QPushButton* exportMarkdownButton_ = nullptr;
    QPushButton* exportCsvButton_ = nullptr;

    // CSV summary
    QLabel* csvN_ = nullptr;
    QLabel* csvMean_ = nullptr;
    QLabel* csvSd_ = nullptr;
    QLabel* csvMin_ = nullptr;
    QLabel* csvMax_ = nullptr;

    // Chart column
    DistributionChart* chart_ = nullptr;
    QLabel* chartSubtitle_ = nullptr;
    QLabel* distributionTag_ = nullptr;

    // Summary / interpretation cards
    QLabel* summaryN_ = nullptr;
    QLabel* summaryMean_ = nullptr;
    QLabel* summarySpread_ = nullptr;
    QLabel* summarySpreadCaption_ = nullptr;
    QLabel* summaryNull_ = nullptr;
    QLabel* summarySe_ = nullptr;
    QLabel* summaryCi_ = nullptr;
    QLabel* decisionBadge_ = nullptr;
    QLabel* effectLabel_ = nullptr;
    QLabel* interpretationText_ = nullptr;

    // Toolbar
    QLabel* toolbarSubtitle_ = nullptr;
    QLabel* statusBadge_ = nullptr;
    QLabel* datasetChip_ = nullptr;

    // LCD readout
    QLabel* pValueBig_ = nullptr;
    QLabel* pValueCaption_ = nullptr;
    QLabel* decisionOutcome_ = nullptr;
    QLabel* nValue_ = nullptr;
    QLabel* testValue_ = nullptr;
    QLabel* statisticValue_ = nullptr;
    QLabel* dfValue_ = nullptr;
    QLabel* seValue_ = nullptr;
    QLabel* criticalValue_ = nullptr;
    QLabel* ciLowValue_ = nullptr;
    QLabel* ciHighValue_ = nullptr;
    QLabel* marginValue_ = nullptr;
    QLabel* differenceValue_ = nullptr;
    QLabel* effectValue_ = nullptr;
};

} // namespace math105::ui
