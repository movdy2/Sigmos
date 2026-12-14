// Qt-free runner: same engine as the workbench, useful for CI smoke tests and quick demos.
#include "CsvData.h"
#include "Distributions.h"
#include "Estimation.h"
#include "Format.h"
#include "FormulaSheet.h"
#include "Inference.h"
#include "Report.h"
#include "Sampling.h"
#include "StudyContent.h"
#include "Stats.h"
#include "version.h"

#include <cmath>
#include <filesystem>
#include <iostream>
#include <sstream>
#include <string>

namespace {

void printUsage() {
    std::cout
        << "Sigmos CLI " << sigmos::kVersion << "\n\n"
        << "Usage: sigmos_cli [options]\n\n"
        << "  --kind z|t             one-sample Z-test (known sigma) or t-test (sample s)\n"
        << "  --tail two|left|right  alternative hypothesis direction (default: two)\n"
        << "  --n <count>            sample size\n"
        << "  --mean <xbar>          sample mean\n"
        << "  --sd <value>           known sigma (z) or sample s (t)\n"
        << "  --mu0 <value>          null mean (default: 78)\n"
        << "  --confidence <pct>     confidence level in percent (default: 95)\n"
        << "  --alpha <value>        significance level (default: 0.05)\n"
        << "  --csv <path>           import scores; implies --kind t\n"
        << "  --column <name>        CSV column to use (default: score)\n"
        << "  --markdown             print the full Markdown report\n"
        << "\nProbability Lab:\n"
        << "  --dist <kind>          normal | binomial | poisson | exponential | uniform | gamma\n"
        << "                         | t | chi2 | f (switches to probability mode)\n"
        << "  --mu <value>           normal mean (default: 0)\n"
        << "  --sigma <value>        normal standard deviation (default: 1)\n"
        << "  --trials <count>       binomial number of trials (default: 10)\n"
        << "  --p <value>            binomial success probability (default: 0.5)\n"
        << "  --lambda <value>       poisson rate (default: 3)\n"
        << "  --x <value>            query point (default: mean / 5 / 2)\n"
        << "  --shape <value>        gamma shape alpha (default: 2)\n"
        << "  --df / --df2 <value>   student t and chi-square df, F numerator and denominator df\n"
        << "  --a / --b <value>      uniform bounds (default: 0 and 1)\n"
        << "  --clt <n>              also simulate the CLT with samples of size n\n"
        << "\nTwo samples, chi-square and regression:\n"
        << "  --two-sample           two-sample t-test (pooled; add --welch for unequal spreads)\n"
        << "  --n1/--mean1/--sd1     first sample (default: 12, 85, 4)\n"
        << "  --n2/--mean2/--sd2     second sample (default: 10, 81, 5)\n"
        << "  --paired <a,b,..> <c,d,..>   paired t-test on two comma-separated lists\n"
        << "  --gof <counts> <expected>    chi-square goodness of fit\n"
        << "  --regression <x,..> <y,..>   least-squares line, r, r², slope test\n"
        << "\nEstimation (chapter 9):\n"
        << "  --proportion <k> --trials <n>    confidence interval for a proportion\n"
        << "  --interval mean                  confidence interval for a mean\n"
        << "                                   (--n --mean --sd, --kind z|t)\n"
        << "  --size mean|proportion           sample size for a target margin\n"
        << "                                   (--sd or --prop <guess>, --margin <moe>)\n"
        << "  --one-sided lower|upper          one bound instead of two, for intervals and sizing\n"
        << "  --confidence <pct>               confidence level in percent (default: 95)\n"
        << "\nSampling tables (chapter 8):\n"
        << "  --tables                         t beside z, chi-square and F critical values\n"
        << "  --alpha <value>                  level for the table (default: 0.05)\n"
        << "  --df2 <value>                    F denominator df (default: 6)\n"
        << "  --rows <count>                   table rows, df = 1..rows (default: 15)\n"
        << "\nStudy sheets:\n"
        << "  --formula-sheet                  print the generated solver/reference sheet\n"
        << "  --chapter <n>                    print the Markdown study sheet of chapter n\n"
        << "  --help                 show this help\n";
}

bool parseDouble(const std::string& text, double& value) {
    try {
        std::size_t used = 0;
        value = std::stod(text, &used);
        return used == text.size();
    } catch (const std::exception&) {
        return false;
    }
}

} // namespace


