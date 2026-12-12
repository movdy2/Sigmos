#include "Stats.h"

#include "Format.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <numbers>

namespace math105 {
namespace {

constexpr double kInfinity = std::numeric_limits<double>::infinity();
const double kSqrtTwo = std::sqrt(2.0);

double clamp01(double value) {
    return std::min(1.0, std::max(0.0, value));
}

bool isWholeNumber(double value) {
    return std::isfinite(value) && std::fabs(value - std::round(value)) <= 1e-9;
}

/// Continued fraction for the incomplete beta function (Lentz/Numerical Recipes).
double betaContinuedFraction(double a, double b, double x) {
    constexpr int kMaxIterations = 300;
    constexpr double kEpsilon = 3.0e-16;
    constexpr double kTiny = 1.0e-300;

    const double qab = a + b;
    const double qap = a + 1.0;
    const double qam = a - 1.0;
    double c = 1.0;
    double d = 1.0 - qab * x / qap;
    if (std::fabs(d) < kTiny) {
        d = kTiny;
    }
    d = 1.0 / d;
    double h = d;
    for (int m = 1; m <= kMaxIterations; ++m) {
        const int m2 = 2 * m;
        double aa = m * (b - m) * x / ((qam + m2) * (a + m2));
        d = 1.0 + aa * d;
        if (std::fabs(d) < kTiny) {
            d = kTiny;
        }
        c = 1.0 + aa / c;
        if (std::fabs(c) < kTiny) {
            c = kTiny;
        }
        d = 1.0 / d;
        h *= d * c;

        aa = -(a + m) * (qab + m) * x / ((a + m2) * (qap + m2));
        d = 1.0 + aa * d;
        if (std::fabs(d) < kTiny) {
            d = kTiny;
        }
        c = 1.0 + aa / c;
        if (std::fabs(c) < kTiny) {
            c = kTiny;
        }
        d = 1.0 / d;
        const double delta = d * c;
        h *= delta;
        if (std::fabs(delta - 1.0) < kEpsilon) {
            break;
        }
    }
    return h;
}

/// Regularised incomplete beta I_x(a, b).
double regularizedIncompleteBeta(double a, double b, double x) {
    if (!(x > 0.0)) {
        return 0.0;
    }
    if (x >= 1.0) {
        return 1.0;
    }
    const double logFactor = std::lgamma(a + b) - std::lgamma(a) - std::lgamma(b) +
                             a * std::log(x) + b * std::log1p(-x);
    const double factor = std::exp(logFactor);
    if (x < (a + 1.0) / (a + b + 2.0)) {
        return factor * betaContinuedFraction(a, b, x) / a;
    }
    return 1.0 - factor * betaContinuedFraction(b, a, 1.0 - x) / b;
}

} // namespace

const char* statisticName(TestKind kind) {
    return kind == TestKind::ZTest ? "z" : "t";
}

const char* testKindLabel(TestKind kind) {
    return kind == TestKind::ZTest ? "Z-TEST" : "T-TEST";
}

const char* tailName(Tail tail) {
    switch (tail) {
    case Tail::LeftTailed:
        return "left-tailed";
    case Tail::RightTailed:
        return "right-tailed";
    case Tail::TwoTailed:
        break;
    }
    return "two-tailed";
}

// ---------------------------------------------------------------- distributions

double normalPdf(double z) {
    return std::exp(-0.5 * z * z) / std::sqrt(2.0 * std::numbers::pi);
}

double normalCdf(double z) {
    return 0.5 * std::erfc(-z / kSqrtTwo);
}

double normalQuantile(double p) {
    if (!(p > 0.0)) {
        return -kInfinity;
    }
    if (!(p < 1.0)) {
        return kInfinity;
    }
    // The CDF is monotonic and smooth, so bisection is both robust and fast enough for an
    // interactive workbench (a few calls per keystroke, terminated at double precision).
    double low = -40.0;
    double high = 40.0;
    for (int i = 0; i < 200; ++i) {
        const double mid = 0.5 * (low + high);
        if (mid == low || mid == high) {
            break;
        }
        if (normalCdf(mid) < p) {
            low = mid;
        } else {
            high = mid;
        }
    }
    return 0.5 * (low + high);
}

double studentTPdf(double t, double df) {
    if (!(df > 0.0) || !std::isfinite(t)) {
        return 0.0;
    }
    const double logCoefficient =
        std::lgamma((df + 1.0) / 2.0) - std::lgamma(df / 2.0) - 0.5 * std::log(df * std::numbers::pi);
    return std::exp(logCoefficient - 0.5 * (df + 1.0) * std::log1p(t * t / df));
}

double studentTCdf(double t, double df) {
    if (!(df > 0.0)) {
        return 0.0;
    }
    if (t == 0.0) {
        return 0.5; // exact, and keeps the quantile at p = 0.5 free of cancellation noise
    }
    if (std::isinf(t)) {
        return t > 0.0 ? 1.0 : 0.0;
    }
    const double x = df / (df + t * t);
    const double halfTail = 0.5 * regularizedIncompleteBeta(df / 2.0, 0.5, x);
    return t >= 0.0 ? 1.0 - halfTail : halfTail;
}

double studentTQuantile(double p, double df) {
    if (!(p > 0.0)) {
        return -kInfinity;
    }
    if (!(p < 1.0)) {
        return kInfinity;
    }
    if (!(df > 0.0)) {
        return std::numeric_limits<double>::quiet_NaN();
    }
    if (p == 0.5) {
        return 0.0;
    }
    if (df > 1.0e7) {
        return normalQuantile(p);
    }
    double low = -1.0;
    double high = 1.0;
    while (studentTCdf(low, df) > p && low > -1.0e12) {
        low *= 2.0;
    }
    while (studentTCdf(high, df) < p && high < 1.0e12) {
        high *= 2.0;
    }
    for (int i = 0; i < 200; ++i) {
        const double mid = 0.5 * (low + high);
        if (mid == low || mid == high) {
            break;
        }
        if (studentTCdf(mid, df) < p) {
            low = mid;
        } else {
            high = mid;
        }
    }
    return 0.5 * (low + high);
}

double distributionPdf(TestKind kind, double x, double df) {
    return kind == TestKind::ZTest ? normalPdf(x) : studentTPdf(x, df);
}

double distributionCdf(TestKind kind, double x, double df) {
    return kind == TestKind::ZTest ? normalCdf(x) : studentTCdf(x, df);
}

double distributionQuantile(TestKind kind, double p, double df) {
    return kind == TestKind::ZTest ? normalQuantile(p) : studentTQuantile(p, df);
}

// ---------------------------------------------------------------- validation & test

std::vector<ValidationIssue> validate(const TestSettings& settings) {
    std::vector<ValidationIssue> issues;

    if (!isWholeNumber(settings.n) || settings.n < 1.0) {
        issues.push_back({"n", "Sample size n must be a whole number >= 1."});
    } else if (settings.kind == TestKind::TTest && settings.n < 2.0) {
        issues.push_back({"n", "A one-sample t-test needs n >= 2 so that df = n - 1 > 0."});
    }

    if (!std::isfinite(settings.mean)) {
        issues.push_back({"mean", "The sample mean x\u0304 must be a finite number."});
    }

    if (!std::isfinite(settings.spread) || settings.spread <= 0.0) {
        issues.push_back({"spread", settings.kind == TestKind::ZTest
                                        ? "The known standard deviation \u03c3 must be greater than 0."
                                        : "The sample standard deviation s must be greater than 0."});
    }

    if (!std::isfinite(settings.nullMean)) {
        issues.push_back({"nullMean", "The null mean \u03bc0 must be a finite number."});
    }

    if (!std::isfinite(settings.confidence) || settings.confidence <= 0.0 ||
        settings.confidence >= 1.0) {
        issues.push_back({"confidence", "The confidence level must lie strictly between 0 % and 100 %."});
    }

    if (!std::isfinite(settings.alpha) || settings.alpha <= 0.0 || settings.alpha >= 1.0) {
        issues.push_back({"alpha", "The significance level \u03b1 must lie strictly between 0 and 1."});
    }

    return issues;
}

TestResult runTest(const TestSettings& settings) {
    TestResult result;
    result.kind = settings.kind;
    result.tail = settings.tail;
    result.n = settings.n;
    result.mean = settings.mean;
    result.spread = settings.spread;
    result.nullMean = settings.nullMean;
    result.confidence = settings.confidence;
    result.alpha = settings.alpha;

    result.issues = validate(settings);
    if (!result.issues.empty()) {
        return result;
    }

    result.df = settings.n - 1.0;
    result.standardError = settings.spread / std::sqrt(settings.n);
    result.difference = settings.mean - settings.nullMean;
    result.statistic = result.difference / result.standardError;
    result.effectSize = result.difference / settings.spread;

    const double cdf = distributionCdf(settings.kind, result.statistic, result.df);
    switch (settings.tail) {
    case Tail::TwoTailed:
        result.pValue = clamp01(2.0 * std::min(cdf, 1.0 - cdf));
        break;
    case Tail::LeftTailed:
        result.pValue = clamp01(cdf);
        break;
    case Tail::RightTailed:
        result.pValue = clamp01(1.0 - cdf);
        break;
    }

    const double sideAlpha = settings.tail == Tail::TwoTailed ? settings.alpha / 2.0 : settings.alpha;
    result.criticalValue = distributionQuantile(settings.kind, 1.0 - sideAlpha, result.df);

    const double confidenceCritical =
        distributionQuantile(settings.kind, 0.5 + settings.confidence / 2.0, result.df);
    result.marginOfError = confidenceCritical * result.standardError;
    result.ciLower = settings.mean - result.marginOfError;
    result.ciUpper = settings.mean + result.marginOfError;

    result.rejectNull = result.pValue < settings.alpha;
    result.ok = std::isfinite(result.statistic) && std::isfinite(result.pValue) &&
                std::isfinite(result.criticalValue);
    return result;
}

// ---------------------------------------------------------------- presentation

std::string verdictLabel(const TestResult& result) {
    if (!result.ok) {
        return "NO RESULT";
    }
    return result.rejectNull ? "REJECT H0" : "FAIL TO REJECT H0";
}

std::string effectSizeLabel(double d) {
    const double magnitude = std::fabs(d);
    if (magnitude < 0.2) {
        return "negligible";
    }
    if (magnitude < 0.5) {
        return "small";
    }
    if (magnitude < 0.8) {
        return "medium";
    }
    return "large";
}

std::string interpretationText(const TestResult& result) {
    if (!result.ok) {
        return "Correct the highlighted inputs to produce a decision.";
    }

    std::string text = "At \u03b1 = " + Format::fixed(result.alpha, 3) + " the " +
                       tailName(result.tail) + " p-value " + Format::pValue(result.pValue);
    text += result.rejectNull ? " is below \u03b1, so H\u2080 is rejected."
                              : " is not below \u03b1, so H\u2080 is not rejected.";
    text += " The sample mean " + Format::fixed(result.mean, 3) + " differs from \u03bc\u2080 = " +
            Format::fixed(result.nullMean, 3) + " by " + Format::signedFixed(result.difference, 3) +
            " (" + statisticName(result.kind) + " = " + Format::fixed(result.statistic, 3) + ").";
    text += " Cohen's d = " + Format::fixed(result.effectSize, 2) + " indicates a " +
            effectSizeLabel(result.effectSize) + " effect.";
    return text;
}

} // namespace math105
