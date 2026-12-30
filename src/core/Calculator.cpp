#include "Calculator.h"

#include <cctype>
#include <cmath>
#include <cstdlib>
#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace sigmos {
namespace {

constexpr double kPi = 3.14159265358979323846;

class Parser {
public:
    Parser(const std::string& text, double ans) : text_(text), ans_(ans) {}

    double parse() {
        const double value = expression();
        skipSpaces();
        if (pos_ != text_.size()) {
            fail("Unexpected character '" + std::string(1, text_[pos_]) + "'");
        }
        if (!std::isfinite(value)) {
            fail("The result is not a finite number");
        }
        return value;
    }

private:
    [[noreturn]] void fail(const std::string& message) {
        throw std::runtime_error(message);
    }

    void skipSpaces() {
        while (pos_ < text_.size() && std::isspace(static_cast<unsigned char>(text_[pos_]))) {
            ++pos_;
        }
    }

    bool consume(char symbol) {
        skipSpaces();
        if (pos_ < text_.size() && text_[pos_] == symbol) {
            ++pos_;
            return true;
        }
        return false;
    }

    double expression() {
        double value = term();
        for (;;) {
            if (consume('+')) {
                value += term();
            } else if (consume('-')) {
                value -= term();
            } else {
                return value;
            }
        }
    }

    double term() {
        double value = unary();
        for (;;) {
            if (consume('*')) {
                value *= unary();
            } else if (consume('/')) {
                const double divisor = unary();
                if (divisor == 0.0) {
                    fail("Division by zero");
                }
                value /= divisor;
            } else {
                skipSpaces();
                // Implicit multiplication: "2pi", "3(4+5)" and "2sqrt(9)" all read naturally.
                if (pos_ < text_.size() &&
                    (std::isalpha(static_cast<unsigned char>(text_[pos_])) || text_[pos_] == '(')) {
                    value *= unary();
                    continue;
                }
                return value;
            }
        }
    }

    double unary() {
        if (consume('+')) {
            return unary();
        }
        if (consume('-')) {
            return -unary();
        }
        return power();
    }

    double power() {
        double base = postfix();
        skipSpaces();
        if (pos_ < text_.size() && text_[pos_] == '^') {
            ++pos_;
            const double exponent = unary();   // right-associative, and 2^-3 works
            base = std::pow(base, exponent);
        }
        return base;
    }

    double postfix() {
        double value = primary();
        for (;;) {
            skipSpaces();
            if (pos_ < text_.size() && text_[pos_] == '!') {
                ++pos_;
                value = factorial(value);
            } else {
                return value;
            }
        }
    }

    static double factorial(double value) {
        if (value < 0.0 || std::fabs(value - std::floor(value + 0.5)) > 1e-9) {
            throw std::runtime_error("Factorial needs a whole number >= 0");
        }
        if (value > 170.0) {
            throw std::runtime_error("Factorial is too large to show");
        }
        double result = 1.0;
        for (int i = 2; i <= static_cast<int>(value); ++i) {
            result *= static_cast<double>(i);
        }
        return result;
    }

    double primary() {
        skipSpaces();
        if (pos_ >= text_.size()) {
            fail("The expression is incomplete");
        }

        if (consume('(')) {
            const double value = expression();
            if (!consume(')')) {
                fail("Missing ')'");
            }
            return value;
        }

        const char current = text_[pos_];
        if (std::isdigit(static_cast<unsigned char>(current)) || current == '.') {
            return number();
        }
        if (std::isalpha(static_cast<unsigned char>(current))) {
            return identifier();
        }
        fail("Unexpected character '" + std::string(1, current) + "'");
    }

    double number() {
        const char* begin = text_.c_str() + static_cast<std::ptrdiff_t>(pos_);
        char* end = nullptr;
        const double value = std::strtod(begin, &end);
        if (end == begin) {
            fail("The expression is incomplete");
        }
        pos_ += static_cast<std::size_t>(end - begin);
        return value;
    }

    double identifier() {
        std::string name;
        while (pos_ < text_.size() && (std::isalpha(static_cast<unsigned char>(text_[pos_])) ||
                                       std::isdigit(static_cast<unsigned char>(text_[pos_])))) {
            name.push_back(text_[pos_]);
            ++pos_;
        }

        if (name == "pi") {
            return kPi;
        }
        if (name == "e") {
            return 2.71828182845904523536;
        }
        if (name == "ans") {
            return ans_;
        }

        if (!consume('(')) {
            fail("Unknown name '" + name + "'");
        }
        const double argument = expression();
        if (!consume(')')) {
            fail("Missing ')' after " + name);
        }
        return call(name, argument);
    }

