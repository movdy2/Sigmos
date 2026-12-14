#pragma once
// CSV ingestion for lab score sheets. Plain C++ so the parser is testable without Qt.
#include <string>
#include <vector>

namespace sigmos {

struct CsvParseResult {
    bool ok = false;
    std::string error;
    int errorLine = 0;

    bool hasHeader = false;
    char delimiter = ',';
    std::vector<std::string> columnNames;
    /// Numeric cells per column; non-numeric cells are skipped, not fatal.
    std::vector<std::vector<double>> columns;
    std::vector<int> numericCounts;

    int dataRows = 0;
    int skippedCells = 0;
};

/// Parses a delimited text file. Supports `,`, `;` and tab delimiters, quoted fields,
/// UTF-8 BOM, blank lines, and `#` comment lines. The first row becomes the header when
/// at least one of its cells is not numeric. Delimiter detection ignores quoted punctuation;
/// multiline quoted fields are supported. Malformed quotes fail with the record's starting line.
CsvParseResult parseCsv(const std::string& text);

/// Case-insensitive column lookup, -1 when absent.
int findColumn(const CsvParseResult& data, const std::string& name);
/// "score" (exact) first, then any name containing "score", then the column with the
/// most numeric values. -1 when no numeric column exists.
int scoreColumnIndex(const CsvParseResult& data);

struct SampleSummary {
    bool ok = false;
    int count = 0;
    double mean = 0.0;
    double standardDeviation = 0.0; // sample s, n - 1 denominator
    double standardError = 0.0;     // s / sqrt(n)
    double minimum = 0.0;
    double maximum = 0.0;
    double median = 0.0;
    double q1 = 0.0;
    double q3 = 0.0;
};

/// Empty/non-finite input or an unrepresentable standard deviation returns ok=false.
/// Finite large-offset samples use scaled/compensated means and overflow-safe deviations.
SampleSummary summarize(const std::vector<double>& values);

/// Reads a whole file; on failure `error` explains why (missing file, permissions).
bool readTextFile(const std::string& path, std::string& text, std::string& error);

} // namespace sigmos
