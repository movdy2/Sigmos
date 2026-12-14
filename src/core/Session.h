#pragma once
// Session model: saved runs, notes, written equations and the last export.
// Serialisation lives here (pure C++) so the file format is unit tested without a GUI.
#include <map>
#include <string>
#include <vector>

namespace sigmos {

/// One saved calculation shown on the Session page and in the printed report.
struct RunRecord {
    int id = 0;
    std::string area;         // "Hypothesis test" / "Probability Lab" / "Calculator"
    std::string description;  // "n = 36 · t-test · two-tailed"
    std::string result;       // "p = 0.0095 · REJECT H0"
    bool valid = true;
    // The inputs that produced the run, so the page can be filled again from the activity log.
    // Encoded with encodePayload(); empty when the page does not record its inputs.
    std::string payload;
};

/// `key=value` pairs joined by `;`, with `%`, `;` and `=` percent-encoded inside a value, so a
/// payload survives the session file and the database unchanged. For a decodable payload, callers
/// must supply unique, non-empty keys (the decoder validates this contract).
std::string encodePayload(const std::vector<std::pair<std::string, std::string>>& fields);

/// Parses encodePayload() output atomically: on failure `fields` is unchanged. Rejects malformed
/// fields/escapes, empty keys and duplicate decoded keys. Empty values and one trailing semicolon
/// (legacy payloads) are accepted; escapes accept uppercase or lowercase hexadecimal letters.
bool decodePayload(const std::string& payload, std::map<std::string, std::string>& fields);

/// The value for `key`, or `fallback` when the payload has no such field.
std::string payloadValue(const std::map<std::string, std::string>& fields, const std::string& key,
                         const std::string& fallback = std::string());

/// A note the student wrote in the LaTeX editor.
struct EquationNote {
    std::string title;    // "Standard error"
    std::string latex;    // "SE = s/\sqrt{n}"
};

/// The whole Sigmos session: everything the Session page lists, the report prints and the
/// `.sigmos` file stores.
class Session {
public:
    /// Appends a run and returns it; ids continue after the highest existing id.
    RunRecord& addRun(const std::string& area, const std::string& description,
                      const std::string& result, bool valid = true,
                      const std::string& payload = std::string());
    const std::vector<RunRecord>& runs() const { return runs_; }
    std::size_t runCount() const { return runs_.size(); }
    /// Newest first, at most `count` entries.
    std::vector<RunRecord> recent(std::size_t count) const;
    bool removeRun(int id);
    void clearRuns() { runs_.clear(); }

    const std::string& notes() const { return notes_; }
    void setNotes(std::string text) { notes_ = std::move(text); }

    const std::vector<EquationNote>& equations() const { return equations_; }
    void setEquations(std::vector<EquationNote> list) { equations_ = std::move(list); }
    void addEquation(EquationNote note) { equations_.push_back(std::move(note)); }

    const std::string& title() const { return title_; }
    void setTitle(std::string title) { title_ = std::move(title); }

    const std::string& lastExport() const { return lastExport_; }
    void setLastExport(std::string path) { lastExport_ = std::move(path); }

    /// Stable, human-readable text format: one `key<TAB>value` line per entry, `\n` escaped.
    std::string toText() const;
    /// Parses toText() output; on failure `session` is left untouched and `error` explains why.
    static bool fromText(const std::string& text, Session& session, std::string* error = nullptr);

    /// "Hypothesis test" -> "hypothesis-test", for file names.
    static std::string slug(const std::string& text);

private:
    std::string title_ = "lab_04 session";
    std::vector<RunRecord> runs_;
    std::string notes_;
    std::vector<EquationNote> equations_;
    std::string lastExport_;
    int nextId_ = 1;
};

} // namespace sigmos
