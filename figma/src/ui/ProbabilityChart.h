#pragma once
// Probability Lab plot: smoothed PDF curve or PMF stems, painted with QPainter.
// The numbers come from sigmos::densityCurve / sigmos::massStems, so the widget holds no maths.
#include "Distributions.h"

#include <QString>
#include <QVector>
#include <QWidget>

#include <vector>

namespace sigmos::ui {

class ProbabilityChart : public QWidget {
    Q_OBJECT

public:
    explicit ProbabilityChart(QWidget* parent = nullptr);

    /// Normal PDF polyline with an optional shaded band and a query marker.
    void setCurve(const std::vector<PlotPoint>& curve, double xMin, double xMax, double yMax,
                  bool hasShade, double shadeFrom, double shadeTo, bool hasMarker, double marker);
    /// Binomial / Poisson stems; `highlightK` (>= 0) marks the queried mass.
    void setStems(const std::vector<BarStem>& stems, int highlightK);

    void setCaptions(const QString& xCaption, const QString& yCaption, const QString& badge);
    void setEmptyMessage(const QString& message);
    void clear();

    QSize sizeHint() const override;
    QSize minimumSizeHint() const override;

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    void paintEmpty(QPainter& painter) const;
    void paintContinuous(QPainter& painter, const QRectF& plot) const;
    void paintDiscrete(QPainter& painter, const QRectF& plot) const;
    void paintAxis(QPainter& painter, const QRectF& plot) const;

    bool continuous_ = true;
    bool ready_ = false;

    std::vector<PlotPoint> curve_;
    double xMin_ = 0.0;
    double xMax_ = 1.0;
    double yMax_ = 1.0;
    bool hasShade_ = false;
    double shadeFrom_ = 0.0;
    double shadeTo_ = 0.0;
    bool hasMarker_ = false;
    double marker_ = 0.0;

    std::vector<BarStem> stems_;
    int highlightK_ = -1;

    QString xCaption_ = QStringLiteral("X");
    QString yCaption_ = QStringLiteral("DENSITY");
    QString badge_ = QStringLiteral("PDF");
    QString emptyMessage_ = QStringLiteral("AWAITING PARAMETERS");
};

} // namespace sigmos::ui
