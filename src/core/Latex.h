#pragma once
// LaTeX writer used by the Notes page, the exported report and the tests.
// This header is Qt-free: the Qt layer only paints the string this module produces.
#include <string>

namespace sigmos::Latex {

/// Converts plain/unicode maths into LaTeX:
///   "x̄ = 82.42, s = 9.65"              -> "\\bar{x} = 82.42, s = 9.65"
///   "sigma / sqrt(n)"                   -> "\\sigma / \\sqrt{n}"
///   "t(0.975, 35)"                      -> "t(0.975, 35)"
/// Text that already contains a backslash is treated as LaTeX and returned unchanged.
std::string fromPlainMath(const std::string& text);

/// Embeds LaTeX in inline `\(...\)` or display `\[...\]` delimiters; empty input stays empty.
std::string inlineMath(const std::string& latex);
std::string displayMath(const std::string& latex);

/// True when the LaTeX braces balance and every command is known to the preview renderer.
/// `error` receives a one-line message naming the first problem.
bool validate(const std::string& latex, std::string* error = nullptr);

/// Every command the preview renderer understands; also used by validate().
bool isKnownCommand(const std::string& command);

/// Readable plain text for a LaTeX fragment: used by the exported Markdown report, where a PDF
/// preview is not available. "\\frac{a}{b}" -> "a/b", "\\sqrt{x}" -> "sqrt(x)", "\\alpha" -> "α".
std::string toPlainText(const std::string& latex);

/// Number as LaTeX: 6 significant digits, scientific notation as `1.5\times10^{-4}`.
std::string number(double value, int significantDigits = 6);

/// "82.42", "9.65" ... with three decimals, for the readout rows embedded in a note.
std::string fixedNumber(double value, int decimals = 4);

} // namespace sigmos::Latex
