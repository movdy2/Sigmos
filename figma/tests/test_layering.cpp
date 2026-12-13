// Architecture guard: src/core stays Qt-free and free of PHY104 leftovers, and the UI never
// reaches into the engine's implementation. Scans the tracked sources, so a violation names
// the offending file and line.
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

namespace {

int failures = 0;

std::vector<fs::path> sourceFiles(const fs::path& directory) {
    std::vector<fs::path> files;
    if (!fs::exists(directory)) {
        return files;
    }
    for (const auto& entry : fs::recursive_directory_iterator(directory)) {
        if (!entry.is_regular_file()) {
            continue;
        }
        const std::string extension = entry.path().extension().string();
        if (extension == ".h" || extension == ".cpp" || extension == ".hpp") {
            files.push_back(entry.path());
        }
    }
    return files;
}

void scan(const fs::path& root, const fs::path& directory, const std::vector<std::string>& banned,
          const std::string& rule) {
    for (const auto& path : sourceFiles(root / directory)) {
        std::ifstream stream(path);
        std::string line;
        int number = 0;
        while (std::getline(stream, line)) {
            ++number;
            for (const auto& needle : banned) {
                if (line.find(needle) != std::string::npos) {
                    ++failures;
                    std::cerr << "layering violation in " << fs::relative(path, root).string() << ":"
                              << number << " (" << rule << "): " << line << "\n";
                }
            }
        }
    }
}

} // namespace

int main(int argc, char** argv) {
    const fs::path root = argc > 1 ? fs::path(argv[1]) : fs::path(SIGMOS_SOURCE_DIR);

    // 1. The engine and the store must stay buildable without Qt.
    scan(root, "src/core", {"#include <Q", "#include \"Q", "QString", "QWidget"}, "core must be Qt-free");
    scan(root, "src/data", {"#include <Q", "#include \"Q", "QString", "QWidget"}, "data must be Qt-free");
    scan(root, "src/data", {"MainWindow", "WorkbenchPage", "QPrinter"}, "data must not depend on the UI");

    // 2. No leftovers from the PHY104 optical assistant.
    scan(root, "src", {"phy104", "PHY104", "Snell", "wavelength", "Optical"}, "no optics leftovers");

    // 3. The UI may depend on the engine, never the other way around.
    scan(root, "src/core", {"../ui/", "ui/", "MainWindow", "WorkbenchPage"}, "core must not depend on the UI");

    // 4. The engine is a library of headers + sources; no hidden main().
    for (const auto& path : sourceFiles(root / "src/core")) {
        std::ifstream stream(path);
        std::string content((std::istreambuf_iterator<char>(stream)), std::istreambuf_iterator<char>());
        if (path.extension() == ".cpp" && content.find("int main(") != std::string::npos) {
            ++failures;
            std::cerr << "layering violation: " << path << " defines main()\n";
        }
    }

    // 5. Reports and the UI are native: no HTML/JS anywhere in the produced artefacts, and the
    //    repository helper tools are Lua only (no Python build/check scripts).
    scan(root, "src", {"<html", "<!DOCTYPE", "</div>", "QWebEngineView", "setHtml("},
         "no HTML/web reports");
    for (const auto& path : sourceFiles(root / "src")) {
        const std::string extension = path.extension().string();
        if (extension == ".html" || extension == ".htm" || extension == ".js") {
            ++failures;
            std::cerr << "layering violation: " << fs::relative(path, root).string()
                      << " is a web asset; Sigmos is a native Qt app\n";
        }
    }
    if (fs::exists(root / "preview")) {
        ++failures;
        std::cerr << "layering violation: preview/ contains a browser mirror; "
                     "the Qt .ui forms are the only UI\n";
    }
    for (const auto& entry : fs::recursive_directory_iterator(root / "tools")) {
        if (!entry.is_regular_file()) {
            continue;
        }
        const std::string extension = entry.path().extension().string();
        if (extension == ".py" || extension == ".sh") {
            ++failures;
            std::cerr << "layering violation: " << fs::relative(entry.path(), root).string()
                      << " is not a Lua tool\n";
        }
    }

    // 6. Qt Designer forms are processed by AUTOUIC (never a hand-edited ui_*.h).
    const fs::path uiDirectory = root / "src/ui";
    if (fs::exists(uiDirectory / "CMakeLists.txt")) {
        std::ifstream stream(uiDirectory / "CMakeLists.txt");
        std::string content((std::istreambuf_iterator<char>(stream)),
                            std::istreambuf_iterator<char>());
        if (content.find("AUTOUIC") == std::string::npos) {
            ++failures;
            std::cerr << "layering violation: src/ui/CMakeLists.txt must enable AUTOUIC\n";
        }
        if (content.find("ui_") != std::string::npos) {
            ++failures;
            std::cerr << "layering violation: src/ui must not reference generated ui_* headers\n";
        }
    }

    // 7. The UI must be part of the CMake graph when Qt is available (guards a silent drop).
    if (!fs::exists(root / "src/ui/CMakeLists.txt")) {
        ++failures;
        std::cerr << "missing src/ui/CMakeLists.txt\n";
    }

    if (failures == 0) {
        std::cout << "test_layering: all checks passed\n";
        return 0;
    }
    std::cerr << "test_layering: " << failures << " violation(s)\n";
    return 1;
}
