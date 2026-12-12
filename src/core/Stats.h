#pragma once
// One-sample statistical engine. Qt-free on purpose: the numeric tests run without a GUI toolkit.
#include <string>
#include <vector>

namespace math105 {

enum class TestKind { ZTest, TTest };
enum class Tail { TwoTailed, LeftTailed, RightTailed };

/// "z", "t" (lower-case symbol used next to numbers in the readout).
const char* statisticName(TestKind kind);
/// "Z-TEST" / "T-TEST".
const char* testKindLabel(TestKind kind);
/// "two-tailed" / "left-tailed" / "right-tailed".
const char* tailName(Tail tail);

/// Everything the workbench needs to run a one-sample test.
/// `spread` is the known population sigma for a Z-test, or the sample s for a t-test.
struct TestSettings {
    TestKind kind = TestKind::TTest;
    Tail tail = Tail::TwoTailed;
    double n = 36.0;
    double mean = 82.4;
    double spread = 9.6;
    double nullMean = 78.0;
    double confidence = 0.95; // 0.95 == 95 %
    double alpha = 0.05;
};

struct ValidationIssue {
    std::string field;
    std::string message;
};

/// A complete readout for one test. `ok` is false when validation failed and
/// `issues` then carries one message per rejected field.
struct TestResult {
    bool ok = false;
    std::vector<ValidationIssue> issues;

    TestKind kind = TestKind::TTest;
    Tail tail = Tail::TwoTailed;
    double n = 0.0;
    double mean = 0.0;
    double spread = 0.0;
    double nullMean = 0.0;
    double confidence = 0.0;
    double alpha = 0.0;

    double df = 0.0;
    double standardError = 0.0;
    double statistic = 0.0;
    double pValue = 1.0;
    /// Positive magnitude of the critical value (1.9600 for alpha = 0.05, two-tailed, Z).
    double criticalValue = 0.0;
    double ciLower = 0.0;
    double ciUpper = 0.0;
    double marginOfError = 0.0;
    double difference = 0.0;
    /// Cohen's d for a one-sample test: (xbar - mu0) / spread.
    double effectSize = 0.0;
    bool rejectNull = false;
};

std::vector<ValidationIssue> validate(const TestSettings& settings);

/// Validates then computes. On failure the returned result keeps the echoed settings,
/// `ok == false`, and the human-readable issues.
TestResult runTest(const TestSettings& settings);

// ---------- distributions ----------
double normalPdf(double z);
double normalCdf(double z);
/// Inverse standard normal CDF (bisection + erfc; exact to double precision).
double normalQuantile(double p);

double studentTPdf(double t, double df);
double studentTCdf(double t, double df);
double studentTQuantile(double p, double df);

double distributionPdf(TestKind kind, double x, double df);
double distributionCdf(TestKind kind, double x, double df);
double distributionQuantile(TestKind kind, double p, double df);

// ---------- presentation helpers (testable, UI-agnostic) ----------
/// "REJECT H0" / "FAIL TO REJECT H0" / "NO RESULT".
std::string verdictLabel(const TestResult& result);
/// |d| < 0.2 negligible, < 0.5 small, < 0.8 medium, >= 0.8 large.
std::string effectSizeLabel(double d);
/// One paragraph of model interpretation for the results card.
std::string interpretationText(const TestResult& result);

} // namespace math105
