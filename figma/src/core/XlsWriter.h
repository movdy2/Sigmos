#pragma once
// A minimal Office Open XML workbook writer: enough of `.xlsx` for a spreadsheet to open with the
// numbers as numbers and the headers in bold, and no third-party library behind it.
//
// The container is a ZIP with stored (uncompressed) entries, so the bytes of every part are the
// bytes in the file: that keeps the writer small, the file readable by Excel and LibreOffice, and
// `test_xls` able to check the parts without a ZIP library of its own.
#include <string>
#include <vector>

namespace sigmos {

/// One cell. A number stays a number in the spreadsheet; text stays text.
struct SpreadsheetCell {
    enum class Kind { Empty, Number, Text };

    Kind kind = Kind::Empty;
    double number = 0.0;
    std::string text;
    bool bold = false;

    static SpreadsheetCell blank();
    static SpreadsheetCell numerical(double value, bool bold = false);
    static SpreadsheetCell literal(std::string value, bool bold = false);
};

/// One worksheet. `name` is what the tab shows: at most 31 characters, no `[]:*?/\`.
struct SpreadsheetSheet {
    std::string name;
    std::vector<std::vector<SpreadsheetCell>> rows;
};

/// `0 -> "A"`, `25 -> "Z"`, `26 -> "AA"`.
std::string columnName(int index);

/// Writes `sheets` to `path`. False when the file cannot be opened; `error` says why.
bool writeWorkbook(const std::string& path, const std::vector<SpreadsheetSheet>& sheets,
                   std::string& error);

} // namespace sigmos
