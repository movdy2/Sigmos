#pragma once
// Probability Lab page: normal / binomial / Poisson densities, tails and the CLT simulation.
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

    void calculate();
    void simulateClt();
    void resetInputs();
    void exportMarkdown();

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
};

} // namespace sigmos::ui
