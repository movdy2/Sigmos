// Qt-free runner: same engine as the workbench, useful for CI smoke tests and quick demos.
#include "CsvData.h"
#include "Distributions.h"
#include "Format.h"
#include "Report.h"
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
        << "  --dist <kind>          normal | binomial | poisson (switches to probability mode)\n"
        << "  --mu <value>           normal mean (default: 0)\n"
        << "  --sigma <value>        normal standard deviation (default: 1)\n"
        << "  --trials <count>       binomial number of trials (default: 10)\n"
        << "  --p <value>            binomial success probability (default: 0.5)\n"
        << "  --lambda <value>       poisson rate (default: 3)\n"
        << "  --x <value>            query point (default: mean / 5 / 2)\n"
        << "  --clt <n>              also simulate the CLT with samples of size n\n"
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

int main(int argc, char** argv) {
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
                   arg == "--x" || arg == "--trials") {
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
            queryX = spec.kind == sigmos::DistributionKind::Normal
                         ? spec.mean
                         : (spec.kind == sigmos::DistributionKind::Binomial
                                ? std::floor(spec.trials * spec.probability + 0.5)
                                : std::floor(spec.rate + 0.5));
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
            std::cerr << "CSV error: " << data.error << "\n";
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