    static double call(const std::string& name, double x) {
        if (name == "sqrt") {
            if (x < 0.0) {
                throw std::runtime_error("sqrt needs a value >= 0");
            }
            return std::sqrt(x);
        }
        if (name == "cbrt") {
            return x < 0.0 ? -std::cbrt(-x) : std::cbrt(x);
        }
        if (name == "abs") {
            return std::fabs(x);
        }
        if (name == "exp") {
            return std::exp(x);
        }
        if (name == "ln") {
            if (x <= 0.0) {
                throw std::runtime_error("ln needs a value > 0");
            }
            return std::log(x);
        }
        if (name == "log") {
            if (x <= 0.0) {
                throw std::runtime_error("log needs a value > 0");
            }
            return std::log10(x);
        }
        if (name == "log2") {
            if (x <= 0.0) {
                throw std::runtime_error("log2 needs a value > 0");
            }
            return std::log2(x);
        }
        if (name == "sin") {
            return std::sin(x);
        }
        if (name == "cos") {
            return std::cos(x);
        }
        if (name == "tan") {
            return std::tan(x);
        }
        if (name == "asin") {
            if (x < -1.0 || x > 1.0) {
                throw std::runtime_error("asin needs a value in [-1, 1]");
            }
            return std::asin(x);
        }
        if (name == "acos") {
            if (x < -1.0 || x > 1.0) {
                throw std::runtime_error("acos needs a value in [-1, 1]");
            }
            return std::acos(x);
        }
        if (name == "atan") {
            return std::atan(x);
        }
        if (name == "floor") {
            return std::floor(x);
        }
        if (name == "ceil") {
            return std::ceil(x);
        }
        if (name == "round") {
            return std::round(x);
        }
        if (name == "rad") {
            return x * kPi / 180.0;
        }
        if (name == "deg") {
            return x * 180.0 / kPi;
        }
        if (name == "gamma") {
            return std::tgamma(x);
        }
        throw std::runtime_error("Unknown function '" + name + "'");
    }

    const std::string& text_;
    double ans_;
    std::size_t pos_ = 0;
};

} // namespace

namespace {

std::string utf8(unsigned code) {
    std::string out;
    if (code < 0x80) {
        out.push_back(static_cast<char>(code));
    } else if (code < 0x800) {
        out.push_back(static_cast<char>(0xC0 | (code >> 6)));
        out.push_back(static_cast<char>(0x80 | (code & 0x3F)));
    } else {
        out.push_back(static_cast<char>(0xE0 | (code >> 12)));
        out.push_back(static_cast<char>(0x80 | ((code >> 6) & 0x3F)));
        out.push_back(static_cast<char>(0x80 | (code & 0x3F)));
    }
    return out;
}

} // namespace

std::string Calculator::normalize(std::string text) {
    struct Replacement {
        unsigned code;
        const char* to;
    };
    static const Replacement replacements[] = {
        {0x00d7, "*"},     // multiplication sign
        {0x00b7, "*"},     // middle dot
        {0x00f7, "/"},     // division sign
        {0x2212, "-"},     // true minus
        {0x03c0, "pi"},    // pi
        {0x221a, "sqrt"},  // radical
        {0x00b2, "^2"},
        {0x00b3, "^3"},
        {0x00b9, "^1"},
        {0x2070, "^0"},
        {0x2074, "^4"},
        {0x2075, "^5"},
        {0x00bd, "0.5"},
        {0x00bc, "0.25"},
    };
    for (const Replacement& replacement : replacements) {
        const std::string from = utf8(replacement.code);
        const std::string to = replacement.to;
        std::string::size_type position = 0;
        while ((position = text.find(from, position)) != std::string::npos) {
            text.replace(position, from.size(), to);
            position += to.size();
        }
    }
    return text;
}

double Calculator::evaluate(const std::string& expression, double ans) {
    if (expression.empty()) {
        throw std::runtime_error("The expression is empty");
    }
    const std::string normalized = normalize(expression);
    Parser parser(normalized, ans);
    return parser.parse();
}

Calculator::Entry Calculator::calculate(const std::string& expression) {
    Entry entry;
    entry.expression = expression;
    try {
        const double value = evaluate(expression, ans_);
        entry.ok = true;
        entry.result = formatResult(value);
        ans_ = value;
    } catch (const std::exception& error) {
        entry.ok = false;
        entry.error = error.what();
    }
    history_.insert(history_.begin(), entry);
    trim();
    return entry;
}

std::string Calculator::formatResult(double value) {
    if (!std::isfinite(value)) {
        return "n/a";
    }
    const double magnitude = std::fabs(value);
    if (magnitude != 0.0 && (magnitude >= 1.0e12 || magnitude < 1.0e-6)) {
        std::ostringstream out;
        out << std::setprecision(10) << std::scientific << value;
        return out.str();
    }
    std::ostringstream out;
    out << std::setprecision(10) << std::defaultfloat << value;
    std::string text = out.str();
    if (text.find('.') != std::string::npos && text.find('e') == std::string::npos) {
        while (!text.empty() && text.back() == '0') {
            text.pop_back();
        }
        if (!text.empty() && text.back() == '.') {
            text.pop_back();
        }
    }
    if (text == "-0") {
        text = "0";
    }
    return text;
}

void Calculator::setHistoryLimit(std::size_t limit) {
    historyLimit_ = limit == 0 ? 1 : limit;
    trim();
}

void Calculator::clearHistory() {
    history_.clear();
    ans_ = 0.0;
}

void Calculator::clearHistoryPreservingAns() {
    history_.clear();
}

void Calculator::trim() {
    while (history_.size() > historyLimit_) {
        history_.pop_back();
    }
}

} // namespace sigmos
