#pragma once

#include "CsvData.h"

#include <QString>

namespace sigmos::ui {

/// Reads the first worksheet of a modern .xlsx workbook and returns its tabular numeric data.
/// Returns a failed CsvParseResult with a human-readable error for unsupported or invalid files.
CsvParseResult parseXlsxFile(const QString& path);

} // namespace sigmos::ui
