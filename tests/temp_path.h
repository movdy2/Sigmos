#pragma once
// A writable file in the system temporary directory. The tests run on Linux and on Windows, and
// "/tmp" only exists on one of them, so the path is asked for rather than assumed.
#include <filesystem>
#include <string>

inline std::string sigmosTestPath(const std::string& name) {
    std::error_code ignored;
    const std::filesystem::path directory = std::filesystem::temp_directory_path(ignored);
    return (directory / name).string();
}
