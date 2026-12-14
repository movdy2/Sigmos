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
    CHECK(near(sigmos::normalCdf(0.0), 0.5, 1e-12));
    CHECK(near(sigmos::normalCdf(1.0), 0.8413447460685429, 1e-12));
    CHECK(near(sigmos::normalCdf(1.96), 0.9750021048517795, 1e-12));
    CHECK(near(sigmos::normalCdf(-1.96), 0.0249978951482205, 1e-12));
    CHECK(near(sigmos::normalCdf(-2.326), 0.0100092753408677, 1e-12));

    CHECK(near(sigmos::normalQuantile(0.5), 0.0, 1e-10));
    CHECK(near(sigmos::normalQuantile(0.975), 1.959963984540054, 1e-9));
    CHECK(near(sigmos::normalQuantile(0.9750021048517795), 1.96, 1e-9));
    CHECK(near(sigmos::normalQuantile(sigmos::normalCdf(1.3)), 1.3, 1e-9));
    CHECK(sigmos::normalQuantile(0.0) < -1e30);
    CHECK(sigmos::normalQuantile(1.0) > 1e30);

    CHECK(near(sigmos::normalPdf(0.0), 0.3989422804014327, 1e-12));
    CHECK(near(sigmos::normalPdf(0.0), sigmos::normalPdf(0.0), 0.0));
    CHECK(near(sigmos::normalPdf(-1.2), sigmos::normalPdf(1.2), 1e-15));
}

void testStudentDistribution() {
    // Table values: t(0.975, 10) = 2.228138852, t(0.975, 9) = 2.262157163,
    // t(0.95, 20) = 1.724718243.
    CHECK(near(sigmos::studentTCdf(0.0, 10.0), 0.5, 1e-12));
    CHECK(near(sigmos::studentTCdf(2.228138852, 10.0), 0.975, 1e-9));
    CHECK(near(sigmos::studentTCdf(-2.228138852, 10.0), 0.025, 1e-9));
    CHECK(near(sigmos::studentTQuantile(0.975, 10.0), 2.228138852, 1e-8));
    CHECK(near(sigmos::studentTQuantile(0.975, 9.0), 2.262157163, 1e-8));
    CHECK(near(sigmos::studentTQuantile(0.95, 20.0), 1.724718243, 1e-8));
    CHECK(near(sigmos::studentTQuantile(0.5, 7.0), 0.0, 1e-12));

    // Heavy tails approach the normal as df grows.
    CHECK(near(sigmos::studentTCdf(1.959963985, 5000.0), 0.975, 1e-4));
    CHECK(near(sigmos::studentTPdf(0.0, 10.0), 0.3891083845857727, 1e-9));
    CHECK(near(sigmos::studentTPdf(1.0, 10.0), sigmos::studentTPdf(-1.0, 10.0), 1e-15));

    CHECK(std::isnan(sigmos::studentTQuantile(0.5, 0.0)));
    CHECK(near(sigmos::studentTCdf(1.0, 0.0), 0.0, 0.0));
}

void testZTest() {
    sigmos::TestSettings settings;
    settings.kind = sigmos::TestKind::ZTest;
    settings.tail = sigmos::Tail::TwoTailed;
    settings.n = 36.0;
    settings.mean = 82.417;
    settings.spread = 9.65;
    settings.nullMean = 78.0;
    settings.confidence = 0.95;
    settings.alpha = 0.05;

    const sigmos::TestResult result = sigmos::runTest(settings);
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
    CHECK(sigmos::verdictLabel(result) == "REJECT H0");
    CHECK(sigmos::effectSizeLabel(result.effectSize) == "small");

    settings.tail = sigmos::Tail::RightTailed;
    const sigmos::TestResult right = sigmos::runTest(settings);
    CHECK(right.ok);
    CHECK(near(right.pValue, result.pValue / 2.0, 1e-12));
    CHECK(near(right.criticalValue, 1.6448536269514722, 1e-9));

    settings.tail = sigmos::Tail::LeftTailed;
    const sigmos::TestResult left = sigmos::runTest(settings);
    CHECK(left.ok);
    CHECK(near(left.pValue, 1.0 - result.pValue / 2.0, 1e-12));
    CHECK(!left.rejectNull);
}

