// Dependency-free numeric tests for the Qt-free statistical engine.
#include "Format.h"
#include "Report.h"
#include "Stats.h"

#include <cmath>
#include <iostream>
#include <limits>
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

bool near(double a, double b, double tolerance = 1e-6) {
    return std::fabs(a - b) <= tolerance;
}

void testNormalDistribution() {
    CHECK(near(math105::normalCdf(0.0), 0.5, 1e-12));
    CHECK(near(math105::normalCdf(1.0), 0.8413447460685429, 1e-12));
    CHECK(near(math105::normalCdf(1.96), 0.9750021048517795, 1e-12));
    CHECK(near(math105::normalCdf(-1.96), 0.0249978951482205, 1e-12));
    CHECK(near(math105::normalCdf(-2.326), 0.0100092753408677, 1e-12));

    CHECK(near(math105::normalQuantile(0.5), 0.0, 1e-10));
    CHECK(near(math105::normalQuantile(0.975), 1.959963984540054, 1e-9));
    CHECK(near(math105::normalQuantile(0.9750021048517795), 1.96, 1e-9));
    CHECK(near(math105::normalQuantile(math105::normalCdf(1.3)), 1.3, 1e-9));
    CHECK(math105::normalQuantile(0.0) < -1e30);
    CHECK(math105::normalQuantile(1.0) > 1e30);

    CHECK(near(math105::normalPdf(0.0), 0.3989422804014327, 1e-12));
    CHECK(near(math105::normalPdf(0.0), math105::normalPdf(0.0), 0.0));
    CHECK(near(math105::normalPdf(-1.2), math105::normalPdf(1.2), 1e-15));
}

void testStudentDistribution() {
    // Table values: t(0.975, 10) = 2.228138852, t(0.975, 9) = 2.262157163,
    // t(0.95, 20) = 1.724718243.
    CHECK(near(math105::studentTCdf(0.0, 10.0), 0.5, 1e-12));
    CHECK(near(math105::studentTCdf(2.228138852, 10.0), 0.975, 1e-9));
    CHECK(near(math105::studentTCdf(-2.228138852, 10.0), 0.025, 1e-9));
    CHECK(near(math105::studentTQuantile(0.975, 10.0), 2.228138852, 1e-8));
    CHECK(near(math105::studentTQuantile(0.975, 9.0), 2.262157163, 1e-8));
    CHECK(near(math105::studentTQuantile(0.95, 20.0), 1.724718243, 1e-8));
    CHECK(near(math105::studentTQuantile(0.5, 7.0), 0.0, 1e-12));

    // Heavy tails approach the normal as df grows.
    CHECK(near(math105::studentTCdf(1.959963985, 5000.0), 0.975, 1e-4));
    CHECK(near(math105::studentTPdf(0.0, 10.0), 0.3891083845857727, 1e-9));
    CHECK(near(math105::studentTPdf(1.0, 10.0), math105::studentTPdf(-1.0, 10.0), 1e-15));

    CHECK(std::isnan(math105::studentTQuantile(0.5, 0.0)));
    CHECK(near(math105::studentTCdf(1.0, 0.0), 0.0, 0.0));
}

