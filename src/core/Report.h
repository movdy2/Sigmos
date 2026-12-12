#pragma once
// Exports used by the workbench buttons and by the CLI (methodology/results slides).
#include "Stats.h"

#include <string>

namespace math105 {

/// Full Markdown report: inputs, formulas, results, decision.
std::string markdownReport(const TestSettings& settings, const TestResult& result,
                           const std::string& datasetLabel);

/// Two-line CSV: header + one fully precise result row.
std::string csvReport(const TestResult& result);

} // namespace math105
