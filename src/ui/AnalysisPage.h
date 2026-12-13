#pragma once
// Analysis page: the inference the one-sample screen does not cover — two-sample t (pooled and
// Welch), chi-square (goodness of fit and independence) and simple linear regression.
// The maths lives in sigmos_core/Inference.h; this file only reads fields and prints them.
#include "Inference.h"
#include "Session.h"

#include <QString>
#include <QStringList>
#include <QWidget>

#include <vector>

class QLineEdit;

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

    /// Re-applies the language to the labels this page writes itself.
    void refresh();

    void run();
    void reset();
    void exportMarkdown();

signals:
    void statusChanged(const QString& text, const QString& state);
    void noticeRequested(const QString& text);
    void runRecorded();

private:
    void connectSignals();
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

    void runTwoSample();
    void runChiSquare();
    void runRegression();

    Ui::AnalysisPage* ui_ = nullptr;
    sigmos::Session* session_ = nullptr;

    QStringList report_;
    QString modelName_;
    QString decisionText_;
    bool lastValid_ = false;
};

} // namespace sigmos::ui
