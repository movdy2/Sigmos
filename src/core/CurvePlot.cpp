#include "CurvePlot.h"

#include "Format.h"

#include <algorithm>
#include <cmath>

namespace math105 {
namespace {

constexpr double kTailSamples = 64.0;

ShadedRegion makeRegion(TestKind kind, double df, double peak, double from, double to,
                        double probability) {
    ShadedRegion region;
    region.probability = probability;
    if (!(to > from)) {
        return region;
    }
    region.points.push_back({from, 0.0});
    const int samples = static_cast<int>(kTailSamples);
    for (int i = 0; i <= samples; ++i) {
        const double x = from + (to - from) * static_cast<double>(i) / static_cast<double>(samples);
        region.points.push_back({x, curveDensity(kind, x, df) / peak});
    }
    region.points.push_back({to, 0.0});
    return region;
}

} // namespace

double curveDensity(TestKind kind, double x, double df) {
    return kind == TestKind::ZTest ? normalPdf(x) : studentTPdf(x, df);
}

CurvePlot buildCurvePlot(const TestResult& result, int samples) {
    CurvePlot plot;
    if (!result.ok || !(result.standardError > 0.0)) {
        return plot;
    }

    plot.ok = true;
    plot.kind = result.kind;
    plot.tail = result.tail;
    plot.df = result.df;
    plot.statistic = result.statistic;
    plot.criticalValue = result.criticalValue;
    plot.pValue = result.pValue;
    plot.alpha = result.alpha;
    plot.densityLabel = result.kind == TestKind::ZTest
                            ? "NORMAL Z"
                            : "STUDENT t (df = " + Format::fixed(result.df, 0) + ")";

    double range = result.kind == TestKind::ZTest ? 4.0 : (result.df < 6.0 ? 5.5 : 4.4);
    if (std::isfinite(result.statistic)) {
        range = std::max(range, std::fabs(result.statistic) + 0.9);
    }
    if (std::isfinite(result.criticalValue)) {
        range = std::max(range, result.criticalValue + 0.9);
    }
    range = std::min(range, 9.0);

    plot.xMin = -range;
    plot.xMax = range;
    plot.yMax = 1.0;

    samples = std::max(samples, 41);
    const double peak = curveDensity(result.kind, 0.0, result.df);
    plot.curve.reserve(static_cast<std::size_t>(samples));
    for (int i = 0; i < samples; ++i) {
        const double x = -range + 2.0 * range * static_cast<double>(i) /
                                      static_cast<double>(samples - 1);
        plot.curve.push_back({x, curveDensity(result.kind, x, result.df) / peak});
    }

    const auto cdfAt = [&result](double x) {
        return distributionCdf(result.kind, x, result.df);
    };

    const double statistic = std::isfinite(result.statistic) ? result.statistic : 0.0;
    const double clampedStatistic = std::clamp(statistic, -range, range);
    const double clampedCritical =
        std::isfinite(result.criticalValue) ? std::min(result.criticalValue, range) : range;

    // p-value shading: the area at least as extreme as the observed statistic.
    if (result.tail == Tail::TwoTailed) {
        const double boundary = std::min(std::fabs(statistic), range);
        if (boundary > 1.0e-9) {
            const double leftMass = cdfAt(-boundary);
            plot.pValueRegions.push_back(makeRegion(result.kind, result.df, peak, -range,
                                                    -boundary, leftMass));
            plot.pValueRegions.push_back(
                makeRegion(result.kind, result.df, peak, boundary, range, 1.0 - cdfAt(boundary)));
        }
    } else if (result.tail == Tail::RightTailed) {
        if (clampedStatistic < range) {
            plot.pValueRegions.push_back(makeRegion(result.kind, result.df, peak, clampedStatistic,
                                                    range, 1.0 - cdfAt(statistic)));
        }
    } else {
        if (clampedStatistic > -range) {
            plot.pValueRegions.push_back(makeRegion(result.kind, result.df, peak, -range,
                                                    clampedStatistic, cdfAt(statistic)));
        }
    }

    // Rejection region: beyond the critical value(s) for the chosen alpha.
    if (result.tail == Tail::TwoTailed) {
        const double leftMass = cdfAt(-clampedCritical);
        plot.rejectionRegions.push_back(
            makeRegion(result.kind, result.df, peak, -range, -clampedCritical, leftMass));
        plot.rejectionRegions.push_back(makeRegion(result.kind, result.df, peak, clampedCritical,
                                                   range, 1.0 - cdfAt(clampedCritical)));
    } else if (result.tail == Tail::RightTailed) {
        plot.rejectionRegions.push_back(makeRegion(result.kind, result.df, peak, clampedCritical,
                                                   range,
                                                   1.0 - cdfAt(clampedCritical)));
    } else {
        plot.rejectionRegions.push_back(
            makeRegion(result.kind, result.df, peak, -range, -clampedCritical,
                       cdfAt(-clampedCritical)));
    }

    return plot;
}

} // namespace math105
