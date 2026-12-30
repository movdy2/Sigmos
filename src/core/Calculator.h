#pragma once
// Scientific calculator engine for the Notes page keypad. Qt-free and unit tested.
#include <cstddef>
#include <string>
#include <vector>

namespace sigmos {

/// Recursive-descent evaluator for calculator text: numbers, + - * / ^ ( ), the constants
/// `pi` and `e`, the previous answer `ans`, postfix `!` and the one-argument functions
/// sqrt abs exp ln log log2 sin cos tan asin acos atan floor ceil round.
///
/// Throws std::runtime_error with a readable message on bad input, so the UI can show the
/// same text the tests assert on.
class Calculator {
public:
    struct Entry {
        std::string expression;
        std::string result;   // formatted value, empty when !ok
        std::string error;    // readable message when !ok
        bool ok = false;
    };

    explicit Calculator(std::size_t historyLimit = 12) : historyLimit_(historyLimit) {}

    static double evaluate(const std::string& expression, double ans = 0.0);

    /// Evaluates, appends to the history (newest first) and updates `ans` on success.
    Entry calculate(const std::string& expression);

    /// 10 significant digits, no trailing zeros: "2.828427125", "1e+20", "0.3".
    static std::string formatResult(double value);

    /// Turns keyboard/unicode maths into ASCII: x, ×, ÷, −, π, √ and superscripts.
    static std::string normalize(std::string text);

    double ans() const { return ans_; }
    const std::vector<Entry>& history() const { return history_; }
    void setHistoryLimit(std::size_t limit);
    void clearHistory();
    void clearHistoryPreservingAns();

private:
    void trim();

    std::size_t historyLimit_;
    std::vector<Entry> history_;
    double ans_ = 0.0;
};

} // namespace sigmos
