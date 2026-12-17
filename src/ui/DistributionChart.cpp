#include "DistributionChart.h"

#include "Theme.h"

#include <QFont>
#include <QFontMetricsF>
#include <QPainter>
#include <QPainterPath>
#include <QPaintEvent>
#include <QPolygonF>

#include <algorithm>
#include <cmath>

namespace sigmos::ui {
namespace {

QFont monoFont(double points, bool bold = false) {
    QFont font;
    font.setFamilies({QStringLiteral("JetBrains Mono"), QStringLiteral("DejaVu Sans Mono"),
                      QStringLiteral("Consolas"), QStringLiteral("monospace")});
    font.setStyleHint(QFont::Monospace);
    font.setPointSizeF(points);
    font.setBold(bold);
    return font;
}

QPointF mapPoint(const CurvePoint& point, const QRectF& plot, const CurvePlot& data) {
    const double xRange = data.xMax - data.xMin;
    const double x = plot.left() + (point.x - data.xMin) / xRange * plot.width();
    const double y = plot.bottom() - point.y * plot.height() * 0.94;
    return QPointF(x, y);
}

QPointF mapValue(double xValue, double yValue, const QRectF& plot, const CurvePlot& data) {
    const double xRange = data.xMax - data.xMin;
    const double x = plot.left() + (xValue - data.xMin) / xRange * plot.width();
    const double y = plot.bottom() - yValue * plot.height() * 0.94;
    return QPointF(x, y);
}

} // namespace

DistributionChart::DistributionChart(QWidget* parent) : QWidget(parent) {
    setObjectName(QStringLiteral("chartCanvas"));
    setAttribute(Qt::WA_StyledBackground, true);
    setMinimumHeight(280);
    // Painted canvas: the accessible description carries the numbers it draws.
    setAccessibleName(QStringLiteral("Test statistic chart"));
    setAccessibleDescription(QStringLiteral("No test plotted yet."));
}

void DistributionChart::setPlot(const CurvePlot& plot) {
    plot_ = plot;
    setAccessibleDescription(
        QStringLiteral("Statistic %1 against %2, axis from %3 to %4.")
            .arg(QString::number(plot.statistic, 'f', 4), QString::number(plot.criticalValue, 'f', 4),
                 QString::number(plot.xMin, 'f', 2), QString::number(plot.xMax, 'f', 2)));
    update();
}

void DistributionChart::setEmptyMessage(const QString& message) {
    emptyMessage_ = message;
    update();
}

QSize DistributionChart::sizeHint() const {
    return QSize(640, 330);
}

QSize DistributionChart::minimumSizeHint() const {
    return QSize(320, 220);
}

void DistributionChart::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setRenderHint(QPainter::TextAntialiasing, true);

    const QRectF plot = QRectF(rect()).adjusted(44.0, 26.0, -16.0, -34.0);
    if (plot.width() < 60.0 || plot.height() < 60.0) {
        return;
    }

    if (!plot_.ok || plot_.curve.empty()) {
        painter.setPen(Palette::muted());
        painter.setFont(monoFont(9.0, true));
        painter.drawText(rect(), Qt::AlignCenter, emptyMessage_);
        painter.setPen(QColor(146, 131, 116, 120));
        painter.setFont(monoFont(8.0));
        painter.drawText(QRectF(rect()).adjusted(0.0, 26.0, 0.0, 0.0), Qt::AlignCenter,
                         QStringLiteral("n  ·  x\u0304  ·  \u03c3 or s  \u2192  p, CI, decision"));
        return;
    }

    painter.save();
    painter.setClipRect(plot);

    // ---- grid -----------------------------------------------------------------
    painter.setPen(QPen(QColor(103, 94, 87, 145), 1.0));
    const int firstTick = static_cast<int>(std::ceil(plot_.xMin));
    const int lastTick = static_cast<int>(std::floor(plot_.xMax));
    for (int tick = firstTick; tick <= lastTick; ++tick) {
        const QPointF point = mapValue(static_cast<double>(tick), 0.0, plot, plot_);
        painter.drawLine(QPointF(point.x(), plot.top()), QPointF(point.x(), plot.bottom()));
    }
    for (int step = 1; step <= 3; ++step) {
        const double level = static_cast<double>(step) * 0.25;
        const QPointF point = mapValue(0.0, level, plot, plot_);
        painter.drawLine(QPointF(plot.left(), point.y()), QPointF(plot.right(), point.y()));
    }

