#pragma once
// Analysis page: the inference the one-sample screen does not cover — two-sample t (pooled and
// Welch), chi-square (goodness of fit, independence and ANOVA), simple linear regression with its
// residuals table, and the chapter 9 estimation extras (one-sided intervals, a proportion interval
// and the sample size for a target margin).
// The maths lives in sigmos_core/Inference.h; this file only reads fields and prints them.
#include "Estimation.h"
#include "Inference.h"
#include "Session.h"

#include <QString>
#include <QStringList>
#include <QWidget>

#include <vector>

class QLineEdit;

namespace sigmos::ui {
class LatexPreview;
}

QT_BEGIN_NAMESPACE
namespace Ui {
class AnalysisPage;
}
QT_END_NAMESPACE

namespace sigmos::ui {

class AnalysisPage : public QWidget {
    Q_OBJECT

public:
    explicit AnalysisPage(QWidget* parent = nullptr);
    ~AnalysisPage() override;

    void attachSession(sigmos::Session* session);

    /// Refills the form from a run payload and runs it again. False when the payload is not ours.
    bool loadPayload(const std::string& payload);

    /// Re-applies the language to the labels this page writes itself.
    void refresh();

    void run();

    /// Switches the page to one of its four models (0 two-sample, 1 chi-square, 2 regression,
    /// 3 estimation) the way the combo box does. Public so a headless check can ask for each model
    /// instead of only the one the page opens on.
    void setModel(int index);
    void reset();
    void exportMarkdown();

    /// The analysis as Markdown, for the save button and for a test that has no dialog to answer:
    /// empty until an analysis has been run.
    QString exportDocument();

signals:
    void statusChanged(const QString& text, const QString& state);
    void noticeRequested(const QString& text);
    void runRecorded();

private:
    void connectSignals();
    /// `mode=<row>` plus every named input on the page: the whole form, so any model replays.
    std::string formPayload() const;
    void showModel(int index);
    void showError(const QString& text);
    void showResult(const QString& model, const QString& statisticCaption,
                    const QString& statistic, const QString& pValue, const QString& critical,
                    const QString& df, const QString& interval, const QString& effect,
                    const QString& interpretation, bool rejectNull);

    bool readNumber(QLineEdit* edit, double& value);
    bool readList(QLineEdit* edit, std::vector<double>& values);
    bool readTable(QLineEdit* edit, std::vector<std::vector<double>>& rows);
    bool readAlpha(double& alpha);

    void showEstimateKind(int kind);
    void runTwoSample();
    void runEstimation();
    void runChiSquare();
    void runRegression();

    Ui::AnalysisPage* ui_ = nullptr;
    sigmos::Session* session_ = nullptr;
    LatexPreview* resultEquationPreview_ = nullptr;

    QStringList report_;
    QString modelName_;
    QString decisionText_;
    bool lastValid_ = false;
    bool replaying_ = false;
};

} // namespace sigmos::ui
