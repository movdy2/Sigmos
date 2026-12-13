#include "Sampling.h"

#include "Format.h"

#include <cmath>

namespace sigmos {
namespace {

DistributionSpec chiSpec(double df) {
    DistributionSpec spec;
    spec.kind = DistributionKind::ChiSquare;
    spec.degrees = df;
    return spec;
}

DistributionSpec fSpec(double df1, double df2) {
    DistributionSpec spec;
    spec.kind = DistributionKind::F;
    spec.degrees = df1;
    spec.degrees2 = df2;
    return spec;
}

} // namespace

SamplingTable samplingTable(double alpha, double df2, int maxDf) {
    SamplingTable table;
    table.alpha = alpha;
    table.df2 = df2;

    if (!std::isfinite(alpha) || !(alpha > 0.0 && alpha < 1.0)) {
        table.issues.push_back("alpha must be between 0 and 1.");
        return table;
    }
    if (!std::isfinite(df2) || !(df2 > 0.0)) {
        table.issues.push_back("the F denominator df must be positive.");
        return table;
    }
    if (maxDf < 1) {
        table.issues.push_back("the table needs at least one row.");
        return table;
    }

    const double twoSided = 1.0 - alpha / 2.0;
    const double oneSided = 1.0 - alpha;
    table.rows.reserve(static_cast<std::size_t>(maxDf));
    for (int df = 1; df <= maxDf; ++df) {
        SamplingRow row;
        row.df = static_cast<double>(df);
        row.tCritical = studentTQuantile(twoSided, row.df);
        row.zCritical = normalQuantile(twoSided);
        row.chiCritical = distributionQuantile(chiSpec(row.df), oneSided);
        row.fCritical = distributionQuantile(fSpec(row.df, df2), oneSided);
        table.rows.push_back(row);
    }
    table.ok = true;
    return table;
}

std::string samplingTableMarkdown(const SamplingTable& table) {
    if (!table.ok) {
        return "- the sampling table was refused\n";
    }
    std::string out = "| df | t (1 - a/2) | z | chi2 (1 - a) | F (1 - a), df2 = " +
                      Format::fixed(table.df2, 0) + " |\n|---|---|---|---|---|\n";
    for (const SamplingRow& row : table.rows) {
        out += "| " + Format::integer(row.df) + " | " + Format::fixed(row.tCritical) + " | " +
               Format::fixed(row.zCritical) + " | " + Format::fixed(row.chiCritical) + " | " +
               Format::fixed(row.fCritical) + " |\n";
    }
    return out;
}

} // namespace sigmos
