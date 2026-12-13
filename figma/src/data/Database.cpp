#include "Database.h"

#include "SessionStore.h"

#include <sqlite3.h>

#include <cstdint>
#include <cstdlib>
#include <filesystem>

namespace sigmos::data {
namespace {

void setError(std::string* error, sqlite3* db, const std::string& fallback) {
    if (error == nullptr) {
        return;
    }
    const char* message = db == nullptr ? nullptr : sqlite3_errmsg(db);
    *error = message == nullptr ? fallback : message;
}

/// A prepared statement that finalises itself, so no path leaks one.
class Stmt {
public:
    Stmt() = default;
    ~Stmt() {
        reset();
    }
    Stmt(const Stmt&) = delete;
    Stmt& operator=(const Stmt&) = delete;

    bool prepare(sqlite3* db, const char* sql, std::string* error) {
        reset();
        if (sqlite3_prepare_v2(db, sql, -1, &stmt_, nullptr) != SQLITE_OK) {
            setError(error, db, std::string("cannot prepare: ") + sql);
            return false;
        }
        return true;
    }

    sqlite3_stmt* get() const { return stmt_; }

    void reset() {
        if (stmt_ != nullptr) {
            sqlite3_finalize(stmt_);
            stmt_ = nullptr;
        }
    }

    void bindText(int index, const std::string& value) {
        sqlite3_bind_text(stmt_, index, value.c_str(), static_cast<int>(value.size()),
                          SQLITE_TRANSIENT);
    }
    void bindInt(int index, int value) { sqlite3_bind_int(stmt_, index, value); }
    void bindDouble(int index, double value) { sqlite3_bind_double(stmt_, index, value); }

    std::string text(int column) const {
        const auto* raw = sqlite3_column_text(stmt_, column);
        if (raw == nullptr) {
            return {};
        }
        return std::string(reinterpret_cast<const char*>(raw),
                           static_cast<std::size_t>(sqlite3_column_bytes(stmt_, column)));
    }
    int integer(int column) const { return sqlite3_column_int(stmt_, column); }
    double real(int column) const { return sqlite3_column_double(stmt_, column); }

private:
    sqlite3_stmt* stmt_ = nullptr;
};

/// True when `table` already carries `column`, which is how a v1 file is told from a v2 one.
bool hasColumn(sqlite3* db, const char* table, const char* column) {
    const std::string sql = std::string("PRAGMA table_info(") + table + ");";
    Stmt info;
    if (!info.prepare(db, sql.c_str(), nullptr)) {
        return false;
    }
    while (sqlite3_step(info.get()) == SQLITE_ROW) {
        if (info.text(1) == column) {
            return true;
        }
    }
    return false;
}

bool exec(sqlite3* db, const char* sql, std::string* error) {
    char* message = nullptr;
    if (sqlite3_exec(db, sql, nullptr, nullptr, &message) != SQLITE_OK) {
        if (error != nullptr) {
            *error = message == nullptr ? sqlite3_errmsg(db) : message;
        }
        sqlite3_free(message);
        return false;
    }
    return true;
}

bool step(sqlite3* db, Stmt& statement, std::string* error) {
    const int rc = sqlite3_step(statement.get());
    if (rc == SQLITE_DONE || rc == SQLITE_ROW) {
        return true;
    }
    setError(error, db, "statement failed");
    return false;
}

const char* kSchema =
    "CREATE TABLE IF NOT EXISTS meta (key TEXT PRIMARY KEY, value TEXT NOT NULL);"

    "CREATE TABLE IF NOT EXISTS formulas (id TEXT PRIMARY KEY, ordinal INTEGER NOT NULL,"
    "  title TEXT NOT NULL, chapter TEXT NOT NULL, note TEXT NOT NULL);"
    "CREATE TABLE IF NOT EXISTS formula_forms (formula_id TEXT NOT NULL, ordinal INTEGER NOT NULL,"
    "  symbol TEXT NOT NULL, expression TEXT NOT NULL, PRIMARY KEY (formula_id, ordinal));"
    "CREATE TABLE IF NOT EXISTS formula_vars (formula_id TEXT NOT NULL, ordinal INTEGER NOT NULL,"
    "  symbol TEXT NOT NULL, name TEXT NOT NULL, unit TEXT NOT NULL, value REAL NOT NULL,"
    "  PRIMARY KEY (formula_id, ordinal));"

