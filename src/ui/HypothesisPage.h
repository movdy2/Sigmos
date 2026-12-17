#pragma once
// Hypothesis testing page: one-sample Z / t test from manual summary values or a CSV column.
// All numbers come from sigmos::runTest; this class only binds the Designer form.
#include "CsvData.h"
#include "Session.h"
#include "Stats.h"

#include <QString>
#include <QWidget>

#include <string>
#include <vector>

QT_BEGIN_NAMESPACE
namespace Ui {
class HypothesisPage;
}
QT_END_NAMESPACE

namespace sigmos::ui {

class LatexPreview;

class HypothesisPage : public QWidget {
    Q_OBJECT

public:
    explicit HypothesisPage(QWidget* parent = nullptr);
    ~HypothesisPage() override;

    void attachSession(sigmos::Session* session);

    /// Fills the form from a run payload and recalculates. False when the payload is not ours.
    bool loadPayload(const std::string& payload);

    // Command surface used by the window menu bar.
    void runCalculation();
    void importCsv();
    bool loadCsvFile(const QString& path, const QString& preferredNumericColumn = QString());
    void loadSampleDataset();
    void loadIrisDataset();
    void loadPenguinsDataset();
    void resetInputs();
    void exportMarkdown();

    /// The report as Markdown, for the save button and for a test that has no dialog to answer: empty
    /// until a valid test has been run.
    QString exportDocument();
    void exportCsv();
    void focusManualSource();
    void focusCsvSource();

signals:
    void statusChanged(const QString& text, const QString& state);
    void datasetChanged(const QString& label);
    void noticeRequested(const QString& text);
    void runRecorded();

private:
    void connectSignals();
    void switchSource(int index);
    void refreshColumnChoices();
    void refreshCsvSummary();
    bool collectSettings(TestSettings& settings);
    void publish(const TestResult& result);
    void publishInvalid(const TestResult& result);
    void clearReadout();
    void recordRun(const TestResult& result, const QString& description);

    Ui::HypothesisPage* ui_ = nullptr;
    sigmos::Session* session_ = nullptr;
    LatexPreview* testEquationPreview_ = nullptr;

    CsvParseResult csv_;
    std::vector<int> csvNumericColumns_;
    QString preferredNumericColumn_;
    int csvColumn_ = -1;
    QString csvFileName_;
    QString datasetLabel_ = QStringLiteral("MANUAL INPUT");
    TestResult lastResult_;
    bool lastValid_ = false;
    /// Set while loadPayload() refills the form, so a replay does not log itself again.
    bool replaying_ = false;
};

} // namespace sigmos::ui