namespace {

/// Comma-separated numbers: "1,2,3" (spaces are ignored).
std::vector<double> parseList(const std::string& text, bool& ok) {
    std::vector<double> values;
    std::stringstream stream(text);
    std::string item;
    ok = true;
    while (std::getline(stream, item, ',')) {
        while (!item.empty() && (item.front() == ' ' || item.front() == '\t')) {
            item.erase(item.begin());
        }
        while (!item.empty() && (item.back() == ' ' || item.back() == '\t')) {
            item.pop_back();
        }
        if (item.empty()) {
            continue;
        }
        try {
            std::size_t used = 0;
            const double value = std::stod(item, &used);
            if (used != item.size()) {
                ok = false;
                return {};
            }
            values.push_back(value);
        } catch (const std::exception&) {
            ok = false;
            return {};
        }
    }
    return values;
}

/// A one-sided interval has an open end; print it as the number line writes it.
std::string intervalText(double value) {
    return std::isinf(value) ? std::string(value > 0.0 ? "+inf" : "-inf")
                             : sigmos::Format::fixed(value);
}

const char* tailToken(sigmos::Tail tail) {
    switch (tail) {
    case sigmos::Tail::LeftTailed:
        return "left-tailed";
    case sigmos::Tail::RightTailed:
        return "right-tailed";
    case sigmos::Tail::TwoTailed:
    default:
        return "two-tailed";
    }
}

/// Two-sample, chi-square and regression modes. Returns -1 when none of their flags is present,
/// so the one-sample / Probability Lab paths below keep their behaviour.
int runInferenceCli(int argc, char** argv) {
    bool twoSample = false;
    bool paired = false;
    bool gof = false;
    bool regression = false;
    bool welch = false;
    bool estimation = false;
    bool tables = false;
    double chapterNumber = 0.0;
    double tableDf2 = 6.0;
    double tableRows = 15.0;
    bool proportion = false;
    bool meanInterval = false;
    std::string sizeMode;
    sigmos::IntervalSide side = sigmos::IntervalSide::TwoSided;
    sigmos::TestKind intervalKind = sigmos::TestKind::TTest;
    double successes = 45.0;
    double trials = 120.0;
    double confidence = 0.95;
    double margin = 0.04;
    double guess = 0.5;
    double sampleMean = 82.4;
    double sampleSd = 9.6;
    double sampleN = 36.0;
    double alpha = 0.05;
    sigmos::Tail tail = sigmos::Tail::TwoTailed;
    double n1 = 12.0, mean1 = 85.0, sd1 = 4.0;
    double n2 = 10.0, mean2 = 81.0, sd2 = 5.0;
    std::string listA, listB;

    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        const auto value = [&]() -> std::string { return i + 1 < argc ? argv[++i] : ""; };
        if (arg == "--two-sample") {
            twoSample = true;
        } else if (arg == "--welch") {
            welch = true;
        } else if (arg == "--paired") {
            paired = true;
            listA = value();
            listB = value();
        } else if (arg == "--gof") {
            gof = true;
            listA = value();
            listB = value();
        } else if (arg == "--regression") {
            regression = true;
            listA = value();
            listB = value();
        } else if (arg == "--tables") {
            tables = true;
        } else if (arg == "--chapter") {
            parseDouble(value(), chapterNumber);
        } else if (arg == "--rows") {
            parseDouble(value(), tableRows);
        } else if (arg == "--df2") {
            parseDouble(value(), tableDf2);
        } else if (arg == "--proportion") {
            estimation = true;
            proportion = true;
            parseDouble(value(), successes);
        } else if (arg == "--trials") {
            parseDouble(value(), trials);
        } else if (arg == "--interval") {
            estimation = true;
            meanInterval = value() == "mean";
        } else if (arg == "--size") {
            estimation = true;
            sizeMode = value();
        } else if (arg == "--one-sided") {
            const std::string direction = value();
            side = direction == "lower"   ? sigmos::IntervalSide::LowerBound
                   : direction == "upper" ? sigmos::IntervalSide::UpperBound
                                          : sigmos::IntervalSide::TwoSided;
        } else if (arg == "--confidence") {
            double percent = 95.0;
            if (parseDouble(value(), percent)) {
                confidence = percent / 100.0;
            }
        } else if (arg == "--margin") {
            parseDouble(value(), margin);
        } else if (arg == "--prop") {
            parseDouble(value(), guess);
        } else if (arg == "--mean") {
            parseDouble(value(), sampleMean);
        } else if (arg == "--sd") {
            parseDouble(value(), sampleSd);
        } else if (arg == "--n1") {
            parseDouble(value(), n1);
        } else if (arg == "--mean1") {
            parseDouble(value(), mean1);
        } else if (arg == "--sd1") {
            parseDouble(value(), sd1);
        } else if (arg == "--n2") {
            parseDouble(value(), n2);
        } else if (arg == "--mean2") {
            parseDouble(value(), mean2);
        } else if (arg == "--sd2") {
            parseDouble(value(), sd2);
        } else if (arg == "--n") {
            parseDouble(value(), sampleN);
        } else if (arg == "--alpha") {
            parseDouble(value(), alpha);
        } else if (arg == "--tail") {
            const std::string direction = value();
            tail = direction == "left"   ? sigmos::Tail::LeftTailed
                   : direction == "right" ? sigmos::Tail::RightTailed
                                          : sigmos::Tail::TwoTailed;
        }
    }

