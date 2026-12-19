#include "ProbabilityChart.h"

#include "Format.h"
#include "Theme.h"

#include <QFont>
#include <QFontMetricsF>
#include <QLinearGradient>
#include <QPainter>
#include <QPainterPath>
#include <QPaintEvent>
#include <QPolygonF>
#include <QRegion>

#include <algorithm>
#include <cmath>
#include <iterator>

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

} // namespace

ProbabilityChart::ProbabilityChart(QWidget* parent) : QWidget(parent) {
    setObjectName(QStringLiteral("probabilityChart"));
    setAttribute(Qt::WA_StyledBackground, true);
    setMinimumHeight(260);
    // A painted canvas tells a screen reader nothing by itself, so the values it draws are also
    // carried as the accessible name and description.
    setAccessibleName(QStringLiteral("Probability chart"));
    setAccessibleDescription(QStringLiteral("No distribution drawn yet."));
}

void ProbabilityChart::setCurve(const std::vector<PlotPoint>& curve, double xMin, double xMax,
                                double yMax, bool hasShade, double shadeFrom, double shadeTo,
                                bool hasMarker, double marker) {
    continuous_ = true;
    ready_ = !curve.empty() && xMax > xMin;
    setAccessibleDescription(
        ready_ ? QStringLiteral("Density curve from %1 to %2, peak %3, shaded up to %4.")
                     .arg(QString::fromStdString(Format::fixed(xMin, 3)),
                          QString::fromStdString(Format::fixed(xMax, 3)),
                          QString::fromStdString(Format::fixed(yMax, 3)),
                          QString::fromStdString(Format::fixed(marker, 3)))
               : QStringLiteral("No distribution drawn yet."));
    curve_ = curve;
    xMin_ = xMin;
    xMax_ = xMax;
    yMax_ = yMax > 0.0 ? yMax : 1.0;
    hasShade_ = hasShade;
    shadeFrom_ = shadeFrom;
    shadeTo_ = shadeTo;
    hasMarker_ = hasMarker;
    marker_ = marker;
    update();
}

void ProbabilityChart::setStems(const std::vector<BarStem>& stems, int highlightK) {
    continuous_ = false;
    stems_ = stems;
    highlightK_ = highlightK;
    ready_ = !stems.empty();
    setAccessibleDescription(
        ready_ ? QStringLiteral("Probability mass from %1 to %2, %3 stems, highlighted at %4.")
                     .arg(QString::fromStdString(Format::integer(stems.front().k)))
                     .arg(QString::fromStdString(Format::integer(stems.back().k)))
                     .arg(stems.size())
                     .arg(QString::fromStdString(Format::integer(highlightK)))
               : QStringLiteral("No distribution drawn yet."));
    xMin_ = ready_ ? stems.front().k : 0.0;
    xMax_ = ready_ ? stems.back().k : 1.0;
    yMax_ = 0.0;
    for (const BarStem& stem : stems) {
        yMax_ = std::max(yMax_, stem.mass);
    }
    if (yMax_ <= 0.0) {
        yMax_ = 1.0;
    }
    update();
}

void ProbabilityChart::setCaptions(const QString& xCaption, const QString& yCaption,
                                   const QString& badge) {
    xCaption_ = xCaption;
    yCaption_ = yCaption;
    badge_ = badge;
    update();
}

void ProbabilityChart::setEmptyMessage(const QString& message) {
    emptyMessage_ = message;
    update();
}

void ProbabilityChart::clear() {
    ready_ = false;
    curve_.clear();
    stems_.clear();
    setAccessibleDescription(QStringLiteral("No distribution drawn yet."));
    update();
}

QSize ProbabilityChart::sizeHint() const {
    return QSize(660, 320);
}

QSize ProbabilityChart::minimumSizeHint() const {
    return QSize(320, 210);
}

void ProbabilityChart::paintEmpty(QPainter& painter) const {
    painter.setPen(Palette::muted());
    painter.setFont(monoFont(9.0, true));
    painter.drawText(rect(), Qt::AlignCenter, emptyMessage_);
    painter.setFont(monoFont(8.0));
    painter.setPen(QColor(146, 131, 116, 140));
    painter.drawText(QRectF(rect()).adjusted(0.0, 30.0, 0.0, 0.0), Qt::AlignCenter,
                     QStringLiteral("parameters  \u2192  PDF / PMF, tails, mean, variance"));
}