    "CREATE TABLE IF NOT EXISTS chapters (number INTEGER PRIMARY KEY, title TEXT NOT NULL,"
    "  reference TEXT NOT NULL, summary TEXT NOT NULL);"
    "CREATE TABLE IF NOT EXISTS objectives (chapter INTEGER NOT NULL, ordinal INTEGER NOT NULL,"
    "  text TEXT NOT NULL, PRIMARY KEY (chapter, ordinal));"
    "CREATE TABLE IF NOT EXISTS sections (id INTEGER PRIMARY KEY AUTOINCREMENT,"
    "  chapter INTEGER NOT NULL, ordinal INTEGER NOT NULL, title TEXT NOT NULL,"
    "  UNIQUE (chapter, ordinal));"
    "CREATE TABLE IF NOT EXISTS points (section INTEGER NOT NULL, ordinal INTEGER NOT NULL,"
    "  text TEXT NOT NULL, PRIMARY KEY (section, ordinal));"
    "CREATE TABLE IF NOT EXISTS section_formulas (section INTEGER NOT NULL,"
    "  ordinal INTEGER NOT NULL, display TEXT NOT NULL, condition TEXT NOT NULL,"
    "  formula_id TEXT NOT NULL, display_only TEXT NOT NULL DEFAULT '',"
    "  PRIMARY KEY (section, ordinal));"

