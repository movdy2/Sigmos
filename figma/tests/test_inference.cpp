// Two-sample, chi-square and regression results against reference values computed independently
// (SciPy 1.17) and the chi-square table of the course book.
#include "Inference.h"

#include <cmath>
#include <iostream>
#include <string>
#include <vector>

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

void testPooled() {
    sigmos::TwoSampleSettings settings;
    settings.n1 = 12.0;
    settings.mean1 = 85.0;
    settings.spread1 = 4.0;
    settings.n2 = 10.0;
    settings.mean2 = 81.0;
    settings.spread2 = 5.0;
    settings.pooled = true;

    const sigmos::TwoSampleResult result = sigmos::runTwoSampleTest(settings);
    check(result.ok, "the pooled test runs");
    near(result.pooledSpread, 4.4777226354, 1e-9, "pooled spread");
    near(result.standardError, 1.9172462892, 1e-9, "pooled standard error");
    near(result.statistic, 2.0863255924, 1e-9, "pooled statistic");
    near(result.df, 20.0, 1e-9, "pooled df is n1 + n2 - 2");
    near(result.pValue, 0.0499638925, 1e-9, "pooled two-tailed p-value");
    near(result.criticalValue, 2.0859634473, 1e-9, "pooled critical value");
    near(result.effectSize, 0.8933112490, 1e-9, "pooled Cohen's d");
    near(result.ciLower, 0.0006943214, 1e-9, "pooled CI lower bound");
    near(result.ciUpper, 7.9993056786, 1e-9, "pooled CI upper bound");
    check(result.rejectNull, "p = 0.0499 rejects at alpha = 0.05");
    check(sigmos::decisionLabel(result.rejectNull) == "REJECT H0", "the decision label");
}

void testWelch() {
    sigmos::TwoSampleSettings settings;
    settings.n1 = 12.0;
    settings.mean1 = 85.0;
    settings.spread1 = 4.0;
    settings.n2 = 10.0;
    settings.mean2 = 81.0;
    settings.spread2 = 5.0;
    settings.pooled = false;

    const sigmos::TwoSampleResult result = sigmos::runTwoSampleTest(settings);
    check(result.ok, "the Welch test runs");
    near(result.standardError, 1.9578900207, 1e-9, "Welch standard error");
    near(result.statistic, 2.0430156738, 1e-9, "Welch statistic");
    near(result.df, 17.1651917404, 1e-9, "Welch degrees of freedom are fractional");
    near(result.pValue, 0.0567159621, 1e-9, "Welch p-value");
    near(result.criticalValue, 2.1082699465, 1e-9, "Welch critical value");
    check(!result.rejectNull, "Welch keeps H0 at alpha = 0.05");
}

void testTails() {
    sigmos::TwoSampleSettings settings;
    settings.n1 = 12.0;
    settings.mean1 = 85.0;
    settings.spread1 = 4.0;
    settings.n2 = 10.0;
    settings.mean2 = 81.0;
    settings.spread2 = 5.0;

    settings.tail = sigmos::Tail::RightTailed;
    const auto right = sigmos::runTwoSampleTest(settings);
    near(right.pValue, 0.0249819462, 1e-8, "right-tailed p is half of the two-tailed p");

    settings.tail = sigmos::Tail::LeftTailed;
    const auto left = sigmos::runTwoSampleTest(settings);
    near(left.pValue, 0.9750180538, 1e-8, "left-tailed p is the complement");
    near(right.criticalValue, left.criticalValue, 1e-12, "a one-tailed critical value in both");
    near(right.criticalValue, 1.7247182429, 1e-9, "one-tailed critical value at alpha = 0.05");
}

void testPaired() {
    const std::vector<double> before = {22, 25, 17, 24, 16, 29, 20, 23, 20, 25};
    const std::vector<double> after = {23, 25, 17, 25, 17, 28, 20, 24, 21, 26};
    const sigmos::TwoSampleResult result =
        sigmos::runPairedTest(before, after, 0.05, sigmos::Tail::TwoTailed);

    check(result.ok, "the paired test runs");
    near(result.n1, 10.0, 1e-12, "ten pairs");
    near(result.difference, 0.5, 1e-12, "mean difference");
    near(result.spread1, 0.7071067812, 1e-9, "SD of the differences");
    near(result.statistic, 2.2360679775, 1e-9, "paired statistic");
    near(result.df, 9.0, 1e-12, "df = pairs - 1");
    near(result.pValue, 0.0521772428, 1e-9, "paired p-value");
    near(result.ciLower, -0.005834, 1e-6, "paired CI lower bound");
    near(result.ciUpper, 1.005834, 1e-6, "paired CI upper bound");
    check(!result.rejectNull, "the paired test keeps H0");

    const auto mismatched = sigmos::runPairedTest({1.0, 2.0}, {1.0}, 0.05,
                                                  sigmos::Tail::TwoTailed);
    check(!mismatched.ok, "unequal paired samples are refused");
}