void testTTest() {
    sigmos::TestSettings settings;
    settings.kind = sigmos::TestKind::TTest;
    settings.tail = sigmos::Tail::TwoTailed;
    settings.n = 10.0;
    settings.mean = 5.2;
    settings.spread = 1.1;
    settings.nullMean = 5.0;
    settings.confidence = 0.95;
    settings.alpha = 0.05;

    const sigmos::TestResult result = sigmos::runTest(settings);
    CHECK(result.ok);
    CHECK(near(result.df, 9.0));
    CHECK(near(result.standardError, 0.34785054261852175, 1e-12));
    CHECK(near(result.statistic, 0.574959574576069, 1e-12));
    CHECK(near(result.pValue, 0.5794058898821647, 1e-9));
    CHECK(near(result.criticalValue, 2.262157163, 1e-8));
    CHECK(near(result.marginOfError, 0.7868925965478296, 1e-7));
    CHECK(!result.rejectNull);
    CHECK(sigmos::verdictLabel(result) == "FAIL TO REJECT H0");

    settings.tail = sigmos::Tail::RightTailed;
    const sigmos::TestResult right = sigmos::runTest(settings);
    CHECK(near(right.pValue, 0.28970294494108234, 1e-9));

    // Lab 04 dataset: n = 36, xbar = 82.4167, s = 9.6519 against mu0 = 78.
    settings.tail = sigmos::Tail::TwoTailed;
    settings.n = 36.0;
    settings.mean = 82.4167;
    settings.spread = 9.6519;
    settings.nullMean = 78.0;
    const sigmos::TestResult lab = sigmos::runTest(settings);
    CHECK(lab.ok);
    CHECK(lab.statistic > 2.7 && lab.statistic < 2.8);
    CHECK(lab.pValue > 0.009 && lab.pValue < 0.010);
    CHECK(lab.rejectNull);
}

void testValidation() {
    sigmos::TestSettings settings;
    settings.kind = sigmos::TestKind::TTest;

    settings.n = 0.0;
    CHECK(sigmos::validate(settings).size() == 1);
    CHECK(sigmos::validate(settings).front().field == "n");
    CHECK(!sigmos::runTest(settings).ok);

    settings.n = 3.5;
    CHECK(!sigmos::validate(settings).empty());

    settings.n = 1.0;
    CHECK(!sigmos::validate(settings).empty());

    settings.n = 36.0;
    settings.spread = 0.0;
    auto issues = sigmos::validate(settings);
    CHECK(issues.size() == 1);
    CHECK(issues.front().field == "spread");
    CHECK(issues.front().message.find("greater than 0") != std::string::npos);

    settings.spread = 9.6;
    settings.alpha = 0.0;
    CHECK(sigmos::validate(settings).size() == 1);
    settings.alpha = 1.0;
    CHECK(sigmos::validate(settings).size() == 1);

    settings.alpha = 0.05;
    settings.confidence = 1.0;
    CHECK(sigmos::validate(settings).size() == 1);
    settings.confidence = 0.0;
    CHECK(sigmos::validate(settings).size() == 1);

    settings.confidence = 0.95;
    settings.mean = std::numeric_limits<double>::quiet_NaN();
    CHECK(sigmos::validate(settings).size() == 1);
    settings.mean = 82.4;

    settings.nullMean = std::numeric_limits<double>::infinity();
    CHECK(sigmos::validate(settings).size() == 1);
    settings.nullMean = 78.0;

    // A Z-test with n = 1 is legal (sigma is known); a t-test is not.
    settings.kind = sigmos::TestKind::ZTest;
    settings.n = 1.0;
    CHECK(sigmos::validate(settings).empty());
    CHECK(sigmos::runTest(settings).ok);

    settings.kind = sigmos::TestKind::TTest;
    CHECK(!sigmos::validate(settings).empty());

    // Several problems at once produce one issue each, in field order.
    settings.kind = sigmos::TestKind::ZTest;
    settings.n = -4.0;
    settings.spread = -1.0;
    settings.alpha = 2.0;
    CHECK(sigmos::validate(settings).size() >= 3);
}

