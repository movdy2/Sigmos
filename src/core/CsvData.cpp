#include "CsvData.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <fstream>
#include <sstream>

namespace math105 {
namespace {

std::string trim(std::string text) {
    auto notSpace = [](unsigned char ch) { return !std::isspace(ch); };
    text.erase(text.begin(), std::find_if(text.begin(), text.end(), notSpace));
    text.erase(std::find_if(text.rbegin(), text.rend(), notSpace).base(), text.end());
    return text;
}

std::string lower(std::string text) {
    std::transform(text.begin(), text.end(), text.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
    return text;
}

/// Splits one row, honouring double quotes. `""` inside quotes means a literal quote.
std::vector<std::string> splitRow(const std::string& line, char delimiter) {
    std::vector<std::string> cells;
    std::string current;
    bool quoted = false;
    for (std::size_t i = 0; i < line.size(); ++i) {
        const char ch = line[i];
        if (quoted) {
            if (ch == '"') {
                if (i + 1 < line.size() && line[i + 1] == '"') {
                    current.push_back('"');
                    ++i;
                } else {
                    quoted = false;
                }
            } else {
                current.push_back(ch);
            }
        } else if (ch == '"') {
            quoted = true;
        } else if (ch == delimiter) {
            cells.push_back(trim(current));
            current.clear();
        } else {
            current.push_back(ch);
        }
    }
    cells.push_back(trim(current));
    return cells;
}

char detectDelimiter(const std::string& line) {
    const int commas = static_cast<int>(std::count(line.begin(), line.end(), ','));
    const int semicolons = static_cast<int>(std::count(line.begin(), line.end(), ';'));
    const int tabs = static_cast<int>(std::count(line.begin(), line.end(), '\t'));
    if (semicolons > commas && semicolons >= tabs) {
        return ';';
    }
    if (tabs > commas && tabs > semicolons) {
        return '\t';
    }
    return ',';
}

bool parseNumber(const std::string& cell, char delimiter, double& value) {
    std::string text = trim(cell);
    if (text.size() >= 2 && text.front() == '"' && text.back() == '"') {
        text = text.substr(1, text.size() - 2);
    }
    if (delimiter == ';') {
        std::replace(text.begin(), text.end(), ',', '.'); // decimal comma row
    }
    if (text.empty()) {
        return false;
    }
    std::size_t used = 0;
    try {
        value = std::stod(text, &used);
    } catch (const std::exception&) {
        return false;
    }
    while (used < text.size() && std::isspace(static_cast<unsigned char>(text[used]))) {
        ++used;
    }
    return used == text.size() && std::isfinite(value);
}

bool looksNumeric(const std::string& cell, char delimiter) {
    double ignored = 0.0;
    return parseNumber(cell, delimiter, ignored);
}

double percentile(const std::vector<double>& sorted, double fraction) {
    if (sorted.empty()) {
        return std::nan("");
    }
    if (sorted.size() == 1) {
        return sorted.front();
    }
    const double position = fraction * static_cast<double>(sorted.size() - 1);
    const auto low = static_cast<std::size_t>(std::floor(position));
    const auto high = static_cast<std::size_t>(std::ceil(position));
    const double weight = position - static_cast<double>(low);
    return sorted[low] * (1.0 - weight) + sorted[high] * weight;
}

} // namespace

CsvParseResult parseCsv(const std::string& text) {
    CsvParseResult data;

    std::string body = text;
    if (body.size() >= 3 && static_cast<unsigned char>(body[0]) == 0xEF &&
        static_cast<unsigned char>(body[1]) == 0xBB && static_cast<unsigned char>(body[2]) == 0xBF) {
        body.erase(0, 3);
    }

    std::vector<std::string> lines;
    std::istringstream stream(body);
    std::string line;
    while (std::getline(stream, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        lines.push_back(line);
    }

    // First meaningful line picks the delimiter.
    char delimiter = ',';
    for (const auto& candidate : lines) {
        const std::string trimmed = trim(candidate);
        if (trimmed.empty() || trimmed.front() == '#') {
            continue;
        }
        delimiter = detectDelimiter(trimmed);
        break;
    }

    struct Row {
        int line = 0;
        std::vector<std::string> cells;
    };
    std::vector<Row> rows;
    for (std::size_t i = 0; i < lines.size(); ++i) {
        const std::string trimmed = trim(lines[i]);
        if (trimmed.empty() || trimmed.front() == '#') {
            continue;
        }
        rows.push_back({static_cast<int>(i) + 1, splitRow(lines[i], delimiter)});
    }

    if (rows.empty()) {
        data.error = "The file contains no data rows.";
        return data;
    }

    data.delimiter = delimiter;

    bool headerCandidate = false;
    for (const auto& cell : rows.front().cells) {
        if (!cell.empty() && !looksNumeric(cell, delimiter)) {
            headerCandidate = true;
            break;
        }
    }
    data.hasHeader = headerCandidate;

    const std::size_t headerLine = rows.front().cells.size();
    std::size_t columnCount = headerLine;
    for (const auto& row : rows) {
        columnCount = std::max(columnCount, row.cells.size());
    }
    if (columnCount == 0) {
        data.error = "The file contains no columns.";
        return data;
    }

    data.columnNames.reserve(columnCount);
    for (std::size_t c = 0; c < columnCount; ++c) {
        if (data.hasHeader && c < rows.front().cells.size()) {
            std::string name = trim(rows.front().cells[c]);
            if (name.empty()) {
                name = "Column " + std::to_string(c + 1);
            }
            data.columnNames.push_back(name);
        } else {
            data.columnNames.push_back("Column " + std::to_string(c + 1));
        }
    }

    const std::size_t firstDataRow = data.hasHeader ? 1 : 0;
    data.dataRows = static_cast<int>(rows.size() - firstDataRow);
    data.columns.resize(columnCount);
    data.numericCounts.assign(columnCount, 0);

    for (std::size_t r = firstDataRow; r < rows.size(); ++r) {
        const auto& cells = rows[r].cells;
        bool rowHasNumber = false;
        for (std::size_t c = 0; c < columnCount; ++c) {
            double value = 0.0;
            if (c < cells.size() && parseNumber(cells[c], delimiter, value)) {
                data.columns[c].push_back(value);
                ++data.numericCounts[c];
                rowHasNumber = true;
            } else if (c < cells.size() && !trim(cells[c]).empty()) {
                ++data.skippedCells;
            }
        }
        if (!rowHasNumber) {
            ++data.skippedCells;
        }
    }

    const auto numericColumns = std::count_if(data.numericCounts.begin(), data.numericCounts.end(),
                                              [](int count) { return count > 0; });
    if (numericColumns == 0) {
        data.error = "No numeric column was found in the CSV file.";
        data.errorLine = rows.front().line;
        return data;
    }

    data.ok = true;
    return data;
}

int findColumn(const CsvParseResult& data, const std::string& name) {
    const std::string wanted = lower(trim(name));
    for (std::size_t i = 0; i < data.columnNames.size(); ++i) {
        if (lower(trim(data.columnNames[i])) == wanted) {
            return static_cast<int>(i);
        }
    }
    for (std::size_t i = 0; i < data.columnNames.size(); ++i) {
        if (lower(data.columnNames[i]).find(wanted) != std::string::npos) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

int scoreColumnIndex(const CsvParseResult& data) {
    int exact = findColumn(data, "score");
    if (exact >= 0 && data.numericCounts[static_cast<std::size_t>(exact)] > 0) {
        return exact;
    }
    for (std::size_t i = 0; i < data.columnNames.size(); ++i) {
        if (lower(data.columnNames[i]).find("score") != std::string::npos &&
            data.numericCounts[i] > 0) {
            return static_cast<int>(i);
        }
    }
    int best = -1;
    int bestCount = 0;
    for (std::size_t i = 0; i < data.numericCounts.size(); ++i) {
        if (data.numericCounts[i] > bestCount) {
            best = static_cast<int>(i);
            bestCount = data.numericCounts[i];
        }
    }
    return best;
}

SampleSummary summarize(const std::vector<double>& values) {
    SampleSummary summary;
    if (values.empty()) {
        return summary;
    }
    summary.ok = true;
    summary.count = static_cast<int>(values.size());

    double sum = 0.0;
    for (const double value : values) {
        sum += value;
    }
    summary.mean = sum / static_cast<double>(values.size());

    if (values.size() > 1) {
        double squares = 0.0;
        for (const double value : values) {
            const double delta = value - summary.mean;
            squares += delta * delta;
        }
        summary.standardDeviation =
            std::sqrt(squares / static_cast<double>(values.size() - 1));
        summary.standardError = summary.standardDeviation / std::sqrt(static_cast<double>(values.size()));
    }

    std::vector<double> sorted = values;
    std::sort(sorted.begin(), sorted.end());
    summary.minimum = sorted.front();
    summary.maximum = sorted.back();
    summary.median = percentile(sorted, 0.5);
    summary.q1 = percentile(sorted, 0.25);
    summary.q3 = percentile(sorted, 0.75);
    return summary;
}

bool readTextFile(const std::string& path, std::string& text, std::string& error) {
    std::ifstream stream(path, std::ios::binary);
    if (!stream) {
        error = "Cannot open the file: " + path;
        return false;
    }
    std::ostringstream buffer;
    buffer << stream.rdbuf();
    text = buffer.str();
    if (text.empty()) {
        error = "The file is empty: " + path;
        return false;
    }
    return true;
}

} // namespace math105