void testChiSquareTables() {
    near(sigmos::chiSquareCdf(7.8147, 3.0), 0.9499993747, 1e-8, "chi-square table, df = 3");
    near(sigmos::chiSquareCdf(3.9403, 10.0), 0.0500000378, 1e-8, "upper tail, df = 10");
    near(sigmos::chiSquareQuantile(0.95, 5.0), 11.0704976935, 1e-8, "the 95 % quantile, df = 5");
    near(sigmos::chiSquareQuantile(0.99, 1.0), 6.6348966010, 1e-8, "the 99 % quantile, df = 1");
    near(sigmos::chiSquareCdf(0.0, 4.0), 0.0, 1e-12, "the CDF starts at zero");
}

void testGoodnessOfFit() {
    const std::vector<double> observed = {4, 6, 17, 16, 8, 9};
    const std::vector<double> expected = {10, 10, 10, 10, 10, 10};
    const sigmos::ChiSquareResult result = sigmos::chiSquareGoodnessOfFit(observed, expected, 0.05);

    check(result.ok, "the goodness-of-fit test runs");
    near(result.statistic, 14.2, 1e-12, "chi-square statistic");
    check(result.df == 5, "df = cells - 1");
    near(result.pValue, 0.0143876782, 1e-9, "goodness-of-fit p-value");
    near(result.criticalValue, 11.0704976935, 1e-8, "the 95 % critical value");
    check(result.rejectNull, "the die is not fair at alpha = 0.05");
    check(result.cells.size() == 6, "one cell per count");
    near(result.cells[0].residual, (4.0 - 10.0) / std::sqrt(10.0), 1e-12, "the first residual");

    const auto bad = sigmos::chiSquareGoodnessOfFit({1, 2, 3}, {10, 10}, 0.05);
    check(!bad.ok, "mismatched counts are refused");
}

void testIndependence() {
    const std::vector<std::vector<double>> table = {{20, 30, 50}, {30, 20, 30}};
    const sigmos::ChiSquareResult result = sigmos::chiSquareIndependence(table, 0.05);

    check(result.ok, "the independence test runs");
    near(result.statistic, 6.8625, 1e-12, "the independence statistic");
    check(result.df == 2, "df = (rows - 1)(columns - 1)");
    near(result.pValue, 0.0323464824, 1e-9, "the independence p-value");
    check(result.columns == 3, "the table width is kept for the residuals");
    near(result.cells[0].expected, 27.7777777778, 1e-9, "the first expected count");
    near(result.cells[2].expected, 44.4444444444, 1e-9, "the third expected count");
    check(result.rejectNull, "the table shows dependence at alpha = 0.05");

    const auto ragged = sigmos::chiSquareIndependence({{1, 2}, {3}}, 0.05);
    check(!ragged.ok, "a ragged table is refused");
}