    if (!twoSample && !paired && !gof && !regression && !estimation && !tables &&
        chapterNumber <= 0.0) {
        return -1;
    }

    std::cout << "Sigmos CLI " << sigmos::kVersion << '\n';

    if (chapterNumber > 0.0) {
        for (const sigmos::StudyChapter& chapter : sigmos::studyChapters()) {
            if (static_cast<double>(chapter.number) == chapterNumber) {
                std::cout << sigmos::chapterMarkdown(chapter);
                return 0;
            }
        }
        std::cout << "INPUT ERROR  there is no chapter " << chapterNumber << '\n';
        return 1;
    }

    if (tables) {
        const sigmos::SamplingTable table =
            sigmos::samplingTable(alpha, tableDf2, static_cast<int>(std::lround(tableRows)));
        if (!table.ok) {
            for (const auto& issue : table.issues) {
                std::cout << "INPUT ERROR  " << issue << '\n';
            }
            return 1;
        }
        std::cout << sigmos::samplingTableMarkdown(table);
        return 0;
    }

    if (proportion) {
        const sigmos::EstimationResult result =
            sigmos::proportionInterval(successes, trials, confidence, side);
        if (!result.ok) {
            for (const auto& issue : result.issues) {
                std::cout << "INPUT ERROR  " << issue.field << ": " << issue.message << '\n';
            }
            return 1;
        }
        std::cout << "proportion interval (" << sigmos::intervalSideName(result.side) << ", "
                  << confidence * 100.0 << " %) on " << successes << " of " << trials << '\n'
                  << "p-hat = " << sigmos::Format::fixed(result.estimate)
                  << " · SE = " << sigmos::Format::fixed(result.standardError)
                  << " · z = " << sigmos::Format::fixed(result.criticalValue)
                  << " · MOE = " << sigmos::Format::fixed(result.marginOfError) << '\n'
                  << "interval [" << intervalText(result.lower) << ", " << intervalText(result.upper)
                  << "]\n";
        return 0;
    }