void ProbabilityChart::paintAxis(QPainter& painter, const QRectF& plot) const {
    painter.setPen(QPen(Palette::border(), 1.0));
    painter.drawLine(QPointF(plot.left(), plot.bottom()), QPointF(plot.right(), plot.bottom()));
    painter.drawLine(QPointF(plot.left(), plot.top()), QPointF(plot.left(), plot.bottom()));

    painter.setFont(monoFont(7.8));
    painter.setPen(Palette::muted());
    painter.drawText(QRectF(plot.left(), plot.bottom() + 17.0, plot.width(), 16.0),
                     Qt::AlignHCenter | Qt::AlignTop, xCaption_);

    painter.save();
    painter.translate(11.0, plot.center().y());
    painter.rotate(-90.0);
    painter.drawText(QRectF(-plot.height() / 2.0, -8.0, plot.height(), 16.0), Qt::AlignCenter,
                     yCaption_);
    painter.restore();

    // Badge in the top-left corner of the plot.
    painter.setFont(monoFont(7.6, true));
    const QFontMetricsF metrics(painter.font());
    const double width = metrics.horizontalAdvance(badge_) + 16.0;
    const QRectF badge(plot.left() + 4.0, plot.top() - 20.0, width, 15.0);
    painter.setPen(QPen(QColor(69, 133, 136, 180), 1.0));
    painter.setBrush(QColor(40, 51, 59, 210));
    painter.drawRoundedRect(badge, 3.0, 3.0);
    painter.setPen(Palette::accentSoft());
    painter.drawText(badge, Qt::AlignCenter, badge_);
}

