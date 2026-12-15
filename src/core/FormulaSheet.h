#pragma once
// MATH 105 formula sheet used by the Study Hub: each formula is stored in every form the
// student may need to solve for, so "solve for the unknown" is a substitution, not algebra.
// Qt-free and dependency-free: the ctest suite covers the catalogue and the solver.
#include <map>
#include <string>
#include <vector>

namespace sigmos {

/// One symbol of a formula, with the label the UI shows and the worked-example default.
struct FormulaVariable {
    std::string symbol;   // "xbar"
    std::string name;     // "sample mean"
    std::string unit;     // "score", "count", "" ...
    double value = 0.0;   // lab_04 default, also the initial field value
};

/// The formula solved for `symbol`: `expression` uses the other symbols plus the usual
/// arithmetic, ^, sqrt, ln, log, exp, sin, cos, tan, abs.
struct FormulaForm {
    std::string symbol;
    std::string expression;
};

struct Formula {
    std::string id;        // "t-statistic"
    std::string chapter;   // "Inference"
    std::string title;     // "One-sample t statistic"
    std::string note;      // one sentence: when it holds
    std::vector<FormulaVariable> variables;
    std::vector<FormulaForm> forms;
};

/// Textbook catalogue, in teaching order. Every entry must be linked from a study chapter.
std::vector<Formula> formulaSheet();

/// Revision-only formulas; not claimed as chapter content.
std::vector<Formula> referenceFormulas();

/// Textbook plus revision entries, for the solver, database and printable document.
std::vector<Formula> allFormulas();

/// Unique chapters in catalogue order.
std::vector<std::string> formulaChapters(const std::vector<Formula>& formulas);

/// Null when the id is unknown.
const Formula* findFormula(const std::vector<Formula>& formulas, const std::string& id);

/// The variables a form needs: every symbol of the formula except the one being solved.
std::vector<FormulaVariable> requiredInputs(const Formula& formula, const std::string& unknown);

struct SolveResult {
    bool ok = false;
    double value = 0.0;
    std::string unknown;
    std::string expression;    // the form that was used
    std::string substitution;  // the same form with the known numbers filled in
    std::string formatted;     // Calculator::formatResult(value)
    std::string error;         // readable message when !ok

    /// The working, in the order the solver panel shows it: the formula, the same formula with the
    /// numbers filled in, and the answer. Symbolic only — no prose — so the panel can show it in
    /// either interface language without translating a sentence.
    std::vector<std::string> steps;
    /// Round trip through another form of the same formula, when the student has typed a value for
    /// that symbol: the answer is put back and must reproduce the value they entered, to the
    /// precision those values were typed in (0.01%), because the worked example is rounded too.
    /// Empty when the formula offers no second form to check against.
    std::string check;
    bool checkOk = true;
};

/// Substitutes `known` into the form solved for `unknown` and evaluates it.
SolveResult solveFormula(const Formula& formula, const std::string& unknown,
                         const std::map<std::string, double>& known);

/// The catalogue as one Markdown document, chapter by chapter: what the formula is, when it holds,
/// its symbols with their worked-example values, and every form it can be solved for. This is the
/// sheet a student reads and prints, so it is built from the same catalogue the solver uses and can
/// never list a formula the solver does not have.
std::string formulaSheetMarkdown(const std::vector<Formula>& formulas);

/// `y = 82.42` style line used by the solver panel and the report.
std::string substitutionPreview(const Formula& formula, const std::string& unknown,
                                const std::map<std::string, double>& known);

} // namespace sigmos