    if (meanInterval) {
        const sigmos::EstimationResult result =
            sigmos::meanInterval(sampleMean, sampleSd, sampleN, confidence, intervalKind, side);
        if (!result.ok) {
            for (const auto& issue : result.issues) {
                std::cout << "INPUT ERROR  " << issue.field << ": " << issue.message << '\n';
            }
            return 1;
        }
        std::cout << "mean interval (" << sigmos::intervalSideName(result.side) << ", "
                  << confidence * 100.0 << " %) on n = " << sampleN << '\n'
                  << "x-bar = " << sigmos::Format::fixed(result.estimate)
                  << " · SE = " << sigmos::Format::fixed(result.standardError)
                  << " · critical = " << sigmos::Format::fixed(result.criticalValue)
                  << " · MOE = " << sigmos::Format::fixed(result.marginOfError) << '\n'
                  << "interval [" << intervalText(result.lower) << ", " << intervalText(result.upper)
                  << "]\n";
        return 0;
    }

    if (sizeMode == "mean" || sizeMode == "proportion") {
        const sigmos::SampleSizeResult result =
            sizeMode == "mean" ? sigmos::sampleSizeForMean(sampleSd, margin, confidence)
                               : sigmos::sampleSizeForProportion(guess, margin, confidence);
        if (!result.ok) {
            for (const auto& issue : result.issues) {
                std::cout << "INPUT ERROR  " << issue.field << ": " << issue.message << '\n';
            }
            return 1;
        }
        std::cout << "sample size for a margin of " << margin << " at " << confidence * 100.0
                  << " %\n"
                  << (sizeMode == "mean" ? "sigma = " : "planning p = ") << result.guess
                  << " · z = " << sigmos::Format::fixed(result.criticalValue)
                  << " · n before rounding = " << sigmos::Format::fixed(result.raw)
                  << " · n = " << sigmos::Format::fixed(result.n) << '\n';
        return 0;
    }

    if (twoSample) {
        sigmos::TwoSampleSettings settings;
        settings.n1 = n1;
        settings.mean1 = mean1;
        settings.spread1 = sd1;
        settings.n2 = n2;
        settings.mean2 = mean2;
        settings.spread2 = sd2;
        settings.alpha = alpha;
        settings.tail = tail;
        settings.pooled = !welch;
        const sigmos::TwoSampleResult result = sigmos::runTwoSampleTest(settings);
        if (!result.ok) {
            for (const auto& issue : result.issues) {
                std::cout << "INPUT ERROR  " << issue.field << ": " << issue.message << '\n';
            }
            return 1;
        }
        std::cout << "two-sample t-test (" << (result.pooled ? "pooled" : "Welch") << ", "
                  << tailToken(result.tail) << ") on n1 = " << n1 << ", n2 = " << n2 << '\n'
                  << "difference = " << sigmos::Format::fixed(result.difference)
                  << " · SE = " << sigmos::Format::fixed(result.standardError)
                  << " · t = " << sigmos::Format::fixed(result.statistic)
                  << " · df = " << sigmos::Format::fixed(result.df) << '\n'
                  << "p = " << sigmos::Format::pValue(result.pValue)
                  << " · critical = " << sigmos::Format::fixed(result.criticalValue)
                  << " · CI [" << sigmos::Format::fixed(result.ciLower) << ", "
                  << sigmos::Format::fixed(result.ciUpper) << "]\n"
                  << "Cohen's d = " << sigmos::Format::fixed(result.effectSize) << " → "
                  << sigmos::decisionLabel(result.rejectNull) << '\n';
        return 0;
    }

    if (paired) {
        bool okA = false;
        bool okB = false;
        const auto before = parseList(listA, okA);
        const auto after = parseList(listB, okB);
        if (!okA || !okB) {
            std::cout << "INPUT ERROR  --paired takes two comma-separated lists of numbers\n";
            return 2;
        }
        const sigmos::TwoSampleResult result = sigmos::runPairedTest(before, after, alpha, tail);
        if (!result.ok) {
            for (const auto& issue : result.issues) {
                std::cout << "INPUT ERROR  " << issue.field << ": " << issue.message << '\n';
            }
            return 1;
        }
        std::cout << "paired t-test (" << tailToken(result.tail) << ") on " << result.n1
                  << " pairs\n"
                  << "mean difference = " << sigmos::Format::fixed(result.difference)
                  << " · SD = " << sigmos::Format::fixed(result.spread1)
                  << " · SE = " << sigmos::Format::fixed(result.standardError)
                  << " · t = " << sigmos::Format::fixed(result.statistic)
                  << " · df = " << sigmos::Format::fixed(result.df) << '\n'
                  << "p = " << sigmos::Format::pValue(result.pValue)
                  << " · CI [" << sigmos::Format::fixed(result.ciLower) << ", "
                  << sigmos::Format::fixed(result.ciUpper) << "] → "
                  << sigmos::decisionLabel(result.rejectNull) << '\n';
        return 0;
    }

