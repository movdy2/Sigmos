#pragma once
// Chapter 8 (`Walpole 9e`): the sampling distributions. One table row per degree of freedom, with
// the t critical value beside the normal one it becomes for large n, and the chi-square and F
// critical values the chapter's tables print. Everything comes from the quantiles already in
// Distributions.h, so the table cannot drift from the engine.
#include "Distributions.h"
#include "Stats.h"

#include <string>
#include <vector>

namespace sigmos {

struct SamplingRow {
    double df = 0.0;           // degrees of freedom: the t and chi-square row
    double tCritical = 0.0;    // t at 1 - alpha/2
    double zCritical = 0.0;    // the normal value the t approaches as df grows
    double chiCritical = 0.0;  // chi-square at 1 - alpha
    double fCritical = 0.0;    // F at 1 - alpha with (df, df2)
};

struct SamplingTable {
    bool ok = false;
    std::vector<std::string> issues;

    double alpha = 0.05;
    double df2 = 6.0;  // F denominator degrees of freedom
    std::vector<SamplingRow> rows;
};

/// Rows for df = 1..maxDf at the given alpha, with `df2` as the F denominator.
SamplingTable samplingTable(double alpha, double df2, int maxDf);

/// A Markdown version of the same table, for the CLI and the export.
std::string samplingTableMarkdown(const SamplingTable& table);

} // namespace sigmos
