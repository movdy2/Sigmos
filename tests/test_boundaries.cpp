// Boundary inputs for the probability engine.
//
// The reference-value tests prove the formulas are right where the textbook is; these prove they do
// not fall apart at the edges, where a division by zero or a log of zero turns a page into NaN. The
// rule the whole file enforces is the same one the UI promises: a probability is a number in [0, 1],
// a density is finite, and a degenerate request is refused with a message rather than answered with
// arithmetic.
#include "Distributions.h"

#include <cmath>
#include <iostream>
#include <limits>
#include <string>
#include <vector>

namespace {

int failures = 0;

#define CHECK(condition)                                                                           \
    do {                                                                                           \
        if (!(condition)) {                                                                        \
            ++failures;                                                                            \
            std::cerr << "FAIL line " << __LINE__ << ": " #condition "\n";                         \
        }                                                                                          \
    } while (0)

bool isFinite(double value) {
    return std::isfinite(value);
}

bool probability(double value) {
    return isFinite(value) && value >= -1e-12 && value <= 1.0 + 1e-12;
}

sigmos::DistributionSpec spec(sigmos::DistributionKind kind) {
    sigmos::DistributionSpec s;
    s.kind = kind;
    return s;
}

void checkSweep(const char* label, const sigmos::DistributionSpec& s, double around,
                double supportLow = -std::numeric_limits<double>::infinity()) {
    // A density, a mass and a cumulative value at, before and after an interesting point. Points
    // below the support are skipped: those families are defined on x > 0, and x^-0.9 of a negative
    // number is not a small number, it is not a number at all.
    const double points[] = {around - 1e3, around - 1.0, around, around + 1.0, around + 1e3};
    for (double x : points) {
        if (x < supportLow) {
            continue;
        }
        const double density = sigmos::probabilityAt(s, x);
        const double cumulative = sigmos::cumulativeAt(s, x);
        if (!isFinite(density) || !probability(cumulative)) {
            ++failures;
            std::cerr << "FAIL " << label << " at x=" << x << ": density=" << density
                      << " cdf=" << cumulative << "\n";
        }
    }
    // A mean may legitimately be infinite - t with one degree of freedom has no finite variance,
    // and neither has F(1,1) - and the panel says so in words. What it may never be is NaN.
    const sigmos::DistributionStats stats = sigmos::distributionStats(s);
    if (std::isnan(stats.mean) || std::isnan(stats.variance)) {
        ++failures;
        std::cerr << "FAIL " << label << ": mean=" << stats.mean << " variance=" << stats.variance
                  << "\n";
    }
    const std::vector<sigmos::PlotPoint> curve = sigmos::densityCurve(s);
    for (const sigmos::PlotPoint& point : curve) {
        if (!isFinite(point.y)) {
            ++failures;
            std::cerr << "FAIL " << label << ": non-finite point on the density curve\n";
            break;
        }
    }
}

}  // namespace

