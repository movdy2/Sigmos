#include "Format.h"

#include <cmath>
#include <iomanip>
#include <locale>
#include <sstream>

namespace math105::Format {
namespace {

std::string fixedWith(double value, int decimals, bool signedValue) {
    if (!std::isfinite(value)) {
        return "n/a";
    }
    std::ostringstream stream;
    stream.imbue(std::locale::classic());
    stream << std::fixed << std::setprecision(decimals);
    if (signedValue && value >= 0.0) {
        stream << '+';
    }
    stream << value;
    return stream.str();
}

} // namespace

std::string fixed(double value, int decimals) {
    return fixedWith(value, decimals, false);
}

std::string signedFixed(double value, int decimals) {
    return fixedWith(value, decimals, true);
}

std::string compact(double value, int decimals) {
    if (!std::isfinite(value)) {
        return "n/a";
    }
    std::ostringstream stream;
    stream.imbue(std::locale::classic());
    stream << std::fixed << std::setprecision(decimals) << value;
    std::string text = stream.str();
    if (text.find('.') != std::string::npos) {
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

std::string pValue(double p) {
    if (!std::isfinite(p)) {
        return "n/a";
    }
    if (p < 0.0) {
        p = 0.0;
    }
    if (p > 1.0) {
        p = 1.0;
    }
    if (p < 0.00005) {
        return "< 0.0001";
    }
    return fixed(p, 4);
}

std::string percent(double fraction, int decimals) {
    if (!std::isfinite(fraction)) {
        return "n/a";
    }
    return fixed(fraction * 100.0, decimals) + "%";
}

std::string integer(double value) {
    if (!std::isfinite(value)) {
        return "n/a";
    }
    if (std::fabs(value - std::round(value)) < 1e-9) {
        std::ostringstream stream;
        stream.imbue(std::locale::classic());
        stream << std::fixed << std::setprecision(0) << std::round(value);
        return stream.str();
    }
    return fixed(value, 2);
}

} // namespace math105::Format
