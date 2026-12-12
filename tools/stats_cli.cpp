// Qt-free runner: same engine as the workbench, useful for CI smoke tests and quick demos.
#include "CsvData.h"
#include "Format.h"
#include "Report.h"
#include "Stats.h"
#include "version.h"

#include <filesystem>
#include <iostream>
#include <sstream>
#include <string>

namespace {

void printUsage() {
    std::cout
        << "MATH 105 Stats CLI " << math105::kVersion << "\n\n"
        << "Usage: math105_cli [options]\n\n"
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
    math105::TestSettings settings;
    std::string csvPath;
    std::string columnName = "score";
    std::string datasetLabel = "manual input";
    bool markdown = false;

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
        } else if (arg == "--csv") {
            csvPath = next("--csv");
        } else if (arg == "--column") {
            columnName = next("--column");
        } else if (arg == "--kind") {
            const std::string value = next("--kind");
            if (value == "z" || value == "Z") {
                settings.kind = math105::TestKind::ZTest;
            } else if (value == "t" || value == "T") {
                settings.kind = math105::TestKind::TTest;
            } else {
                std::cerr << "Unknown test kind: " << value << "\n";
                return 2;
            }
        } else if (arg == "--tail") {
            const std::string value = next("--tail");
            if (value == "two") {
                settings.tail = math105::Tail::TwoTailed;
            } else if (value == "left") {
                settings.tail = math105::Tail::LeftTailed;
            } else if (value == "right") {
                settings.tail = math105::Tail::RightTailed;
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
        } else {
            std::cerr << "Unknown option: " << arg << "\n\n";
            printUsage();
            return 2;
        }
    }

    if (!csvPath.empty()) {
        std::string text;
        std::string error;
        if (!math105::readTextFile(csvPath, text, error)) {
            std::cerr << error << "\n";
            return 2;
        }
        const math105::CsvParseResult data = math105::parseCsv(text);
        if (!data.ok) {
            std::cerr << "CSV error: " << data.error << "\n";
            return 2;
        }
        int column = math105::findColumn(data, columnName);
        if (column < 0) {
            column = math105::scoreColumnIndex(data);
        }
        if (column < 0 || data.numericCounts[static_cast<std::size_t>(column)] == 0) {
            std::cerr << "CSV error: no usable numeric column for '" << columnName << "'\n";
            return 2;
        }
        const math105::SampleSummary summary = math105::summarize(data.columns[static_cast<std::size_t>(column)]);
        if (!summary.ok) {
            std::cerr << "CSV error: the selected column is empty\n";
            return 2;
        }
        settings.kind = math105::TestKind::TTest;
        settings.n = static_cast<double>(summary.count);
        settings.mean = summary.mean;
        settings.spread = summary.standardDeviation;
        datasetLabel = std::filesystem::path(csvPath).filename().string() + " · " +
                       data.columnNames[static_cast<std::size_t>(column)];
    }

    const math105::TestResult result = math105::runTest(settings);

    if (markdown) {
        std::cout << math105::markdownReport(settings, result, datasetLabel);
        return result.ok ? 0 : 3;
    }

    std::cout << "\nMATH 105 STATS \u00b7 one-sample test  (build " << math105::kBuildCommit << ")\n";
    std::cout << "-------------------------------------------------------------\n";
    std::cout << "dataset        " << datasetLabel << "\n";
    std::cout << "model          " << math105::testKindLabel(settings.kind) << " \u00b7 "
              << math105::tailName(settings.tail) << "\n";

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

    row("n", math105::Format::integer(result.n));
    row("xbar", math105::Format::fixed(result.mean, 4));
    row(settings.kind == math105::TestKind::ZTest ? "sigma" : "s", math105::Format::fixed(result.spread, 4));
    row("mu0", math105::Format::fixed(result.nullMean, 4));
    row("df", math105::Format::fixed(result.df, 0));
    row("SE", math105::Format::fixed(result.standardError, 4));
    row(math105::statisticName(result.kind), math105::Format::fixed(result.statistic, 4));
    const std::string prefix = settings.tail == math105::Tail::TwoTailed
                                   ? "+/- "
                                   : (settings.tail == math105::Tail::RightTailed ? "+" : "-");
    const std::string critical = prefix + math105::Format::fixed(result.criticalValue, 4);
    row("critical", critical);
    row("p-value", math105::Format::pValue(result.pValue));
    std::ostringstream confidenceInterval;
    confidenceInterval << "[" << math105::Format::fixed(result.ciLower, 4) << ", "
                       << math105::Format::fixed(result.ciUpper, 4) << "]";
    row("CI", confidenceInterval.str());
    row("margin", math105::Format::fixed(result.marginOfError, 4));
    row("difference", math105::Format::signedFixed(result.difference, 4));
    std::ostringstream effect;
    effect << math105::Format::fixed(result.effectSize, 3) << " ("
           << math105::effectSizeLabel(result.effectSize) << ")";
    row("Cohen d", effect.str());
    std::cout << "-------------------------------------------------------------\n";
    row("decision", math105::verdictLabel(result) + " at alpha = " +
                         math105::Format::fixed(result.alpha, 3));
    std::cout << "\n" << math105::interpretationText(result) << "\n\n";
    return 0;
}
