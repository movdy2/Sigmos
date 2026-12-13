#pragma once
// Estimation extras for chapter 9 (`Walpole 9e` §9.4-9.5): one-sided intervals for a mean, the
// large-sample interval for a proportion, and the sample size that buys a target margin for either.
// Qt-free, like the rest of sigmos_core, so the numbers are tested without a GUI toolkit.
#include "Stats.h"

#include <string>
#include <vector>

namespace sigmos {

/// Where the interval stops. `TwoSided` uses z_{alpha/2}; a one-sided interval spends the whole
/// alpha on one tail, so it is shorter and answers "at least" or "at most" instead of "between".
enum class IntervalSide { TwoSided, LowerBound, UpperBound };

/// "two-sided" / "lower bound" / "upper bound", for the readout.
const char* intervalSideName(IntervalSide side);

struct EstimationResult {
    bool ok = false;
    std::vector<ValidationIssue> issues;

    IntervalSide side = IntervalSide::TwoSided;
    double confidence = 0.95;
    double alpha = 0.05;
    double estimate = 0.0;      // x-bar for a mean, p-hat for a proportion
    double standardError = 0.0;
    double criticalValue = 0.0;
    double marginOfError = 0.0;
    double lower = 0.0;  // -infinity for a lower bound only
    double upper = 0.0;  // +infinity for an upper bound only
};

/// `p-hat ± z sqrt(p-hat (1 - p-hat) / n)`, with `successes` out of `n` (`Walpole 9e` ch. 9, eq. 9.5).
/// A one-sided call halves nothing: it uses z_alpha on the side asked for.
EstimationResult proportionInterval(double successes, double n, double confidence, IntervalSide side);

/// Interval for a mean. `TestKind::ZTest` reads `spread` as the known sigma; `TestKind::TTest`
/// reads it as the sample s and uses df = n - 1.
EstimationResult meanInterval(double mean, double spread, double n, double confidence, TestKind kind,
                             IntervalSide side);

struct SampleSizeResult {
    bool ok = false;
    std::vector<ValidationIssue> issues;

    double confidence = 0.95;
    double criticalValue = 0.0;
    double guess = 0.0;   // sigma for a mean, p for a proportion
    double margin = 0.0;  // the target margin of error
    double raw = 0.0;     // n before rounding up
    double n = 0.0;       // ceil(raw): you cannot take a fraction of an observation
};

/// `n = (z sigma / margin)^2`, with z at confidence/2 (`Walpole 9e` ch. 9, eq. 9.7 style).
SampleSizeResult sampleSizeForMean(double spread, double margin, double confidence);

/// `n = z^2 p (1 - p) / margin^2` with the planner's guess for p (`Walpole 9e` §9.5).
SampleSizeResult sampleSizeForProportion(double guess, double margin, double confidence);

/// The conservative choice p = 0.5, which gives the largest n for any guess.
SampleSizeResult sampleSizeForProportionWorstCase(double margin, double confidence);

} // namespace sigmos