void testRegression() {
    const std::vector<double> xs = {1, 2, 3, 4, 5, 6};
    const std::vector<double> ys = {2.1, 3.9, 6.2, 8.1, 9.8, 12.3};
    const sigmos::RegressionResult result = sigmos::linearRegression(xs, ys, 0.05);

    check(result.ok, "the regression runs");
    near(result.slope, 2.0171428571, 1e-9, "slope");
    near(result.intercept, 0.0066666667, 1e-9, "intercept");
    near(result.r, 0.9988210605, 1e-9, "correlation coefficient");
    near(result.rSquared, 0.9976435110, 1e-9, "coefficient of determination");
    near(result.df, 4.0, 1e-12, "df = n - 2");
    near(result.slopeStandardError, 0.0490175590, 1e-9, "standard error of the slope");
    near(result.tStatistic, 41.1514342836, 1e-8, "slope t statistic");
    near(result.pValue, 0.0000020840, 5e-10, "slope p-value");
    check(result.slopeSignificant, "the slope is significant");
    near(sigmos::predict(result, 7.0), result.intercept + 7.0 * result.slope, 1e-12,
         "the prediction follows the fitted line");
    near(sigmos::predict(result, 0.0), result.intercept, 1e-12, "the intercept is y at x = 0");

    // The residuals table: one row per input pair, fitted on the line, e = y - yhat.
    check(result.residuals.size() == xs.size(), "one residual row per point");
    near(result.residuals.front().fitted, 2.0238095238, 1e-9, "first fitted value");
    near(result.residuals.front().residual, 0.0761904762, 1e-9, "first residual");
    near(result.residuals.back().fitted, 12.1095238095, 1e-9, "last fitted value");
    near(result.residuals.back().residual, 0.1904761905, 1e-9, "last residual");
    double sumResiduals = 0.0;
    double sumSquares = 0.0;
    for (const sigmos::ResidualRow& row : result.residuals) {
        near(row.residual, row.y - row.fitted, 1e-12, "e = y - yhat on every row");
        sumResiduals += row.residual;
        sumSquares += row.residual * row.residual;
    }
    near(sumResiduals, 0.0, 1e-12, "the residuals sum to zero when the line has an intercept");
    near(std::sqrt(sumSquares / result.df), result.standardError, 1e-12,
         "s is the root mean square of the residuals");

    check(!sigmos::linearRegression({1, 2}, {3, 4}, 0.05).ok, "two points are refused");
    check(!sigmos::linearRegression({2, 2, 2}, {1, 2, 3}, 0.05).ok, "constant x is refused");
    check(!sigmos::linearRegression({1, 2, 3}, {1, 2}, 0.05).ok, "unequal lengths are refused");
    check(sigmos::predict(sigmos::RegressionResult{}, 3.0) == 0.0, "a failed fit predicts zero");
}

void testValidation() {
    sigmos::TwoSampleSettings settings;
    settings.n1 = 1.0;
    settings.spread2 = 0.0;
    settings.alpha = 1.5;
    const auto result = sigmos::runTwoSampleTest(settings);
    check(!result.ok, "invalid settings are refused");
    check(result.issues.size() >= 3, "every rejected field is reported");
}

void testFDistribution() {
    near(sigmos::fCdf(3.3258, 5.0, 10.0), 0.9499985985, 1e-8, "F table, 5 and 10 df");
    near(sigmos::fCdf(4.7571, 3.0, 12.0), 0.9792445837, 1e-8, "F table, 3 and 12 df");
    near(sigmos::fQuantile(0.95, 3.0, 12.0), 3.4902948195, 1e-8, "the 95 % F quantile");
    near(sigmos::fCdf(0.0, 3.0, 12.0), 0.0, 1e-12, "the F CDF starts at zero");
}

void testAnova() {
    const std::vector<std::vector<double>> groups = {
        {82, 79, 85, 90, 78}, {75, 72, 80, 71, 77}, {90, 95, 88, 92, 96}};
    const sigmos::AnovaResult result = sigmos::anovaOneWay(groups, 0.05);

    check(result.ok, "the ANOVA runs");
    check(result.dfBetween == 2, "between df = groups - 1");
    check(result.dfWithin == 12, "within df = n - groups");
    near(result.ssBetween, 741.7333333333, 1e-8, "between sum of squares");
    near(result.ssWithin, 193.6, 1e-9, "within sum of squares");
    near(result.msBetween, 370.8666666667, 1e-8, "between mean square");
    near(result.msWithin, 16.1333333333, 1e-9, "within mean square");
    near(result.f, 22.9876033058, 1e-8, "the F statistic");
    near(result.pValue, 0.0000786382, 1e-10, "the ANOVA p-value");
    near(result.criticalValue, 3.8852938347, 1e-8, "the critical value");
    check(result.rejectNull, "the means differ at alpha = 0.05");
    check(result.means.size() == 3, "one mean per group");
    near(result.means[0], 82.8, 1e-12, "the first group mean");
    near(result.means[2], 92.2, 1e-12, "the third group mean");

    check(!sigmos::anovaOneWay({{1, 2, 3}}, 0.05).ok, "one group is refused");
    check(!sigmos::anovaOneWay({{5, 5, 5}, {5, 5, 5}}, 0.05).ok, "a flat table is refused");
    check(!sigmos::anovaOneWay({{1, 2}, {3}}, 0.05).ok, "a group of one value is refused");
}

} // namespace

int main() {
    testPooled();
    testWelch();
    testTails();
    testPaired();
    testChiSquareTables();
    testGoodnessOfFit();
    testIndependence();
    testRegression();
    testFDistribution();
    testAnova();
    testValidation();

    if (failures == 0) {
        std::cout << "test_inference: all checks passed\n";
        return 0;
    }
    std::cerr << "test_inference: " << failures << " failure(s)\n";
    return 1;
}
