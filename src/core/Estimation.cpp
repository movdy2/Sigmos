#include "Estimation.h"

#include <cmath>
#include <limits>
#include <utility>

namespace sigmos {
namespace {

constexpr double kInfinity = std::numeric_limits<double>::infinity();

ValidationIssue issue(std::string field, std::string message) {
    return ValidationIssue{std::move(field), std::move(message)};
}

bool validConfidence(double confidence) {
    return std::isfinite(confidence) && confidence > 0.0 && confidence < 1.0;
}

/// z at 1 - alpha/2 for a two-sided interval, or z at 1 - alpha when one tail carries all of it.
double criticalZ(double confidence, IntervalSide side) {
    const double alpha = 1.0 - confidence;
    return normalQuantile(side == IntervalSide::TwoSided ? 1.0 - alpha / 2.0 : 1.0 - alpha);
}

void applyBounds(EstimationResult& result) {
    if (result.side == IntervalSide::TwoSided) {
        result.lower = result.estimate - result.marginOfError;
        result.upper = result.estimate + result.marginOfError;
    } else if (result.side == IntervalSide::LowerBound) {
        result.lower = result.estimate - result.marginOfError;
        result.upper = kInfinity;
    } else {
        result.lower = -kInfinity;
        result.upper = result.estimate + result.marginOfError;
    }
}

} // namespace

const char* intervalSideName(IntervalSide side) {
    switch (side) {
    case IntervalSide::LowerBound:
        return "lower bound";
    case IntervalSide::UpperBound:
        return "upper bound";
    case IntervalSide::TwoSided:
    default:
        return "two-sided";
    }
}

EstimationResult proportionInterval(double successes, double n, double confidence,
                                    IntervalSide side) {
    EstimationResult result;
    result.side = side;
    result.confidence = confidence;
    result.alpha = 1.0 - confidence;

    if (!std::isfinite(n) || n < 1.0 || std::fabs(n - std::round(n)) > 1e-9) {
        result.issues.push_back(issue("n", "n must be a whole number of trials, at least 1."));
    }
    if (!std::isfinite(successes) || successes < 0.0) {
        result.issues.push_back(issue("successes", "the number of successes must be at least 0."));
    } else if (std::isfinite(n) && successes > n) {
        result.issues.push_back(issue("successes", "the successes cannot exceed the trials."));
    }
    if (!validConfidence(confidence)) {
        result.issues.push_back(issue("confidence", "the confidence must be between 0 and 1."));
    }
    if (!result.issues.empty()) {
        return result;
    }

    result.estimate = successes / n;
    result.standardError = std::sqrt(result.estimate * (1.0 - result.estimate) / n);
    result.criticalValue = criticalZ(confidence, side);
    result.marginOfError = result.criticalValue * result.standardError;
    applyBounds(result);
    result.ok = true;
    return result;
}

EstimationResult meanInterval(double mean, double spread, double n, double confidence,
                              TestKind kind, IntervalSide side) {
    EstimationResult result;
    result.side = side;
    result.confidence = confidence;
    result.alpha = 1.0 - confidence;

    if (!std::isfinite(n) || n < (kind == TestKind::TTest ? 2.0 : 1.0)) {
        result.issues.push_back(
            issue("n", kind == TestKind::TTest
                          ? "a t interval needs at least two observations."
                          : "the sample size must be at least 1."));
    }
    if (!std::isfinite(spread) || !(spread > 0.0)) {
        result.issues.push_back(issue("spread", "the standard deviation must be positive."));
    }
    if (!std::isfinite(mean)) {
        result.issues.push_back(issue("mean", "the sample mean must be a number."));
    }
    if (!validConfidence(confidence)) {
        result.issues.push_back(issue("confidence", "the confidence must be between 0 and 1."));
    }
    if (!result.issues.empty()) {
        return result;
    }

    const double df = n - 1.0;
    result.estimate = mean;
    result.standardError = spread / std::sqrt(n);
    const double alpha = result.alpha;
    const double level = side == IntervalSide::TwoSided ? 1.0 - alpha / 2.0 : 1.0 - alpha;
    result.criticalValue = kind == TestKind::TTest ? studentTQuantile(level, df) : normalQuantile(level);
    result.marginOfError = result.criticalValue * result.standardError;
    applyBounds(result);
    result.ok = std::isfinite(result.criticalValue) && std::isfinite(result.marginOfError);
    return result;
}

SampleSizeResult sampleSizeForMean(double spread, double margin, double confidence) {
    SampleSizeResult result;
    result.confidence = confidence;
    result.guess = spread;
    result.margin = margin;

    if (!std::isfinite(spread) || !(spread > 0.0)) {
        result.issues.push_back(issue("spread", "the standard deviation must be positive."));
    }
    if (!std::isfinite(margin) || !(margin > 0.0)) {
        result.issues.push_back(issue("margin", "the target margin must be positive."));
    }
    if (!validConfidence(confidence)) {
        result.issues.push_back(issue("confidence", "the confidence must be between 0 and 1."));
    }
    if (!result.issues.empty()) {
        return result;
    }

    result.criticalValue = criticalZ(confidence, IntervalSide::TwoSided);
    const double ratio = result.criticalValue * spread / margin;
    result.raw = ratio * ratio;
    result.n = std::ceil(result.raw);
    result.ok = true;
    return result;
}

SampleSizeResult sampleSizeForProportion(double guess, double margin, double confidence) {
    SampleSizeResult result;
    result.confidence = confidence;
    result.guess = guess;
    result.margin = margin;

    if (!std::isfinite(guess) || !(guess > 0.0 && guess < 1.0)) {
        result.issues.push_back(issue("guess", "the planning guess for p must be between 0 and 1."));
    }
    if (!std::isfinite(margin) || !(margin > 0.0)) {
        result.issues.push_back(issue("margin", "the target margin must be positive."));
    }
    if (!validConfidence(confidence)) {
        result.issues.push_back(issue("confidence", "the confidence must be between 0 and 1."));
    }
    if (!result.issues.empty()) {
        return result;
    }

    result.criticalValue = criticalZ(confidence, IntervalSide::TwoSided);
    const double numerator = result.criticalValue * result.criticalValue * guess * (1.0 - guess);
    result.raw = numerator / (margin * margin);
    result.n = std::ceil(result.raw);
    result.ok = true;
    return result;
}

SampleSizeResult sampleSizeForProportionWorstCase(double margin, double confidence) {
    return sampleSizeForProportion(0.5, margin, confidence);
}

} // namespace sigmos
