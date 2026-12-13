#include "SessionStore.h"

#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <system_error>

namespace sigmos::data {
namespace fs = std::filesystem;

namespace {

void setError(std::string* error, const std::string& message) {
    if (error != nullptr) {
        *error = message;
    }
}

std::string formatTime(const fs::file_time_type& time) {
    const auto systemTime = std::chrono::system_clock::now() +
                            (time - fs::file_time_type::clock::now());
    const std::time_t stamp = std::chrono::system_clock::to_time_t(systemTime);
    std::tm local{};
#if defined(_WIN32)
    localtime_s(&local, &stamp);
#else
    localtime_r(&stamp, &local);
#endif
    char buffer[32] = {};
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M", &local);
    return buffer;
}

} // namespace

std::string dataDirectory() {
    if (const char* xdg = std::getenv("XDG_DATA_HOME"); xdg != nullptr && *xdg != '\0') {
        return (fs::path(xdg) / "sigmos").string();
    }
    if (const char* home = std::getenv("HOME"); home != nullptr && *home != '\0') {
        return (fs::path(home) / ".local" / "share" / "sigmos").string();
    }
    return "sigmos-data";
}

std::string sessionsDirectory() {
    return (fs::path(dataDirectory()) / "sessions").string();
}

std::string sessionPath(const std::string& slug) {
    return (fs::path(sessionsDirectory()) / (Session::slug(slug) + ".sigmos")).string();
}

bool ensureDirectory(const std::string& path, std::string* error) {
    std::error_code code;
    if (fs::exists(path, code)) {
        return fs::is_directory(path, code);
    }
    if (!fs::create_directories(path, code)) {
        setError(error, "Could not create " + path + ": " + code.message());
        return false;
    }
    return true;
}

bool saveSession(const std::string& path, const Session& session, std::string* error) {
    const fs::path target(path);
    if (!ensureDirectory(target.parent_path().string(), error)) {
        return false;
    }

    const fs::path temporary = target.string() + ".tmp";
    {
        std::ofstream out(temporary, std::ios::binary | std::ios::trunc);
        if (!out) {
            setError(error, "Could not open " + temporary.string() + " for writing.");
            return false;
        }
        out << session.toText();
        if (!out.good()) {
            setError(error, "Writing " + temporary.string() + " failed.");
            return false;
        }
    }

    std::error_code code;
    fs::rename(temporary, target, code);
    if (code) {
        fs::remove(temporary, code);
        setError(error, "Could not replace " + path + ".");
        return false;
    }
    return true;
}

bool loadSession(const std::string& path, Session& session, std::string* error) {
    std::ifstream in(path, std::ios::binary);
    if (!in) {
        setError(error, "Could not read " + path + ".");
        return false;
    }
    std::ostringstream buffer;
    buffer << in.rdbuf();
    if (!Session::fromText(buffer.str(), session, error)) {
        return false;
    }
    return true;
}

std::vector<SessionFile> listSessions(std::string* error) {
    std::vector<SessionFile> files;
    const fs::path directory(sessionsDirectory());
    std::error_code code;
    if (!fs::exists(directory, code)) {
        return files;   // nothing saved yet is not an error
    }
    for (const fs::directory_entry& entry : fs::directory_iterator(directory, code)) {
        if (!entry.is_regular_file(code)) {
            continue;
        }
        if (entry.path().extension() != ".sigmos") {
            continue;
        }
        SessionFile file;
        file.path = entry.path().string();
        file.name = entry.path().stem().string();
        file.modified = formatTime(entry.last_write_time(code));
        Session parsed;
        std::string ignored;
        if (loadSession(file.path, parsed, &ignored)) {
            file.runs = parsed.runCount();
        }
        files.push_back(file);
    }
    std::sort(files.begin(), files.end(),
              [](const SessionFile& left, const SessionFile& right) {
                  return left.modified > right.modified;
              });
    if (code) {
        setError(error, "Could not list " + directory.string() + ": " + code.message());
    }
    return files;
}

bool removeSession(const std::string& path, std::string* error) {
    std::error_code code;
    if (!fs::remove(path, code)) {
        setError(error, "Could not remove " + path + ".");
        return false;
    }
    return true;
}

} // namespace sigmos::data
