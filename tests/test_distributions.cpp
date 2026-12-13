// Probability Lab engine: closed-form values, validation and the deterministic CLT sampler.
#include "Distributions.h"

#include <cmath>
#include <iostream>
#include <string>

namespace {

int failures = 0;

#define CHECK(condition)                                                                           \
    do {                                                                                           \
        if (!(condition)) {                                                                        \
            ++failures;                                                                            \
            std::cerr << "FAIL line " << __LINE__ << ": " #condition "\n";                         \
        }                                                                                          \
    } while (0)

bool near(double a, double b, double tolerance = 1e-9) {
    return std::fabs(a - b) <= tolerance;
}

bool hasIssue(const std::vector<std::string>& issues, const std::string& fragment) {
    for (const std::string& issue : issues) {
        if (issue.find(fragment) != std::string::npos) {
            return true;
        }
    }
    return false;
}

void testNormal() {
    CHECK(near(sigmos::normalDensity(0.0, 1.0, 0.0), 0.3989422804014327, 1e-12));
    CHECK(near(sigmos::normalDensity(10.0, 2.0, 10.0), 0.19947114020071635, 1e-12));
    CHECK(near(sigmos::normalCdf(0.0, 1.0, 1.0), 0.8413447460685429, 1e-12));
    // 115 on N(100, 15) is the classic z = 1 case.
    CHECK(near(sigmos::normalCdf(100.0, 15.0, 115.0), 0.8413447460685429, 1e-12));
    CHECK(near(sigmos::normalQuantile(0.975, 0.0, 1.0), 1.959963984540054, 1e-9));
    CHECK(near(sigmos::normalQuantile(0.5, 100.0, 15.0), 100.0, 1e-9));
    CHECK(near(sigmos::normalQuantile(0.975, 100.0, 15.0), 129.39945976810082, 1e-8));

    const sigmos::DistributionSpec spec{};
    const sigmos::ProbabilityResult low = sigmos::evaluateProbability(spec, -1.0);
    const sigmos::ProbabilityResult high = sigmos::evaluateProbability(spec, 1.0);
    CHECK(low.ok && high.ok);
    CHECK(near(low.upperTail, high.lowerTail, 1e-12));
    CHECK(near(low.lowerTail + low.upperTail, 1.0, 1e-12));
    CHECK(near(high.strictLower, high.lowerTail, 1e-15));   // continuous: < and <= agree
}

void testBinomial() {
    // C(10,5) / 2^10 = 252/1024
    CHECK(near(sigmos::binomialMass(10, 0.5, 5), 0.24609375, 1e-12));
    CHECK(near(sigmos::binomialCdf(10, 0.5, 5), 0.623046875, 1e-12));
    CHECK(near(sigmos::binomialCdf(10, 0.5, 10), 1.0, 0.0));
    CHECK(near(sigmos::binomialCdf(10, 0.5, -1), 0.0, 0.0));
    CHECK(near(sigmos::binomialMass(10, 0.5, 11), 0.0, 0.0));

    double total = 0.0;
    for (int k = 0; k <= 20; ++k) {
        total += sigmos::binomialMass(20, 0.35, k);
    }
    CHECK(near(total, 1.0, 1e-12));

    sigmos::DistributionSpec spec;
    spec.kind = sigmos::DistributionKind::Binomial;
    spec.trials = 20;
    spec.probability = 0.3;
    const sigmos::DistributionStats stats = sigmos::distributionStats(spec);
    CHECK(near(stats.mean, 6.0, 1e-12));
    CHECK(near(stats.variance, 4.2, 1e-12));
    CHECK(near(stats.sd, std::sqrt(4.2), 1e-12));

    const std::vector<sigmos::BarStem> stems = sigmos::massStems(spec);
    CHECK(!stems.empty());
    CHECK(stems.front().k >= 0);
    CHECK(stems.back().k <= 20);
    double massSum = 0.0;
    for (const sigmos::BarStem& stem : stems) {
        massSum += stem.mass;
    }
    CHECK(massSum > 0.99 && massSum <= 1.0 + 1e-12);

    const sigmos::ProbabilityResult result = sigmos::evaluateProbability(spec, 6);
    CHECK(result.ok);
    CHECK(near(result.density, sigmos::binomialMass(20, 0.3, 6), 1e-15));
    CHECK(near(result.strictLower, result.lowerTail - result.density, 1e-12));
}

void testPoisson() {
    // P(X = 2 | lambda = 3) = 9e^-3 / 2
    CHECK(near(sigmos::poissonMass(3.0, 2), 0.22404180765538775, 1e-12));
    CHECK(near(sigmos::poissonCdf(3.0, 2), 0.42319008112684353, 1e-12));
    CHECK(near(sigmos::poissonCdf(3.0, -2), 0.0, 0.0));

    double total = 0.0;
    for (int k = 0; k < 60; ++k) {
        total += sigmos::poissonMass(4.0, k);
    }
    CHECK(near(total, 1.0, 1e-12));

    sigmos::DistributionSpec spec;
    spec.kind = sigmos::DistributionKind::Poisson;
    spec.rate = 4.0;
    const sigmos::DistributionStats stats = sigmos::distributionStats(spec);
    CHECK(near(stats.mean, 4.0, 1e-12));
    CHECK(near(stats.variance, 4.0, 1e-12));
    CHECK(!sigmos::massStems(spec).empty());
}

void testValidation() {
    sigmos::DistributionSpec normal;
    normal.spread = 0.0;
    CHECK(hasIssue(sigmos::validateDistribution(normal), "sigma"));

    sigmos::DistributionSpec binomial;
    binomial.kind = sigmos::DistributionKind::Binomial;
    binomial.trials = 0;
    binomial.probability = 1.0;
    const std::vector<std::string> binomialIssues = sigmos::validateDistribution(binomial);
    CHECK(binomialIssues.size() == 2);
    CHECK(hasIssue(binomialIssues, "trials"));

    sigmos::DistributionSpec poisson;
    poisson.kind = sigmos::DistributionKind::Poisson;
    poisson.rate = -1.0;
    CHECK(hasIssue(sigmos::validateDistribution(poisson), "lambda"));

    // Discrete query points must be whole and in range.
    sigmos::DistributionSpec counts;
    counts.kind = sigmos::DistributionKind::Binomial;
    counts.trials = 10;
    counts.probability = 0.5;
    CHECK(!sigmos::evaluateProbability(counts, 2.5).ok);
    CHECK(!sigmos::evaluateProbability(counts, 11.0).ok);
    CHECK(!sigmos::evaluateProbability(counts, -1.0).ok);
    CHECK(sigmos::evaluateProbability(counts, 10.0).ok);

    CHECK(!sigmos::evaluateProbability(sigmos::DistributionSpec{}, NAN).ok);
}

void testDescribeAndClt() {
    const sigmos::SampleStats summary = sigmos::describe({1.0, 2.0, 3.0, 4.0});
    CHECK(summary.ok);
    CHECK(summary.count == 4);
    CHECK(near(summary.mean, 2.5, 1e-12));
    CHECK(near(summary.sd, std::sqrt(5.0 / 3.0), 1e-12));
    CHECK(near(summary.minimum, 1.0, 0.0));
    CHECK(near(summary.maximum, 4.0, 0.0));
    CHECK(!sigmos::describe({}).ok);

    sigmos::DistributionSpec normal;
    normal.mean = 50.0;
    normal.spread = 10.0;
    const sigmos::CltResult first = sigmos::simulateSampling(normal, 30, 400, 105u);
    CHECK(first.ok);
    CHECK(near(first.populationMean, 50.0, 1e-12));
    CHECK(near(first.expectedStandardError, 10.0 / std::sqrt(30.0), 1e-12));
    CHECK(near(first.meanOfMeans, 50.0, 0.75));
    CHECK(near(first.sdOfMeans, first.expectedStandardError, 0.05));
    CHECK(first.means.size() == 400);

    const sigmos::CltResult second = sigmos::simulateSampling(normal, 30, 400, 105u);
    CHECK(near(second.meanOfMeans, first.meanOfMeans, 0.0));   // deterministic seed

    const sigmos::CltResult other = sigmos::simulateSampling(normal, 30, 400, 7u);
    CHECK(!near(other.meanOfMeans, first.meanOfMeans, 1e-12));

    const sigmos::CltResult invalid = sigmos::simulateSampling(normal, 0, 10, 1u);
    CHECK(!invalid.ok);
    CHECK(!invalid.issues.empty());

    // The same sampler works for the discrete kinds.
    sigmos::DistributionSpec poisson;
    poisson.kind = sigmos::DistributionKind::Poisson;
    poisson.rate = 6.0;
    const sigmos::CltResult poissonRun = sigmos::simulateSampling(poisson, 40, 200, 3u);
    CHECK(poissonRun.ok);
    CHECK(near(poissonRun.meanOfMeans, 6.0, 0.35));

    CHECK(sigmos::parameterSummary(normal).find("50.00") != std::string::npos);
}

void testCurve() {
    sigmos::DistributionSpec normal;
    normal.spread = 2.0;
    const std::vector<sigmos::PlotPoint> curve = sigmos::densityCurve(normal, 4, 161);
    CHECK(curve.size() == 161);
    CHECK(near(curve[80].x, 0.0, 1e-12));
    CHECK(near(curve[80].y, sigmos::normalDensity(0.0, 2.0, 0.0), 1e-12));
    CHECK(curve[80].y > curve.front().y);
    CHECK(sigmos::densityCurve(sigmos::DistributionSpec{}, 0, 2).size() == 3);

    sigmos::DistributionSpec discrete;
    discrete.kind = sigmos::DistributionKind::Poisson;
    CHECK(sigmos::densityCurve(discrete).empty());
}

void testContinuousKinds() {
    // Reference values from SciPy 1.17.
    sigmos::DistributionSpec exponential;
    exponential.kind = sigmos::DistributionKind::Exponential;
    exponential.rate = 2.0;
    CHECK(near(sigmos::probabilityAt(exponential, 1.0), 0.2706705664732254));
    CHECK(near(sigmos::cumulativeAt(exponential, 1.0), 0.8646647167633873));
    CHECK(near(sigmos::distributionQuantile(exponential, 0.95), 1.497866136776995, 1e-9));
    const auto exponentialStats = sigmos::distributionStats(exponential);
    CHECK(near(exponentialStats.mean, 0.5));
    CHECK(near(exponentialStats.variance, 0.25));

    sigmos::DistributionSpec uniform;
    uniform.kind = sigmos::DistributionKind::Uniform;
    uniform.lower = 1.0;
    uniform.upper = 5.0;
    CHECK(near(sigmos::probabilityAt(uniform, 2.0), 0.25));
    CHECK(near(sigmos::cumulativeAt(uniform, 3.0), 0.5));
    CHECK(near(sigmos::distributionQuantile(uniform, 0.25), 2.0));
    CHECK(near(sigmos::cumulativeAt(uniform, 0.5), 0.0));
    CHECK(near(sigmos::cumulativeAt(uniform, 9.0), 1.0));

    sigmos::DistributionSpec gamma;
    gamma.kind = sigmos::DistributionKind::Gamma;
    gamma.shape = 2.0;
    gamma.rate = 3.0;
    CHECK(near(sigmos::probabilityAt(gamma, 1.0), 0.44808361531077556, 1e-9));
    CHECK(near(sigmos::cumulativeAt(gamma, 1.0), 0.8008517265285442, 1e-9));
    CHECK(near(sigmos::distributionQuantile(gamma, 0.5), 0.5594489966722204, 1e-9));

    sigmos::DistributionSpec t;
    t.kind = sigmos::DistributionKind::StudentT;
    t.degrees = 7.0;
    CHECK(near(sigmos::probabilityAt(t, 1.0), 0.22567492027545746, 1e-9));
    CHECK(near(sigmos::cumulativeAt(t, 1.0), 0.8246916685898963, 1e-9));
    CHECK(near(sigmos::distributionQuantile(t, 0.975), 2.364624251592784, 1e-9));
    CHECK(near(sigmos::distributionStats(t).variance, 1.4, 1e-12));

    sigmos::DistributionSpec chi;
    chi.kind = sigmos::DistributionKind::ChiSquare;
    chi.degrees = 6.0;
    CHECK(near(sigmos::probabilityAt(chi, 3.0), 0.12551071508349182, 1e-9));
    CHECK(near(sigmos::cumulativeAt(chi, 3.0), 0.19115316946194183, 1e-9));
    CHECK(near(sigmos::distributionQuantile(chi, 0.95), 12.591587243743977, 1e-8));

    sigmos::DistributionSpec f;
    f.kind = sigmos::DistributionKind::F;
    f.degrees = 5.0;
    f.degrees2 = 10.0;
    CHECK(near(sigmos::probabilityAt(f, 1.0), 0.4954797834866395, 1e-9));
    CHECK(near(sigmos::cumulativeAt(f, 1.0), 0.5348805734621996, 1e-9));
    CHECK(near(sigmos::distributionQuantile(f, 0.95), 3.3258345304130104, 1e-8));
    CHECK(near(sigmos::distributionStats(f).mean, 1.25, 1e-12));

    // The continuous kinds report P(X < x) = P(X <= x) and shade a real curve.
    const auto result = sigmos::evaluateProbability(gamma, 1.0);
    CHECK(result.ok);
    CHECK(near(result.strictLower, result.lowerTail, 1e-12));
    CHECK(!sigmos::densityCurve(gamma).empty());
    CHECK(!sigmos::densityCurve(f).empty());
    CHECK(sigmos::isDiscrete(sigmos::DistributionKind::Poisson));
    CHECK(!sigmos::isDiscrete(sigmos::DistributionKind::Gamma));
}

void testContinuousValidation() {
    sigmos::DistributionSpec uniform;
    uniform.kind = sigmos::DistributionKind::Uniform;
    uniform.lower = 5.0;
    uniform.upper = 5.0;
    CHECK(hasIssue(sigmos::validateDistribution(uniform), "upper bound"));

    sigmos::DistributionSpec gamma;
    gamma.kind = sigmos::DistributionKind::Gamma;
    gamma.shape = 0.0;
    CHECK(hasIssue(sigmos::validateDistribution(gamma), "shape"));

    sigmos::DistributionSpec f;
    f.kind = sigmos::DistributionKind::F;
    f.degrees2 = 0.0;
    CHECK(hasIssue(sigmos::validateDistribution(f), "denominator"));

    sigmos::DistributionSpec token;
    CHECK(sigmos::parseDistributionToken("gamma", token.kind));
    CHECK(token.kind == sigmos::DistributionKind::Gamma);
    CHECK(sigmos::parseDistributionToken("chi2", token.kind));
    CHECK(token.kind == sigmos::DistributionKind::ChiSquare);
    CHECK(!sigmos::parseDistributionToken("laplace", token.kind));
    CHECK(std::string(sigmos::distributionName(sigmos::DistributionKind::StudentT)) == "Student t");
}

} // namespace

int main() {
    testNormal();
    testBinomial();
    testPoisson();
    testValidation();
    testDescribeAndClt();
    testCurve();
    testContinuousKinds();
    testContinuousValidation();

    if (failures == 0) {
        std::cout << "test_distributions: all checks passed\n";
        return 0;
    }
    std::cerr << "test_distributions: " << failures << " failure(s)\n";
    return 1;
}
