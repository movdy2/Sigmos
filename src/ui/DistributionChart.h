#pragma once
// Custom-painted sampling distribution. No Qt Charts dependency: the geometry comes from
// sigmos::CurvePlot (core) and this widget only maps it to pixels.
#include "CurvePlot.h"

#include <QString>
#include <QWidget>

namespace sigmos::ui {

class DistributionChart : public QWidget {
    Q_OBJECT

public:
    explicit DistributionChart(QWidget* parent = nullptr);

    void setPlot(const CurvePlot& plot);
    void setEmptyMessage(const QString& message);

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    CurvePlot plot_;
    QString emptyMessage_ = QStringLiteral("AWAITING INPUT");
};

} // namespace sigmos::ui
