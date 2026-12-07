#include "DailyPlanner.h"
#include "DataStorage.h"
#include "TaskManager.h"
#include "TaskUI.h"
#include "WebServer.h"

#include <iostream>
#include <string>

int runConsoleApplication() {
    TaskManager taskManager;
    TaskUI taskUI(taskManager, taskManager);
    taskUI.run();
    return 0;
}

int runWebApplication() {
    DataStorage storage("Agentic-Programming/data/planner-data.json");
    DailyPlanner planner(storage);
    const StorageLoadResult loadResult = planner.load();

    if (loadResult.status == StorageLoadStatus::Corrupt ||
        loadResult.status == StorageLoadStatus::Error) {
        std::cerr << "Unable to load planner data: " << loadResult.message
                  << '\n';
        return 1;
    }

    WebServer server(planner, "Agentic-Programming/web", 8080);
    return server.run();
}

int main(int argc, char* argv[]) {
    if (argc == 1) {
        return runConsoleApplication();
    }

    if (argc == 2 && std::string(argv[1]) == "--web") {
        return runWebApplication();
    }

    std::cerr << "Usage: " << argv[0] << " [--web]\n";
    return 1;
}
