#pragma once
// The rest of the MATH 105 inference syllabus: two-sample tests (Walpole 9e ch. 10), chi-square
// goodness-of-fit and independence, and simple linear regression (ch. 11).
// Qt-free and dependency-free, like the one-sample engine in Stats.h, so every result here is
// covered by the numeric tests and by the CLI without a GUI toolkit.
#include "Stats.h"

#include <string>
#include <vector>

namespace sigmos {

/// "REJECT H0" / "FAIL TO REJECT H0".
std::string decisionLabel(bool rejectNull);

// ------------------------------------------------------------------ two samples ------

struct TwoSampleSettings {
    double n1 = 12.0;
    double mean1 = 85.0;
    double spread1 = 4.0;   // sample s1
    double n2 = 10.0;
    double mean2 = 81.0;
    double spread2 = 5.0;   // sample s2
    double alpha = 0.05;
    Tail tail = Tail::TwoTailed;
    /// Pooled variance (equal spreads) or Welch (unequal spreads, fractional df).
    bool pooled = true;
};

struct TwoSampleResult {
    bool ok = false;
    std::vector<ValidationIssue> issues;

    bool pooled = true;
    double n1 = 0.0, mean1 = 0.0, spread1 = 0.0;
    double n2 = 0.0, mean2 = 0.0, spread2 = 0.0;
    double alpha = 0.0;
    Tail tail = Tail::TwoTailed;

    double difference = 0.0;      // mean1 - mean2
    double pooledSpread = 0.0;    // sp (pooled) or the Welch denominator's components
    double df = 0.0;
    double standardError = 0.0;
    double statistic = 0.0;
    double pValue = 1.0;
    double criticalValue = 0.0;
    double ciLower = 0.0, ciUpper = 0.0;
    double effectSize = 0.0;      // (mean1 - mean2) / sp, pooled spread in both variants
    bool rejectNull = false;
};

TwoSampleResult runTwoSampleTest(const TwoSampleSettings& settings);

/// Paired differences: `before` and `after` must have the same length.
TwoSampleResult runPairedTest(const std::vector<double>& before, const std::vector<double>& after,
                              double alpha, Tail tail);

// ------------------------------------------------------------------ chi-square -------

/// (O - E) / sqrt(E) per cell, the signed contribution the residuals table prints.
struct ChiSquareCell {
    double observed = 0.0;
    double expected = 0.0;
    double residual = 0.0;
};

struct ChiSquareResult {
    bool ok = false;
    std::vector<ValidationIssue> issues;

    int df = 0;
    double statistic = 0.0;
    double pValue = 1.0;
    double criticalValue = 0.0;
    double alpha = 0.05;
    bool rejectNull = false;
    std::vector<ChiSquareCell> cells;   // row-major
    int columns = 0;
};

ChiSquareResult chiSquareGoodnessOfFit(const std::vector<double>& observed,
                                       const std::vector<double>& expected, double alpha);

ChiSquareResult chiSquareIndependence(const std::vector<std::vector<double>>& table, double alpha);

/// CDF of the chi-square distribution, and its inverse.
double chiSquareCdf(double x, double df);
double chiSquareQuantile(double p, double df);

/// CDF of the F distribution with `df1` and `df2` degrees of freedom, and its inverse.
double fCdf(double x, double df1, double df2);
double fQuantile(double p, double df1, double df2);

// ------------------------------------------------------------------ ANOVA ------------

struct AnovaResult {
    bool ok = false;
    std::vector<ValidationIssue> issues;

    std::size_t groups = 0;
    std::size_t observations = 0;
    int dfBetween = 0;
    int dfWithin = 0;
    double ssBetween = 0.0;
    double ssWithin = 0.0;
    double msBetween = 0.0;
    double msWithin = 0.0;
    double f = 0.0;
    double pValue = 1.0;
    double criticalValue = 0.0;
    double alpha = 0.05;
    bool rejectNull = false;
    std::vector<double> means;   // one per group, in input order
};

/// One-way analysis of variance over two or more samples (`Walpole 9e` ch. 13).
AnovaResult anovaOneWay(const std::vector<std::vector<double>>& groups, double alpha);

// ------------------------------------------------------------------ regression -------

/// One line of the residuals table: the input pair, the fitted value on the least-squares line and
/// the deviation `e = y - yhat`, in input order (`Walpole 9e` ch. 11).
struct ResidualRow {
    double x = 0.0;
    double y = 0.0;
    double fitted = 0.0;
    double residual = 0.0;
};

struct RegressionResult {
    bool ok = false;
    std::vector<ValidationIssue> issues;

    std::size_t n = 0;
    double alpha = 0.05;
    double slope = 0.0;
    double intercept = 0.0;
    double r = 0.0;
    double rSquared = 0.0;
    double standardError = 0.0;      // s of the residuals, sqrt(SSE / (n - 2))
    double slopeStandardError = 0.0;
    double df = 0.0;
    double tStatistic = 0.0;
    double pValue = 1.0;
    double criticalValue = 0.0;
    double slopeCiLower = 0.0;
    double slopeCiUpper = 0.0;
    bool slopeSignificant = false;
    std::vector<ResidualRow> residuals;  // n rows, input order
};

RegressionResult linearRegression(const std::vector<double>& xs, const std::vector<double>& ys,
                                  double alpha);

/// y at `x` on the fitted line (0 with `result.ok == false`).
double predict(const RegressionResult& result, double x);

} // namespace sigmos