int main() {
    using sigmos::DistributionKind;

    // --- binomial at the ends of p -----------------------------------------------------------
    CHECK(probability(sigmos::binomialMass(10, 0.0, 0)));
    CHECK(probability(sigmos::binomialMass(10, 0.0, 5)));
    CHECK(probability(sigmos::binomialMass(10, 1.0, 10)));
    CHECK(probability(sigmos::binomialMass(10, 1.0, 0)));
    CHECK(probability(sigmos::binomialMass(1, 0.5, 0)));
    CHECK(probability(sigmos::binomialMass(1, 0.5, 1)));
    CHECK(probability(sigmos::binomialCdf(10, 0.0, 5)));
    CHECK(probability(sigmos::binomialCdf(10, 1.0, 9)));

    // --- poisson as lambda goes to nothing and to plenty --------------------------------------
    CHECK(probability(sigmos::poissonMass(1e-9, 0)));
    CHECK(probability(sigmos::poissonMass(1e-9, 3)));
    CHECK(probability(sigmos::poissonMass(1e-300, 0)));
    CHECK(probability(sigmos::poissonCdf(1e-9, 0)));
    CHECK(probability(sigmos::poissonCdf(200.0, 0)));

    // --- t with one degree of freedom is the widest it gets -----------------------------------
    {
        sigmos::DistributionSpec t = spec(DistributionKind::StudentT);
        t.degrees = 1.0;
        checkSweep("t df=1", t, 0.0);
    }
    // --- chi-square with half a degree --------------------------------------------------------
    {
        sigmos::DistributionSpec chi = spec(DistributionKind::ChiSquare);
        chi.degrees = 0.5;
        checkSweep("chi-square df=0.5", chi, 0.5, 0.0);
    }
    // --- F with both degrees at one ------------------------------------------------------------
    {
        sigmos::DistributionSpec f = spec(DistributionKind::F);
        f.degrees = 1.0;
        f.degrees2 = 1.0;
        checkSweep("F(1,1)", f, 1.0, 0.0);
    }
    // --- gamma with a tiny shape ---------------------------------------------------------------
    {
        sigmos::DistributionSpec gamma = spec(DistributionKind::Gamma);
        gamma.shape = 0.1;
        gamma.rate = 2.0;
        checkSweep("gamma shape=0.1", gamma, 0.05, 0.0);
    }
    // --- exponential with a tiny rate: a nearly flat density over a huge range ------------------
    {
        sigmos::DistributionSpec expo = spec(DistributionKind::Exponential);
        expo.rate = 1e-6;
        checkSweep("exponential rate=1e-6", expo, 1.0, 0.0);
    }

    // --- degenerate requests are refused, not answered -----------------------------------------
    {
        sigmos::DistributionSpec normal = spec(DistributionKind::Normal);
        normal.spread = 0.0;
        CHECK(!sigmos::validateDistribution(normal).empty());
    }
    {
        sigmos::DistributionSpec uniform = spec(DistributionKind::Uniform);
        uniform.lower = 1.0;
        uniform.upper = 1.0;
        CHECK(!sigmos::validateDistribution(uniform).empty());
    }
    {
        sigmos::DistributionSpec binomial = spec(DistributionKind::Binomial);
        binomial.trials = 0;
        CHECK(!sigmos::validateDistribution(binomial).empty());
    }
    {
        sigmos::DistributionSpec poisson = spec(DistributionKind::Poisson);
        poisson.rate = 0.0;
        CHECK(!sigmos::validateDistribution(poisson).empty());
    }

    // --- the sampler survives the sizes the panel lets a person type ---------------------------
    {
        // A request the engine cannot answer may be refused or answered with nothing, but it may
        // never come back claiming success with a number that is not one.
        const sigmos::CltResult none = sigmos::simulateSampling(spec(DistributionKind::Normal), 30, 0);
        CHECK(!none.ok || (isFinite(none.sdOfMeans) && isFinite(none.meanOfMeans)));

        const sigmos::CltResult single = sigmos::simulateSampling(spec(DistributionKind::Normal), 1, 50);
        CHECK(single.ok);
        CHECK(isFinite(single.sdOfMeans));
        CHECK(isFinite(single.expectedStandardError));

        const sigmos::CltResult tiny = sigmos::simulateSampling(spec(DistributionKind::Normal), 0, 50);
        CHECK(!tiny.ok || isFinite(tiny.sdOfMeans));

        // The same seed has to give the same answer, or the tests and the UI disagree.
        const sigmos::CltResult a = sigmos::simulateSampling(spec(DistributionKind::Normal), 10, 20, 7u);
        const sigmos::CltResult b = sigmos::simulateSampling(spec(DistributionKind::Normal), 10, 20, 7u);
        CHECK(a.meanOfMeans == b.meanOfMeans);
    }

    // --- the two distributions whose moments genuinely do not exist ----------------------------
    {
        sigmos::DistributionSpec t = spec(DistributionKind::StudentT);
        t.degrees = 1.0;
        const sigmos::DistributionStats stats = sigmos::distributionStats(t);
        CHECK(std::isinf(stats.variance));      // Cauchy: no second moment
        CHECK(!std::isnan(stats.mean));

        sigmos::DistributionSpec f = spec(DistributionKind::F);
        f.degrees = 1.0;
        f.degrees2 = 1.0;
        const sigmos::DistributionStats heavy = sigmos::distributionStats(f);
        CHECK(std::isinf(heavy.mean));          // df2 = 1: no first moment
    }

    // --- the quantile at the ends of the interval ----------------------------------------------
    {
        sigmos::DistributionSpec normal = spec(DistributionKind::Normal);
        const double low = sigmos::distributionQuantile(normal, 1e-9);
        const double high = sigmos::distributionQuantile(normal, 1.0 - 1e-9);
        CHECK(isFinite(low) && isFinite(high));
        CHECK(low < high);
    }

    if (failures != 0) {
        std::cerr << "test_boundaries: " << failures << " failure(s)\n";
        return 1;
    }
    std::cout << "test_boundaries: probabilities stay in [0,1], densities stay finite, "
                 "degenerate requests are refused\n";
    return 0;
}
