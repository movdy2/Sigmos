#include "Distributions.h"

#include "Inference.h"
#include "Stats.h"

#include "Format.h"
#include "Stats.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <cstdint>
#include <sstream>

namespace sigmos {
namespace {

constexpr double kSqrtTwoPi = 2.5066282746310002;

double logFactorial(int k) {
    if (k < 0) {
        return 0.0;
    }
    return std::lgamma(static_cast<double>(k) + 1.0);
}

/// xorshift64* - small, deterministic and identical on every platform.
class Rng {
public:
    explicit Rng(std::uint64_t seed) : state_(seed == 0 ? 0x9e3779b97f4a7c15ull : seed) {}

    double uniform() {
        state_ ^= state_ >> 12;
        state_ ^= state_ << 25;
        state_ ^= state_ >> 27;
        const std::uint64_t value = state_ * 0x2545f4914f6cdd1dull;
        return static_cast<double>(value >> 11) * (1.0 / 9007199254740992.0);
    }

    double normal() {
        double u1 = uniform();
        if (u1 < 1e-12) {
            u1 = 1e-12;
        }
        const double u2 = uniform();
        return std::sqrt(-2.0 * std::log(u1)) * std::cos(6.283185307179586 * u2);
    }

    int binomial(int n, double p) {
        int successes = 0;
        for (int i = 0; i < n; ++i) {
            if (uniform() < p) {
                ++successes;
            }
        }
        return successes;
    }

