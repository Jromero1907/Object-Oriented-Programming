#include "ApplicationPaths.h"
#include "DailyPlanner.h"
#include "DataStorage.h"
#include "TaskManager.h"
#include "TaskUI.h"
#include "WebServer.h"

#include <iostream>
#include <filesystem>
#include <limits>
#include <string>

int runConsoleApplication() {
    TaskManager taskManager;
    TaskUI taskUI(taskManager, taskManager);
    taskUI.run();
    return 0;
}

int runWebApplication(const ApplicationPaths& paths, int port,
                      const std::filesystem::path& dataFile) {
    DataStorage storage(dataFile.string());
    DailyPlanner planner(storage);
    const StorageLoadResult loadResult = planner.load();

    if (loadResult.status == StorageLoadStatus::Corrupt ||
        loadResult.status == StorageLoadStatus::Error) {
        std::cerr << "Unable to load planner data: " << loadResult.message
                  << '\n';
        return 1;
    }

    WebServer server(planner, paths.websiteDirectory().string(), port);
    return server.run();
}

bool parsePort(const std::string& text, int& port) {
    try {
        std::size_t parsedCharacters = 0;
        const long long parsedPort = std::stoll(text, &parsedCharacters);
        if (parsedCharacters != text.size() || parsedPort < 1 ||
            parsedPort > 65535) {
            return false;
        }
        port = static_cast<int>(parsedPort);
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

int main(int argc, char* argv[]) {
    if (argc == 1) {
        return runConsoleApplication();
    }

    bool webMode = false;
    int port = 8080;
    std::filesystem::path dataOverride;

    for (int index = 1; index < argc; ++index) {
        const std::string argument = argv[index];
        if (argument == "--web") {
            webMode = true;
        } else if (argument == "--port" && index + 1 < argc) {
            if (!parsePort(argv[++index], port)) {
                std::cerr << "The port must be an integer from 1 to 65535.\n";
                return 1;
            }
        } else if (argument == "--data" && index + 1 < argc) {
            dataOverride = argv[++index];
            if (dataOverride.empty()) {
                std::cerr << "The data path cannot be empty.\n";
                return 1;
            }
        } else {
            std::cerr << "Usage: " << argv[0]
                      << " [--web] [--port PORT] [--data DATA_FILE]\n";
            return 1;
        }
    }

    if (!webMode) {
        std::cerr << "The --port and --data options require --web.\n";
        return 1;
    }

    const ApplicationPaths paths = ApplicationPaths::fromExecutable(argv[0]);
    const std::filesystem::path dataFile = dataOverride.empty()
        ? paths.defaultDataFile()
        : dataOverride;
    return runWebApplication(paths, port, dataFile);
}
