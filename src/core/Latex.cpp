#include "Latex.h"

#include <cctype>
#include <cstdlib>
#include <cmath>
#include <iomanip>
#include <locale>
#include <sstream>
#include <vector>

namespace sigmos::Latex {
namespace {

std::string encode(unsigned code) {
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

std::vector<unsigned> decode(const std::string& text) {
    std::vector<unsigned> codes;
    codes.reserve(text.size());
    for (std::size_t i = 0; i < text.size();) {
        const unsigned char lead = static_cast<unsigned char>(text[i]);
        if (lead < 0x80) {
            codes.push_back(lead);
            ++i;
        } else if ((lead & 0xE0) == 0xC0 && i + 1 < text.size()) {
            codes.push_back(static_cast<unsigned>((lead & 0x1F) << 6) |
                            (static_cast<unsigned char>(text[i + 1]) & 0x3F));
            i += 2;
        } else if ((lead & 0xF0) == 0xE0 && i + 2 < text.size()) {
            codes.push_back(static_cast<unsigned>((lead & 0x0F) << 12) |
                            (static_cast<unsigned>((static_cast<unsigned char>(text[i + 1]) & 0x3F)) << 6) |
                            (static_cast<unsigned char>(text[i + 2]) & 0x3F));
            i += 3;
        } else {
            codes.push_back('?');
            ++i;
        }
    }
    return codes;
}

struct SymbolEntry {
    unsigned code;
    const char* command;   // includes the leading backslash
};

const SymbolEntry kSymbols[] = {
    {0x03b1, "\\alpha"},   {0x03b2, "\\beta"},   {0x03b3, "\\gamma"},  {0x03b4, "\\delta"},
    {0x03b5, "\\epsilon"}, {0x03b8, "\\theta"},  {0x03bb, "\\lambda"}, {0x03bc, "\\mu"},
    {0x03bd, "\\nu"},      {0x03c0, "\\pi"},     {0x03c1, "\\rho"},    {0x03c3, "\\sigma"},
    {0x03c4, "\\tau"},      {0x03c7, "\\chi"},
    {0x03c6, "\\phi"},     {0x03c9, "\\omega"},  {0x03a3, "\\Sigma"},  {0x0394, "\\Delta"},
    {0x03a9, "\\Omega"},   {0x221e, "\\infty"},  {0x00d7, "\\times"},  {0x00b7, "\\cdot"},
    {0x00f7, "\\div"},     {0x00b1, "\\pm"},     {0x2264, "\\leq"},    {0x2265, "\\geq"},
    {0x2260, "\\neq"},     {0x2248, "\\approx"}, {0x2192, "\\to"},     {0x00b0, "^{\\circ}"},
    {0x007c, "\\mid"},
    {0x2026, "\\dots"},    {0x2211, "\\sum"},    {0x222b, "\\int"},    {0x2202, "\\partial"},
    {0x2208, "\\in"},      {0x2212, "-"},
};

const char* symbolCommand(unsigned code) {
    for (const SymbolEntry& entry : kSymbols) {
        if (entry.code == code) {
            return entry.command;
        }
    }
    return nullptr;
}

/// The unicode character a command stands for, when it has a printable one.
bool plainSymbol(unsigned code, unsigned& out) {
    // Keep the plain-text bridge useful to the native preview as well as exported notes. Each
    // printable entry in kSymbols resolves to a glyph instead of leaking its `\\name`.
    switch (code) {
    case 0x03b1: case 0x03b2: case 0x03b3: case 0x03b4: case 0x03b5: case 0x03b8:
    case 0x03bb: case 0x03bc: case 0x03bd: case 0x03c0: case 0x03c1: case 0x03c3: case 0x03c4:
    case 0x03c7:
    case 0x03c6: case 0x03c9: case 0x03a3: case 0x0394: case 0x03a9:
    case 0x221e: case 0x00d7: case 0x00b7: case 0x00f7: case 0x00b1:
    case 0x2264: case 0x2265: case 0x2260: case 0x2248: case 0x2192:
    case 0x2026: case 0x2211: case 0x222b: case 0x2202: case 0x2208: case 0x007c:
        out = code;
        return true;
    default:
        return false;
    }
}

/// 0x2070 is not a contiguous digit block: 1, 2 and 3 live in Latin-1.
unsigned superscriptDigit(unsigned digit) {
    switch (digit) {
    case 1:
        return 0x00b9;
    case 2:
        return 0x00b2;
    case 3:
        return 0x00b3;
    default:
        return 0x2070 + digit;
    }
}

unsigned subscriptDigit(unsigned digit) {
    return 0x2080 + digit;
}

/// Reads `{...}` starting at `pos` (which must point at the opening brace); returns the content
/// and advances `pos` past the closing brace.
std::string readGroup(const std::string& text, std::size_t& pos) {
    std::string content;
    int depth = 0;
    for (; pos < text.size(); ++pos) {
        const char current = text[pos];
        if (current == '{') {
            ++depth;
            if (depth == 1) {
                continue;
            }
        } else if (current == '}') {
            --depth;
            if (depth == 0) {
                ++pos;
                return content;
            }
        }
        content.push_back(current);
    }
    return content;
}

} // namespace

std::string fromPlainMath(const std::string& text) {
    if (text.find('\\') != std::string::npos) {
        return text;
    }

    const std::vector<unsigned> codes = decode(text);
    std::string out;
    for (std::size_t i = 0; i < codes.size(); ++i) {
        const unsigned code = codes[i];

        // Combining macron/hat belongs to the character before it: x + U+0304 -> \bar{x}.
        if (code == 0x0304 || code == 0x0302) {
            if (!out.empty() && std::isalpha(static_cast<unsigned char>(out.back()))) {
                const char base = out.back();
                out.pop_back();
                out += code == 0x0304 ? "\\bar{" : "\\hat{";
                out.push_back(base);
                out.push_back('}');
            }
            continue;
        }

        if (code == 0x221a) {   // square root sign
            std::string radicand;
            if (i + 1 < codes.size() && codes[i + 1] == '(') {
                int depth = 0;
                std::size_t j = i + 1;
                for (; j < codes.size(); ++j) {
                    if (codes[j] == '(') {
                        ++depth;
                        if (depth == 1) {
                            continue;
                        }
                    } else if (codes[j] == ')') {
                        --depth;
                        if (depth == 0) {
                            break;
                        }
                    }
                    radicand += encode(codes[j]);
                }
                i = j;
            } else {
                std::size_t j = i + 1;
                while (j < codes.size() && (std::isalnum(static_cast<unsigned char>(codes[j])) ||
                                            codes[j] == '.')) {
                    radicand += encode(codes[j]);
                    ++j;
                }
                i = j == i + 1 ? i : j - 1;
            }
            out += "\\sqrt{" + radicand + "}";
            continue;
        }

        if (code >= 0x2070 && code <= 0x2079) {   // superscript digits
            out += "^{";
            out.push_back(static_cast<char>('0' + (code - 0x2070)));
            out.push_back('}');
            continue;
        }
        if (code == 0x00b2 || code == 0x00b3 || code == 0x00b9) {
            const char digit = code == 0x00b2 ? '2' : (code == 0x00b3 ? '3' : '1');
            out += "^{";
            out.push_back(digit);
            out.push_back('}');
            continue;
        }
        if (code >= 0x2080 && code <= 0x2089) {   // subscript digits
            out += "_{";
            out.push_back(static_cast<char>('0' + (code - 0x2080)));
            out.push_back('}');
            continue;
        }

        if (const char* command = symbolCommand(code)) {
            out += command;
            if (code == 0x007c) {
                // A command name must end before the next letter (e.g. |dx|).
                out += "{}";
            }
            continue;
        }

        if (code == '%' || code == '&' || code == '#' || code == '$') {
            out.push_back('\\');
            out.push_back(static_cast<char>(code));
            continue;
        }

        out += encode(code);
    }
    return out;
}

std::string inlineMath(const std::string& latex) {
    if (latex.empty()) {
        return {};
    }
    return "\\(" + latex + "\\)";
}

std::string displayMath(const std::string& latex) {
    if (latex.empty()) {
        return {};
    }
    return "\\[" + latex + "\\]";
}

bool isKnownCommand(const std::string& command) {
    static const char* known[] = {
        "alpha", "beta", "gamma", "delta", "epsilon", "theta", "lambda", "mu", "nu", "pi", "rho",
        "chi",
        "sigma", "tau", "phi", "omega", "Sigma", "Delta", "Omega", "infty", "times", "cdot", "div",
        "pm", "leq", "geq", "neq", "approx", "to", "circ", "dots", "sum", "int", "partial", "in",
        "mid",
        "frac", "dfrac", "sqrt", "bar", "hat", "vec", "text", "mathrm", "left", "right", "bar",
        "sin", "cos", "tan", "log", "ln", "exp",
    };
    for (const char* name : known) {
        if (command == name) {
            return true;
        }
    }
    return false;
}

bool validate(const std::string& latex, std::string* error) {
    int depth = 0;
    for (std::size_t i = 0; i < latex.size(); ++i) {
        const char current = latex[i];
        if (current == '{') {
            ++depth;
        } else if (current == '}') {
            --depth;
            if (depth < 0) {
                if (error != nullptr) {
                    *error = "Unmatched '}' at position " + std::to_string(i);
                }
                return false;
            }
        } else if (current == '\\') {
            std::size_t j = i + 1;
            std::string name;
            while (j < latex.size() && std::isalpha(static_cast<unsigned char>(latex[j]))) {
                name.push_back(latex[j]);
                ++j;
            }
            if (name.empty()) {
                if (j >= latex.size()) {
                    if (error != nullptr) {
                        *error = "The formula ends with a lone backslash";
                    }
                    return false;
                }
                ++i;   // escaped character such as '\{' or '\%'
                continue;
            }
            if (!isKnownCommand(name)) {
                if (error != nullptr) {
                    *error = "Unknown command \\" + name;
                }
                return false;
            }
            i = j - 1;
        }
    }
    if (depth != 0) {
        if (error != nullptr) {
            *error = depth > 0 ? "Missing '}'" : "Missing '{'";
        }
        return false;
    }
    return true;
}

std::string toPlainText(const std::string& latex) {
    std::string out;
    for (std::size_t i = 0; i < latex.size();) {
        const char current = latex[i];
        if (current == '\\') {
            std::size_t j = i + 1;
            std::string name;
            while (j < latex.size() && std::isalpha(static_cast<unsigned char>(latex[j]))) {
                name.push_back(latex[j]);
                ++j;
            }
            if (name == "frac" || name == "dfrac") {
                std::size_t pos = j;
                while (pos < latex.size() && latex[pos] == ' ') {
                    ++pos;
                }
                if (pos < latex.size() && latex[pos] == '{') {
                    std::string numerator = readGroup(latex, pos);
                    while (pos < latex.size() && latex[pos] == ' ') {
                        ++pos;
                    }
                    std::string denominator;
                    if (pos < latex.size() && latex[pos] == '{') {
                        denominator = readGroup(latex, pos);
                    }
                    out += toPlainText(numerator) + "/" + toPlainText(denominator);
                    i = pos;
                    continue;
                }
            }
            if (name == "sqrt") {
                std::size_t pos = j;
                while (pos < latex.size() && latex[pos] == ' ') {
                    ++pos;
                }
                if (pos < latex.size() && latex[pos] == '{') {
                    const std::string radicand = readGroup(latex, pos);
                    out += "sqrt(" + toPlainText(radicand) + ")";
                    i = pos;
                    continue;
                }
            }
            if (name == "bar" || name == "hat" || name == "vec") {
                std::size_t pos = j;
                while (pos < latex.size() && latex[pos] == ' ') {
                    ++pos;
                }
                if (pos < latex.size() && latex[pos] == '{') {
                    std::string base = toPlainText(readGroup(latex, pos));
                    out += base;
                    out += name == "bar" ? "\u0304" : (name == "hat" ? "\u0302" : "\u20d7");
                    i = pos;
                    continue;
                }
            }
            if (name == "text" || name == "mathrm") {
                std::size_t pos = j;
                while (pos < latex.size() && latex[pos] == ' ') {
                    ++pos;
                }
                if (pos < latex.size() && latex[pos] == '{') {
                    out += readGroup(latex, pos);
                    i = pos;
                    continue;
                }
            }
            bool replaced = false;
            for (const SymbolEntry& entry : kSymbols) {
                if (entry.command[0] != '\\' || name != entry.command + 1) {
                    continue;
                }
                unsigned code = 0;
                if (plainSymbol(entry.code, code)) {
                    out += encode(code);
                } else if (entry.code == 0x00b0) {
                    out += encode(0x00b0);
                } else {
                    out += entry.command;
                }
                replaced = true;
                break;
            }
            if (!replaced && (name == "sin" || name == "cos" || name == "tan" ||
                              name == "log" || name == "ln" || name == "exp")) {
                out += name;
                replaced = true;
            }
            if (!replaced) {
                out += "\\" + name;
            }
            i = j;
            continue;
        }
        if (current == '{' || current == '}') {
            ++i;
            continue;
        }
        if (current == '^' || current == '_') {
            std::size_t pos = i + 1;
            if (pos < latex.size() && latex[pos] == '{') {
                const std::string group = readGroup(latex, pos);
                if (group.size() == 1 && std::isdigit(static_cast<unsigned char>(group[0]))) {
                    const unsigned digit = static_cast<unsigned>(group[0] - '0');
                    out += encode(current == '^' ? superscriptDigit(digit) : subscriptDigit(digit));
                } else {
                    out += std::string(current == '^' ? "^" : "_") + "(" + group + ")";
                }
                i = pos;
                continue;
            }
            if (pos < latex.size() && std::isdigit(static_cast<unsigned char>(latex[pos]))) {
                const unsigned digit = static_cast<unsigned>(latex[pos] - '0');
                out += encode(current == '^' ? superscriptDigit(digit) : subscriptDigit(digit));
                i = pos + 1;
                continue;
            }
        }
        out.push_back(current);
        ++i;
    }
    return out;
}

std::string number(double value, int significantDigits) {
    if (!std::isfinite(value)) {
        return "n/a";
    }
    std::ostringstream out;
    out.imbue(std::locale::classic());
    out << std::setprecision(significantDigits <= 0 ? 6 : significantDigits) << value;
    std::string text = out.str();

    const std::string::size_type e = text.find('e');
    if (e == std::string::npos) {
        return text;
    }
    const std::string mantissa = text.substr(0, e);
    const int exponent = std::atoi(text.c_str() + static_cast<std::ptrdiff_t>(e) + 1);
    return mantissa + "\\times10^{" + std::to_string(exponent) + "}";
}

std::string fixedNumber(double value, int decimals) {
    if (!std::isfinite(value)) {
        return "n/a";
    }
    std::ostringstream out;
    out.imbue(std::locale::classic());
    out << std::fixed << std::setprecision(decimals < 0 ? 0 : decimals) << value;
    return out.str();
}

} // namespace sigmos::Latex
