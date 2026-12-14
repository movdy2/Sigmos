#pragma once
// Probability Lab page: all nine distribution families, tails and the CLT simulation.
// Everything numeric comes from sigmos::Distributions; the page only binds the Designer form.
#include "Distributions.h"
#include "Session.h"

#include <QString>
#include <QWidget>

QT_BEGIN_NAMESPACE
namespace Ui {
class ProbabilityLabPage;
}
QT_END_NAMESPACE

namespace sigmos::ui {

class ProbabilityLabPage : public QWidget {
    Q_OBJECT

public:
    explicit ProbabilityLabPage(QWidget* parent = nullptr);
    ~ProbabilityLabPage() override;

    void attachSession(sigmos::Session* session);

    /// Fills the form from a run payload and recalculates. False when the payload is not ours.
    bool loadPayload(const std::string& payload);

    void calculate();
    void simulateClt();
    void resetInputs();
    void exportMarkdown();

    /// The report as Markdown, for the save button and for a test that has no dialog to answer: empty
    /// until a probability has been calculated.
    QString exportDocument();

signals:
    void statusChanged(const QString& text, const QString& state);
    void noticeRequested(const QString& text);
    void runRecorded();

private:
    void connectSignals();
    void switchDistribution(int index);
    bool collectSpec(DistributionSpec& spec, double& query);
    void publish(const ProbabilityResult& result);
    void publishInvalid(const std::vector<std::string>& issues);
    void publishClt(const CltResult& result);
    void updateChart(const ProbabilityResult& result);
    void clearReadout();

    Ui::ProbabilityLabPage* ui_ = nullptr;
    sigmos::Session* session_ = nullptr;

    ProbabilityResult lastResult_;
    DistributionSpec lastSpec_;
    bool lastValid_ = false;
    /// Set while loadPayload() refills the form, so a replay does not log itself again.
    bool replaying_ = false;
};

} // namespace sigmos::ui
