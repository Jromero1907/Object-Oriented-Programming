#ifndef WEB_SERVER_H
#define WEB_SERVER_H

#include "DailyPlanner.h"

#include <string>

class WebServer {
public:
    WebServer(DailyPlanner& planner, const std::string& websiteDirectory,
              int port = 8080);

    int run();

private:
    DailyPlanner& planner_;
    std::string websiteDirectory_;
    int port_;
};

#endif  // WEB_SERVER_H