    "CREATE TABLE IF NOT EXISTS runs (id INTEGER PRIMARY KEY, area TEXT NOT NULL,"
    "  description TEXT NOT NULL, result TEXT NOT NULL, valid INTEGER NOT NULL,"
    "  payload TEXT NOT NULL DEFAULT '');"
    "CREATE TABLE IF NOT EXISTS equations (id INTEGER PRIMARY KEY AUTOINCREMENT,"
    "  title TEXT NOT NULL, latex TEXT NOT NULL);"
    "CREATE TABLE IF NOT EXISTS notes (id INTEGER PRIMARY KEY CHECK (id = 1), body TEXT NOT NULL);"
    "CREATE TABLE IF NOT EXISTS session_meta (key TEXT PRIMARY KEY, value TEXT NOT NULL);"
    "CREATE TABLE IF NOT EXISTS settings (key TEXT PRIMARY KEY, value TEXT NOT NULL);";

const char* kContentTables =
    "DELETE FROM section_formulas; DELETE FROM points; DELETE FROM sections;"
    "DELETE FROM objectives; DELETE FROM chapters;"
    "DELETE FROM formula_vars; DELETE FROM formula_forms; DELETE FROM formulas;";

const char* kSessionTables =
    "DELETE FROM runs; DELETE FROM equations; DELETE FROM notes; DELETE FROM session_meta;";

bool readMeta(sqlite3* db, const std::string& key, std::string& value) {
    Stmt statement;
    if (!statement.prepare(db, "SELECT value FROM meta WHERE key = ?1;", nullptr)) {
        return false;
    }
    statement.bindText(1, key);
    if (sqlite3_step(statement.get()) != SQLITE_ROW) {
        return false;
    }
    value = statement.text(0);
    return true;
}

bool writeMeta(sqlite3* db, const std::string& key, const std::string& value,
               std::string* error) {
    Stmt statement;
    if (!statement.prepare(db,
                           "INSERT INTO meta (key, value) VALUES (?1, ?2)"
                           " ON CONFLICT (key) DO UPDATE SET value = excluded.value;",
                           error)) {
        return false;
    }
    statement.bindText(1, key);
    statement.bindText(2, value);
    return step(db, statement, error);
}

bool writeContent(sqlite3* db, const std::vector<Formula>& formulas,
                  const std::vector<StudyChapter>& chapters, std::string* error) {
    Stmt formula;
    Stmt form;
    Stmt variable;
    Stmt chapter;
    Stmt objective;
    Stmt section;
    Stmt point;
    Stmt sectionFormula;

    if (!formula.prepare(db,
                         "INSERT INTO formulas (id, ordinal, title, chapter, note)"
                         " VALUES (?1, ?2, ?3, ?4, ?5);",
                         error) ||
        !form.prepare(db,
                      "INSERT INTO formula_forms (formula_id, ordinal, symbol, expression)"
                      " VALUES (?1, ?2, ?3, ?4);",
                      error) ||
        !variable.prepare(db,
                          "INSERT INTO formula_vars (formula_id, ordinal, symbol, name, unit, value)"
                          " VALUES (?1, ?2, ?3, ?4, ?5, ?6);",
                          error) ||
        !chapter.prepare(db,
                         "INSERT INTO chapters (number, title, reference, summary)"
                         " VALUES (?1, ?2, ?3, ?4);",
                         error) ||
        !objective.prepare(db,
                           "INSERT INTO objectives (chapter, ordinal, text) VALUES (?1, ?2, ?3);",
                           error) ||
        !section.prepare(db,
                         "INSERT INTO sections (chapter, ordinal, title) VALUES (?1, ?2, ?3);",
                         error) ||
        !point.prepare(db, "INSERT INTO points (section, ordinal, text) VALUES (?1, ?2, ?3);",
                       error) ||
        !sectionFormula.prepare(db,
                                "INSERT INTO section_formulas (section, ordinal, display, condition,"
                                " formula_id, display_only) VALUES (?1, ?2, ?3, ?4, ?5, ?6);",
                                error)) {
        return false;
    }

    for (std::size_t index = 0; index < formulas.size(); ++index) {
        const Formula& entry = formulas[index];
        formula.bindText(1, entry.id);
        formula.bindInt(2, static_cast<int>(index));
        formula.bindText(3, entry.title);
        formula.bindText(4, entry.chapter);
        formula.bindText(5, entry.note);
        if (!step(db, formula, error) || sqlite3_reset(formula.get()) != SQLITE_OK) {
            return false;
        }

        for (std::size_t i = 0; i < entry.forms.size(); ++i) {
            form.bindText(1, entry.id);
            form.bindInt(2, static_cast<int>(i));
            form.bindText(3, entry.forms[i].symbol);
            form.bindText(4, entry.forms[i].expression);
            if (!step(db, form, error) || sqlite3_reset(form.get()) != SQLITE_OK) {
                return false;
            }
        }

        for (std::size_t i = 0; i < entry.variables.size(); ++i) {
            variable.bindText(1, entry.id);
            variable.bindInt(2, static_cast<int>(i));
            variable.bindText(3, entry.variables[i].symbol);
            variable.bindText(4, entry.variables[i].name);
            variable.bindText(5, entry.variables[i].unit);
            variable.bindDouble(6, entry.variables[i].value);
            if (!step(db, variable, error) || sqlite3_reset(variable.get()) != SQLITE_OK) {
                return false;
            }
        }
    }

    for (const StudyChapter& entry : chapters) {
        chapter.bindInt(1, entry.number);
        chapter.bindText(2, entry.title);
        chapter.bindText(3, entry.reference);
        chapter.bindText(4, entry.summary);
        if (!step(db, chapter, error) || sqlite3_reset(chapter.get()) != SQLITE_OK) {
            return false;
        }

        for (std::size_t i = 0; i < entry.objectives.size(); ++i) {
            objective.bindInt(1, entry.number);
            objective.bindInt(2, static_cast<int>(i));
            objective.bindText(3, entry.objectives[i]);
            if (!step(db, objective, error) || sqlite3_reset(objective.get()) != SQLITE_OK) {
                return false;
            }
        }

        for (std::size_t s = 0; s < entry.sections.size(); ++s) {
            const StudySection& block = entry.sections[s];
            section.bindInt(1, entry.number);
            section.bindInt(2, static_cast<int>(s));
            section.bindText(3, block.title);
            if (!step(db, section, error) || sqlite3_reset(section.get()) != SQLITE_OK) {
                return false;
            }
            const sqlite3_int64 sectionId = sqlite3_last_insert_rowid(db);

            for (std::size_t i = 0; i < block.points.size(); ++i) {
                point.bindInt(1, static_cast<int>(sectionId));
                point.bindInt(2, static_cast<int>(i));
                point.bindText(3, block.points[i]);
                if (!step(db, point, error) || sqlite3_reset(point.get()) != SQLITE_OK) {
                    return false;
                }
            }

            for (std::size_t i = 0; i < block.formulas.size(); ++i) {
                sectionFormula.bindInt(1, static_cast<int>(sectionId));
                sectionFormula.bindInt(2, static_cast<int>(i));
                sectionFormula.bindText(3, block.formulas[i].display);
                sectionFormula.bindText(4, block.formulas[i].condition);
                sectionFormula.bindText(5, block.formulas[i].formulaId);
                sectionFormula.bindText(6, block.formulas[i].displayOnly);
                if (!step(db, sectionFormula, error) ||
                    sqlite3_reset(sectionFormula.get()) != SQLITE_OK) {
                    return false;
                }
            }
        }
    }
    return true;
}

void hashText(std::uint64_t& hash, const std::string& text) {
    for (const char byte : text) {
        hash ^= static_cast<unsigned char>(byte);
        hash *= 1099511628211ULL;
    }
    hash ^= 0x1fU;   // field separator, so ["ab","c"] and ["a","bc"] differ
    hash *= 1099511628211ULL;
}

void hashNumber(std::uint64_t& hash, long long value) {
    hashText(hash, std::to_string(value));
}

} // namespace

std::string contentSignature(const std::vector<Formula>& formulas,
                             const std::vector<StudyChapter>& chapters) {
    std::uint64_t hash = 1469598103934665603ULL;
    hashNumber(hash, static_cast<long long>(formulas.size()));
    for (const Formula& formula : formulas) {
        hashText(hash, formula.id);
        hashText(hash, formula.chapter);
        hashText(hash, formula.title);
        hashText(hash, formula.note);
        for (const FormulaForm& form : formula.forms) {
            hashText(hash, form.symbol);
            hashText(hash, form.expression);
        }
        for (const FormulaVariable& variable : formula.variables) {
            hashText(hash, variable.symbol);
            hashText(hash, variable.name);
            hashText(hash, variable.unit);
        }
    }
    hashNumber(hash, static_cast<long long>(chapters.size()));
    for (const StudyChapter& chapter : chapters) {
        hashNumber(hash, chapter.number);
        hashText(hash, chapter.title);
        hashText(hash, chapter.reference);
        hashText(hash, chapter.summary);
        for (const std::string& objective : chapter.objectives) {
            hashText(hash, objective);
        }
        for (const StudySection& section : chapter.sections) {
            hashText(hash, section.title);
            for (const std::string& point : section.points) {
                hashText(hash, point);
            }
            for (const StudyFormula& formula : section.formulas) {
                hashText(hash, formula.display);
                hashText(hash, formula.condition);
                hashText(hash, formula.formulaId);
                hashText(hash, formula.displayOnly);
            }
        }
    }

    static const char* digits = "0123456789abcdef";
    std::string text(16, '0');
    for (int i = 15; i >= 0; --i) {
        text[static_cast<std::size_t>(i)] = digits[hash & 0xfU];
        hash >>= 4U;
    }
    return text;
}

struct Database::Impl {
    sqlite3* db = nullptr;
    std::string path;
    std::string backup;   ///< the pre-migration copy, empty when the file was current
};

Database::Database() : impl_(std::make_unique<Impl>()) {}

Database::~Database() {
    close();
}

bool Database::open(const std::string& path, std::string* error) {
    close();
    const int flags = SQLITE_OPEN_READWRITE | SQLITE_OPEN_CREATE | SQLITE_OPEN_FULLMUTEX;
    if (sqlite3_open_v2(path.c_str(), &impl_->db, flags, nullptr) != SQLITE_OK) {
        setError(error, impl_->db, "cannot open " + path);
        close();
        return false;
    }
    impl_->path = path;
    sqlite3_busy_timeout(impl_->db, 2000);

    if (!exec(impl_->db, "PRAGMA foreign_keys = ON;", error)) {
        close();
        return false;
    }
    if (path != ":memory:" &&
        !exec(impl_->db, "PRAGMA journal_mode = WAL; PRAGMA synchronous = NORMAL;", error)) {
        close();
        return false;
    }
    if (!exec(impl_->db, kSchema, error)) {
        close();
        return false;
    }
    // Before an older file is changed, keep a copy of it: a migration that goes wrong must cost
    // nothing. The copy is named after the version it holds, so two migrations do not overwrite
    // each other's evidence.
    impl_->backup.clear();
    const int versionBefore = schemaVersion();
    if (path != ":memory:" && versionBefore > 0 && versionBefore < kSchemaVersion) {
        const std::string backup = path + ".v" + std::to_string(versionBefore) + ".bak";
        std::error_code ignored;
        std::filesystem::copy_file(path, backup, std::filesystem::copy_options::overwrite_existing,
                                   ignored);
        if (!ignored) {
            impl_->backup = backup;
        }
    }

    if (schemaVersion() == 0) {
        if (!writeMeta(impl_->db, "schema_version", std::to_string(kSchemaVersion), error)) {
            close();
            return false;
        }
    } else if (schemaVersion() < 2) {
        // v2 added `display_only` to the section formulas: a v1 file keeps its rows.
        if (!hasColumn(impl_->db, "section_formulas", "display_only") &&
            !exec(impl_->db,
                  "ALTER TABLE section_formulas ADD COLUMN display_only TEXT NOT NULL"
                  " DEFAULT '';",
                  error)) {
            close();
            return false;
        }
        if (!writeMeta(impl_->db, "schema_version", std::to_string(kSchemaVersion), error)) {
            close();
            return false;
        }
    }
    if (schemaVersion() < 4) {
        // v4 added the `settings` table (kSchema creates it); the version is what records that the
        // file may hold preferences now.
        if (!writeMeta(impl_->db, "schema_version", std::to_string(kSchemaVersion), error)) {
            close();
            return false;
        }
    }
    if (schemaVersion() < 3) {
        // v3 added `runs.payload`: the inputs a run came from, so it can be reloaded.
        if (!hasColumn(impl_->db, "runs", "payload") &&
            !exec(impl_->db,
                  "ALTER TABLE runs ADD COLUMN payload TEXT NOT NULL DEFAULT '';", error)) {
            close();
            return false;
        }
        if (!writeMeta(impl_->db, "schema_version", std::to_string(kSchemaVersion), error)) {
            close();
            return false;
        }
    }
    return true;
}

void Database::close() {
    if (impl_->db != nullptr) {
        sqlite3_close(impl_->db);
        impl_->db = nullptr;
    }
    impl_->path.clear();
}

bool Database::isOpen() const {
    return impl_->db != nullptr;
}

const std::string& Database::path() const {
    return impl_->path;
}

namespace {

void loadFormulaChildren(sqlite3* db, Formula& formula) {
    Stmt forms;
    if (forms.prepare(db,
                      "SELECT symbol, expression FROM formula_forms"
                      " WHERE formula_id = ?1 ORDER BY ordinal;",
                      nullptr)) {
        forms.bindText(1, formula.id);
        while (sqlite3_step(forms.get()) == SQLITE_ROW) {
            formula.forms.push_back(FormulaForm{forms.text(0), forms.text(1)});
        }
    }

    Stmt variables;
    if (variables.prepare(db,
                          "SELECT symbol, name, unit, value FROM formula_vars"
                          " WHERE formula_id = ?1 ORDER BY ordinal;",
                          nullptr)) {
        variables.bindText(1, formula.id);
        while (sqlite3_step(variables.get()) == SQLITE_ROW) {
            formula.variables.push_back(
                FormulaVariable{variables.text(0), variables.text(1), variables.text(2),
                                variables.real(3)});
        }
    }
}

} // namespace

int Database::schemaVersion() const {
    if (!isOpen()) {
        return 0;
    }
    std::string value;
    if (!readMeta(impl_->db, "schema_version", value) || value.empty()) {
        return 0;
    }
    return std::stoi(value);
}

bool Database::setting(const std::string& key, std::string& value) const {
    if (!isOpen()) {
        return false;
    }
    Stmt statement;
    if (!statement.prepare(impl_->db, "SELECT value FROM settings WHERE key = ?1;", nullptr)) {
        return false;
    }
    statement.bindText(1, key);
    if (sqlite3_step(statement.get()) != SQLITE_ROW) {
        return false;
    }
    value = statement.text(0);
    return true;
}

bool Database::setSetting(const std::string& key, const std::string& value, std::string* error) {
    if (!isOpen()) {
        if (error != nullptr) {
            *error = "the database is not open";
        }
        return false;
    }
    Stmt statement;
    if (!statement.prepare(impl_->db,
                           "INSERT INTO settings (key, value) VALUES (?1, ?2)"
                           " ON CONFLICT (key) DO UPDATE SET value = excluded.value;",
                           error)) {
        return false;
    }
    statement.bindText(1, key);
    statement.bindText(2, value);
    return step(impl_->db, statement, error);
}

std::string Database::migrationBackup() const {
    return impl_->backup;
}

bool Database::prepare(const std::vector<Formula>& formulas,
                       const std::vector<StudyChapter>& chapters, std::string* error) {
    if (!isOpen()) {
        if (error != nullptr) {
            *error = "database is not open";
        }
        return false;
    }

    if (formulas.empty() || chapters.empty()) {
        if (error != nullptr) {
            *error = "refusing to seed an empty catalogue";
        }
        return false;
    }

    const std::string signature = contentSignature(formulas, chapters);
    std::string stored;
    if (readMeta(impl_->db, "content_signature", stored) && stored == signature) {
        return true;
    }

    if (!exec(impl_->db, "BEGIN IMMEDIATE;", error)) {
        return false;
    }
    std::string failure;
    const bool ok = exec(impl_->db, kContentTables, &failure) &&
                    writeContent(impl_->db, formulas, chapters, &failure) &&
                    writeMeta(impl_->db, "content_signature", signature, &failure);
    if (!ok) {
        exec(impl_->db, "ROLLBACK;", nullptr);
        if (error != nullptr) {
            *error = failure;
        }
        return false;
    }
    return exec(impl_->db, "COMMIT;", error);
}

std::vector<Formula> Database::formulas(std::string* error) const {
    std::vector<Formula> result;
    if (!isOpen()) {
        if (error != nullptr) {
            *error = "database is not open";
        }
        return result;
    }

    Stmt statement;
    if (!statement.prepare(impl_->db,
                           "SELECT id, title, chapter, note FROM formulas ORDER BY ordinal;",
                           error)) {
        return result;
    }
    while (sqlite3_step(statement.get()) == SQLITE_ROW) {
        Formula formula;
        formula.id = statement.text(0);
        formula.title = statement.text(1);
        formula.chapter = statement.text(2);
        formula.note = statement.text(3);
        result.push_back(std::move(formula));
    }
    for (Formula& formula : result) {
        loadFormulaChildren(impl_->db, formula);
    }
    return result;
}

std::vector<StudyChapter> Database::chapters(std::string* error) const {
    std::vector<StudyChapter> result;
    if (!isOpen()) {
        if (error != nullptr) {
            *error = "database is not open";
        }
        return result;
    }

    Stmt statement;
    if (!statement.prepare(impl_->db,
                           "SELECT number, title, reference, summary FROM chapters"
                           " ORDER BY number;",
                           error)) {
        return result;
    }
    while (sqlite3_step(statement.get()) == SQLITE_ROW) {
        StudyChapter chapter;
        chapter.number = statement.integer(0);
        chapter.title = statement.text(1);
        chapter.reference = statement.text(2);
        chapter.summary = statement.text(3);
        result.push_back(std::move(chapter));
    }

    for (StudyChapter& chapter : result) {
        Stmt objectives;
        if (objectives.prepare(impl_->db,
                               "SELECT text FROM objectives WHERE chapter = ?1 ORDER BY ordinal;",
                               nullptr)) {
            objectives.bindInt(1, chapter.number);
            while (sqlite3_step(objectives.get()) == SQLITE_ROW) {
                chapter.objectives.push_back(objectives.text(0));
            }
        }

        Stmt sections;
        if (!sections.prepare(impl_->db,
                              "SELECT id, title FROM sections WHERE chapter = ?1"
                              " ORDER BY ordinal;",
                              nullptr)) {
            continue;
        }
        sections.bindInt(1, chapter.number);
        while (sqlite3_step(sections.get()) == SQLITE_ROW) {
            StudySection block;
            block.title = sections.text(1);
            const int sectionId = sections.integer(0);

            Stmt points;
            if (points.prepare(impl_->db,
                               "SELECT text FROM points WHERE section = ?1 ORDER BY ordinal;",
                               nullptr)) {
                points.bindInt(1, sectionId);
                while (sqlite3_step(points.get()) == SQLITE_ROW) {
                    block.points.push_back(points.text(0));
                }
            }

            Stmt formulas;
            if (formulas.prepare(impl_->db,
                                 "SELECT display, condition, formula_id, display_only"
                                 " FROM section_formulas"
                                 " WHERE section = ?1 ORDER BY ordinal;",
                                 nullptr)) {
                formulas.bindInt(1, sectionId);
                while (sqlite3_step(formulas.get()) == SQLITE_ROW) {
                    block.formulas.push_back(
                        StudyFormula{formulas.text(0), formulas.text(1), formulas.text(2),
                                     formulas.text(3)});
                }
            }
            chapter.sections.push_back(std::move(block));
        }
    }
    return result;
}

bool Database::saveSession(const Session& session, std::string* error) {
    if (!isOpen()) {
        if (error != nullptr) {
            *error = "database is not open";
        }
        return false;
    }

    if (!exec(impl_->db, "BEGIN IMMEDIATE;", error)) {
        return false;
    }

    std::string failure;
    bool ok = exec(impl_->db, kSessionTables, &failure);

    Stmt run;
    if (ok) {
        ok = run.prepare(impl_->db,
                         "INSERT INTO runs (id, area, description, result, valid, payload)"
                         " VALUES (?1, ?2, ?3, ?4, ?5, ?6);",
                         &failure);
    }
    for (const RunRecord& record : session.runs()) {
        if (!ok) {
            break;
        }
        run.bindInt(1, record.id);
        run.bindText(2, record.area);
        run.bindText(3, record.description);
        run.bindText(4, record.result);
        run.bindInt(5, record.valid ? 1 : 0);
        run.bindText(6, record.payload);
        ok = step(impl_->db, run, &failure) && sqlite3_reset(run.get()) == SQLITE_OK;
    }

    Stmt equation;
    if (ok) {
        ok = equation.prepare(impl_->db,
                              "INSERT INTO equations (title, latex) VALUES (?1, ?2);", &failure);
    }
    for (const EquationNote& note : session.equations()) {
        if (!ok) {
            break;
        }
        equation.bindText(1, note.title);
        equation.bindText(2, note.latex);
        ok = step(impl_->db, equation, &failure) && sqlite3_reset(equation.get()) == SQLITE_OK;
    }

    Stmt text;
    if (ok) {
        ok = text.prepare(impl_->db, "INSERT INTO notes (id, body) VALUES (1, ?1);", &failure);
    }
    if (ok) {
        text.bindText(1, session.notes());
        ok = step(impl_->db, text, &failure);
    }

    if (ok) {
        ok = writeMeta(impl_->db, "session_title", session.title(), &failure) &&
             writeMeta(impl_->db, "session_export", session.lastExport(), &failure);
    }

    if (!ok) {
        exec(impl_->db, "ROLLBACK;", nullptr);
        if (error != nullptr) {
            *error = failure;
        }
        return false;
    }
    return exec(impl_->db, "COMMIT;", error);
}

bool Database::loadSession(Session& session, std::string* error) const {
    if (!isOpen()) {
        if (error != nullptr) {
            *error = "database is not open";
        }
        return false;
    }

    session = Session{};

    Stmt runs;
    if (!runs.prepare(impl_->db,
                      "SELECT area, description, result, valid, payload FROM runs ORDER BY id;",
                      error)) {
        return false;
    }
    while (sqlite3_step(runs.get()) == SQLITE_ROW) {
        session.addRun(runs.text(0), runs.text(1), runs.text(2), runs.integer(3) != 0,
                       runs.text(4));
    }

    Stmt equations;
    if (!equations.prepare(impl_->db, "SELECT title, latex FROM equations ORDER BY id;", error)) {
        return false;
    }
    while (sqlite3_step(equations.get()) == SQLITE_ROW) {
        session.addEquation(EquationNote{equations.text(0), equations.text(1)});
    }

    Stmt notes;
    if (!notes.prepare(impl_->db, "SELECT body FROM notes WHERE id = 1;", error)) {
        return false;
    }
    if (sqlite3_step(notes.get()) == SQLITE_ROW) {
        session.setNotes(notes.text(0));
    }

    std::string value;
    if (readMeta(impl_->db, "session_title", value)) {
        session.setTitle(value);
    }
    if (readMeta(impl_->db, "session_export", value)) {
        session.setLastExport(value);
    }
    return true;
}

std::string Database::defaultPath() {
    return dataDirectory() + "/sigmos.db";
}

} // namespace sigmos::data