    // ---- rejection regions (behind the p-value shading) -----------------------
    for (const auto& region : plot_.rejectionRegions) {
        QPolygonF polygon;
        for (const auto& point : region.points) {
            polygon << mapPoint(point, plot, plot_);
        }
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(251, 73, 52, 34));
        painter.drawPolygon(polygon);
    }

    // ---- p-value shading ------------------------------------------------------
    for (const auto& region : plot_.pValueRegions) {
        QPolygonF polygon;
        for (const auto& point : region.points) {
            polygon << mapPoint(point, plot, plot_);
        }
        painter.setPen(Qt::NoPen);
        painter.setBrush(QColor(69, 133, 136, 120));
        painter.drawPolygon(polygon);
    }

    // ---- density curve --------------------------------------------------------
    QPainterPath curve;
    bool started = false;
    for (const auto& point : plot_.curve) {
        const QPointF mapped = mapPoint(point, plot, plot_);
        if (!started) {
            curve.moveTo(mapped);
            started = true;
        } else {
            curve.lineTo(mapped);
        }
    }
    painter.setBrush(Qt::NoBrush);
    painter.setPen(QPen(Palette::accentSoft(), 2.0));
    painter.drawPath(curve);

    // ---- critical boundaries --------------------------------------------------
    QPen criticalPen(Palette::amber(), 1.2, Qt::DashLine);
    painter.setPen(criticalPen);
    const double critical = std::fabs(plot_.criticalValue);
    if (plot_.tail == Tail::TwoTailed) {
        for (const double bound : {-critical, critical}) {
            const QPointF point = mapValue(bound, 0.0, plot, plot_);
            painter.drawLine(QPointF(point.x(), plot.top()), QPointF(point.x(), plot.bottom()));
        }
    } else if (plot_.tail == Tail::RightTailed) {
        const QPointF point = mapValue(critical, 0.0, plot, plot_);
        painter.drawLine(QPointF(point.x(), plot.top()), QPointF(point.x(), plot.bottom()));
    } else {
        const QPointF point = mapValue(-critical, 0.0, plot, plot_);
        painter.drawLine(QPointF(point.x(), plot.top()), QPointF(point.x(), plot.bottom()));
    }

    // ---- observed statistic ---------------------------------------------------
    const double statistic = std::clamp(plot_.statistic, plot_.xMin, plot_.xMax);
    const QPointF markerTop = mapValue(statistic, 1.0, plot, plot_);
    const QPointF markerBottom = mapValue(statistic, 0.0, plot, plot_);
    painter.setPen(QPen(Palette::amberSoft(), 1.6));
    painter.drawLine(markerTop, markerBottom);

    const QPointF dot = mapValue(statistic, std::min(1.0, curveDensity(plot_.kind, statistic, plot_.df) /
                                                              curveDensity(plot_.kind, 0.0, plot_.df)),
                                 plot, plot_);
    painter.setPen(Qt::NoPen);
    painter.setBrush(Palette::amberSoft());
    painter.drawEllipse(dot, 3.0, 3.0);

    // ---- plot frame and baseline ---------------------------------------------
    painter.setClipping(false);
    painter.setPen(QPen(Palette::border(), 1.0));
    painter.drawLine(QPointF(plot.left(), plot.bottom()), QPointF(plot.right(), plot.bottom()));
    painter.drawLine(QPointF(plot.left(), plot.top()), QPointF(plot.left(), plot.bottom()));

    // ---- axis labels ----------------------------------------------------------
    painter.setFont(monoFont(7.8));
    painter.setPen(Palette::muted());
    for (int tick = firstTick; tick <= lastTick; ++tick) {
        const QPointF point = mapValue(static_cast<double>(tick), 0.0, plot, plot_);
        const QString text = QString::number(tick);
        const QRectF labelRect(point.x() - 16.0, plot.bottom() + 5.0, 32.0, 16.0);
        painter.drawText(labelRect, Qt::AlignHCenter | Qt::AlignTop, text);
    }
    painter.drawText(QRectF(plot.left(), plot.bottom() + 17.0, plot.width(), 16.0),
                     Qt::AlignHCenter | Qt::AlignTop,
                     QStringLiteral("STANDARDISED TEST STATISTIC (%1)")
                         .arg(QString::fromLatin1(statisticName(plot_.kind)).toUpper()));

    painter.save();
    painter.translate(11.0, plot.center().y());
    painter.rotate(-90.0);
    painter.drawText(QRectF(-plot.height() / 2.0, -8.0, plot.height(), 16.0),
                     Qt::AlignCenter, QStringLiteral("DENSITY"));
    painter.restore();

    // ---- observed value label -------------------------------------------------
    painter.setFont(monoFont(7.8, true));
    const QString valueLabel =
        QStringLiteral("%1 = %2")
            .arg(QString::fromLatin1(statisticName(plot_.kind)),
                 QString::number(plot_.statistic, 'f', 2));
    const QFontMetricsF metrics(painter.font());
    const double chipWidth = metrics.horizontalAdvance(valueLabel) + 14.0;
    double chipLeft = markerTop.x() - chipWidth / 2.0;
    chipLeft = std::clamp(chipLeft, plot.left() + 2.0, plot.right() - chipWidth - 2.0);
    const QRectF chip(chipLeft, plot.top() + 2.0, chipWidth, 17.0);
    painter.setPen(QPen(Palette::amberSoft(), 1.0));
    painter.setBrush(QColor(40, 40, 40, 220));
    painter.drawRoundedRect(chip, 3.0, 3.0);
    painter.setPen(Palette::amberSoft());
    painter.drawText(chip, Qt::AlignCenter, valueLabel);

    // ---- critical value labels ------------------------------------------------
    painter.setFont(monoFont(7.4));
    painter.setPen(Palette::amber());
    if (plot_.tail == Tail::TwoTailed) {
        for (const double bound : {-critical, critical}) {
            const QPointF point = mapValue(bound, 0.0, plot, plot_);
            const QRectF label(point.x() - 22.0, plot.top() - 18.0, 44.0, 14.0);
            painter.drawText(label, Qt::AlignCenter,
                             QStringLiteral("\u00b1%1").arg(QString::number(critical, 'f', 2)));
        }
    }

    painter.restore();
}

} // namespace sigmos::ui
