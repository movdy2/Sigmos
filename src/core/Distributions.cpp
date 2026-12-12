#include "Distributions.h"

#include "Format.h"
#include "Stats.h"

#include <algorithm>
#include <cmath>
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

bool isWhole(double value) {
    return std::isfinite(value) && std::fabs(value - std::floor(value + 0.5)) < 1e-9;
}

} // namespace

const char* distributionName(DistributionKind kind) {
    switch (kind) {
    case DistributionKind::Normal:
        return "Normal";
    case DistributionKind::Binomial:
        return "Binomial";
    case DistributionKind::Poisson:
        return "Poisson";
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
    }
    return 0.0;
}

ProbabilityResult evaluateProbability(const DistributionSpec& spec, double x) {
    ProbabilityResult result;
    result.spec = spec;
    result.x = x;
    result.issues = validateDistribution(spec);
    if (!std::isfinite(x)) {
        result.issues.push_back("The query point x must be a finite number.");
    }
    if (spec.kind != DistributionKind::Normal && isWhole(x) && x < 0.0) {
        result.issues.push_back("A discrete query point cannot be negative.");
    }
    if (spec.kind == DistributionKind::Binomial && isWhole(x) && x > spec.trials) {
        result.issues.push_back("The query point k cannot exceed the number of trials n.");
    }
    if (!result.issues.empty()) {
        return result;
    }

    if (spec.kind != DistributionKind::Normal && !isWhole(x)) {
        result.issues.push_back("A discrete distribution needs a whole-number query point k.");
        return result;
    }

    result.stats = distributionStats(spec);
    result.density = probabilityAt(spec, x);
    result.lowerTail = cumulativeAt(spec, x);
    result.upperTail = std::max(0.0, 1.0 - result.lowerTail);
    // For a continuous kind P(X < x) and P(X <= x) agree; only the discrete kinds subtract the mass.
    result.strictLower = spec.kind == DistributionKind::Normal
                             ? result.lowerTail
                             : std::max(0.0, result.lowerTail - result.density);
    result.complement = 1.0 - result.lowerTail;
    result.ok = true;
    return result;
}

std::vector<PlotPoint> densityCurve(const DistributionSpec& spec, int sigmaSpan, int points) {
    std::vector<PlotPoint> curve;
    if (spec.kind != DistributionKind::Normal || !(spec.spread > 0.0)) {
        return curve;
    }
    const int count = std::max(3, points);
    const int span = std::max(1, sigmaSpan);
    const double low = spec.mean - span * spec.spread;
    const double high = spec.mean + span * spec.spread;
    curve.reserve(static_cast<std::size_t>(count));
    for (int i = 0; i < count; ++i) {
        const double x = low + (high - low) * static_cast<double>(i) /
                                   static_cast<double>(count - 1);
        curve.push_back({x, normalDensity(spec.mean, spec.spread, x)});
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
        out << "lambda = " << Format::fixed(spec.rate, 2);
        break;
    }
    return out.str();
}

} // namespace sigmos