    if (gof) {
        bool okA = false;
        bool okB = false;
        const auto observed = parseList(listA, okA);
        const auto expected = parseList(listB, okB);
        if (!okA || !okB || observed.empty() || expected.empty()) {
            std::cout << "INPUT ERROR  --gof takes two comma-separated lists of counts\n";
            return 2;
        }
        const sigmos::ChiSquareResult result =
            sigmos::chiSquareGoodnessOfFit(observed, expected, alpha);
        if (!result.ok) {
            for (const auto& issue : result.issues) {
                std::cout << "INPUT ERROR  " << issue.field << ": " << issue.message << '\n';
            }
            return 1;
        }
        std::cout << "chi-square goodness of fit, df = " << result.df << '\n'
                  << "chi2 = " << sigmos::Format::fixed(result.statistic)
                  << " · p = " << sigmos::Format::pValue(result.pValue)
                  << " · critical = " << sigmos::Format::fixed(result.criticalValue) << " → "
                  << sigmos::decisionLabel(result.rejectNull) << '\n';
        return 0;
    }

    bool okA = false;
    bool okB = false;
    const auto xs = parseList(listA, okA);
    const auto ys = parseList(listB, okB);
    if (!okA || !okB || xs.empty() || ys.empty()) {
        std::cout << "INPUT ERROR  --regression takes two comma-separated lists of numbers\n";
        return 2;
    }
    const sigmos::RegressionResult result = sigmos::linearRegression(xs, ys, alpha);
    if (!result.ok) {
        for (const auto& issue : result.issues) {
            std::cout << "INPUT ERROR  " << issue.field << ": " << issue.message << '\n';
        }
        return 1;
    }
    std::cout << "simple linear regression on " << result.n << " points\n"
              << "y = " << sigmos::Format::fixed(result.intercept) << " + "
              << sigmos::Format::fixed(result.slope) << " x · r = "
              << sigmos::Format::fixed(result.r) << " · r² = "
              << sigmos::Format::fixed(result.rSquared) << '\n'
              << "slope SE = " << sigmos::Format::fixed(result.slopeStandardError)
              << " · t = " << sigmos::Format::fixed(result.tStatistic)
              << " · p = " << sigmos::Format::pValue(result.pValue)
              << " · CI [" << sigmos::Format::fixed(result.slopeCiLower) << ", "
              << sigmos::Format::fixed(result.slopeCiUpper) << "]\n"
              << (result.slopeSignificant ? "the slope is significant at alpha = "
                                          : "the slope is not significant at alpha = ")
              << alpha << '\n';
    return 0;
}

} // namespace