    int poisson(double lambda) {
        // Knuth's method; lambda stays small in the lab, and the loop is bounded anyway.
        const double limit = std::exp(-lambda);
        double product = 1.0;
        int k = 0;
        do {
            ++k;
            product *= uniform();
        } while (product > limit && k < 10000);
        return k - 1;
    }

private:
    std::uint64_t state_;
};

bool isContinuousAtAll(DistributionKind kind) {
    return kind != DistributionKind::Binomial && kind != DistributionKind::Poisson;
}

bool isWhole(double value) {
    return std::isfinite(value) && std::fabs(value - std::floor(value + 0.5)) < 1e-9;
}

} // namespace

bool isDiscrete(DistributionKind kind) {
    return kind == DistributionKind::Binomial || kind == DistributionKind::Poisson;
}

const char* distributionName(DistributionKind kind) {
    switch (kind) {
    case DistributionKind::Normal:
        return "Normal";
    case DistributionKind::Binomial:
        return "Binomial";
    case DistributionKind::Poisson:
        return "Poisson";
    case DistributionKind::Exponential:
        return "Exponential";
    case DistributionKind::Uniform:
        return "Uniform";
    case DistributionKind::Gamma:
        return "Gamma";
    case DistributionKind::StudentT:
        return "Student t";
    case DistributionKind::ChiSquare:
        return "Chi-square";
    case DistributionKind::F:
        return "F";
    }
    return "Normal";
}

const char* distributionToken(DistributionKind kind) {
    switch (kind) {
    case DistributionKind::Normal:
        return "normal";
    case DistributionKind::Binomial:
        return "binomial";
    case DistributionKind::Poisson:
        return "poisson";
    case DistributionKind::Exponential:
        return "exponential";
    case DistributionKind::Uniform:
        return "uniform";
    case DistributionKind::Gamma:
        return "gamma";
    case DistributionKind::StudentT:
        return "t";
    case DistributionKind::ChiSquare:
        return "chisquare";
    case DistributionKind::F:
        return "f";
    }
    return "normal";
}

bool parseDistributionToken(const std::string& token, DistributionKind& out) {
    if (token == "normal" || token == "norm" || token == "gauss" || token == "gaussian") {
        out = DistributionKind::Normal;
        return true;
    }
    if (token == "binomial" || token == "binom") {
        out = DistributionKind::Binomial;
        return true;
    }
    if (token == "poisson") {
        out = DistributionKind::Poisson;
        return true;
    }
    if (token == "exponential" || token == "exp") {
        out = DistributionKind::Exponential;
        return true;
    }
    if (token == "uniform") {
        out = DistributionKind::Uniform;
        return true;
    }
    if (token == "gamma") {
        out = DistributionKind::Gamma;
        return true;
    }
    if (token == "t" || token == "student" || token == "studentt") {
        out = DistributionKind::StudentT;
        return true;
    }
    if (token == "chisquare" || token == "chi2" || token == "chi") {
        out = DistributionKind::ChiSquare;
        return true;
    }
    if (token == "f" || token == "fisher") {
        out = DistributionKind::F;
        return true;
    }
    return false;
}

DistributionStats distributionStats(const DistributionSpec& spec) {
    DistributionStats stats;
    switch (spec.kind) {
    case DistributionKind::Normal:
        stats.mean = spec.mean;
        stats.variance = spec.spread * spec.spread;
        break;
    case DistributionKind::Binomial:
        stats.mean = spec.trials * spec.probability;
        stats.variance = spec.trials * spec.probability * (1.0 - spec.probability);
        break;
    case DistributionKind::Poisson:
        stats.mean = spec.rate;
        stats.variance = spec.rate;
        break;
    case DistributionKind::Exponential:
        stats.mean = 1.0 / spec.rate;
        stats.variance = stats.mean * stats.mean;
        break;
    case DistributionKind::Uniform:
        stats.mean = (spec.lower + spec.upper) / 2.0;
        stats.variance = (spec.upper - spec.lower) * (spec.upper - spec.lower) / 12.0;
        break;
    case DistributionKind::Gamma:
        stats.mean = spec.shape / spec.rate;
        stats.variance = spec.shape / (spec.rate * spec.rate);
        break;
    case DistributionKind::StudentT:
        stats.mean = 0.0;
        stats.variance = spec.degrees > 2.0 ? spec.degrees / (spec.degrees - 2.0)
                                            : std::numeric_limits<double>::infinity();
        break;
    case DistributionKind::ChiSquare:
        stats.mean = spec.degrees;
        stats.variance = 2.0 * spec.degrees;
        break;
    case DistributionKind::F:
        stats.mean = spec.degrees2 > 2.0 ? spec.degrees2 / (spec.degrees2 - 2.0)
                                         : std::numeric_limits<double>::infinity();
        if (spec.degrees2 > 4.0) {
            const double d1 = spec.degrees;
            const double d2 = spec.degrees2;
            stats.variance = 2.0 * d2 * d2 * (d1 + d2 - 2.0) /
                             (d1 * (d2 - 2.0) * (d2 - 2.0) * (d2 - 4.0));
        } else {
            stats.variance = std::numeric_limits<double>::infinity();
        }
        break;
    }
    stats.sd = std::sqrt(std::max(0.0, stats.variance));
    return stats;
}

std::vector<std::string> validateDistribution(const DistributionSpec& spec) {
    std::vector<std::string> issues;
    switch (spec.kind) {
    case DistributionKind::Normal:
        if (!std::isfinite(spec.mean)) {
            issues.push_back("The population mean mu must be a finite number.");
        }
        if (!std::isfinite(spec.spread) || spec.spread <= 0.0) {
            issues.push_back("The standard deviation sigma must be greater than 0.");
        }
        break;
    case DistributionKind::Binomial:
        if (spec.trials < 1) {
            issues.push_back("The number of trials n must be a whole number >= 1.");
        }
        if (!(spec.probability > 0.0 && spec.probability < 1.0)) {
            issues.push_back("The success probability p must lie strictly between 0 and 1.");
        }
        break;
    case DistributionKind::Poisson:
        if (!std::isfinite(spec.rate) || spec.rate <= 0.0) {
            issues.push_back("The rate lambda must be greater than 0.");
        }
        break;
    case DistributionKind::Exponential:
        if (!std::isfinite(spec.rate) || spec.rate <= 0.0) {
            issues.push_back("The rate lambda must be greater than 0.");
        }
        break;
    case DistributionKind::Uniform:
        if (!std::isfinite(spec.lower) || !std::isfinite(spec.upper) || spec.upper <= spec.lower) {
            issues.push_back("The upper bound b must be greater than the lower bound a.");
        }
        break;
    case DistributionKind::Gamma:
        if (!std::isfinite(spec.shape) || spec.shape <= 0.0) {
            issues.push_back("The shape alpha must be greater than 0.");
        }
        if (!std::isfinite(spec.rate) || spec.rate <= 0.0) {
            issues.push_back("The rate beta must be greater than 0.");
        }
        break;
    case DistributionKind::StudentT:
    case DistributionKind::ChiSquare:
        if (!std::isfinite(spec.degrees) || spec.degrees <= 0.0) {
            issues.push_back("The degrees of freedom must be greater than 0.");
        }
        break;
    case DistributionKind::F:
        if (!std::isfinite(spec.degrees) || spec.degrees <= 0.0) {
            issues.push_back("The numerator degrees of freedom must be greater than 0.");
        }
        if (!std::isfinite(spec.degrees2) || spec.degrees2 <= 0.0) {
            issues.push_back("The denominator degrees of freedom must be greater than 0.");
        }
        break;
    }
    return issues;
}

double normalDensity(double mu, double sigma, double x) {
    if (!(sigma > 0.0)) {
        return 0.0;
    }
    const double z = (x - mu) / sigma;
    return std::exp(-0.5 * z * z) / (sigma * kSqrtTwoPi);
}

double normalCdf(double mu, double sigma, double x) {
    if (!(sigma > 0.0)) {
        return 0.0;
    }
    return sigmos::normalCdf((x - mu) / sigma);
}

double normalQuantile(double p, double mu, double sigma) {
    return mu + sigma * sigmos::normalQuantile(p);
}

double binomialMass(int n, double p, int k) {
    if (n < 1 || k < 0 || k > n || !(p > 0.0 && p < 1.0)) {
        return 0.0;
    }
    const double logMass = logFactorial(n) - logFactorial(k) - logFactorial(n - k) +
                           k * std::log(p) + (n - k) * std::log(1.0 - p);
    return std::exp(logMass);
}

double binomialCdf(int n, double p, int k) {
    if (k < 0) {
        return 0.0;
    }
    if (k >= n) {
        return 1.0;
    }
    double total = 0.0;
    for (int i = 0; i <= k; ++i) {
        total += binomialMass(n, p, i);
    }
    return std::min(1.0, total);
}

double poissonMass(double lambda, int k) {
    if (!(lambda > 0.0) || k < 0) {
        return 0.0;
    }
    return std::exp(-lambda + k * std::log(lambda) - logFactorial(k));
}

double poissonCdf(double lambda, int k) {
    if (k < 0) {
        return 0.0;
    }
    double total = 0.0;
    for (int i = 0; i <= k; ++i) {
        total += poissonMass(lambda, i);
    }
    return std::min(1.0, total);
}

double probabilityAt(const DistributionSpec& spec, double x) {
    switch (spec.kind) {
    case DistributionKind::Normal:
        return normalDensity(spec.mean, spec.spread, x);
    case DistributionKind::Binomial:
        return binomialMass(spec.trials, spec.probability, static_cast<int>(std::lround(x)));
    case DistributionKind::Poisson:
        return poissonMass(spec.rate, static_cast<int>(std::lround(x)));
    case DistributionKind::Exponential:
        return x < 0.0 ? 0.0 : spec.rate * std::exp(-spec.rate * x);
    case DistributionKind::Uniform:
        return x < spec.lower || x > spec.upper ? 0.0 : 1.0 / (spec.upper - spec.lower);
    case DistributionKind::Gamma: {
        if (x < 0.0) {
            return 0.0;
        }
        if (x == 0.0) {
            return spec.shape < 1.0 ? std::numeric_limits<double>::infinity()
                   : spec.shape == 1.0
                       ? spec.rate
                       : 0.0;
        }
        return std::exp(spec.shape * std::log(spec.rate) + (spec.shape - 1.0) * std::log(x) -
                        spec.rate * x - std::lgamma(spec.shape));
    }
    case DistributionKind::StudentT:
        return sigmos::studentTPdf(x, spec.degrees);
    case DistributionKind::ChiSquare: {
        if (x < 0.0) {
            return 0.0;
        }
        const double half = spec.degrees / 2.0;
        if (x == 0.0) {
            return half < 1.0 ? std::numeric_limits<double>::infinity()
                   : half == 1.0
                       ? 0.5
                       : 0.0;
        }
        return std::exp((half - 1.0) * std::log(x) - x / 2.0 - half * std::log(2.0) -
                        std::lgamma(half));
    }
    case DistributionKind::F: {
        if (x <= 0.0) {
            return 0.0;
        }
        const double d1 = spec.degrees;
        const double d2 = spec.degrees2;
        const double logBeta = std::lgamma(d1 / 2.0) + std::lgamma(d2 / 2.0) -
                               std::lgamma((d1 + d2) / 2.0);
        return std::exp((d1 / 2.0) * std::log(d1 / d2) + (d1 / 2.0 - 1.0) * std::log(x) -
                        ((d1 + d2) / 2.0) * std::log(1.0 + d1 * x / d2) - logBeta);
    }
    }
    return 0.0;
}

double cumulativeAt(const DistributionSpec& spec, double x) {
    switch (spec.kind) {
    case DistributionKind::Normal:
        return normalCdf(spec.mean, spec.spread, x);
    case DistributionKind::Binomial:
        return binomialCdf(spec.trials, spec.probability, static_cast<int>(std::floor(x + 1e-9)));
    case DistributionKind::Poisson:
        return poissonCdf(spec.rate, static_cast<int>(std::floor(x + 1e-9)));
    case DistributionKind::Exponential:
        return x <= 0.0 ? 0.0 : 1.0 - std::exp(-spec.rate * x);
    case DistributionKind::Uniform:
        if (x <= spec.lower) {
            return 0.0;
        }
        if (x >= spec.upper) {
            return 1.0;
        }
        return (x - spec.lower) / (spec.upper - spec.lower);
    case DistributionKind::Gamma:
        return x <= 0.0 ? 0.0 : sigmos::chiSquareCdf(2.0 * spec.rate * x, 2.0 * spec.shape);
    case DistributionKind::StudentT:
        return sigmos::studentTCdf(x, spec.degrees);
    case DistributionKind::ChiSquare:
        return sigmos::chiSquareCdf(x, spec.degrees);
    case DistributionKind::F:
        return sigmos::fCdf(x, spec.degrees, spec.degrees2);
    }
    return 0.0;
}

double distributionQuantile(const DistributionSpec& spec, double p) {
    if (!(p > 0.0 && p < 1.0)) {
        return 0.0;
    }
    switch (spec.kind) {
    case DistributionKind::Normal:
        return normalQuantile(p, spec.mean, spec.spread);
    case DistributionKind::Uniform:
        return spec.lower + p * (spec.upper - spec.lower);
    case DistributionKind::StudentT:
        return sigmos::studentTQuantile(p, spec.degrees);
    default:
        break;
    }
    if (!isContinuousAtAll(spec.kind)) {
        return 0.0;
    }
    // The positive continuous kinds (exponential, gamma, chi-square, F) are monotone, so a
    // bisection on the CDF is exact to double precision and needs no special functions.
    double low = 0.0;
    double high = 1.0;
    while (cumulativeAt(spec, high) < p && high < 1.0e12) {
        high *= 2.0;
    }
    for (int i = 0; i < 200; ++i) {
        const double mid = 0.5 * (low + high);
        if (cumulativeAt(spec, mid) < p) {
            low = mid;
        } else {
            high = mid;
        }
    }
    return 0.5 * (low + high);
}

ProbabilityResult evaluateProbability(const DistributionSpec& spec, double x) {
    ProbabilityResult result;
    result.spec = spec;
    result.x = x;
    result.issues = validateDistribution(spec);
    if (!std::isfinite(x)) {
        result.issues.push_back("The query point x must be a finite number.");
    }
    if (isDiscrete(spec.kind) && isWhole(x) && x < 0.0) {
        result.issues.push_back("A discrete query point cannot be negative.");
    }
    if (spec.kind == DistributionKind::Binomial && isWhole(x) && x > spec.trials) {
        result.issues.push_back("The query point k cannot exceed the number of trials n.");
    }
    if (!result.issues.empty()) {
        return result;
    }

    if (isDiscrete(spec.kind) && !isWhole(x)) {
        result.issues.push_back("A discrete distribution needs a whole-number query point k.");
        return result;
    }

    result.stats = distributionStats(spec);
    result.density = probabilityAt(spec, x);
    result.lowerTail = cumulativeAt(spec, x);
    result.upperTail = std::max(0.0, 1.0 - result.lowerTail);
    // For a continuous kind P(X < x) and P(X <= x) agree; only the discrete kinds subtract the mass.
    result.strictLower = isDiscrete(spec.kind)
                             ? std::max(0.0, result.lowerTail - result.density)
                             : result.lowerTail;
    result.complement = 1.0 - result.lowerTail;
    result.ok = true;
    return result;
}

std::vector<PlotPoint> densityCurve(const DistributionSpec& spec, int sigmaSpan, int points) {
    std::vector<PlotPoint> curve;
    if (!isContinuousAtAll(spec.kind)) {
        return curve;
    }
    const int count = std::max(3, points);

    double low = 0.0;
    double high = 1.0;
    if (spec.kind == DistributionKind::Normal) {
        if (!(spec.spread > 0.0)) {
            return curve;
        }
        const int span = std::max(1, sigmaSpan);
        low = spec.mean - span * spec.spread;
        high = spec.mean + span * spec.spread;
    } else if (spec.kind == DistributionKind::Uniform) {
        if (!(spec.upper > spec.lower)) {
            return curve;
        }
        low = spec.lower;
        high = spec.upper;
    } else {
        low = distributionQuantile(spec, 0.0005);
        high = distributionQuantile(spec, 0.9995);
        if (!(high > low)) {
            return curve;
        }
    }

    curve.reserve(static_cast<std::size_t>(count));
    for (int i = 0; i < count; ++i) {
        const double x = low + (high - low) * static_cast<double>(i) /
                                   static_cast<double>(count - 1);
        const double y = probabilityAt(spec, x);
        curve.push_back({x, std::isfinite(y) ? y : 0.0});
    }
    return curve;
}

std::vector<BarStem> massStems(const DistributionSpec& spec) {
    std::vector<BarStem> stems;
    if (spec.kind == DistributionKind::Binomial) {
        const double mean = spec.trials * spec.probability;
        const double sd = std::sqrt(std::max(0.0, spec.trials * spec.probability * (1.0 - spec.probability)));
        int low = std::max(0, static_cast<int>(std::floor(mean - 4.0 * sd)));
        int high = std::min(spec.trials, static_cast<int>(std::ceil(mean + 4.0 * sd)));
        if (high - low > 80) {
            low = std::max(0, spec.trials / 2 - 40);
            high = std::min(spec.trials, low + 80);
        }
        for (int k = low; k <= high; ++k) {
            stems.push_back({k, binomialMass(spec.trials, spec.probability, k)});
        }
    } else if (spec.kind == DistributionKind::Poisson) {
        const int low = 0;
        const int high = std::max(4, static_cast<int>(std::ceil(spec.rate + 4.0 * std::sqrt(spec.rate))));
        for (int k = low; k <= high; ++k) {
            stems.push_back({k, poissonMass(spec.rate, k)});
        }
    }
    return stems;
}

SampleStats describe(const std::vector<double>& values) {
    SampleStats stats;
    if (values.empty()) {
        return stats;
    }
    stats.count = static_cast<int>(values.size());
    stats.minimum = values.front();
    stats.maximum = values.front();
    double sum = 0.0;
    for (double value : values) {
        sum += value;
        stats.minimum = std::min(stats.minimum, value);
        stats.maximum = std::max(stats.maximum, value);
    }
    stats.mean = sum / static_cast<double>(values.size());
    if (values.size() > 1) {
        double squares = 0.0;
        for (double value : values) {
            squares += (value - stats.mean) * (value - stats.mean);
        }
        stats.sd = std::sqrt(squares / static_cast<double>(values.size() - 1));
    }
    stats.ok = true;
    return stats;
}

CltResult simulateSampling(const DistributionSpec& spec, int sampleSize, int trials,
                           unsigned seed) {
    CltResult result;
    result.spec = spec;
    result.sampleSize = sampleSize;
    result.trials = trials;
    result.issues = validateDistribution(spec);
    if (sampleSize < 1) {
        result.issues.push_back("The sample size n must be a whole number >= 1.");
    }
    if (trials < 1 || trials > 20000) {
        result.issues.push_back("The number of simulated samples must lie between 1 and 20000.");
    }
    if (!result.issues.empty()) {
        return result;
    }

    const DistributionStats stats = distributionStats(spec);
    result.populationMean = stats.mean;
    result.populationSd = stats.sd;
    result.expectedStandardError =
        sampleSize > 0 ? stats.sd / std::sqrt(static_cast<double>(sampleSize)) : 0.0;

    Rng rng(seed);
    result.means.reserve(static_cast<std::size_t>(trials));
    for (int t = 0; t < trials; ++t) {
        double total = 0.0;
        for (int i = 0; i < sampleSize; ++i) {
            switch (spec.kind) {
            case DistributionKind::Normal:
                total += spec.mean + spec.spread * rng.normal();
                break;
            case DistributionKind::Binomial:
                total += rng.binomial(spec.trials, spec.probability);
                break;
            case DistributionKind::Poisson:
                total += rng.poisson(spec.rate);
                break;
            case DistributionKind::Exponential:
            case DistributionKind::Uniform:
            case DistributionKind::Gamma:
            case DistributionKind::StudentT:
            case DistributionKind::ChiSquare:
            case DistributionKind::F:
                // Inverse transform: the quantile of a uniform draw is a draw from the
                // distribution, and it keeps one code path for the six continuous kinds.
                total += distributionQuantile(spec, 0.0001 + 0.9998 * rng.uniform());
                break;
            }
        }
        result.means.push_back(total / static_cast<double>(sampleSize));
    }

    const SampleStats summary = describe(result.means);
    result.meanOfMeans = summary.mean;
    result.sdOfMeans = summary.sd;
    result.ok = true;
    return result;
}

std::string parameterSummary(const DistributionSpec& spec) {
    std::ostringstream out;
    switch (spec.kind) {
    case DistributionKind::Normal:
        out << "mu = " << Format::fixed(spec.mean, 2) << "  sigma = "
            << Format::fixed(spec.spread, 2);
        break;
    case DistributionKind::Binomial:
        out << "n = " << spec.trials << "  p = " << Format::fixed(spec.probability, 3);
        break;
    case DistributionKind::Poisson:
    case DistributionKind::Exponential:
        out << "lambda = " << Format::fixed(spec.rate, 2);
        break;
    case DistributionKind::Uniform:
        out << "a = " << Format::fixed(spec.lower, 2) << "  b = " << Format::fixed(spec.upper, 2);
        break;
    case DistributionKind::Gamma:
        out << "alpha = " << Format::fixed(spec.shape, 2) << "  beta = "
            << Format::fixed(spec.rate, 2);
        break;
    case DistributionKind::StudentT:
        out << "df = " << Format::fixed(spec.degrees, 1);
        break;
    case DistributionKind::ChiSquare:
        out << "df = " << Format::fixed(spec.degrees, 1);
        break;
    case DistributionKind::F:
        out << "df1 = " << Format::fixed(spec.degrees, 1) << "  df2 = "
            << Format::fixed(spec.degrees2, 1);
        break;
    }
    return out.str();
}

} // namespace sigmos
