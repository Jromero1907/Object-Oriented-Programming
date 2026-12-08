#include "ApplicationPaths.h"

ApplicationPaths ApplicationPaths::fromExecutable(
    const std::string& executablePath) {
    std::error_code error;
    std::filesystem::path path(executablePath);
    path = std::filesystem::absolute(path, error);
    if (error) {
        path = std::filesystem::current_path(error) / executablePath;
    }

    path = std::filesystem::weakly_canonical(path, error);
    if (error) {
        path = path.lexically_normal();
    }

    std::filesystem::path directory = path.parent_path();
    if (std::filesystem::is_directory(directory / "web")) {
        return ApplicationPaths(directory);
    }

    const std::filesystem::path nestedDirectory =
        directory / "Agentic-Programming";
    if (std::filesystem::is_directory(nestedDirectory / "web")) {
        return ApplicationPaths(nestedDirectory);
    }

    return ApplicationPaths(directory);
}

ApplicationPaths::ApplicationPaths(const std::filesystem::path& directory)
    : applicationDirectory_(directory) {}

const std::filesystem::path& ApplicationPaths::applicationDirectory() const {
    return applicationDirectory_;
}

std::filesystem::path ApplicationPaths::websiteDirectory() const {
    return applicationDirectory_ / "web";
}

std::filesystem::path ApplicationPaths::defaultDataFile() const {
    return applicationDirectory_ / "data" / "planner-data.json";
}
