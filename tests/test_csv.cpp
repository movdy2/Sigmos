// CSV ingestion + sample summary tests (no Qt).
#include "CsvData.h"
#include "temp_path.h"

#include <cmath>
#include <fstream>
#include <iostream>
#include <limits>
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

void testLogicalRecordsAndDelimiterDetection() {
    const auto semicolon = sigmos::parseCsv("\"name,with,many,commas\";score\nAlice;7,5\nBob;8,5\n");
    CHECK(semicolon.ok);
    CHECK(semicolon.delimiter == ';');
    CHECK(semicolon.columnNames.size() == 2);
    CHECK(near(semicolon.columns[1][0], 7.5));
    const auto tab = sigmos::parseCsv("\"name;with;many;semicolons\"\tscore\nAlice\t80\n");
    CHECK(tab.ok);
    CHECK(tab.delimiter == '\t');
    CHECK(tab.columns.size() == 2);
    const auto multiline = sigmos::parseCsv(
        "# comment\r\nname,score\r\n\"first line\r\n# not a comment\r\n\r\nlast \"\"quoted\"\" line\",80\r\nBob,90");
    CHECK(multiline.ok);
    CHECK(multiline.dataRows == 2);
    CHECK(multiline.columns.size() == 2);
    CHECK(multiline.columns[1].size() == 2);
    CHECK(near(multiline.columns[1][0], 80));
    CHECK(near(multiline.columns[1][1], 90));
    const auto header = sigmos::parseCsv("\"name\ncontinued\",score\nAlice,82\n");
    CHECK(header.ok);
    CHECK(header.columnNames[0] == "name\ncontinued");
    const auto padded = sigmos::parseCsv("name,score\n  \"Alice\"  ,  \"80\"  \n");
    CHECK(padded.ok);
    CHECK(padded.columns[1][0] == 80);
    const auto escaped = sigmos::parseCsv("\"name\"\";still name\",score\nAlice,85\n");
    CHECK(escaped.ok);
    CHECK(escaped.delimiter == ',');
    CHECK(escaped.columnNames[0] == "name\";still name");
}

void testMalformedQuotes() {
    for (const std::string record : {"\"Alice,80", "Ali\"ce\",80", "\"Alice\"junk,80"}) {
        const auto data = sigmos::parseCsv("# source\n\nname,score\n" + record);
        CHECK(!data.ok);
        CHECK(!data.error.empty());
        CHECK(data.errorLine == 4);
        CHECK(data.columns.empty());
    }
    const auto data = sigmos::parseCsv("name,score\n\"first\nsecond\"junk,80\n");
    CHECK(!data.ok);
    CHECK(data.errorLine == 2);
    const auto unfinished = sigmos::parseCsv("name,score\nAlice,80\n\"unfinished\n\n# continuation");
    CHECK(!unfinished.ok);
    CHECK(unfinished.errorLine == 3);
}

void testStableSummaries() {
    const auto large = sigmos::summarize({1e308, 1e308});
    CHECK(large.ok);
    CHECK(large.mean == 1e308);
    CHECK(large.standardDeviation == 0);
    const auto balanced = sigmos::summarize({-1e308, 1e308});
    CHECK(balanced.ok);
    CHECK(balanced.mean == 0);
    CHECK(near(balanced.standardDeviation / 1e308, std::sqrt(2.0)));
    CHECK(std::isfinite(balanced.q1));
    CHECK(std::isfinite(balanced.q3));
    const auto cancellation = sigmos::summarize({1e308, 1.0, -1e308});
    CHECK(cancellation.ok);
    CHECK(near(cancellation.mean, 1.0 / 3.0));
    const auto residual = sigmos::summarize({1e308, 1e308, -1e308, -1e308, 1.0});
    CHECK(residual.ok);
    CHECK(near(residual.mean, 0.2));
    const auto offset = sigmos::summarize({1e12, 1e12 + 1, 1e12 + 2, 1e12 + 3, 1e12 + 4});
    CHECK(offset.ok);
    CHECK(offset.mean == 1e12 + 2);
    CHECK(near(offset.standardDeviation, std::sqrt(2.5)));
    const auto tiny = sigmos::summarize({-1e-310, 1e-310});
    CHECK(tiny.ok);
    CHECK(near(tiny.standardDeviation / 1e-310, std::sqrt(2.0), 1e-12));
    const double maximum = std::numeric_limits<double>::max();
    CHECK(!sigmos::summarize({-maximum, maximum}).ok);
    // The direct subtraction max - mean overflows here, but the final sample SD is representable.
    const auto extreme = sigmos::summarize({maximum, -maximum, -maximum, -maximum, -maximum});
    CHECK(extreme.ok);
    CHECK(near(extreme.mean / maximum, -0.6));
    CHECK(near(extreme.standardDeviation / maximum, std::sqrt(0.8)));
    for (double invalid : {std::numeric_limits<double>::infinity(),
                           -std::numeric_limits<double>::infinity(),
                           std::numeric_limits<double>::quiet_NaN()}) {
        const auto rejected = sigmos::summarize({1.0, invalid, 2.0});
        CHECK(!rejected.ok);
        CHECK(rejected.count == 0);
    }
    CHECK(sigmos::summarize({0, 0, 0}).standardDeviation == 0);
}