void testZTest() {
    math105::TestSettings settings;
    settings.kind = math105::TestKind::ZTest;
    settings.tail = math105::Tail::TwoTailed;
    settings.n = 36.0;
    settings.mean = 82.417;
    settings.spread = 9.65;
    settings.nullMean = 78.0;
    settings.confidence = 0.95;
    settings.alpha = 0.05;

    const math105::TestResult result = math105::runTest(settings);
    CHECK(result.ok);
    CHECK(result.issues.empty());
    CHECK(near(result.df, 35.0));
    CHECK(near(result.standardError, 1.6083333333333334, 1e-12));
    CHECK(near(result.statistic, 2.746321243523317, 1e-12));
    CHECK(near(result.pValue, 0.0060267718960727, 1e-10));
    CHECK(near(result.criticalValue, 1.959963984540054, 1e-9));
    CHECK(near(result.marginOfError, 3.152275408468585, 1e-9));
    CHECK(near(result.ciLower, 79.26472459153142, 1e-9));
    CHECK(near(result.ciUpper, 85.56927540846858, 1e-9));
    CHECK(near(result.difference, 4.417, 1e-12));
    CHECK(near(result.effectSize, 0.457720207253886, 1e-12));
    CHECK(result.rejectNull);
    CHECK(math105::verdictLabel(result) == "REJECT H0");
    CHECK(math105::effectSizeLabel(result.effectSize) == "small");

    settings.tail = math105::Tail::RightTailed;
    const math105::TestResult right = math105::runTest(settings);
    CHECK(right.ok);
    CHECK(near(right.pValue, result.pValue / 2.0, 1e-12));
    CHECK(near(right.criticalValue, 1.6448536269514722, 1e-9));

    settings.tail = math105::Tail::LeftTailed;
    const math105::TestResult left = math105::runTest(settings);
    CHECK(left.ok);
    CHECK(near(left.pValue, 1.0 - result.pValue / 2.0, 1e-12));
    CHECK(!left.rejectNull);
}

void testTTest() {
    math105::TestSettings settings;
    settings.kind = math105::TestKind::TTest;
    settings.tail = math105::Tail::TwoTailed;
    settings.n = 10.0;
    settings.mean = 5.2;
    settings.spread = 1.1;
    settings.nullMean = 5.0;
    settings.confidence = 0.95;
    settings.alpha = 0.05;

    const math105::TestResult result = math105::runTest(settings);
    CHECK(result.ok);
    CHECK(near(result.df, 9.0));
    CHECK(near(result.standardError, 0.34785054261852175, 1e-12));
    CHECK(near(result.statistic, 0.574959574576069, 1e-12));
    CHECK(near(result.pValue, 0.5794058898821647, 1e-9));
    CHECK(near(result.criticalValue, 2.262157163, 1e-8));
    CHECK(near(result.marginOfError, 0.7868925965478296, 1e-7));
    CHECK(!result.rejectNull);
    CHECK(math105::verdictLabel(result) == "FAIL TO REJECT H0");

    settings.tail = math105::Tail::RightTailed;
    const math105::TestResult right = math105::runTest(settings);
    CHECK(near(right.pValue, 0.28970294494108234, 1e-9));

    // Lab 04 dataset: n = 36, xbar = 82.4167, s = 9.6519 against mu0 = 78.
    settings.tail = math105::Tail::TwoTailed;
    settings.n = 36.0;
    settings.mean = 82.4167;
    settings.spread = 9.6519;
    settings.nullMean = 78.0;
    const math105::TestResult lab = math105::runTest(settings);
    CHECK(lab.ok);
    CHECK(lab.statistic > 2.7 && lab.statistic < 2.8);
    CHECK(lab.pValue > 0.009 && lab.pValue < 0.010);
    CHECK(lab.rejectNull);
}

