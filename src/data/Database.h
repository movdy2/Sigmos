#pragma once
// Persistence layer, SQLite edition: the session, the formula sheet and the Study Hub course text
// in one database file. Still Qt-free and still testable without a GUI.
//
// The compiled-in catalogues (`sigmos::formulaSheet()`, `sigmos::studyChapters()`) are the seed,
// never the runtime source: `prepare()` copies them into the database, and the application reads
// them back through `formulas()` / `chapters()`. The seed runs again when the signature of the
// compiled catalogue changes, without touching runs, equations or notes.
#include "FormulaSheet.h"
#include "Session.h"
#include "StudyContent.h"

#include <memory>
#include <string>
#include <vector>

namespace sigmos::data {

/// The database schema version this build writes.
inline constexpr int kSchemaVersion = 4;

/// One SQLite file holding the session and the course content.
///
/// The object owns a single connection; it is neither copyable nor thread safe, and the caller
/// keeps it on one thread (the GUI thread, or a test's stack).
class Database {
public:
    Database();
    ~Database();
    Database(const Database&) = delete;
    Database& operator=(const Database&) = delete;

    /// Opens `path` (":memory:" for a throwaway database) and applies the schema.
    bool open(const std::string& path, std::string* error = nullptr);
    void close();
    bool isOpen() const;
    const std::string& path() const;

    /// Schema version stored in the file, 0 when the file has no schema yet.
    int schemaVersion() const;

    /// Writes the catalogue when it is missing or when the compiled catalogue changed.
    /// Returns false and fills `error` when the write fails; user data is never dropped.
    bool prepare(const std::vector<Formula>& formulas,
                 const std::vector<StudyChapter>& chapters,
                 std::string* error = nullptr);

    /// The catalogue as stored, in catalogue order. Empty when `prepare()` has not run.
    std::vector<Formula> formulas(std::string* error = nullptr) const;
    std::vector<StudyChapter> chapters(std::string* error = nullptr) const;

    /// A preference the application keeps for the user (last page, window geometry, ...).
    /// False when the key was never written.
    bool setting(const std::string& key, std::string& value) const;
    bool setSetting(const std::string& key, const std::string& value, std::string* error = nullptr);

    /// The copy this build made before migrating an older file, or an empty string when the file
    /// was already current. Exposed so the interface can say where the old data went.
    std::string migrationBackup() const;

    /// Replaces the stored session (runs, equations, notes, title, last export) in one transaction.
    bool saveSession(const Session& session, std::string* error = nullptr);

    /// Reads the stored session into `session`; a missing row set leaves it empty, not broken.
    bool loadSession(Session& session, std::string* error = nullptr) const;

    /// `<dataDirectory()>/sigmos.db` — the file the application opens.
    static std::string defaultPath();

private:
    struct Impl;
    std::unique_ptr<Impl> impl_;
};

/// Short signature of a catalogue, used to decide whether the stored content is stale.
std::string contentSignature(const std::vector<Formula>& formulas,
                             const std::vector<StudyChapter>& chapters);

} // namespace sigmos::data
