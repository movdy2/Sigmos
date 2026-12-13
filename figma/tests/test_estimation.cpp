// Estimation extras (chapter 9) against reference values from SciPy 1.17: one-sided intervals, the
// large-sample proportion interval and the two sample-size formulas.
#include "Estimation.h"

#include <cmath>
#include <iostream>
#include <string>

namespace {

int failures = 0;

void check(bool condition, const std::string& what) {
    if (!condition) {
        std::cerr << "FAIL: " << what << '\n';
        ++failures;
    }
}

void near(double actual, double expected, double tolerance, const std::string& what) {
    if (!(std::abs(actual - expected) <= tolerance)) {
        std::cerr << "FAIL: " << what << "\n  expected " << expected << "\n  actual   " << actual
                  << '\n';
        ++failures;
    }
}

void testProportion() {
    const sigmos::EstimationResult result =
        sigmos::proportionInterval(45.0, 120.0, 0.95, sigmos::IntervalSide::TwoSided);

    check(result.ok, "the proportion interval runs");
    near(result.estimate, 0.375, 1e-12, "p-hat = 45 / 120");
    near(result.standardError, 0.04419417382415922, 1e-12, "sqrt(p q / n)");
    near(result.criticalValue, 1.959963984540054, 1e-9, "z at 0.975");
    near(result.marginOfError, 0.08661898902185487, 1e-9, "margin of error");
    near(result.lower, 0.2883810109781451, 1e-9, "lower end");
    near(result.upper, 0.4616189890218549, 1e-9, "upper end");

    // One-sided intervals spend the whole alpha on one tail, so they are shorter on that side.
    const sigmos::EstimationResult lower =
        sigmos::proportionInterval(45.0, 120.0, 0.95, sigmos::IntervalSide::LowerBound);
    check(lower.ok, "the lower bound runs");
    near(lower.criticalValue, 1.6448536269514722, 1e-9, "z at 0.95 for a one-sided interval");
    near(lower.lower, 0.3023070528952079, 1e-9, "one-sided lower bound");
    check(std::isinf(lower.upper) && lower.upper > 0.0, "a lower bound leaves the top open");

    const sigmos::EstimationResult upper =
        sigmos::proportionInterval(45.0, 120.0, 0.95, sigmos::IntervalSide::UpperBound);
    near(upper.upper, 0.4476929471047921, 1e-9, "one-sided upper bound");
    check(std::isinf(upper.lower) && upper.lower < 0.0, "an upper bound leaves the bottom open");

    // p-hat = 0 or 1 is legitimate: the standard error is zero and the interval collapses.
    const sigmos::EstimationResult none =
        sigmos::proportionInterval(0.0, 40.0, 0.9, sigmos::IntervalSide::TwoSided);
    check(none.ok, "zero successes still estimate");
    near(none.standardError, 0.0, 1e-15, "no spread when every trial fails");

    check(!sigmos::proportionInterval(50.0, 40.0, 0.95, sigmos::IntervalSide::TwoSided).ok,
          "more successes than trials is refused");
    check(!sigmos::proportionInterval(4.0, 10.5, 0.95, sigmos::IntervalSide::TwoSided).ok,
          "a fractional trial count is refused");
    check(!sigmos::proportionInterval(4.0, 10.0, 1.2, sigmos::IntervalSide::TwoSided).ok,
          "a confidence outside (0, 1) is refused");
}

void testMeanInterval() {
    // x-bar = 82.4, s = 9.6, n = 36: t(35) rather than z, because sigma is estimated.
    const sigmos::EstimationResult result = sigmos::meanInterval(
        82.4, 9.6, 36.0, 0.95, sigmos::TestKind::TTest, sigmos::IntervalSide::TwoSided);
    check(result.ok, "the t interval runs");
    near(result.standardError, 1.6, 1e-12, "s / sqrt(n)");
    near(result.criticalValue, 2.030107928250343, 1e-9, "t at 0.975 with df 35");
    near(result.marginOfError, 3.2481726852005486, 1e-9, "margin of error");
    near(result.lower, 79.15182731479946, 1e-9, "lower end");
    near(result.upper, 85.64817268520055, 1e-9, "upper end");

    const sigmos::EstimationResult oneSided = sigmos::meanInterval(
        82.4, 9.6, 36.0, 0.95, sigmos::TestKind::TTest, sigmos::IntervalSide::LowerBound);
    near(oneSided.criticalValue, 1.6895724577802655, 1e-9, "t at 0.95 with df 35");
    near(oneSided.lower, 79.69668406755159, 1e-9, "one-sided lower bound");

    // With sigma known the interval narrows to the z version of the same data.
    const sigmos::EstimationResult knownSigma = sigmos::meanInterval(
        82.4, 9.6, 36.0, 0.95, sigmos::TestKind::ZTest, sigmos::IntervalSide::TwoSided);
    near(knownSigma.criticalValue, 1.959963984540054, 1e-9, "z at 0.975");
    near(knownSigma.lower, 79.26405762473593, 1e-9, "the z interval is tighter");

    check(!sigmos::meanInterval(82.4, 9.6, 1.0, 0.95, sigmos::TestKind::TTest,
                                sigmos::IntervalSide::TwoSided)
               .ok,
          "a t interval with one observation is refused");
    check(!sigmos::meanInterval(82.4, 0.0, 36.0, 0.95, sigmos::TestKind::TTest,
                                sigmos::IntervalSide::TwoSided)
               .ok,
          "a zero spread is refused");
}

void testSampleSizes() {
    const sigmos::SampleSizeResult mean = sigmos::sampleSizeForMean(15.0, 4.9, 0.95);
    check(mean.ok, "the mean sizing runs");
    near(mean.criticalValue, 1.959963984540054, 1e-9, "z at 0.975");
    near(mean.raw, 35.998676993788045, 1e-6, "n before rounding");
    near(mean.n, 36.0, 1e-12, "n rounds up");

    const sigmos::SampleSizeResult proportion = sigmos::sampleSizeForProportion(0.3, 0.04, 0.95);
    check(proportion.ok, "the proportion sizing runs");
    near(proportion.raw, 504.1914701954965, 1e-6, "z^2 p q / margin^2");
    near(proportion.n, 505.0, 1e-12, "505 questionnaires");

    const sigmos::SampleSizeResult worst = sigmos::sampleSizeForProportionWorstCase(0.04, 0.95);
    near(worst.guess, 0.5, 1e-15, "the worst case uses p = 1/2");
    near(worst.raw, 600.2279407089245, 1e-6, "the conservative n");
    near(worst.n, 601.0, 1e-12, "n rounds up");

    check(!sigmos::sampleSizeForMean(15.0, 0.0, 0.95).ok, "a zero margin is refused");
    check(!sigmos::sampleSizeForMean(-15.0, 4.9, 0.95).ok, "a negative sigma is refused");
    check(!sigmos::sampleSizeForProportion(1.0, 0.04, 0.95).ok, "p = 1 is refused as a guess");
    check(!sigmos::sampleSizeForProportion(0.3, 0.04, 1.5).ok, "a broken confidence is refused");
}

} // namespace

int main() {
    testProportion();
    testMeanInterval();
    testSampleSizes();

    if (failures != 0) {
        std::cerr << failures << " check(s) failed\n";
        return 1;
    }
    std::cout << "estimation: all checks passed\n";
    return 0;
}
