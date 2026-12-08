#include "WebServer.h"

#include "PlannerApi.h"

#include "httplib.h"

#include <csignal>
#include <filesystem>
#include <iostream>

namespace {

httplib::Server* activeServer = nullptr;

void stopActiveServer(int) {
    if (activeServer != nullptr) {
        activeServer->stop();
    }
}

}  // namespace

WebServer::WebServer(DailyPlanner& planner,
                     const std::string& websiteDirectory, int port)
    : planner_(planner), websiteDirectory_(websiteDirectory), port_(port) {}

int WebServer::run() {
    httplib::Server server;
    PlannerApi plannerApi(planner_);
    plannerApi.registerRoutes(server);

    const std::filesystem::path websitePath(websiteDirectory_);
    if (std::filesystem::is_directory(websitePath)) {
        if (!server.set_mount_point("/", websiteDirectory_)) {
            std::cerr << "Unable to serve the website directory: "
                      << websiteDirectory_ << '\n';
            return 1;
        }
    } else {
        server.Get("/", [](const httplib::Request&, httplib::Response& response) {
            response.set_content(
                "Daily Focus Planner API is running. The website files are not "
                "available yet.\n",
                "text/plain");
        });
    }

    server.set_error_handler([](const httplib::Request& request,
                                httplib::Response& response) {
        if (response.status != 404) {
            // Route handlers already provided a specific error response.
            // Preserve its status and body instead of replacing it.
            return;
        }

        if (request.path.rfind("/api/", 0) == 0) {
            response.set_content(
                "{\"error\":\"The requested API route was not found.\"}",
                "application/json");
        } else {
            response.set_content("The requested local planner resource was not found.\n",
                                 "text/plain");
        }
    });

    activeServer = &server;
    std::signal(SIGINT, stopActiveServer);
    std::signal(SIGTERM, stopActiveServer);

    std::cout << "Starting Daily Focus Planner API on http://127.0.0.1:"
              << port_ << '\n';
    std::cout << "Press Ctrl+C to stop the local server.\n";

    const bool started = server.listen("127.0.0.1", port_);
    activeServer = nullptr;

    if (!started) {
        std::cerr << "Unable to start the local planner server on "
                  << "127.0.0.1:" << port_
                  << ". The port may already be in use or unavailable.\n";
        return 1;
    }

    if (started) {
        std::cout << "The local planner server stopped cleanly.\n";
    }
    return 0;
}
