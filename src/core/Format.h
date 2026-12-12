#pragma once
// Number formatting shared by the LCD readout, the CLI and the exported report.
#include <string>

namespace math105::Format {

/// Fixed notation, 4 decimals by default: "82.4170"; non-finite values render as "n/a".
std::string fixed(double value, int decimals = 4);
/// With an explicit sign: "+4.4170", "-1.9600".
std::string signedFixed(double value, int decimals = 4);
/// Shortened fixed notation for axis ticks: "2.75", "0".
std::string compact(double value, int decimals = 2);
/// p-values read as "< 0.0001" instead of "0.0000".
std::string pValue(double p);
/// Fraction to percent: 0.95 -> "95.0%".
std::string percent(double fraction, int decimals = 1);
/// "36" for whole numbers, otherwise fixed(2).
std::string integer(double value);

} // namespace math105::Format
