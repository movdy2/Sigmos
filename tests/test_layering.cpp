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
    const fs::path root = argc > 1 ? fs::path(argv[1]) : fs::path(MATH105_SOURCE_DIR);

    // 1. The engine must stay buildable without Qt.
    scan(root, "src/core", {"#include <Q", "#include \"Q", "QString", "QWidget"}, "core must be Qt-free");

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

    // 5. The UI must be part of the CMake graph when Qt is available (guards a silent drop).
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