int main(int argc, char** argv) {
    if (argc == 2 && std::string(argv[1]) == "--formula-sheet") {
        std::cout << sigmos::formulaSheetMarkdown(sigmos::allFormulas());
        return std::cout ? 0 : 1;
    }
    if (const int inference = runInferenceCli(argc, argv); inference >= 0) {
        return inference;
    }

    sigmos::TestSettings settings;
    std::string csvPath;
    std::string columnName = "score";
    std::string datasetLabel = "manual input";
    bool markdown = false;

    // Probability Lab mode (--dist switches the CLI from the hypothesis test to a distribution).
    bool probabilityMode = false;
    bool hasX = false;
    double queryX = 0.0;
    int cltSampleSize = 0;
    sigmos::DistributionSpec spec;

    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        const auto next = [&](const char* name) -> std::string {
            if (i + 1 >= argc) {
                std::cerr << "Missing value for " << name << "\n";
                std::exit(2);
            }
            return argv[++i];
        };

        if (arg == "--help" || arg == "-h") {
            printUsage();
            return 0;
        } else if (arg == "--markdown") {
            markdown = true;
        } else if (arg == "--dist") {
            const std::string value = next("--dist");
            if (!sigmos::parseDistributionToken(value, spec.kind)) {
                std::cerr << "Unknown distribution: " << value
                          << " (expected normal|binomial|poisson)\n";
                return 2;
            }
            probabilityMode = true;
        } else if (arg == "--clt") {
            double value = 0.0;
            if (!parseDouble(next("--clt"), value) || value < 1.0) {
                std::cerr << "Invalid sample size for --clt\n";
                return 2;
            }
            cltSampleSize = static_cast<int>(value);
        } else if (arg == "--csv") {
            csvPath = next("--csv");
        } else if (arg == "--column") {
            columnName = next("--column");
        } else if (arg == "--kind") {
            const std::string value = next("--kind");
            if (value == "z" || value == "Z") {
                settings.kind = sigmos::TestKind::ZTest;
            } else if (value == "t" || value == "T") {
                settings.kind = sigmos::TestKind::TTest;
            } else {
                std::cerr << "Unknown test kind: " << value << "\n";
                return 2;
            }
        } else if (arg == "--tail") {
            const std::string value = next("--tail");
            if (value == "two") {
                settings.tail = sigmos::Tail::TwoTailed;
            } else if (value == "left") {
                settings.tail = sigmos::Tail::LeftTailed;
            } else if (value == "right") {
                settings.tail = sigmos::Tail::RightTailed;
            } else {
                std::cerr << "Unknown tail: " << value << " (expected two|left|right)\n";
                return 2;
            }
        } else if (arg == "--n" || arg == "--mean" || arg == "--sd" || arg == "--mu0" ||
                   arg == "--alpha" || arg == "--confidence") {
            double value = 0.0;
            if (!parseDouble(next(arg.c_str()), value)) {
                std::cerr << "Invalid number for " << arg << "\n";
                return 2;
            }
            if (arg == "--n") {
                settings.n = value;
            } else if (arg == "--mean") {
                settings.mean = value;
            } else if (arg == "--sd") {
                settings.spread = value;
            } else if (arg == "--mu0") {
                settings.nullMean = value;
            } else if (arg == "--alpha") {
                settings.alpha = value;
            } else {
                settings.confidence = value > 1.0 ? value / 100.0 : value;
            }
        } else if (arg == "--mu" || arg == "--sigma" || arg == "--p" || arg == "--lambda" ||
                   arg == "--x" || arg == "--trials" || arg == "--df" || arg == "--df2" ||
                   arg == "--shape" || arg == "--a" || arg == "--b") {
            double value = 0.0;
            if (!parseDouble(next(arg.c_str()), value)) {
                std::cerr << "Invalid number for " << arg << "\n";
                return 2;
            }
            if (arg == "--mu") {
                spec.mean = value;
            } else if (arg == "--sigma") {
                spec.spread = value;
            } else if (arg == "--p") {
                spec.probability = value;
            } else if (arg == "--lambda") {
                spec.rate = value;
            } else if (arg == "--trials") {
                spec.trials = static_cast<int>(value);
            } else if (arg == "--df") {
                spec.degrees = value;
            } else if (arg == "--df2") {
                spec.degrees2 = value;
            } else if (arg == "--shape") {
                spec.shape = value;
            } else if (arg == "--a") {
                spec.lower = value;
            } else if (arg == "--b") {
                spec.upper = value;
            } else {
                queryX = value;
                hasX = true;
            }
        } else {
            std::cerr << "Unknown option: " << arg << "\n\n";
            printUsage();
            return 2;
        }
    }

    if (probabilityMode) {
        if (!hasX) {
            // A sensible default query point per kind: the mean, the mode, or the median.
            switch (spec.kind) {
            case sigmos::DistributionKind::Binomial:
                queryX = std::floor(spec.trials * spec.probability + 0.5);
                break;
            case sigmos::DistributionKind::Poisson:
                queryX = std::floor(spec.rate + 0.5);
                break;
            case sigmos::DistributionKind::Exponential:
                queryX = 1.0 / spec.rate;
                break;
            case sigmos::DistributionKind::Uniform:
                queryX = (spec.lower + spec.upper) / 2.0;
                break;
            case sigmos::DistributionKind::Gamma:
                queryX = spec.shape / spec.rate;
                break;
            case sigmos::DistributionKind::StudentT:
                queryX = 0.0;
                break;
            case sigmos::DistributionKind::ChiSquare:
                queryX = spec.degrees;
                break;
            case sigmos::DistributionKind::F:
                queryX = 1.0;
                break;
            case sigmos::DistributionKind::Normal:
            default:
                queryX = spec.mean;
                break;
            }
        }
        const sigmos::ProbabilityResult result = sigmos::evaluateProbability(spec, queryX);
        if (markdown) {
            std::cout << sigmos::probabilityMarkdown(spec, result);
            return result.ok ? 0 : 3;
        }

        std::cout << "\nSIGMOS \u00b7 Probability Lab  (build " << sigmos::kBuildCommit << ")\n";
        std::cout << "-------------------------------------------------------------\n";
        std::cout << "distribution   " << sigmos::distributionName(spec.kind) << "\n";
        std::cout << "parameters     " << sigmos::parameterSummary(spec) << "\n";
        std::cout << "x              " << sigmos::Format::fixed(queryX, 4) << "\n";

        if (!result.ok) {
            std::cout << "status         INPUT ERROR\n";
            for (const std::string& issue : result.issues) {
                std::cout << "  ! " << issue << "\n";
            }
            std::cout << "-------------------------------------------------------------\n";
            return 3;
        }

        const auto row = [](const char* label, const std::string& value) {
            std::cout << label;
            for (int i = static_cast<int>(std::string(label).size()); i < 15; ++i) {
                std::cout << ' ';
            }
            std::cout << value << "\n";
        };
        row("mean", sigmos::Format::fixed(result.stats.mean, 4));
        row("variance", sigmos::Format::fixed(result.stats.variance, 4));
        row("sd", sigmos::Format::fixed(result.stats.sd, 4));
        row(spec.kind == sigmos::DistributionKind::Normal ? "f(x)" : "p(k)",
            sigmos::Format::fixed(result.density, 6));
        row("P(X <= x)", sigmos::Format::fixed(result.lowerTail, 6));
        row("P(X < x)", sigmos::Format::fixed(result.strictLower, 6));
        row("P(X > x)", sigmos::Format::fixed(result.upperTail, 6));

        if (cltSampleSize > 0) {
            const sigmos::CltResult clt = sigmos::simulateSampling(spec, cltSampleSize, 400);
            std::cout << "-------------------------------------------------------------\n";
            if (!clt.ok) {
                std::cout << "CLT status     INPUT ERROR\n";
                for (const std::string& issue : clt.issues) {
                    std::cout << "  ! " << issue << "\n";
                }
                return 3;
            }
            row("CLT sample n", std::to_string(clt.sampleSize));
            row("CLT trials", std::to_string(clt.trials));
            row("E[xbar]", sigmos::Format::fixed(clt.populationMean, 4));
            row("SE theory", sigmos::Format::fixed(clt.expectedStandardError, 4));
            row("mean of means", sigmos::Format::fixed(clt.meanOfMeans, 4));
            row("sd of means", sigmos::Format::fixed(clt.sdOfMeans, 4));
        }
        std::cout << "-------------------------------------------------------------\n";
        return 0;
    }

    if (!csvPath.empty()) {
        std::string text;
        std::string error;
        if (!sigmos::readTextFile(csvPath, text, error)) {
            std::cerr << error << "\n";
            return 2;
        }
        const sigmos::CsvParseResult data = sigmos::parseCsv(text);
        if (!data.ok) {
            std::cerr << "CSV error";
            if (data.errorLine > 0) std::cerr << " at line " << data.errorLine;
            std::cerr << ": " << data.error << "\n";
            return 2;
        }
        int column = sigmos::findColumn(data, columnName);
        if (column < 0) {
            column = sigmos::scoreColumnIndex(data);
        }
        if (column < 0 || data.numericCounts[static_cast<std::size_t>(column)] == 0) {
            std::cerr << "CSV error: no usable numeric column for '" << columnName << "'\n";
            return 2;
        }
        const sigmos::SampleSummary summary = sigmos::summarize(data.columns[static_cast<std::size_t>(column)]);
        if (!summary.ok) {
            std::cerr << "CSV error: the selected column is empty\n";
            return 2;
        }
        settings.kind = sigmos::TestKind::TTest;
        settings.n = static_cast<double>(summary.count);
        settings.mean = summary.mean;
        settings.spread = summary.standardDeviation;
        datasetLabel = std::filesystem::path(csvPath).filename().string() + " · " +
                       data.columnNames[static_cast<std::size_t>(column)];
    }

    const sigmos::TestResult result = sigmos::runTest(settings);

    if (markdown) {
        std::cout << sigmos::markdownReport(settings, result, datasetLabel);
        return result.ok ? 0 : 3;
    }

    std::cout << "\nSIGMOS \u00b7 one-sample test  (build " << sigmos::kBuildCommit << ")\n";
    std::cout << "-------------------------------------------------------------\n";
    std::cout << "dataset        " << datasetLabel << "\n";
    std::cout << "model          " << sigmos::testKindLabel(settings.kind) << " \u00b7 "
              << sigmos::tailName(settings.tail) << "\n";

    if (!result.ok) {
        std::cout << "status         INPUT ERROR\n";
        for (const auto& issue : result.issues) {
            std::cout << "  ! " << issue.field << ": " << issue.message << "\n";
        }
        std::cout << "-------------------------------------------------------------\n";
        return 3;
    }

    const auto row = [](const char* label, const std::string& value) {
        std::cout << label;
        for (int i = static_cast<int>(std::string(label).size()); i < 15; ++i) {
            std::cout << ' ';
        }
        std::cout << value << "\n";
    };

    row("n", sigmos::Format::integer(result.n));
    row("xbar", sigmos::Format::fixed(result.mean, 4));
    row(settings.kind == sigmos::TestKind::ZTest ? "sigma" : "s", sigmos::Format::fixed(result.spread, 4));
    row("mu0", sigmos::Format::fixed(result.nullMean, 4));
    row("df", sigmos::Format::fixed(result.df, 0));
    row("SE", sigmos::Format::fixed(result.standardError, 4));
    row(sigmos::statisticName(result.kind), sigmos::Format::fixed(result.statistic, 4));
    const std::string prefix = settings.tail == sigmos::Tail::TwoTailed
                                   ? "+/- "
                                   : (settings.tail == sigmos::Tail::RightTailed ? "+" : "-");
    const std::string critical = prefix + sigmos::Format::fixed(result.criticalValue, 4);
    row("critical", critical);
    row("p-value", sigmos::Format::pValue(result.pValue));
    std::ostringstream confidenceInterval;
    confidenceInterval << "[" << sigmos::Format::fixed(result.ciLower, 4) << ", "
                       << sigmos::Format::fixed(result.ciUpper, 4) << "]";
    row("CI", confidenceInterval.str());
    row("margin", sigmos::Format::fixed(result.marginOfError, 4));
    row("difference", sigmos::Format::signedFixed(result.difference, 4));
    std::ostringstream effect;
    effect << sigmos::Format::fixed(result.effectSize, 3) << " ("
           << sigmos::effectSizeLabel(result.effectSize) << ")";
    row("Cohen d", effect.str());
    std::cout << "-------------------------------------------------------------\n";
    row("decision", sigmos::verdictLabel(result) + " at alpha = " +
                         sigmos::Format::fixed(result.alpha, 3));
    std::cout << "\n" << sigmos::interpretationText(result) << "\n\n";
    return 0;
}
