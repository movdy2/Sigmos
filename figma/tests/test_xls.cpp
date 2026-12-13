// The workbook writer: the ZIP container, the parts Excel needs, and what a cell becomes.
#include "Report.h"
#include "Session.h"
#include "XlsWriter.h"

#include <cstdio>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

int failures = 0;

#define CHECK(condition)                                                                           \
    do {                                                                                           \
        if (!(condition)) {                                                                        \
            ++failures;                                                                            \
            std::cerr << "FAIL line " << __LINE__ << ": " #condition "\n";                          \
        }                                                                                          \
    } while (0)

#define CHECK_EQUAL(actual, expected)                                                              \
    do {                                                                                           \
        const std::string value_ = (actual);                                                       \
        const std::string wanted_ = (expected);                                                    \
        if (value_ != wanted_) {                                                                   \
            ++failures;                                                                            \
            std::cerr << "FAIL line " << __LINE__ << ": got '" << value_ << "' wanted '" << wanted_ \
                      << "'\n";                                                                    \
        }                                                                                          \
    } while (0)

std::string readFile(const std::string& path) {
    std::ifstream file(path, std::ios::binary);
    std::ostringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

bool contains(const std::string& haystack, const std::string& needle) {
    return haystack.find(needle) != std::string::npos;
}

/// The number of entries the central directory announces.
long centralEntries(const std::string& archive) {
    if (archive.size() < 22) {
        return -1;
    }
    const std::size_t end = archive.size() - 22;
    if (archive.compare(end, 4, "PK\5\6") != 0) {
        return -1;
    }
    const auto byte = [&archive, end](std::size_t offset) {
        return static_cast<unsigned char>(archive[end + offset]);
    };
    return static_cast<long>(byte(10)) | (static_cast<long>(byte(11)) << 8);
}

std::string tempPath(const char* name) {
    return std::string("sigmos-test-") + name + ".xlsx";
}

using sigmos::SpreadsheetCell;
using sigmos::SpreadsheetSheet;

void testColumnNames() {
    CHECK_EQUAL(sigmos::columnName(0), "A");
    CHECK_EQUAL(sigmos::columnName(25), "Z");
    CHECK_EQUAL(sigmos::columnName(26), "AA");
    CHECK_EQUAL(sigmos::columnName(27), "AB");
    CHECK_EQUAL(sigmos::columnName(51), "AZ");
    CHECK_EQUAL(sigmos::columnName(52), "BA");
    CHECK_EQUAL(sigmos::columnName(701), "ZZ");
    CHECK_EQUAL(sigmos::columnName(702), "AAA");
}

void testCells() {
    CHECK(SpreadsheetCell::blank().kind == SpreadsheetCell::Kind::Empty);
    const SpreadsheetCell number = SpreadsheetCell::numerical(2.5, true);
    CHECK(number.kind == SpreadsheetCell::Kind::Number);
    CHECK(number.number == 2.5);
    CHECK(number.bold);
    const SpreadsheetCell text = SpreadsheetCell::literal("x");
    CHECK(text.kind == SpreadsheetCell::Kind::Text);
    CHECK_EQUAL(text.text, "x");
    CHECK(!text.bold);
}

void testWorkbook() {
    SpreadsheetSheet header;
    header.name = "Runs";
    header.rows.push_back({SpreadsheetCell::literal("Id", true), SpreadsheetCell::literal("Value", true)});
    header.rows.push_back({SpreadsheetCell::numerical(1), SpreadsheetCell::numerical(42.5)});
    header.rows.push_back({SpreadsheetCell::numerical(2), SpreadsheetCell::literal("a < b & \"c\"")});

    SpreadsheetSheet second;
    second.name = "Bad/Name: *?";
    second.rows.push_back({SpreadsheetCell::literal("Ref")});

    const std::string path = tempPath("write");
    std::string error = "not cleared";
    CHECK(sigmos::writeWorkbook(path, {header, second}, error));
    CHECK(error.empty());

    const std::string archive = readFile(path);
    CHECK(archive.size() > 200);
    CHECK(archive.rfind("PK\3\4", 0) == 0);
    CHECK_EQUAL(std::to_string(centralEntries(archive)), "7");   // 5 package parts + 2 sheets

    // The parts Excel opens by name.
    CHECK(contains(archive, "[Content_Types].xml"));
    CHECK(contains(archive, "_rels/.rels"));
    CHECK(contains(archive, "xl/workbook.xml"));
    CHECK(contains(archive, "xl/_rels/workbook.xml.rels"));
    CHECK(contains(archive, "xl/styles.xml"));
    CHECK(contains(archive, "xl/worksheets/sheet1.xml"));
    CHECK(contains(archive, "xl/worksheets/sheet2.xml"));

    // Sheet names are sanitised for Excel, and the bold header carries the bold cell format.
    CHECK(contains(archive, "name=\"Runs\""));
    CHECK(contains(archive, "name=\"BadName \""));
    CHECK(contains(archive, "\" s=\"1\" t=\"inlineStr\">"));
    CHECK(contains(archive, "<t xml:space=\"preserve\">Id</t>"));

    // A number stays a number; text is escaped; the tab characters become spaces.
    CHECK(contains(archive, "<v>42.5</v>"));
    CHECK(contains(archive, "a &lt; b &amp; &quot;c&quot;"));
    CHECK(!contains(archive, "a < b &"));

    std::remove(path.c_str());
}

void testRefusals() {
    std::string error;
    CHECK(!sigmos::writeWorkbook(tempPath("empty"), {}, error));
    CHECK(!error.empty());

    error.clear();
    CHECK(!sigmos::writeWorkbook("/no/such/directory/out.xlsx",
                                 {{"One", {{SpreadsheetCell::literal("x")}}}}, error));
    CHECK(contains(error, "cannot open"));
}

void testSessionWorkbook() {
    sigmos::Session session;
    session.setTitle("lab_04");
    session.addRun("Hypothesis test", "t-test on lab04_scores.csv", "p = 0.0095", true, "kind=t");
    session.addRun("Calculator", "2+2", "4", true);

    const std::vector<SpreadsheetSheet> sheets = sigmos::sessionWorkbook(session, "2026-12-13");
    CHECK(sheets.size() == 3);
    CHECK_EQUAL(sheets[0].name, "Activity log");
    CHECK_EQUAL(sheets[1].name, "Summary");
    CHECK_EQUAL(sheets[2].name, "Report");

    // The log: a bold header, then one row per run with the id as a number.
    CHECK(sheets[0].rows.size() == 3);
    CHECK(sheets[0].rows[0].size() == 5);
    CHECK(sheets[0].rows[0][0].bold);
    CHECK(sheets[0].rows[1][0].kind == SpreadsheetCell::Kind::Number);
    CHECK(sheets[0].rows[1][0].number == static_cast<double>(session.runs()[0].id));
    CHECK_EQUAL(sheets[0].rows[1][1].text, "Hypothesis test");
    CHECK_EQUAL(sheets[0].rows[1][4].text, "yes");

    // The summary counts, and the report is one line per row.
    CHECK(sheets[1].rows.size() >= 5);
    CHECK(sheets[1].rows[2][1].kind == SpreadsheetCell::Kind::Number);
    CHECK(sheets[1].rows[2][1].number == 2.0);
    CHECK(!sheets[2].rows.empty());
    CHECK(contains(sheets[2].rows.front()[0].text, "SIGMOS"));
    for (const std::vector<SpreadsheetCell>& row : sheets[2].rows) {
        CHECK(row.size() == 1);
    }

    // And it round-trips through the writer.
    const std::string path = tempPath("session");
    std::string error;
    CHECK(sigmos::writeWorkbook(path, sheets, error));
    const std::string archive = readFile(path);
    CHECK(contains(archive, "Activity log"));
    CHECK(contains(archive, "Hypothesis test"));
    CHECK_EQUAL(std::to_string(centralEntries(archive)), "8");   // 5 package parts + 3 sheets
    std::remove(path.c_str());
}

} // namespace

int main() {
    testColumnNames();
    testCells();
    testWorkbook();
    testRefusals();
    testSessionWorkbook();

    if (failures == 0) {
        std::cout << "test_xls: all checks passed\n";
        return 0;
    }
    std::cerr << "test_xls: " << failures << " failure(s)\n";
    return 1;
}