void testFormattingAndReport() {
    CHECK(sigmos::Format::fixed(82.4, 2) == "82.40");
    CHECK(sigmos::Format::fixed(std::nan(""), 2) == "n/a");
    CHECK(sigmos::Format::signedFixed(4.417, 3) == "+4.417");
    CHECK(sigmos::Format::signedFixed(-1.0, 1) == "-1.0");
    CHECK(sigmos::Format::pValue(0.0060268) == "0.0060");
    CHECK(sigmos::Format::pValue(0.00001) == "< 0.0001");
    CHECK(sigmos::Format::pValue(1.2) == "1.0000");
    CHECK(sigmos::Format::percent(0.95) == "95.0%");
    CHECK(sigmos::Format::integer(36.0) == "36");
    CHECK(sigmos::Format::compact(2.750, 2) == "2.75");
    CHECK(sigmos::Format::compact(3.0, 2) == "3");

    CHECK(sigmos::effectSizeLabel(0.1) == "negligible");
    CHECK(sigmos::effectSizeLabel(0.3) == "small");
    CHECK(sigmos::effectSizeLabel(0.6) == "medium");
    CHECK(sigmos::effectSizeLabel(-1.2) == "large");

    sigmos::TestSettings settings;
    settings.kind = sigmos::TestKind::ZTest;
    settings.n = 36.0;
    settings.mean = 82.417;
    settings.spread = 9.65;
    settings.nullMean = 78.0;
    const sigmos::TestResult result = sigmos::runTest(settings);
    CHECK(!sigmos::interpretationText(result).empty());
    CHECK(sigmos::interpretationText(result).find("rejected") != std::string::npos);

    const std::string report = sigmos::markdownReport(settings, result, "lab04_scores.csv");
    CHECK(report.find("lab04_scores.csv") != std::string::npos);
    CHECK(report.find("Z-test") != std::string::npos);
    CHECK(report.find("REJECT H0") != std::string::npos);
    CHECK(report.find("0.0060") != std::string::npos);

    const std::string csv = sigmos::csvReport(result);
    CHECK(csv.find("test,n,mean") == 0);
    CHECK(csv.find("z-test,36,") != std::string::npos);

    sigmos::TestSettings broken;
    broken.alpha = 0.0;
    const std::string badReport = sigmos::markdownReport(broken, sigmos::runTest(broken), "");
    CHECK(badReport.find("Input error") != std::string::npos);
}

// The export is read by spreadsheets, which is a stricter reader than a person: a column that gains
// a comma, a decimal point that becomes a decimal comma under a locale, or a stray blank line at the
// end is a broken file. The header promises sixteen columns; the row has to keep the promise.
void testCsvExport() {
    sigmos::TestSettings settings;
    settings.kind = sigmos::TestKind::TTest;
    settings.mean = 12.5;
    settings.spread = 3.25;
    settings.n = 18.0;
    settings.nullMean = 11.0;
    settings.alpha = 0.05;
    const sigmos::TestResult result = sigmos::runTest(settings);
    const std::string csv = sigmos::csvReport(result);

    const std::size_t newline = csv.find('\n');
    CHECK(newline != std::string::npos);
    const std::string header = csv.substr(0, newline);
    const std::string row = csv.substr(newline + 1);
    CHECK(row.find('\n') == row.size() - 1);   // one row, one line, nothing after it

    int headerFields = 1;
    int rowFields = 1;
    for (const char c : header) {
        if (c == ',') {
            ++headerFields;
        }
    }
    for (const char c : row) {
        if (c == ',') {
            ++rowFields;
        }
    }
    CHECK(headerFields == 16);
    CHECK(rowFields == headerFields);
    CHECK(header.find(";") == std::string::npos);   // the separator is the comma, and only that
    CHECK(header.find("test,n,mean,spread") == 0);
    CHECK(header.find("decision") != std::string::npos);

    // The decimal point, not a comma: a decimal comma would add a column.
    CHECK(row.find("12.500000") != std::string::npos);
    CHECK(row.find("3.250000") != std::string::npos);
    CHECK(row.find(',') != 0);
    // And the decision is one of the two phrases the report prints, never an empty cell.
    CHECK(row.find("fail to reject H0") != std::string::npos ||
          row.find("reject H0") != std::string::npos);
}

} // namespace

int main() {
    testNormalDistribution();
    testStudentDistribution();
    testZTest();
    testTTest();
    testValidation();
    testFormattingAndReport();
    testCsvExport();

    if (failures == 0) {
        std::cout << "test_statistics: all checks passed\n";
        return 0;
    }
    std::cerr << "test_statistics: " << failures << " failure(s)\n";
    return 1;
}