void testShippedIrisDataset() {
    const std::string path = std::string(SIGMOS_SOURCE_DIR) + "/sources/iris.csv";
    std::string text;
    std::string error;
    CHECK(sigmos::readTextFile(path, text, error));
    CHECK(error.empty());

    const sigmos::CsvParseResult data = sigmos::parseCsv(text);
    CHECK(data.ok);
    CHECK(data.hasHeader);
    CHECK(data.dataRows == 150);
    CHECK(data.columnNames.size() == 5);
    CHECK(data.columnNames[0] == "sepal_length");
    CHECK(data.columnNames[4] == "species");
    CHECK(data.columns.size() == 5);
    CHECK(data.numericCounts[4] == 0);
    CHECK(sigmos::scoreColumnIndex(data) == 0);

    const sigmos::SampleSummary summary = sigmos::summarize(data.columns[0]);
    CHECK(summary.ok);
    CHECK(summary.count == 150);
    CHECK(near(summary.mean, 5.843333333333335, 1e-12));
    CHECK(near(summary.standardDeviation, 0.828066127977863, 1e-12));
    CHECK(near(summary.minimum, 4.3));
    CHECK(near(summary.maximum, 7.9));
}

void testShippedPenguinsDataset() {
    const std::string path = std::string(SIGMOS_SOURCE_DIR) + "/sources/penguins.csv";
    std::string text;
    std::string error;
    CHECK(sigmos::readTextFile(path, text, error));
    CHECK(error.empty());

    const sigmos::CsvParseResult data = sigmos::parseCsv(text);
    CHECK(data.ok);
    CHECK(data.hasHeader);
    CHECK(data.dataRows == 344);
    CHECK(data.columnNames.size() == 8);
    CHECK(data.columnNames[0] == "species");
    CHECK(data.columnNames[5] == "body_mass_g");
    CHECK(data.columnNames[7] == "year");

    const int column = sigmos::findColumn(data, "body_mass_g");
    CHECK(column == 5);
    if (column < 0 || column >= static_cast<int>(data.columns.size()) ||
        column >= static_cast<int>(data.numericCounts.size())) {
        return;
    }
    CHECK(data.numericCounts[static_cast<std::size_t>(column)] == 342);
    const sigmos::SampleSummary summary =
        sigmos::summarize(data.columns[static_cast<std::size_t>(column)]);
    CHECK(summary.ok);
    CHECK(summary.count == 342);
    CHECK(near(summary.mean, 4201.754385964912, 1e-9));
    CHECK(near(summary.minimum, 2700.0));
    CHECK(near(summary.maximum, 6300.0));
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
    testShippedIrisDataset();
    testShippedPenguinsDataset();
    testShippedLab04Dataset();
    testLogicalRecordsAndDelimiterDetection();
    testMalformedQuotes();
    testStableSummaries();

    if (failures == 0) {
        std::cout << "test_csv: all checks passed\n";
        return 0;
    }
    std::cerr << "test_csv: " << failures << " failure(s)\n";
    return 1;
}
