#pragma once
// Persistence layer: where `.sigmos` session files live on disk.
// No Qt and no SQL: one plain-text file per session, written by src/core/Session.
#include "Session.h"

#include <string>
#include <vector>

namespace sigmos::data {

/// One `.sigmos` file found on disk, as listed by the Session page.
struct SessionFile {
    std::string path;   // absolute path
    std::string name;   // file name without the extension
    std::size_t runs = 0;
    std::string modified;   // "2026-12-12 22:41" (local time)
};

/// `$XDG_DATA_HOME/sigmos`, falling back to `$HOME/.local/share/sigmos`, then `./sigmos-data`.
std::string dataDirectory();

/// `dataDirectory()/sessions`.
std::string sessionsDirectory();

/// `<sessionsDirectory()>/<slug>.sigmos`.
std::string sessionPath(const std::string& slug);

bool ensureDirectory(const std::string& path, std::string* error = nullptr);

/// Writes the session atomically (temporary file + rename).
bool saveSession(const std::string& path, const Session& session, std::string* error = nullptr);

/// Reads and parses a session file.
bool loadSession(const std::string& path, Session& session, std::string* error = nullptr);

/// Every readable `.sigmos` file, newest first. A missing directory is not an error.
std::vector<SessionFile> listSessions(std::string* error = nullptr);

bool removeSession(const std::string& path, std::string* error = nullptr);

} // namespace sigmos::data
