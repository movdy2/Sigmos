// CSV ingestion + sample summary tests (no Qt).
#include "CsvData.h"
#include "temp_path.h"

#include <cmath>
#include <fstream>
#include <iostream>
#include <string>

namespace {

int failures = 0;

#define CHECK(condition)                                                                           \
    do {                                                                                           \
        if (!(condition)) {                                                                        \
            ++failures;                                                                            \
            std::cerr << "FAIL line " << __LINE__ << ": " #condition "\n";                         \
        }                                                                                          \
    } while (0)

bool near(double a, double b, double tolerance = 1e-9) {
    return std::fabs(a - b) <= tolerance;
}

void testHeaderAndSummary() {
    const std::string text =
        "student_id,section,score\n"
        "2401,A,74\n"
        "2402,A,87\n"
        "2403,B,94\n";
    const sigmos::CsvParseResult data = sigmos::parseCsv(text);
    CHECK(data.ok);
    CHECK(data.error.empty());
    CHECK(data.hasHeader);
    CHECK(data.delimiter == ',');
    CHECK(data.columnNames.size() == 3);
    CHECK(data.columnNames[2] == "score");
    CHECK(data.dataRows == 3);
    CHECK(data.numericCounts[0] == 3);
    CHECK(data.numericCounts[2] == 3);
    CHECK(sigmos::findColumn(data, "SCORE") == 2);
    CHECK(sigmos::findColumn(data, "missing") == -1);
    CHECK(sigmos::scoreColumnIndex(data) == 2);

    const sigmos::SampleSummary summary = sigmos::summarize(data.columns[2]);
    CHECK(summary.ok);
    CHECK(summary.count == 3);
    CHECK(near(summary.mean, 85.0));
    CHECK(near(summary.standardDeviation, std::sqrt(103.0)));
    CHECK(near(summary.standardError, std::sqrt(103.0) / std::sqrt(3.0)));
    CHECK(near(summary.minimum, 74.0));
    CHECK(near(summary.maximum, 94.0));
    CHECK(near(summary.median, 87.0));
    CHECK(near(summary.q1, 80.5));
    CHECK(near(summary.q3, 90.5));
}

void testSemicolonDecimalComma() {
    const std::string text =
        "student;score\n"
        "1;7,5\n"
        "2;8,5\n"
        "3;9,5\n";
    const sigmos::CsvParseResult data = sigmos::parseCsv(text);
    CHECK(data.ok);
    CHECK(data.delimiter == ';');
    CHECK(data.hasHeader);
    CHECK(data.columnNames[1] == "score");
    CHECK(data.columns[1].size() == 3);
    CHECK(near(data.columns[1][0], 7.5));
    CHECK(near(data.columns[1][2], 9.5));
    const sigmos::SampleSummary summary = sigmos::summarize(data.columns[1]);
    CHECK(near(summary.mean, 8.5));
    CHECK(near(summary.standardDeviation, 1.0));
}

void testHeaderlessSingleColumn() {
    const sigmos::CsvParseResult data = sigmos::parseCsv("10\n12\n14\n");
    CHECK(data.ok);
    CHECK(!data.hasHeader);
    CHECK(data.columnNames.size() == 1);
    CHECK(data.columnNames[0] == "Column 1");
    CHECK(data.dataRows == 3);
    CHECK(sigmos::scoreColumnIndex(data) == 0);
    const sigmos::SampleSummary summary = sigmos::summarize(data.columns[0]);
    CHECK(near(summary.mean, 12.0));
}

void testQuotesBomAndComments() {
    const std::string text =
        "\xEF\xBB\xBF# exported from the lab sheet\n"
        "\"student_id\",\"score, points\"\n"
        "1,88\n"
        "2,92\n";
    const sigmos::CsvParseResult data = sigmos::parseCsv(text);
    CHECK(data.ok);
    CHECK(data.hasHeader);
    CHECK(data.columnNames[1] == "score, points");
    CHECK(sigmos::findColumn(data, "score, points") == 1);
    CHECK(data.columns[1].size() == 2);
    CHECK(near(sigmos::summarize(data.columns[1]).mean, 90.0));

    // Quotes around numbers and internal escaped quotes are tolerated.
    const sigmos::CsvParseResult quoted = sigmos::parseCsv("\"score\"\n\"\"\"80\"\"\"\n90\n");
    CHECK(quoted.ok);
    CHECK(quoted.hasHeader);
    CHECK(quoted.columnNames[0] == "score");
}

void testSkippedCellsAndFailures() {
    const sigmos::CsvParseResult partial = sigmos::parseCsv("score\n80\nn/a\n90\n\n");
    CHECK(partial.ok);
    CHECK(partial.columns[0].size() == 2);
    CHECK(partial.skippedCells >= 1);
    CHECK(near(sigmos::summarize(partial.columns[0]).mean, 85.0));

    const sigmos::CsvParseResult textOnly = sigmos::parseCsv("name,city\nAli,Tanta\nMona,Cairo\n");
    CHECK(!textOnly.ok);
    CHECK(!textOnly.error.empty());

    const sigmos::CsvParseResult empty = sigmos::parseCsv("   \n\n");
    CHECK(!empty.ok);

    const sigmos::SampleSummary none = sigmos::summarize({});
    CHECK(!none.ok);

    const sigmos::SampleSummary single = sigmos::summarize({42.0});
    CHECK(single.ok);
    CHECK(single.count == 1);
    CHECK(near(single.mean, 42.0));
    CHECK(near(single.standardDeviation, 0.0));
}

void testShippedLab04Dataset() {
    const std::string path = std::string(SIGMOS_SOURCE_DIR) + "/data/lab04_scores.csv";
    std::string text;
    std::string error;
    CHECK(sigmos::readTextFile(path, text, error));
    CHECK(error.empty());

    const sigmos::CsvParseResult data = sigmos::parseCsv(text);
    CHECK(data.ok);
    CHECK(data.columnNames.size() == 3);
    const int column = sigmos::scoreColumnIndex(data);
    CHECK(column == 2);

    const sigmos::SampleSummary summary = sigmos::summarize(data.columns[static_cast<std::size_t>(column)]);
    CHECK(summary.ok);
    CHECK(summary.count == 36);
    CHECK(near(summary.mean, 82.41666666666667, 1e-9));
    CHECK(near(summary.standardDeviation, 9.65216482009532, 1e-9));
    CHECK(near(summary.minimum, 63.0));
    CHECK(near(summary.maximum, 100.0));

    std::string ignored;
    CHECK(!sigmos::readTextFile("/definitely/not/a/file.csv", ignored, error));
    CHECK(!error.empty());

    // A stray empty file is an error, not an empty sample.
    const std::string emptyPath = sigmosTestPath("sigmos_empty_test.csv");
    std::ofstream(emptyPath).close();
    CHECK(!sigmos::readTextFile(emptyPath, ignored, error));
}

} // namespace

int main() {
    testHeaderAndSummary();
    testSemicolonDecimalComma();
    testHeaderlessSingleColumn();
    testQuotesBomAndComments();
    testSkippedCellsAndFailures();
    testShippedLab04Dataset();

    if (failures == 0) {
        std::cout << "test_csv: all checks passed\n";
        return 0;
    }
    std::cerr << "test_csv: " << failures << " failure(s)\n";
    return 1;
}