void ProbabilityChart::paintContinuous(QPainter& painter, const QRectF& plot) const {
    const auto mapX = [&](double x) {
        return plot.left() + (x - xMin_) / (xMax_ - xMin_) * plot.width();
    };
    const auto mapY = [&](double y) {
        return plot.bottom() - (y / yMax_) * plot.height() * 0.94;
    };

    painter.save();
    painter.setClipRect(plot);

    // Grid.
    painter.setPen(QPen(QColor(80, 73, 69, 110), 1.0));
    const double tickSpan = xMax_ - xMin_;
    const double tickStep = tickSpan <= 10.0 ? 1.0 : std::pow(10.0, std::ceil(std::log10(tickSpan / 8.0)));
    const double firstTick = std::ceil(xMin_ / tickStep) * tickStep;
    const double lastTick = std::floor(xMax_ / tickStep) * tickStep;
    for (double tick = firstTick; tick <= lastTick + tickStep * 1e-9; tick += tickStep) {
        painter.drawLine(QPointF(mapX(tick), plot.top()), QPointF(mapX(tick), plot.bottom()));
    }
    for (int step = 1; step <= 3; ++step) {
        const double y = mapY(yMax_ * step / 4.0);
        painter.drawLine(QPointF(plot.left(), y), QPointF(plot.right(), y));
    }

    // Area under the curve.
    QPainterPath area;
    area.moveTo(mapX(curve_.front().x), plot.bottom());
    for (const PlotPoint& point : curve_) {
        area.lineTo(mapX(point.x), mapY(point.y));
    }
    area.lineTo(mapX(curve_.back().x), plot.bottom());
    area.closeSubpath();

    QLinearGradient fill(QPointF(0.0, plot.top()), QPointF(0.0, plot.bottom()));
    fill.setColorAt(0.0, QColor(69, 133, 136, 120));
    fill.setColorAt(1.0, QColor(69, 133, 136, 18));
    painter.setPen(Qt::NoPen);
    painter.setBrush(fill);
    painter.drawPath(area);

    // Shaded probability region: clip the area polygon to [shadeFrom, shadeTo].
    if (hasShade_) {
        painter.save();
        painter.setClipRegion(QRegion(QPolygonF{
            QPointF(mapX(shadeFrom_), plot.top()), QPointF(mapX(shadeTo_), plot.top()),
            QPointF(mapX(shadeTo_), plot.bottom()), QPointF(mapX(shadeFrom_), plot.bottom())}
                                          .toPolygon()));
        painter.setBrush(QColor(131, 165, 152, 110));
        painter.drawPath(area);
        painter.restore();
    }

    // Curve stroke.
    QPainterPath curve;
    bool started = false;
    for (const PlotPoint& point : curve_) {
        const QPointF mapped(mapX(point.x), mapY(point.y));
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

    if (hasMarker_) {
        painter.setPen(QPen(Palette::amberSoft(), 1.4, Qt::DashLine));
        const double x = mapX(std::clamp(marker_, xMin_, xMax_));
        painter.drawLine(QPointF(x, plot.top()), QPointF(x, plot.bottom()));
    }

    painter.restore();

    // Tick labels.
    painter.setFont(monoFont(7.6));
    painter.setPen(Palette::muted());
    for (double tick = firstTick; tick <= lastTick + tickStep * 1e-9; tick += tickStep) {
        const QRectF label(mapX(tick) - 22.0, plot.bottom() + 4.0, 44.0, 14.0);
        painter.drawText(label, Qt::AlignHCenter | Qt::AlignTop, QString::number(tick, 'g', 4));
    }

    if (hasMarker_) {
        const QString text = QStringLiteral("x = %1").arg(marker_, 0, 'g', 5);
        painter.setFont(monoFont(7.8, true));
        const QFontMetricsF metrics(painter.font());
        const double width = metrics.horizontalAdvance(text) + 14.0;
        double left = mapX(marker_) - width / 2.0;
        left = std::clamp(left, plot.left() + 2.0, plot.right() - width - 2.0);
        const QRectF chip(left, plot.top() + 4.0, width, 17.0);
        painter.setPen(QPen(Palette::amberSoft(), 1.0));
        painter.setBrush(QColor(40, 40, 40, 220));
        painter.drawRoundedRect(chip, 3.0, 3.0);
        painter.setPen(Palette::amberSoft());
        painter.drawText(chip, Qt::AlignCenter, text);
    }
}

void ProbabilityChart::paintDiscrete(QPainter& painter, const QRectF& plot) const {
    if (stems_.empty()) {
        return;
    }
    const int count = static_cast<int>(stems_.size());
    const double slot = plot.width() / static_cast<double>(std::max(1, count));
    const double barWidth = std::max(2.0, slot * 0.62);
    const double top = yMax_ > 0.0 ? yMax_ : 1.0;

    painter.save();
    painter.setClipRect(plot);

    painter.setPen(QPen(QColor(80, 73, 69, 110), 1.0));
    for (int step = 1; step <= 3; ++step) {
        const double y = plot.bottom() - (static_cast<double>(step) / 4.0) * plot.height() * 0.94;
        painter.drawLine(QPointF(plot.left(), y), QPointF(plot.right(), y));
    }

    for (int index = 0; index < count; ++index) {
        const BarStem& stem = stems_[static_cast<std::size_t>(index)];
        const double height = (stem.mass / top) * plot.height() * 0.94;
        const double centre = plot.left() + (static_cast<double>(index) + 0.5) * slot;
        const QRectF bar(centre - barWidth / 2.0, plot.bottom() - height, barWidth, height);
        const bool highlighted = stem.k == highlightK_;
        painter.setPen(QPen(highlighted ? Palette::amberSoft() : QColor(69, 133, 136, 210), 1.0));
        painter.setBrush(highlighted ? QColor(215, 153, 33, 150) : QColor(69, 133, 136, 120));
        painter.drawRect(bar);
    }

    painter.restore();

    painter.setFont(monoFont(7.6));
    painter.setPen(Palette::muted());
    const int labelStep = count > 14 ? std::max(2, static_cast<int>(std::ceil(count / 8.0))) : 1;
    for (int index = 0; index < count; ++index) {
        if (index % labelStep != 0 && index != count - 1) {
            continue;
        }
        const double centre = plot.left() + (static_cast<double>(index) + 0.5) * slot;
        const QRectF label(centre - slot, plot.bottom() + 4.0, slot * 2.0, 14.0);
        painter.drawText(label, Qt::AlignHCenter | Qt::AlignTop,
                         QString::number(stems_[static_cast<std::size_t>(index)].k));
    }

    if (highlightK_ >= 0) {
        const auto it = std::find_if(stems_.begin(), stems_.end(),
                                     [this](const BarStem& stem) { return stem.k == highlightK_; });
        if (it != stems_.end()) {
            painter.setFont(monoFont(7.8, true));
            painter.setPen(Palette::amberSoft());
            const QString text = QStringLiteral("P(X = %1) = %2")
                                     .arg(it->k)
                                     .arg(it->mass, 0, 'f', 4);
            const QFontMetricsF metrics(painter.font());
            const double width = metrics.horizontalAdvance(text) + 14.0;
            const int index = static_cast<int>(std::distance(stems_.begin(), it));
            const double centre = plot.left() + (static_cast<double>(index) + 0.5) * slot;
            double left = centre - width / 2.0;
            left = std::clamp(left, plot.left() + 2.0, plot.right() - width - 2.0);
            const QRectF chip(left, plot.top() + 4.0, width, 17.0);
            painter.setPen(QPen(Palette::amberSoft(), 1.0));
            painter.setBrush(QColor(40, 40, 40, 220));
            painter.drawRoundedRect(chip, 3.0, 3.0);
            painter.setPen(Palette::amberSoft());
            painter.drawText(chip, Qt::AlignCenter, text);
        }
    }
}

void ProbabilityChart::paintEvent(QPaintEvent*) {
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing, true);
    painter.setRenderHint(QPainter::TextAntialiasing, true);
    painter.fillRect(rect(), Palette::panelDeep());

    const QRectF plot = QRectF(rect()).adjusted(48.0, 30.0, -16.0, -36.0);
    if (plot.width() < 60.0 || plot.height() < 50.0) {
        return;
    }
    if (!ready_) {
        paintEmpty(painter);
        return;
    }

    if (continuous_) {
        paintContinuous(painter, plot);
    } else {
        paintDiscrete(painter, plot);
    }
    paintAxis(painter, plot);
}

} // namespace sigmos::ui
