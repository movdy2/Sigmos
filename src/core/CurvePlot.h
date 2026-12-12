#pragma once
// Geometry for the sampling-distribution chart. Qt-free: the widget only scales these
// points into pixels, and the tests can check the shading without opening a window.
#include "Stats.h"

#include <string>
#include <vector>

namespace math105 {

struct CurvePoint {
    double x = 0.0;
    /// Normalised density: the mode of the curve is exactly 1.
    double y = 0.0;
};

struct ShadedRegion {
    /// Closed polygon: baseline -> density samples -> baseline.
    std::vector<CurvePoint> points;
    /// Exact probability mass of the region (from the CDF, not the polygon area).
    double probability = 0.0;
};

struct CurvePlot {
    bool ok = false;
    double xMin = -4.0;
    double xMax = 4.0;
    double yMax = 1.0;

    std::vector<CurvePoint> curve;
    std::vector<ShadedRegion> pValueRegions;
    std::vector<ShadedRegion> rejectionRegions;

    double statistic = 0.0;
    double criticalValue = 0.0;
    double pValue = 1.0;
    double alpha = 0.05;
    TestKind kind = TestKind::TTest;
    Tail tail = Tail::TwoTailed;
    double df = 0.0;
    std::string densityLabel; // "NORMAL Z" / "STUDENT t (df = 35)"
};

double curveDensity(TestKind kind, double x, double df);

/// Builds the sampling curve for a finished test. For a two-tailed test the p-value
/// shading is split into the two tails; the stored `probability` values sum to p.
CurvePlot buildCurvePlot(const TestResult& result, int samples = 241);

} // namespace math105
