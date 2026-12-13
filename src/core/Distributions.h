#pragma once
// Probability Lab engine: normal, binomial and Poisson distributions, plus a CLT sampler.
// Qt-free: everything here is covered by the dependency-free ctest binaries.
#include <string>
#include <vector>

namespace sigmos {

enum class DistributionKind {
    Normal,
    Binomial,
    Poisson,
    Exponential,
    Uniform,
    Gamma,
    StudentT,
    ChiSquare,
    F
};

/// Binomial and Poisson are the discrete kinds; everything else has a density.
bool isDiscrete(DistributionKind kind);

/// "Normal" / "Binomial" / "Poisson" / "Exponential" / "Uniform" / "Gamma" / "Student t" /
/// "Chi-square" / "F".
const char* distributionName(DistributionKind kind);
/// "norm" token used by the CLI and the session file.
const char* distributionToken(DistributionKind kind);
bool parseDistributionToken(const std::string& token, DistributionKind& out);

/// One distribution, with its parameters. Only the fields of `kind` are read.
struct DistributionSpec {
    DistributionKind kind = DistributionKind::Normal;
    double mean = 0.0;        // normal mu
    double spread = 1.0;      // normal sigma  (> 0)
    int trials = 10;          // binomial n   (>= 1)
    double probability = 0.5; // binomial p   (0 < p < 1)
    double rate = 3.0;        // poisson lambda (> 0), exponential lambda, gamma rate
    double lower = 0.0;       // uniform a
    double upper = 1.0;       // uniform b (> a)
    double shape = 2.0;       // gamma shape alpha (> 0)
    double degrees = 5.0;     // student t / chi-square df, F df1 (all > 0)
    double degrees2 = 10.0;   // F df2 (> 0)
};

struct DistributionStats {
    double mean = 0.0;
    double variance = 0.0;
    double sd = 0.0;
};

/// Closed-form mean / variance / sd of the distribution.
DistributionStats distributionStats(const DistributionSpec& spec);

/// One message per rejected parameter (empty when the spec is usable).
std::vector<std::string> validateDistribution(const DistributionSpec& spec);

// ---------- densities / masses ----------
double normalDensity(double mu, double sigma, double x);   // PDF
double normalCdf(double mu, double sigma, double x);       // P(X <= x)
double normalQuantile(double p, double mu, double sigma);  // inverse CDF, 0 < p < 1

double binomialMass(int n, double p, int k);               // PMF
double binomialCdf(int n, double p, int k);                // P(X <= k)

double poissonMass(double lambda, int k);                  // PMF
double poissonCdf(double lambda, int k);                   // P(X <= k)

/// Density for a continuous kind, mass for a discrete one.
double probabilityAt(const DistributionSpec& spec, double x);

/// P(X <= x) for a continuous kind; P(X <= k) for a discrete one.
double cumulativeAt(const DistributionSpec& spec, double x);

/// Inverse CDF of a continuous kind (0 for a discrete one or a probability outside (0, 1)).
double distributionQuantile(const DistributionSpec& spec, double p);

/// Every number the Probability Lab readout shows for one query point.
struct ProbabilityResult {
    bool ok = false;
    DistributionSpec spec;
    double x = 0.0;            // query point (integer for discrete kinds)
    double density = 0.0;      // PDF value, or PMF at k
    double lowerTail = 0.0;    // P(X <= x)  (P(X <= k) discrete)
    double strictLower = 0.0;  // P(X < x)   (P(X < k) discrete)
    double upperTail = 0.0;    // P(X > x)   (P(X > k) discrete)
    double complement = 0.0;   // 1 - lowerTail, reported so the two never disagree
    DistributionStats stats;
    std::vector<std::string> issues;
};

/// Validates the spec and (for discrete kinds) that x is a non-negative whole number.
ProbabilityResult evaluateProbability(const DistributionSpec& spec, double x);

// ---------- plot geometry ----------
struct PlotPoint {
    double x = 0.0;
    double y = 0.0;
};

/// Smooth PDF polyline: [mean - k*sigma, mean + k*sigma] for the normal, the 0.1 %-99.9 %
/// quantile range for the other continuous kinds (an empty curve for the discrete ones).
std::vector<PlotPoint> densityCurve(const DistributionSpec& spec, int sigmaSpan = 4, int points = 161);

/// PMF stems for every plausible k. `upper` is exclusive.
struct BarStem {
    int k = 0;
    double mass = 0.0;
};
std::vector<BarStem> massStems(const DistributionSpec& spec);

// ---------- CLT / sampling simulation ----------
struct CltResult {
    bool ok = false;
    DistributionSpec spec;
    int sampleSize = 30;
    int trials = 400;
    double populationMean = 0.0;
    double populationSd = 0.0;
    double expectedStandardError = 0.0;  // sd / sqrt(n)
    double meanOfMeans = 0.0;
    double sdOfMeans = 0.0;
    std::vector<double> means;           // the simulated xbar values, in draw order
    std::vector<std::string> issues;
};

/// Draws `trials` samples of `sampleSize` values from the distribution (deterministic LCG so the
/// tests and the UI agree), and summarises the sample means.
CltResult simulateSampling(const DistributionSpec& spec, int sampleSize, int trials,
                           unsigned seed = 105u);

/// Descriptive summary of a list of numbers (used by the CLT panel and the tests).
struct SampleStats {
    bool ok = false;
    int count = 0;
    double mean = 0.0;
    double sd = 0.0;   // sample standard deviation (n - 1)
    double minimum = 0.0;
    double maximum = 0.0;
};
SampleStats describe(const std::vector<double>& values);

/// `mu = 81.2`, `sigma = 3.4`, `n = 20`, `p = 0.35`, `lambda = 2.5` as report/readout text.
std::string parameterSummary(const DistributionSpec& spec);

} // namespace sigmos