void testValidation() {
    math105::TestSettings settings;
    settings.kind = math105::TestKind::TTest;

    settings.n = 0.0;
    CHECK(math105::validate(settings).size() == 1);
    CHECK(math105::validate(settings).front().field == "n");
    CHECK(!math105::runTest(settings).ok);

    settings.n = 3.5;
    CHECK(!math105::validate(settings).empty());

    settings.n = 1.0;
    CHECK(!math105::validate(settings).empty());

    settings.n = 36.0;
    settings.spread = 0.0;
    auto issues = math105::validate(settings);
    CHECK(issues.size() == 1);
    CHECK(issues.front().field == "spread");
    CHECK(issues.front().message.find("greater than 0") != std::string::npos);

    settings.spread = 9.6;
    settings.alpha = 0.0;
    CHECK(math105::validate(settings).size() == 1);
    settings.alpha = 1.0;
    CHECK(math105::validate(settings).size() == 1);

    settings.alpha = 0.05;
    settings.confidence = 1.0;
    CHECK(math105::validate(settings).size() == 1);
    settings.confidence = 0.0;
    CHECK(math105::validate(settings).size() == 1);

    settings.confidence = 0.95;
    settings.mean = std::numeric_limits<double>::quiet_NaN();
    CHECK(math105::validate(settings).size() == 1);
    settings.mean = 82.4;

    settings.nullMean = std::numeric_limits<double>::infinity();
    CHECK(math105::validate(settings).size() == 1);
    settings.nullMean = 78.0;

    // A Z-test with n = 1 is legal (sigma is known); a t-test is not.
    settings.kind = math105::TestKind::ZTest;
    settings.n = 1.0;
    CHECK(math105::validate(settings).empty());
    CHECK(math105::runTest(settings).ok);

    settings.kind = math105::TestKind::TTest;
    CHECK(!math105::validate(settings).empty());

    // Several problems at once produce one issue each, in field order.
    settings.kind = math105::TestKind::ZTest;
    settings.n = -4.0;
    settings.spread = -1.0;
    settings.alpha = 2.0;
    CHECK(math105::validate(settings).size() >= 3);
}

void testFormattingAndReport() {
    CHECK(math105::Format::fixed(82.4, 2) == "82.40");
    CHECK(math105::Format::fixed(std::nan(""), 2) == "n/a");
    CHECK(math105::Format::signedFixed(4.417, 3) == "+4.417");
    CHECK(math105::Format::signedFixed(-1.0, 1) == "-1.0");
    CHECK(math105::Format::pValue(0.0060268) == "0.0060");
    CHECK(math105::Format::pValue(0.00001) == "< 0.0001");
    CHECK(math105::Format::pValue(1.2) == "1.0000");
    CHECK(math105::Format::percent(0.95) == "95.0%");
    CHECK(math105::Format::integer(36.0) == "36");
    CHECK(math105::Format::compact(2.750, 2) == "2.75");
    CHECK(math105::Format::compact(3.0, 2) == "3");

    CHECK(math105::effectSizeLabel(0.1) == "negligible");
    CHECK(math105::effectSizeLabel(0.3) == "small");
    CHECK(math105::effectSizeLabel(0.6) == "medium");
    CHECK(math105::effectSizeLabel(-1.2) == "large");

    math105::TestSettings settings;
    settings.kind = math105::TestKind::ZTest;
    settings.n = 36.0;
    settings.mean = 82.417;
    settings.spread = 9.65;
    settings.nullMean = 78.0;
    const math105::TestResult result = math105::runTest(settings);
    CHECK(!math105::interpretationText(result).empty());
    CHECK(math105::interpretationText(result).find("rejected") != std::string::npos);

    const std::string report = math105::markdownReport(settings, result, "lab04_scores.csv");
    CHECK(report.find("lab04_scores.csv") != std::string::npos);
    CHECK(report.find("Z-test") != std::string::npos);
    CHECK(report.find("REJECT H0") != std::string::npos);
    CHECK(report.find("0.0060") != std::string::npos);

    const std::string csv = math105::csvReport(result);
    CHECK(csv.find("test,n,mean") == 0);
    CHECK(csv.find("z-test,36,") != std::string::npos);

    math105::TestSettings broken;
    broken.alpha = 0.0;
    const std::string badReport = math105::markdownReport(broken, math105::runTest(broken), "");
    CHECK(badReport.find("Input error") != std::string::npos);
}

} // namespace

int main() {
    testNormalDistribution();
    testStudentDistribution();
    testZTest();
    testTTest();
    testValidation();
    testFormattingAndReport();

    if (failures == 0) {
        std::cout << "test_statistics: all checks passed\n";
        return 0;
    }
    std::cerr << "test_statistics: " << failures << " failure(s)\n";
    return 1;
}
