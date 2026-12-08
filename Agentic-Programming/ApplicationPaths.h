#ifndef APPLICATION_PATHS_H
#define APPLICATION_PATHS_H

#include <filesystem>
#include <string>

class ApplicationPaths {
public:
    static ApplicationPaths fromExecutable(const std::string& executablePath);

    const std::filesystem::path& applicationDirectory() const;
    std::filesystem::path websiteDirectory() const;
    std::filesystem::path defaultDataFile() const;

private:
    explicit ApplicationPaths(const std::filesystem::path& directory);

    std::filesystem::path applicationDirectory_;
};

#endif  // APPLICATION_PATHS_H
