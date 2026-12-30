// LaTeX writer: plain maths -> LaTeX, validation, and the plain-text mirror used in reports.
#include "Latex.h"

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

#define CHECK_EQUAL(actual, expected)                                                              \
    do {                                                                                           \
        const std::string value_ = (actual);                                                       \
        const std::string wanted_ = (expected);                                                    \
        if (value_ != wanted_) {                                                                   \
            ++failures;                                                                            \
            std::cerr << "FAIL line " << __LINE__ << ": got '" << value_ << "' wanted '" << wanted_ \
                      << "'\n";                                                                    \
        }                                                                                          \
    } while (0)

void testPlainToLatex() {
    // x with a combining macron becomes \bar{x}
    CHECK_EQUAL(sigmos::Latex::fromPlainMath("x\u0304 = 82.4167"), "\\bar{x} = 82.4167");
    CHECK_EQUAL(sigmos::Latex::fromPlainMath("p\u0302 = 0.35"), "\\hat{p} = 0.35");
    CHECK_EQUAL(sigmos::Latex::fromPlainMath("\u03c3 / \u221an"), "\\sigma / \\sqrt{n}");
    CHECK_EQUAL(sigmos::Latex::fromPlainMath("\u221a(9.6522^2/36)"), "\\sqrt{9.6522^2/36}");
    CHECK_EQUAL(sigmos::Latex::fromPlainMath("\u03b1 = 0.05"), "\\alpha = 0.05");
    CHECK_EQUAL(sigmos::Latex::fromPlainMath("\u03c0 = 3.14"), "\\pi = 3.14");
    CHECK_EQUAL(sigmos::Latex::fromPlainMath("\u03c7^2 = 4.1"), "\\chi^2 = 4.1");
    CHECK_EQUAL(sigmos::Latex::fromPlainMath("t = 2.7455 \u00b7 df 35"), "t = 2.7455 \\cdot df 35");
    CHECK_EQUAL(sigmos::Latex::fromPlainMath("H\u2080 : \u03bc = 78"), "H_{0} : \\mu = 78");
    CHECK_EQUAL(sigmos::Latex::fromPlainMath("s\u00b2 = 93.16"), "s^{2} = 93.16");
    CHECK_EQUAL(sigmos::Latex::fromPlainMath("P(X \u2264 2) = 0.42"), "P(X \\leq 2) = 0.42");
    CHECK_EQUAL(sigmos::Latex::fromPlainMath("5% of n"), "5\\% of n");

    // Already-LaTeX input is returned untouched.
    CHECK_EQUAL(sigmos::Latex::fromPlainMath("\\frac{x}{n}"), "\\frac{x}{n}");
    CHECK_EQUAL(sigmos::Latex::fromPlainMath(""), "");
}

void testWrappers() {
    CHECK_EQUAL(sigmos::Latex::inlineMath("x=1"), "\\(x=1\\)");
    CHECK_EQUAL(sigmos::Latex::displayMath("x=1"), "\\[x=1\\]");
    CHECK_EQUAL(sigmos::Latex::inlineMath(""), "");
}

void testValidation() {
    std::string error;
    CHECK(sigmos::Latex::validate("\\frac{x}{n}", &error));
    CHECK(error.empty());
    CHECK(sigmos::Latex::validate("\\sqrt{9.65^2/36}"));
    CHECK(sigmos::Latex::validate("H_{0}: \\mu = 78"));
    CHECK(sigmos::Latex::validate("\\chi^{2} = 4.1"));
    CHECK(sigmos::Latex::validate("p = P(A \\mid H_0)"));

    CHECK(!sigmos::Latex::validate("\\frac{x}{n", &error));
    CHECK(error.find('}') != std::string::npos);
    CHECK(!sigmos::Latex::validate("x}", &error));
    CHECK(!sigmos::Latex::validate("\\unknown{x}", &error));
    CHECK(error.find("unknown") != std::string::npos);
    CHECK(!sigmos::Latex::validate("x \\", &error));
    CHECK(sigmos::Latex::isKnownCommand("sigma"));
    CHECK(sigmos::Latex::isKnownCommand("chi"));
    CHECK(sigmos::Latex::isKnownCommand("mid"));
    CHECK(!sigmos::Latex::isKnownCommand("optics"));
}

void testPlainText() {
    CHECK_EQUAL(sigmos::Latex::toPlainText("\\frac{x}{n}"), "x/n");
    CHECK_EQUAL(sigmos::Latex::toPlainText("\\sqrt{n}"), "sqrt(n)");
    CHECK_EQUAL(sigmos::Latex::toPlainText("H_{0}"), "H\u2080");
    CHECK_EQUAL(sigmos::Latex::toPlainText("s^{2}"), "s\u00b2");
    CHECK_EQUAL(sigmos::Latex::toPlainText("\\bar{x}"), "x\u0304");
    CHECK_EQUAL(sigmos::Latex::toPlainText("\\sigma"), "\u03c3");
    CHECK_EQUAL(sigmos::Latex::toPlainText("\\chi^{2}"), "\u03c7\u00b2");
    CHECK_EQUAL(sigmos::Latex::toPlainText("A \\mid H_0"), "A | H\u2080");
    CHECK_EQUAL(sigmos::Latex::toPlainText("\\neq \\leq \\geq \\infty"),
                "\u2260 \u2264 \u2265 \u221e");
    CHECK_EQUAL(sigmos::Latex::toPlainText("\\beta + \\epsilon + \\sum + \\int"),
                "\u03b2 + \u03b5 + \u2211 + \u222b");
    CHECK_EQUAL(sigmos::Latex::toPlainText("\\pi \\sin(x)"), "\u03c0 sin(x)");
    CHECK_EQUAL(sigmos::Latex::toPlainText("\\frac{\\bar{x} - \\mu}{s/\\sqrt{n}}"),
                "x\u0304 - \u03bc/s/sqrt(n)");
    CHECK_EQUAL(sigmos::Latex::toPlainText("plain text"), "plain text");
}

void testNumbers() {
    CHECK_EQUAL(sigmos::Latex::number(0.5), "0.5");
    CHECK_EQUAL(sigmos::Latex::number(1234567.0, 6), "1.23457\\times10^{6}");
    // Regression: preserve a negative scientific-notation exponent as a grouped LaTeX power.
    CHECK_EQUAL(sigmos::Latex::number(0.000001234, 3), "1.23\\times10^{-6}");
    CHECK_EQUAL(sigmos::Latex::number(0.0001234, 3), "0.000123");
    CHECK_EQUAL(sigmos::Latex::fixedNumber(82.41666, 4), "82.4167");
    CHECK_EQUAL(sigmos::Latex::fixedNumber(9.65, 2), "9.65");
}

} // namespace

int main() {
    testPlainToLatex();
    testWrappers();
    testValidation();
    testPlainText();
    testNumbers();

    if (failures == 0) {
        std::cout << "test_latex: all checks passed\n";
        return 0;
    }
    std::cerr << "test_latex: " << failures << " failure(s)\n";
    return 1;
}
