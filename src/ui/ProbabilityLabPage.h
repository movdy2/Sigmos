#pragma once
// Probability Lab page: all nine distribution families, tails and the CLT simulation.
// Everything numeric comes from sigmos::Distributions; the page only binds the Designer form.
#include "Distributions.h"
#include "Session.h"

#include <QString>
#include <QWidget>

#include <array>

QT_BEGIN_NAMESPACE
namespace Ui {
class ProbabilityLabPage;
}
QT_END_NAMESPACE

namespace sigmos::ui {

class LatexPreview;

class ProbabilityLabPage : public QWidget {
    Q_OBJECT

public:
    explicit ProbabilityLabPage(QWidget* parent = nullptr);
    ~ProbabilityLabPage() override;

    void attachSession(sigmos::Session* session);

    /// Restores a distribution query from the activity log and recalculates it when recognized.
    bool loadPayload(const std::string& payload);

    void calculate();
    void simulateClt();
    void resetInputs();
    void exportMarkdown();

    /// Markdown for the last calculated probability query; empty until one exists.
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
    LatexPreview* probabilityEquationPreview_ = nullptr;
    LatexPreview* cltEquationPreview_ = nullptr;
    std::array<LatexPreview*, 6> probabilityReadoutPreviews_{};

    ProbabilityResult lastResult_;
    DistributionSpec lastSpec_;
    bool lastValid_ = false;
    bool replaying_ = false;
};

} // namespace sigmos::ui
