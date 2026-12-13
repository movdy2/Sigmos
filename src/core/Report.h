#pragma once
// Exports used by the workbench buttons and by the CLI (methodology/results slides).
#include "Distributions.h"
#include "XlsWriter.h"
#include "Session.h"
#include "Stats.h"
#include "StudyContent.h"

#include <string>
#include <vector>

namespace sigmos {

/// Full Markdown report: inputs, formulas, results, decision.
std::string markdownReport(const TestSettings& settings, const TestResult& result,
                           const std::string& datasetLabel);

/// Two-line CSV: header + one fully precise result row.
std::string csvReport(const TestResult& result);

/// Probability Lab report: parameters, probabilities, plot summary and formulas.
std::string probabilityMarkdown(const DistributionSpec& spec, const ProbabilityResult& result);

/// Whole-session report: title, notes, written equations and every saved run.
/// `generated` is supplied by the caller so the core stays free of clocks and locales.
std::string sessionMarkdown(const Session& session, const std::string& generated);

/// A study sheet for one chapter of the course: the reference, the objectives, one statement per
/// line and every formula with its condition, as Markdown.
std::string chapterMarkdown(const StudyChapter& chapter);

/// The same sheet as plain text, for the QPainter print path (no HTML anywhere).
std::string chapterPlainText(const StudyChapter& chapter);

/// The activity log as CSV, one row per run, so the log opens in a spreadsheet. Fields that carry
/// a comma, a quote or a line break are quoted the way RFC 4180 asks.
std::string runsCsv(const Session& session);

/// Plain-text mirror of sessionMarkdown(), for printing through QPainter (no HTML anywhere).
std::string sessionPlainText(const Session& session, const std::string& generated);

/// The session as a workbook: the activity log (numbers as numbers), a key/value summary and the
/// report itself, one line per row. What a student opens in Excel, not a CSV that Excel guesses at.
std::vector<SpreadsheetSheet> sessionWorkbook(const Session& session, const std::string& generated);

} // namespace sigmos
