// Geometry checks for the sampling-distribution chart (still no Qt).
#include "CurvePlot.h"
#include "Stats.h"

#include <cmath>
#include <iostream>

namespace {

int failures = 0;

#define CHECK(condition)                                                                           \
    do {                                                                                           \
        if (!(condition)) {                                                                        \
            ++failures;                                                                            \
            std::cerr << "FAIL line " << __LINE__ << ": " #condition "\n";                         \
        }                                                                                          \
    } while (0)

bool near(double a, double b, double tolerance = 1e-6) {
    return std::fabs(a - b) <= tolerance;
}

double totalMass(const std::vector<math105::ShadedRegion>& regions) {
    double total = 0.0;
    for (const auto& region : regions) {
        total += region.probability;
    }
    return total;
}

math105::TestSettings labSettings(math105::Tail tail) {
    math105::TestSettings settings;
    settings.kind = math105::TestKind::TTest;
    settings.tail = tail;
    settings.n = 36.0;
    settings.mean = 82.4167;
    settings.spread = 9.6519;
    settings.nullMean = 78.0;
    settings.alpha = 0.05;
    return settings;
}

void testTwoTailedGeometry() {
    const math105::TestResult result = math105::runTest(labSettings(math105::Tail::TwoTailed));
    CHECK(result.ok);
    const math105::CurvePlot plot = math105::buildCurvePlot(result);

    CHECK(plot.ok);
    CHECK(plot.xMin < -3.0);
    CHECK(plot.xMax > 3.0);
    CHECK(near(plot.xMin, -plot.xMax, 1e-12));
    CHECK(plot.yMax == 1.0);
    CHECK(plot.curve.size() >= 41);
    CHECK(plot.densityLabel.find("STUDENT t") != std::string::npos);
    CHECK(plot.pValueRegions.size() == 2);
    CHECK(plot.rejectionRegions.size() == 2);

    double previous = plot.xMin - 1.0;
    double mode = 0.0;
    for (const auto& point : plot.curve) {
        CHECK(point.x > previous);
        CHECK(point.y >= 0.0);
        CHECK(point.y <= 1.0 + 1e-12);
        previous = point.x;
        mode = std::max(mode, point.y);
    }
    CHECK(near(mode, 1.0, 1e-12));

    // The shaded p areas integrate (through the CDF) to exactly the reported p-value.
    CHECK(near(totalMass(plot.pValueRegions), result.pValue, 1e-9));
    CHECK(near(totalMass(plot.rejectionRegions), result.alpha, 1e-9));

    // Each shaded polygon is closed along the baseline.
    for (const auto& region : plot.pValueRegions) {
        CHECK(region.points.size() > 3);
        CHECK(near(region.points.front().y, 0.0));
        CHECK(near(region.points.back().y, 0.0));
    }

    // Statistic lies inside the p-value boundaries.
    const double magnitude = std::fabs(result.statistic);
    CHECK(near(plot.pValueRegions[0].points.back().x, -magnitude, 1e-12));
}

void testOneTailedGeometry() {
    const math105::TestResult right = math105::runTest(labSettings(math105::Tail::RightTailed));
    const math105::CurvePlot rightPlot = math105::buildCurvePlot(right);
    CHECK(rightPlot.ok);
    CHECK(rightPlot.pValueRegions.size() == 1);
    CHECK(near(totalMass(rightPlot.pValueRegions), right.pValue, 1e-9));
    CHECK(near(totalMass(rightPlot.rejectionRegions), right.alpha, 1e-9));
    CHECK(rightPlot.pValueRegions.front().points.front().x > -0.01);

    const math105::TestResult left = math105::runTest(labSettings(math105::Tail::LeftTailed));
    const math105::CurvePlot leftPlot = math105::buildCurvePlot(left);
    CHECK(leftPlot.ok);
    CHECK(leftPlot.pValueRegions.size() == 1);
    CHECK(near(totalMass(leftPlot.pValueRegions), left.pValue, 1e-9));
    CHECK(near(leftPlot.pValueRegions.front().points.back().x, left.statistic, 1e-9));
}

void testZCurveAndEmptyStates() {
    math105::TestSettings settings;
    settings.kind = math105::TestKind::ZTest;
    settings.n = 25.0;
    settings.mean = 105.0;
    settings.spread = 15.0;
    settings.nullMean = 100.0;
    const math105::TestResult result = math105::runTest(settings);
    const math105::CurvePlot plot = math105::buildCurvePlot(result);
    CHECK(plot.ok);
    CHECK(plot.densityLabel == "NORMAL Z");
    CHECK(near(totalMass(plot.pValueRegions), result.pValue, 1e-9));

    const double peak = math105::curveDensity(math105::TestKind::ZTest, 0.0, 0.0);
    CHECK(near(peak, 0.3989422804014327, 1e-12));

    math105::TestSettings broken;
    broken.n = 0.0;
    const math105::TestResult bad = math105::runTest(broken);
    CHECK(!bad.ok);
    CHECK(!math105::buildCurvePlot(bad).ok);
}

void testOffScaleStatistic() {
    math105::TestSettings settings;
    settings.kind = math105::TestKind::ZTest;
    settings.n = 100.0;
    settings.mean = 10000.0;
    settings.spread = 1.0;
    settings.nullMean = 0.0;
    const math105::TestResult result = math105::runTest(settings);
    CHECK(result.ok);
    const math105::CurvePlot plot = math105::buildCurvePlot(result);
    CHECK(plot.ok);
    CHECK(plot.xMax <= 9.0);
    CHECK(std::isfinite(plot.curve.back().y));
    CHECK(plot.pValue < 1e-12);
}

} // namespace

int main() {
    testTwoTailedGeometry();
    testOneTailedGeometry();
    testZCurveAndEmptyStates();
    testOffScaleStatistic();

    if (failures == 0) {
        std::cout << "test_curve: all checks passed\n";
        return 0;
    }
    std::cerr << "test_curve: " << failures << " failure(s)\n";
    return 1;
}
