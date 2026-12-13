// Session persistence: `.sigmos` files are written atomically, listed and read back.
#include "SessionStore.h"

#include <chrono>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

namespace {

int failures = 0;

#define CHECK(condition)                                                                           \
    do {                                                                                           \
        if (!(condition)) {                                                                        \
            ++failures;                                                                            \
            std::cerr << "FAIL line " << __LINE__ << ": " #condition "\n";                         \
        }                                                                                          \
    } while (0)

bool contains(const std::string& text, const std::string& fragment) {
    return text.find(fragment) != std::string::npos;
}

void setDataHome(const fs::path& path) {
#if defined(_WIN32)
    _putenv_s("XDG_DATA_HOME", path.string().c_str());
#else
    setenv("XDG_DATA_HOME", path.string().c_str(), 1);
#endif
}

void testDirectories(const fs::path& sandbox) {
    setDataHome(sandbox);
    const std::string directory = sigmos::data::dataDirectory();
    CHECK(directory == (sandbox / "sigmos").string());
    CHECK(contains(sigmos::data::sessionsDirectory(), "sessions"));
    CHECK(contains(sigmos::data::sessionPath("Lab 04 · t-test"), "lab-04-t-test.sigmos"));

    // Nothing saved yet: an empty list, not an error.
    std::string error;
    CHECK(sigmos::data::listSessions(&error).empty());
    CHECK(error.empty());
}

void testSaveLoadList(const fs::path& sandbox) {
    setDataHome(sandbox);
    sigmos::Session session;
    session.setTitle("lab_04 session");
    session.setNotes("Sample mean 82.42 against μ0 = 78.");
    session.addRun("Hypothesis test", "n = 36 · t = 2.7455", "p = 0.0095 · reject H0");

    const std::string path = sigmos::data::sessionPath("lab_04 session");
    std::string error;
    CHECK(sigmos::data::saveSession(path, session, &error));
    CHECK(error.empty());
    CHECK(fs::exists(path));
    CHECK(!fs::exists(path + ".tmp"));   // the temporary file was renamed away

    const std::vector<sigmos::data::SessionFile> files = sigmos::data::listSessions(&error);
    CHECK(files.size() == 1);
    if (!files.empty()) {
        CHECK(files.front().name == "lab-04-session");
        CHECK(files.front().runs == 1);
        CHECK(!files.front().modified.empty());
    }

    sigmos::Session loaded;
    CHECK(sigmos::data::loadSession(path, loaded, &error));
    CHECK(loaded.title() == "lab_04 session");
    CHECK(loaded.runCount() == 1);
    CHECK(loaded.notes() == session.notes());

    // A second save replaces the file instead of appending.
    loaded.addRun("Probability Lab", "Normal μ = 100 σ = 15", "P(X ≤ 115) = 0.8413");
    CHECK(sigmos::data::saveSession(path, loaded, &error));
    sigmos::Session reloaded;
    CHECK(sigmos::data::loadSession(path, reloaded, &error));
    CHECK(reloaded.runCount() == 2);

    CHECK(sigmos::data::removeSession(path, &error));
    CHECK(!fs::exists(path));
    CHECK(sigmos::data::listSessions(&error).empty());
}

void testFailures(const fs::path& sandbox) {
    setDataHome(sandbox);
    std::string error;

    sigmos::Session session;
    CHECK(!sigmos::data::loadSession((sandbox / "missing.sigmos").string(), session, &error));
    CHECK(contains(error, "Could not read"));

    // A broken file is reported, and the caller's session stays untouched.
    const fs::path broken = sandbox / "sigmos" / "sessions" / "broken.sigmos";
    fs::create_directories(broken.parent_path());
    {
        std::ofstream out(broken);
        out << "not a sigmos file\n";
    }
    error.clear();
    CHECK(!sigmos::data::loadSession(broken.string(), session, &error));
    CHECK(contains(error, "header"));
    CHECK(session.runCount() == 0);
    CHECK(!sigmos::data::removeSession((sandbox / "missing.sigmos").string(), &error));
}

} // namespace

int main() {
    const fs::path sandbox =
        fs::temp_directory_path() /
        ("sigmos-store-test-" +
         std::to_string(std::chrono::steady_clock::now().time_since_epoch().count()));
    std::error_code code;
    fs::remove_all(sandbox, code);
    fs::create_directories(sandbox, code);
    CHECK(!code);

    testDirectories(sandbox);
    testSaveLoadList(sandbox);
    testFailures(sandbox);

    fs::remove_all(sandbox, code);

    if (failures == 0) {
        std::cout << "test_session_store: all checks passed\n";
        return 0;
    }
    std::cerr << "test_session_store: " << failures << " failure(s)\n";
    return 1;
}
