#include "Inference.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <numbers>

namespace sigmos {
namespace {

constexpr double kEpsilon = 1.0e-12;

ValidationIssue issue(const char* field, const char* message) {
    return ValidationIssue{field, message};
}

/// Two-sided p-value from a statistic and a tail, using the Student t CDF.
double tailPValue(double statistic, double df, Tail tail) {
    switch (tail) {
    case Tail::LeftTailed:
        return studentTCdf(statistic, df);
    case Tail::RightTailed:
        return 1.0 - studentTCdf(statistic, df);
    case Tail::TwoTailed:
    default:
        return 2.0 * (1.0 - studentTCdf(std::abs(statistic), df));
    }
}

/// Positive critical value for the tail: z_{1-alpha/2} for two tails, z_{1-alpha} otherwise.
double criticalFor(double alpha, double df, Tail tail) {
    const double p = tail == Tail::TwoTailed ? 1.0 - alpha / 2.0 : 1.0 - alpha;
    return studentTQuantile(p, df);
}

bool rejects(double statistic, double critical, Tail tail) {
    if (tail == Tail::TwoTailed) {
        return std::abs(statistic) > critical;
    }
    if (tail == Tail::LeftTailed) {
        return statistic < -critical;
    }
    return statistic > critical;
}

// ---------------------------------------------------------- regularised gamma -------

/// Series expansion of the lower regularised incomplete gamma, for x < a + 1.
double gammaSeries(double a, double x) {
    double sum = 1.0 / a;
    double term = sum;
    double ap = a;
    for (int i = 0; i < 10000; ++i) {
        ap += 1.0;
        term *= x / ap;
        sum += term;
        if (std::abs(term) < std::abs(sum) * kEpsilon) {
            break;
        }
    }
    return sum * std::exp(-x + a * std::log(x) - std::lgamma(a));
}

/// Continued fraction for the upper regularised incomplete gamma, for x >= a + 1 (Lentz).
double gammaContinuedFraction(double a, double x) {
    const double tiny = 1.0e-300;
    double b = x + 1.0 - a;
    double c = 1.0 / tiny;
    double d = 1.0 / b;
    double h = d;
    for (int i = 1; i <= 10000; ++i) {
        const double an = -static_cast<double>(i) * (static_cast<double>(i) - a);
        b += 2.0;
        d = an * d + b;
        if (std::abs(d) < tiny) {
            d = tiny;
        }
        c = b + an / c;
        if (std::abs(c) < tiny) {
            c = tiny;
        }
        d = 1.0 / d;
        const double delta = d * c;
        h *= delta;
        if (std::abs(delta - 1.0) < kEpsilon) {
            break;
        }
    }
    return std::exp(-x + a * std::log(x) - std::lgamma(a)) * h;
}

/// P(a, x): the lower regularised incomplete gamma.
double regularisedGamma(double a, double x) {
    if (x <= 0.0) {
        return 0.0;
    }
    if (x < a + 1.0) {
        return gammaSeries(a, x);
    }
    return 1.0 - gammaContinuedFraction(a, x);
}

/// Regularised incomplete beta I_x(a, b), the same series/continued-fraction pair Stats.cpp uses
/// for the Student t; F needs it too and both must agree to the last digit.
double betaContinuedFractionLocal(double a, double b, double x) {
    const double tiny = 1.0e-300;
    const double qab = a + b;
    const double qap = a + 1.0;
    const double qam = a - 1.0;
    double c = 1.0;
    double d = 1.0 - qab * x / qap;
    if (std::abs(d) < tiny) {
        d = tiny;
    }
    d = 1.0 / d;
    double h = d;
    for (int m = 1; m <= 10000; ++m) {
        const int m2 = 2 * m;
        double aa = static_cast<double>(m) * (b - static_cast<double>(m)) * x /
                    ((qam + static_cast<double>(m2)) * (a + static_cast<double>(m2)));
        d = 1.0 + aa * d;
        if (std::abs(d) < tiny) {
            d = tiny;
        }
        c = 1.0 + aa / c;
        if (std::abs(c) < tiny) {
            c = tiny;
        }
        d = 1.0 / d;
        h *= d * c;
        aa = -(a + static_cast<double>(m)) * (qab + static_cast<double>(m)) * x /
             ((a + static_cast<double>(m2)) * (qap + static_cast<double>(m2)));
        d = 1.0 + aa * d;
        if (std::abs(d) < tiny) {
            d = tiny;
        }
        c = 1.0 + aa / c;
        if (std::abs(c) < tiny) {
            c = tiny;
        }
        d = 1.0 / d;
        const double delta = d * c;
        h *= delta;
        if (std::abs(delta - 1.0) < 1.0e-14) {
            break;
        }
    }
    return h;
}

double regularisedBetaLocal(double a, double b, double x) {
    if (x <= 0.0) {
        return 0.0;
    }
    if (x >= 1.0) {
        return 1.0;
    }
    const double factor = std::exp(std::lgamma(a + b) - std::lgamma(a) - std::lgamma(b) +
                                   a * std::log(x) + b * std::log(1.0 - x));
    if (x < (a + 1.0) / (a + b + 2.0)) {
        return factor * betaContinuedFractionLocal(a, b, x) / a;
    }
    return 1.0 - factor * betaContinuedFractionLocal(b, a, 1.0 - x) / b;
}

} // namespace

std::string decisionLabel(bool rejectNull) {
    return rejectNull ? "REJECT H0" : "FAIL TO REJECT H0";
}

// ------------------------------------------------------------------ two samples ------

TwoSampleResult runTwoSampleTest(const TwoSampleSettings& settings) {
    TwoSampleResult result;
    result.pooled = settings.pooled;
    result.n1 = settings.n1;
    result.mean1 = settings.mean1;
    result.spread1 = settings.spread1;
    result.n2 = settings.n2;
    result.mean2 = settings.mean2;
    result.spread2 = settings.spread2;
    result.alpha = settings.alpha;
    result.tail = settings.tail;

    if (!(settings.n1 >= 2.0)) {
        result.issues.push_back(issue("n1", "n1 must be a whole number of at least 2."));
    }
    if (!(settings.n2 >= 2.0)) {
        result.issues.push_back(issue("n2", "n2 must be a whole number of at least 2."));
    }
    if (!(settings.spread1 > 0.0)) {
        result.issues.push_back(issue("s1", "s1 must be a positive number."));
    }
    if (!(settings.spread2 > 0.0)) {
        result.issues.push_back(issue("s2", "s2 must be a positive number."));
    }
    if (!(settings.alpha > 0.0 && settings.alpha < 1.0)) {
        result.issues.push_back(issue("alpha", "alpha must be between 0 and 1."));
    }
    if (!result.issues.empty()) {
        return result;
    }

    result.difference = settings.mean1 - settings.mean2;

    const double v1 = settings.spread1 * settings.spread1 / settings.n1;
    const double v2 = settings.spread2 * settings.spread2 / settings.n2;

    if (settings.pooled) {
        const double pooledVariance = ((settings.n1 - 1.0) * settings.spread1 * settings.spread1 +
                                       (settings.n2 - 1.0) * settings.spread2 * settings.spread2) /
                                      (settings.n1 + settings.n2 - 2.0);
        result.pooledSpread = std::sqrt(pooledVariance);
        result.df = settings.n1 + settings.n2 - 2.0;
        result.standardError = result.pooledSpread * std::sqrt(1.0 / settings.n1 +
                                                              1.0 / settings.n2);
        result.effectSize = result.difference / result.pooledSpread;
    } else {
        // Welch: the spreads stay separate and the degrees of freedom become fractional.
        result.standardError = std::sqrt(v1 + v2);
        const double numerator = (v1 + v2) * (v1 + v2);
        const double denominator = v1 * v1 / (settings.n1 - 1.0) + v2 * v2 / (settings.n2 - 1.0);
        result.df = numerator / denominator;
        const double pooledVariance =
            ((settings.n1 - 1.0) * settings.spread1 * settings.spread1 +
             (settings.n2 - 1.0) * settings.spread2 * settings.spread2) /
            (settings.n1 + settings.n2 - 2.0);
        result.pooledSpread = std::sqrt(pooledVariance);
        result.effectSize = result.difference / result.pooledSpread;
    }

    result.statistic = result.difference / result.standardError;
    result.pValue = tailPValue(result.statistic, result.df, settings.tail);
    result.criticalValue = criticalFor(settings.alpha, result.df, settings.tail);
    result.ciLower = result.difference - result.criticalValue * result.standardError;
    result.ciUpper = result.difference + result.criticalValue * result.standardError;
    result.rejectNull = result.pValue < settings.alpha;
    result.ok = true;
    return result;
}

TwoSampleResult runPairedTest(const std::vector<double>& before, const std::vector<double>& after,
                              double alpha, Tail tail) {
    TwoSampleResult result;
    result.tail = tail;
    result.alpha = alpha;

    if (before.size() != after.size()) {
        result.issues.push_back(issue("pairs", "the paired samples need the same number of rows."));
        return result;
    }
    if (before.size() < 2) {
        result.issues.push_back(issue("pairs", "a paired test needs at least two pairs."));
        return result;
    }
    if (!(alpha > 0.0 && alpha < 1.0)) {
        result.issues.push_back(issue("alpha", "alpha must be between 0 and 1."));
        return result;
    }

    const std::size_t n = before.size();
    double sum = 0.0;
    for (std::size_t i = 0; i < n; ++i) {
        sum += after[i] - before[i];
    }
    const double meanDifference = sum / static_cast<double>(n);

    double squares = 0.0;
    for (std::size_t i = 0; i < n; ++i) {
        const double d = (after[i] - before[i]) - meanDifference;
        squares += d * d;
    }
    const double spread = std::sqrt(squares / static_cast<double>(n - 1));

    result.n1 = static_cast<double>(n);
    result.n2 = static_cast<double>(n);
    result.mean1 = meanDifference;
    result.mean2 = 0.0;
    result.spread1 = spread;
    result.spread2 = spread;
    result.difference = meanDifference;
    result.pooledSpread = spread;
    result.df = static_cast<double>(n - 1);
    result.standardError = spread / std::sqrt(static_cast<double>(n));
    result.statistic = meanDifference / result.standardError;
    result.pValue = tailPValue(result.statistic, result.df, tail);
    result.criticalValue = criticalFor(alpha, result.df, tail);
    result.ciLower = meanDifference - result.criticalValue * result.standardError;
    result.ciUpper = meanDifference + result.criticalValue * result.standardError;
    result.effectSize = spread == 0.0 ? 0.0 : meanDifference / spread;
    result.rejectNull = result.pValue < alpha;
    result.ok = true;
    return result;
}

// ------------------------------------------------------------------ chi-square -------

double chiSquareCdf(double x, double df) {
    if (df <= 0.0) {
        return 0.0;
    }
    if (x <= 0.0) {
        return 0.0;
    }
    return regularisedGamma(df / 2.0, x / 2.0);
}

double chiSquareQuantile(double p, double df) {
    if (df <= 0.0 || p <= 0.0) {
        return 0.0;
    }
    if (p >= 1.0) {
        return std::numeric_limits<double>::infinity();
    }
    double low = 0.0;
    double high = std::max(10.0, df);
    while (chiSquareCdf(high, df) < p && high < 1.0e12) {
        high *= 2.0;
    }
    for (int i = 0; i < 200; ++i) {
        const double mid = 0.5 * (low + high);
        if (chiSquareCdf(mid, df) < p) {
            low = mid;
        } else {
            high = mid;
        }
    }
    return 0.5 * (low + high);
}

namespace {

ChiSquareResult finishChiSquare(const std::vector<ChiSquareCell>& cells, int df, double alpha) {
    ChiSquareResult result;
    result.cells = cells;
    result.df = df;
    result.alpha = alpha;

    double statistic = 0.0;
    for (const ChiSquareCell& cell : cells) {
        statistic += (cell.observed - cell.expected) * (cell.observed - cell.expected) /
                     cell.expected;
    }
    result.statistic = statistic;
    result.pValue = 1.0 - chiSquareCdf(statistic, static_cast<double>(df));
    result.criticalValue = chiSquareQuantile(1.0 - alpha, static_cast<double>(df));
    result.rejectNull = result.pValue < alpha;
    for (ChiSquareCell& cell : result.cells) {
        cell.residual = (cell.observed - cell.expected) / std::sqrt(cell.expected);
    }
    result.ok = true;
    return result;
}

} // namespace

ChiSquareResult chiSquareGoodnessOfFit(const std::vector<double>& observed,
                                       const std::vector<double>& expected, double alpha) {
    ChiSquareResult result;
    if (observed.size() != expected.size() || observed.empty()) {
        result.issues.push_back(
            issue("counts", "observed and expected counts must be the same length."));
        return result;
    }
    if (observed.size() < 2) {
        result.issues.push_back(issue("counts", "a goodness-of-fit test needs at least two cells."));
        return result;
    }
    if (!(alpha > 0.0 && alpha < 1.0)) {
        result.issues.push_back(issue("alpha", "alpha must be between 0 and 1."));
        return result;
    }

    std::vector<ChiSquareCell> cells;
    for (std::size_t i = 0; i < observed.size(); ++i) {
        if (!(expected[i] > 0.0)) {
            result.issues.push_back(issue("expected", "every expected count must be positive."));
            return result;
        }
        if (observed[i] < 0.0) {
            result.issues.push_back(issue("observed", "an observed count cannot be negative."));
            return result;
        }
        cells.push_back(ChiSquareCell{observed[i], expected[i], 0.0});
    }
    return finishChiSquare(cells, static_cast<int>(observed.size()) - 1, alpha);
}

ChiSquareResult chiSquareIndependence(const std::vector<std::vector<double>>& table, double alpha) {
    ChiSquareResult result;
    if (table.size() < 2) {
        result.issues.push_back(issue("table", "a contingency table needs at least two rows."));
        return result;
    }
    const std::size_t columns = table.front().size();
    if (columns < 2) {
        result.issues.push_back(issue("table", "a contingency table needs at least two columns."));
        return result;
    }
    for (const auto& row : table) {
        if (row.size() != columns) {
            result.issues.push_back(issue("table", "every row needs the same number of cells."));
            return result;
        }
        for (const double value : row) {
            if (value < 0.0) {
                result.issues.push_back(issue("table", "a cell cannot be negative."));
                return result;
            }
        }
    }
    if (!(alpha > 0.0 && alpha < 1.0)) {
        result.issues.push_back(issue("alpha", "alpha must be between 0 and 1."));
        return result;
    }

    std::vector<double> rowTotals(table.size(), 0.0);
    std::vector<double> columnTotals(columns, 0.0);
    double total = 0.0;
    for (std::size_t r = 0; r < table.size(); ++r) {
        for (std::size_t c = 0; c < columns; ++c) {
            rowTotals[r] += table[r][c];
            columnTotals[c] += table[r][c];
            total += table[r][c];
        }
    }
    if (!(total > 0.0)) {
        result.issues.push_back(issue("table", "the table has no observations."));
        return result;
    }

    std::vector<ChiSquareCell> cells;
    cells.reserve(table.size() * columns);
    for (std::size_t r = 0; r < table.size(); ++r) {
        for (std::size_t c = 0; c < columns; ++c) {
            const double expected = rowTotals[r] * columnTotals[c] / total;
            if (!(expected > 0.0)) {
                result.issues.push_back(issue("table", "a row or column total is zero."));
                return result;
            }
            cells.push_back(ChiSquareCell{table[r][c], expected, 0.0});
        }
    }

    const int df = static_cast<int>(table.size() - 1) * static_cast<int>(columns - 1);
    result = finishChiSquare(cells, df, alpha);
    result.columns = static_cast<int>(columns);
    return result;
}

double fCdf(double x, double df1, double df2) {
    if (df1 <= 0.0 || df2 <= 0.0 || x <= 0.0) {
        return 0.0;
    }
    const double z = df1 * x / (df1 * x + df2);
    return regularisedBetaLocal(df1 / 2.0, df2 / 2.0, z);
}

double fQuantile(double p, double df1, double df2) {
    if (df1 <= 0.0 || df2 <= 0.0 || p <= 0.0) {
        return 0.0;
    }
    if (p >= 1.0) {
        return std::numeric_limits<double>::infinity();
    }
    double low = 0.0;
    double high = 10.0;
    while (fCdf(high, df1, df2) < p && high < 1.0e12) {
        high *= 2.0;
    }
    for (int i = 0; i < 200; ++i) {
        const double mid = 0.5 * (low + high);
        if (fCdf(mid, df1, df2) < p) {
            low = mid;
        } else {
            high = mid;
        }
    }
    return 0.5 * (low + high);
}

// ------------------------------------------------------------------ ANOVA ------------

AnovaResult anovaOneWay(const std::vector<std::vector<double>>& groups, double alpha) {
    AnovaResult result;
    result.alpha = alpha;
    result.groups = groups.size();

    if (groups.size() < 2) {
        result.issues.push_back(issue("groups", "an ANOVA needs at least two groups."));
        return result;
    }
    if (!(alpha > 0.0 && alpha < 1.0)) {
        result.issues.push_back(issue("alpha", "alpha must be between 0 and 1."));
        return result;
    }

    std::size_t total = 0;
    for (const auto& group : groups) {
        if (group.size() < 2) {
            result.issues.push_back(issue("groups", "every group needs at least two values."));
            return result;
        }
        total += group.size();
    }
    if (total <= groups.size()) {
        result.issues.push_back(issue("groups", "the samples carry no variation to test."));
        return result;
    }

    double grandTotal = 0.0;
    for (const auto& group : groups) {
        for (const double value : group) {
            grandTotal += value;
        }
    }
    const double grandMean = grandTotal / static_cast<double>(total);

    double ssBetween = 0.0;
    double ssWithin = 0.0;
    for (const auto& group : groups) {
        double sum = 0.0;
        for (const double value : group) {
            sum += value;
        }
        const double mean = sum / static_cast<double>(group.size());
        result.means.push_back(mean);
        ssBetween += static_cast<double>(group.size()) * (mean - grandMean) * (mean - grandMean);
        for (const double value : group) {
            ssWithin += (value - mean) * (value - mean);
        }
    }

    result.observations = total;
    result.dfBetween = static_cast<int>(groups.size()) - 1;
    result.dfWithin = static_cast<int>(total) - static_cast<int>(groups.size());
    result.ssBetween = ssBetween;
    result.ssWithin = ssWithin;
    result.msBetween = ssBetween / static_cast<double>(result.dfBetween);
    result.msWithin = ssWithin / static_cast<double>(result.dfWithin);

    if (!(result.msWithin > 0.0)) {
        result.issues.push_back(issue("groups", "every group has the same value: no variance."));
        return result;
    }

    result.f = result.msBetween / result.msWithin;
    result.pValue = 1.0 - fCdf(result.f, static_cast<double>(result.dfBetween),
                               static_cast<double>(result.dfWithin));
    result.criticalValue = fQuantile(1.0 - alpha, static_cast<double>(result.dfBetween),
                                     static_cast<double>(result.dfWithin));
    result.rejectNull = result.pValue < alpha;
    result.ok = true;
    return result;
}

// ------------------------------------------------------------------ regression -------

RegressionResult linearRegression(const std::vector<double>& xs, const std::vector<double>& ys,
                                  double alpha) {
    RegressionResult result;
    result.alpha = alpha;

    if (xs.size() != ys.size()) {
        result.issues.push_back(issue("data", "x and y need the same number of rows."));
        return result;
    }
    if (xs.size() < 3) {
        result.issues.push_back(issue("data", "a regression needs at least three points."));
        return result;
    }
    if (!(alpha > 0.0 && alpha < 1.0)) {
        result.issues.push_back(issue("alpha", "alpha must be between 0 and 1."));
        return result;
    }

    const auto n = static_cast<double>(xs.size());
    double sumX = 0.0;
    double sumY = 0.0;
    for (std::size_t i = 0; i < xs.size(); ++i) {
        sumX += xs[i];
        sumY += ys[i];
    }
    const double meanX = sumX / n;
    const double meanY = sumY / n;

    double sxx = 0.0;
    double syy = 0.0;
    double sxy = 0.0;
    for (std::size_t i = 0; i < xs.size(); ++i) {
        const double dx = xs[i] - meanX;
        const double dy = ys[i] - meanY;
        sxx += dx * dx;
        syy += dy * dy;
        sxy += dx * dy;
    }
    if (!(sxx > 0.0)) {
        result.issues.push_back(issue("x", "the x values are all the same."));
        return result;
    }

    result.n = xs.size();
    result.slope = sxy / sxx;
    result.intercept = meanY - result.slope * meanX;
    result.r = syy > 0.0 ? sxy / std::sqrt(sxx * syy) : 0.0;
    result.rSquared = result.r * result.r;
    result.df = n - 2.0;

    double sse = 0.0;
    result.residuals.reserve(xs.size());
    for (std::size_t i = 0; i < xs.size(); ++i) {
        const double fitted = result.intercept + result.slope * xs[i];
        const double deviation = ys[i] - fitted;
        sse += deviation * deviation;
        result.residuals.push_back(ResidualRow{xs[i], ys[i], fitted, deviation});
    }
    result.standardError = std::sqrt(sse / result.df);
    result.slopeStandardError =
        sxx > 0.0 ? result.standardError / std::sqrt(sxx) : 0.0;
    result.tStatistic =
        result.slopeStandardError > 0.0 ? result.slope / result.slopeStandardError : 0.0;
    result.pValue = tailPValue(result.tStatistic, result.df, Tail::TwoTailed);
    result.criticalValue = criticalFor(alpha, result.df, Tail::TwoTailed);
    result.slopeCiLower = result.slope - result.criticalValue * result.slopeStandardError;
    result.slopeCiUpper = result.slope + result.criticalValue * result.slopeStandardError;
    result.slopeSignificant = result.pValue < alpha;
    result.ok = true;
    return result;
}

double predict(const RegressionResult& result, double x) {
    if (!result.ok) {
        return 0.0;
    }
    return result.intercept + result.slope * x;
}

} // namespace sigmos
