#ifndef PLANNER_API_H
#define PLANNER_API_H

#include "DailyPlanner.h"

#include "httplib.h"

#include <mutex>

class PlannerApi {
public:
    explicit PlannerApi(DailyPlanner& planner);

    void registerRoutes(httplib::Server& server);

private:
    DailyPlanner& planner_;
    std::mutex mutationMutex_;
};

#endif  // PLANNER_API_H
