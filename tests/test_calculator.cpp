// Calculator engine: precedence, functions, error messages, Ans/history and formatting.
#include "Calculator.h"

#include <cmath>
#include <iostream>
#include <stdexcept>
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

std::string errorOf(const std::string& expression) {
    try {
        sigmos::Calculator::evaluate(expression);
    } catch (const std::exception& error) {
        return error.what();
    }
    return {};
}

void testArithmetic() {
    CHECK(near(sigmos::Calculator::evaluate("1+2*3"), 7.0));
    CHECK(near(sigmos::Calculator::evaluate("(1+2)*3"), 9.0));
    CHECK(near(sigmos::Calculator::evaluate("2^3^2"), 512.0));      // right-associative
    CHECK(near(sigmos::Calculator::evaluate("-2^2"), -4.0));        // unary binds looser than ^
    CHECK(near(sigmos::Calculator::evaluate("2^-3"), 0.125));
    CHECK(near(sigmos::Calculator::evaluate("10/4"), 2.5));
    CHECK(near(sigmos::Calculator::evaluate("0.1+0.2"), 0.3, 1e-12));
    CHECK(near(sigmos::Calculator::evaluate("5!"), 120.0));
    CHECK(near(sigmos::Calculator::evaluate("2!+3"), 5.0));
    CHECK(near(sigmos::Calculator::evaluate("  7  "), 7.0));
}

void testFunctions() {
    CHECK(near(sigmos::Calculator::evaluate("sqrt(16)"), 4.0));
    CHECK(near(sigmos::Calculator::evaluate("cbrt(-27)"), -3.0));
    CHECK(near(sigmos::Calculator::evaluate("abs(-3.5)"), 3.5));
    CHECK(near(sigmos::Calculator::evaluate("ln(e)"), 1.0, 1e-12));
    CHECK(near(sigmos::Calculator::evaluate("log(1000)"), 3.0, 1e-12));
    CHECK(near(sigmos::Calculator::evaluate("log2(8)"), 3.0, 1e-12));
    CHECK(near(sigmos::Calculator::evaluate("exp(0)"), 1.0, 1e-12));
    CHECK(near(sigmos::Calculator::evaluate("sin(pi/2)"), 1.0, 1e-12));
    CHECK(near(sigmos::Calculator::evaluate("cos(0)"), 1.0, 1e-12));
    CHECK(near(sigmos::Calculator::evaluate("atan(1)"), 0.7853981633974483, 1e-12));
    CHECK(near(sigmos::Calculator::evaluate("round(2.6)"), 3.0));
    CHECK(near(sigmos::Calculator::evaluate("floor(2.6)"), 2.0));
    CHECK(near(sigmos::Calculator::evaluate("ceil(2.1)"), 3.0));
    // Statistics-flavoured helpers used by the notes keypad.
    CHECK(near(sigmos::Calculator::evaluate("sqrt(36)/6"), 1.0));
    CHECK(near(sigmos::Calculator::evaluate("1.96*sqrt(9.65^2/36)"), 3.1523333, 1e-6));
    CHECK(near(sigmos::Calculator::evaluate("deg(pi)"), 180.0, 1e-9));
}

void testErrors() {
    CHECK(errorOf("1/0") == "Division by zero");
    CHECK(errorOf("sqrt(-1)") == "sqrt needs a value >= 0");
    CHECK(errorOf("ln(0)") == "ln needs a value > 0");
    CHECK(errorOf("2+") == "The expression is incomplete");
    CHECK(errorOf("") == "The expression is empty");
    CHECK(errorOf("foo(1)") == "Unknown function 'foo'");
    CHECK(errorOf("x+1") == "Unknown name 'x'");
    CHECK(errorOf("1.5!") == "Factorial needs a whole number >= 0");
    CHECK(errorOf("(1+2") == "Missing ')'");
    CHECK(errorOf("1+2)").find("Unexpected character") == 0);
    CHECK(!errorOf("asin(2)").empty());
}

void testHistoryAndAns() {
    sigmos::Calculator calculator(3);
    const sigmos::Calculator::Entry first = calculator.calculate("2+2");
    CHECK(first.ok);
    CHECK(first.result == "4");
    CHECK(near(calculator.ans(), 4.0));

    const sigmos::Calculator::Entry second = calculator.calculate("ans*3");
    CHECK(second.ok);
    CHECK(second.result == "12");

    const sigmos::Calculator::Entry broken = calculator.calculate("1/0");
    CHECK(!broken.ok);
    CHECK(broken.error == "Division by zero");
    CHECK(near(calculator.ans(), 12.0));   // a failed entry never moves Ans

    CHECK(calculator.history().size() == 3);
    CHECK(calculator.history().front().expression == "1/0");
    CHECK(calculator.history().back().expression == "2+2");

    calculator.calculate("1+1");
    CHECK(calculator.history().size() == 3);   // limit respected, newest kept

    calculator.clearHistory();
    CHECK(calculator.history().empty());
    CHECK(near(calculator.ans(), 0.0));

    calculator.calculate("8+5");
    calculator.clearHistoryPreservingAns();
    CHECK(calculator.history().empty());
    CHECK(near(calculator.ans(), 13.0));
}

void testFormatting() {
    CHECK(sigmos::Calculator::formatResult(0.1 + 0.2) == "0.3");
    CHECK(sigmos::Calculator::formatResult(4.0) == "4");
    CHECK(sigmos::Calculator::formatResult(-0.0) == "0");
    CHECK(sigmos::Calculator::formatResult(1.0 / 3.0) == "0.3333333333");
    CHECK(sigmos::Calculator::formatResult(1e20).find("e+20") != std::string::npos);
    CHECK(sigmos::Calculator::formatResult(std::nan("")) == "n/a");
}

void testNormalize() {
    CHECK(sigmos::Calculator::normalize("2\u00d73") == "2*3");
    CHECK(sigmos::Calculator::normalize("6\u00f72") == "6/2");
    CHECK(sigmos::Calculator::normalize("5\u22123") == "5-3");
    CHECK(sigmos::Calculator::normalize("2\u00b2") == "2^2");
    CHECK(near(sigmos::Calculator::evaluate("\u221a(9)"), 3.0));
    CHECK(near(sigmos::Calculator::evaluate("2\u00d73"), 6.0));
    CHECK(near(sigmos::Calculator::evaluate("2\u03c0"), 6.283185307179586, 1e-12));
}

} // namespace

int main() {
    testArithmetic();
    testFunctions();
    testErrors();
    testHistoryAndAns();
    testFormatting();
    testNormalize();

    if (failures == 0) {
        std::cout << "test_calculator: all checks passed\n";
        return 0;
    }
    std::cerr << "test_calculator: " << failures << " failure(s)\n";
    return 1;
}
