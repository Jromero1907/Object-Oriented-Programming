#include "PlannerApi.h"

#include "DateUtils.h"

#include <nlohmann/json.hpp>

#include <limits>
#include <string>

namespace {

using json = nlohmann::json;
constexpr std::size_t kMaximumRequestBodyBytes = 1024 * 1024;

void sendJson(httplib::Response& response, int status, const json& value) {
    response.status = status;
    response.set_content(value.dump(), "application/json");
}

void sendError(httplib::Response& response, int status,
               const std::string& message) {
    sendJson(response, status, json{{"error", message}});
}

bool requireDate(const httplib::Request& request, httplib::Response& response,
                 std::string& date) {
    if (!request.has_param("date")) {
        sendError(response, 400,
                  "A date query parameter in YYYY-MM-DD format is required.");
        return false;
    }

    date = request.get_param_value("date");
    if (!DateUtils::isValidDate(date)) {
        sendError(response, 400,
                  "The date must be a valid calendar date in YYYY-MM-DD format.");
        return false;
    }

    return true;
}

bool parseBody(const httplib::Request& request, httplib::Response& response,
               json& body) {
    if (request.body.size() > kMaximumRequestBodyBytes) {
        sendError(response, 413, "The request body is too large.");
        return false;
    }

    body = json::parse(request.body, nullptr, false);
    if (body.is_discarded() || !body.is_object()) {
        sendError(response, 400, "The request body must be a valid JSON object.");
        return false;
    }

    return true;
}

bool requireString(const json& body, const char* field,
                   std::string& value) {
    if (!body.contains(field) || !body.at(field).is_string()) {
        return false;
    }

    value = body.at(field).get<std::string>();
    return true;
}

bool requireBoolean(const json& body, const char* field, bool& value) {
    if (!body.contains(field) || !body.at(field).is_boolean()) {
        return false;
    }

    value = body.at(field).get<bool>();
    return true;
}

bool requireInteger(const json& body, const char* field, int& value) {
    if (!body.contains(field) || !body.at(field).is_number_integer()) {
        return false;
    }

    try {
        value = body.at(field).get<int>();
    } catch (const json::exception&) {
        return false;
    }

    return true;
}

bool savePlanner(DailyPlanner& planner, httplib::Response& response) {
    if (!planner.save()) {
        sendError(response, 500,
                  "The planner change was not saved to local storage.");
        return false;
    }

    return true;
}

json recordResponse(const std::string& date, const PlannerRecord& record) {
    json value = DataStorage::serializeRecord(record);
    value["date"] = date;
    return value;
}

bool loadRecordForResponse(DailyPlanner& planner, const std::string& date,
                           PlannerRecord& record) {
    if (planner.copyRecord(date, record)) {
        return true;
    }

    record = PlannerRecord(date);
    return true;
}

bool parsePathId(const httplib::Request& request, int& id) {
    try {
        const long long parsed = std::stoll(request.matches[1].str());
        if (parsed <= 0 || parsed > std::numeric_limits<int>::max()) {
            return false;
        }
        id = static_cast<int>(parsed);
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

bool parsePathIndex(const httplib::Request& request, std::size_t& index) {
    try {
        const unsigned long long parsed =
            std::stoull(request.matches[1].str());
        if (parsed > std::numeric_limits<std::size_t>::max()) {
            return false;
        }
        index = static_cast<std::size_t>(parsed);
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

}  // namespace

PlannerApi::PlannerApi(DailyPlanner& planner)
    : planner_(planner) {}

void PlannerApi::registerRoutes(httplib::Server& server) {
    server.Get("/api/day", [this](const httplib::Request& request,
                                   httplib::Response& response) {
        std::string date;
        if (!requireDate(request, response, date)) {
            return;
        }

        PlannerRecord record;
        loadRecordForResponse(planner_, date, record);
        sendJson(response, 200, recordResponse(date, record));
    });

    server.Put("/api/day", [this](const httplib::Request& request,
                                   httplib::Response& response) {
        std::lock_guard<std::mutex> mutationLock(mutationMutex_);
        std::string date;
        if (!requireDate(request, response, date)) {
            return;
        }

        json body;
        if (!parseBody(request, response, body)) {
            return;
        }

        std::uint64_t requestedRevision = 0;
        bool validRevision = false;
        try {
            if (!body.contains("revision") ||
                !body.at("revision").is_number_integer() ||
                body.at("revision").get<long long>() < 0) {
                validRevision = false;
            } else {
                requestedRevision = body.at("revision").get<std::uint64_t>();
                validRevision = true;
            }
        } catch (const json::exception&) {
            validRevision = false;
        }
        if (!validRevision) {
            sendError(response, 400,
                      "A non-negative planner revision is required.");
            return;
        }

        PlannerRecord record;
        if (!DataStorage::deserializeRecord(date, body, record)) {
            sendError(response, 400, "The planner record is invalid.");
            return;
        }
        record.setRevision(requestedRevision);

        if (!planner_.replaceRecordIfNewer(date, record)) {
            sendError(response, 409,
                      "This planner snapshot is older than the saved information.");
            return;
        }

        if (!savePlanner(planner_, response)) {
            return;
        }

        sendJson(response, 200, recordResponse(date, record));
    });

    server.Get("/api/tasks", [this](const httplib::Request& request,
                                     httplib::Response& response) {
        std::string date;
        if (!requireDate(request, response, date)) {
            return;
        }

        PlannerRecord record;
        loadRecordForResponse(planner_, date, record);
        const json completeRecord = DataStorage::serializeRecord(record);
        sendJson(response, 200, json{
            {"date", date},
            {"tasks", completeRecord.at("tasks")},
            {"nextTaskId", completeRecord.at("nextTaskId")}
        });
    });

    server.Post("/api/tasks", [this](const httplib::Request& request,
                                      httplib::Response& response) {
        std::lock_guard<std::mutex> mutationLock(mutationMutex_);
        std::string date;
        if (!requireDate(request, response, date)) {
            return;
        }

        json body;
        std::string description;
        if (!parseBody(request, response, body) ||
            !requireString(body, "description", description) ||
            description.size() > 1000) {
            sendError(response, 400,
                      "A task description of 1,000 characters or fewer is required.");
            return;
        }

        const int taskId = planner_.addTask(date, description);
        if (taskId < 0) {
            sendError(response, 400,
                      "The task description cannot be empty or whitespace-only.");
            return;
        }
        if (!savePlanner(planner_, response)) {
            return;
        }

        sendJson(response, 201, json{{"date", date}, {"id", taskId}});
    });

    server.Patch(R"(/api/tasks/(\d+))",
                 [this](const httplib::Request& request,
                        httplib::Response& response) {
        std::lock_guard<std::mutex> mutationLock(mutationMutex_);
        std::string date;
        int taskId = 0;
        if (!requireDate(request, response, date) ||
            !parsePathId(request, taskId)) {
            sendError(response, 400, "A valid task ID is required.");
            return;
        }

        json body;
        bool completed = false;
        if (!parseBody(request, response, body) ||
            !requireBoolean(body, "completed", completed)) {
            sendError(response, 400,
                      "The completed field must be a boolean.");
            return;
        }

        if (!planner_.setTaskCompleted(date, taskId, completed)) {
            sendError(response, 404, "The task was not found for that date.");
            return;
        }
        if (!savePlanner(planner_, response)) {
            return;
        }

        sendJson(response, 200,
                 json{{"date", date}, {"id", taskId}, {"completed", completed}});
    });

    server.Delete(R"(/api/tasks/(\d+))",
                  [this](const httplib::Request& request,
                         httplib::Response& response) {
        std::lock_guard<std::mutex> mutationLock(mutationMutex_);
        std::string date;
        int taskId = 0;
        if (!requireDate(request, response, date) ||
            !parsePathId(request, taskId)) {
            sendError(response, 400, "A valid task ID is required.");
            return;
        }

        if (!planner_.deleteTask(date, taskId)) {
            sendError(response, 404, "The task was not found for that date.");
            return;
        }
        if (!savePlanner(planner_, response)) {
            return;
        }

        sendJson(response, 200, json{{"date", date}, {"deleted", taskId}});
    });

    server.Patch("/api/morning", [this](const httplib::Request& request,
                                         httplib::Response& response) {
        std::lock_guard<std::mutex> mutationLock(mutationMutex_);
        std::string date;
        json body;
        std::string field;
        bool checked = false;
        if (!requireDate(request, response, date) ||
            !parseBody(request, response, body) ||
            !requireString(body, "field", field) ||
            !requireBoolean(body, "checked", checked) ||
            !planner_.setMorningField(date, field, checked)) {
            sendError(response, 400,
                      "A valid morning field and boolean checked value are required.");
            return;
        }
        if (savePlanner(planner_, response)) {
            sendJson(response, 200, json{{"date", date}, {"field", field},
                                         {"checked", checked}});
        }
    });

    server.Patch("/api/priorities", [this](const httplib::Request& request,
                                            httplib::Response& response) {
        std::lock_guard<std::mutex> mutationLock(mutationMutex_);
        std::string date;
        json body;
        int index = -1;
        std::string priority;
        if (!requireDate(request, response, date) ||
            !parseBody(request, response, body) ||
            !requireInteger(body, "index", index) || index < 0 || index > 2 ||
            !requireString(body, "priority", priority) ||
            priority.size() > 1000 ||
            !planner_.setPriority(date, static_cast<std::size_t>(index), priority)) {
            sendError(response, 400,
                      "A priority index from 0 to 2 and valid priority text are required.");
            return;
        }
        if (savePlanner(planner_, response)) {
            sendJson(response, 200, json{{"date", date}, {"index", index},
                                         {"priority", priority}});
        }
    });

    server.Patch("/api/water", [this](const httplib::Request& request,
                                       httplib::Response& response) {
        std::lock_guard<std::mutex> mutationLock(mutationMutex_);
        std::string date;
        json body;
        int cups = -1;
        if (!requireDate(request, response, date) ||
            !parseBody(request, response, body) ||
            !requireInteger(body, "cups", cups) || cups < 0 || cups > 8 ||
            !planner_.setWaterCups(date, cups)) {
            sendError(response, 400, "Water intake must be an integer from 0 to 8.");
            return;
        }
        if (savePlanner(planner_, response)) {
            sendJson(response, 200, json{{"date", date}, {"cups", cups}});
        }
    });

    server.Patch("/api/movement", [this](const httplib::Request& request,
                                          httplib::Response& response) {
        std::lock_guard<std::mutex> mutationLock(mutationMutex_);
        std::string date;
        json body;
        std::string field;
        bool completed = false;
        if (!requireDate(request, response, date) ||
            !parseBody(request, response, body) ||
            !requireString(body, "field", field) ||
            !requireBoolean(body, "completed", completed)) {
            sendError(response, 400,
                      "A movement field and boolean completed value are required.");
            return;
        }

        bool changed = false;
        if (field == "additionalActivity") {
            std::string description;
            if (!requireString(body, "description", description) ||
                description.size() > 1000) {
                sendError(response, 400,
                          "Additional movement requires valid description text.");
                return;
            }
            changed = planner_.setAdditionalActivity(
                date, ChecklistItem{description, completed});
        } else {
            changed = planner_.setMovementField(date, field, completed);
        }

        if (!changed) {
            sendError(response, 400, "The movement field is invalid.");
            return;
        }
        if (savePlanner(planner_, response)) {
            sendJson(response, 200, json{{"date", date}, {"field", field},
                                         {"completed", completed}});
        }
    });

    server.Patch("/api/journal", [this](const httplib::Request& request,
                                         httplib::Response& response) {
        std::lock_guard<std::mutex> mutationLock(mutationMutex_);
        std::string date;
        json body;
        std::string field;
        std::string text;
        if (!requireDate(request, response, date) ||
            !parseBody(request, response, body) ||
            !requireString(body, "field", field) ||
            !requireString(body, "text", text) || text.size() > 10000 ||
            !planner_.setJournalField(date, field, text)) {
            sendError(response, 400,
                      "A valid journal field and text value are required.");
            return;
        }
        if (savePlanner(planner_, response)) {
            sendJson(response, 200, json{{"date", date}, {"field", field}});
        }
    });

    server.Post("/api/must-do", [this](const httplib::Request& request,
                                        httplib::Response& response) {
        std::lock_guard<std::mutex> mutationLock(mutationMutex_);
        std::string date;
        json body;
        std::string description;
        if (!requireDate(request, response, date) ||
            !parseBody(request, response, body) ||
            !requireString(body, "description", description) ||
            description.size() > 1000 ||
            !planner_.addMustDoItem(date, description)) {
            sendError(response, 400,
                      "A non-empty Must Do Today description is required.");
            return;
        }
        if (savePlanner(planner_, response)) {
            sendJson(response, 201, json{{"date", date}, {"created", true}});
        }
    });

    server.Patch(R"(/api/must-do/(\d+))",
                 [this](const httplib::Request& request,
                        httplib::Response& response) {
        std::lock_guard<std::mutex> mutationLock(mutationMutex_);
        std::string date;
        if (!requireDate(request, response, date)) {
            return;
        }
        json body;
        bool completed = false;
        if (!parseBody(request, response, body) ||
            !requireBoolean(body, "completed", completed)) {
            sendError(response, 400, "The completed field must be a boolean.");
            return;
        }
        std::size_t index = 0;
        if (!parsePathIndex(request, index)) {
            sendError(response, 400, "A valid Must Do Today index is required.");
            return;
        }
        if (!planner_.setMustDoCompleted(date, index, completed)) {
            sendError(response, 404, "The Must Do Today item was not found.");
            return;
        }
        if (savePlanner(planner_, response)) {
            sendJson(response, 200, json{{"date", date}, {"index", index},
                                         {"completed", completed}});
        }
    });

    server.Delete(R"(/api/must-do/(\d+))",
                  [this](const httplib::Request& request,
                         httplib::Response& response) {
        std::lock_guard<std::mutex> mutationLock(mutationMutex_);
        std::string date;
        if (!requireDate(request, response, date)) {
            return;
        }
        std::size_t index = 0;
        if (!parsePathIndex(request, index)) {
            sendError(response, 400, "A valid Must Do Today index is required.");
            return;
        }
        if (!planner_.removeMustDoItem(date, index)) {
            sendError(response, 404, "The Must Do Today item was not found.");
            return;
        }
        if (savePlanner(planner_, response)) {
            sendJson(response, 200, json{{"date", date}, {"deleted", index}});
        }
    });

    server.Post("/api/quick-wins", [this](const httplib::Request& request,
                                           httplib::Response& response) {
        std::lock_guard<std::mutex> mutationLock(mutationMutex_);
        std::string date;
        json body;
        std::string description;
        if (!requireDate(request, response, date) ||
            !parseBody(request, response, body) ||
            !requireString(body, "description", description) ||
            description.size() > 1000 ||
            !planner_.addQuickWin(date, description)) {
            sendError(response, 400,
                      "A non-empty Quick Win description is required.");
            return;
        }
        if (savePlanner(planner_, response)) {
            sendJson(response, 201, json{{"date", date}, {"created", true}});
        }
    });

    server.Patch(R"(/api/quick-wins/(\d+))",
                 [this](const httplib::Request& request,
                        httplib::Response& response) {
        std::lock_guard<std::mutex> mutationLock(mutationMutex_);
        std::string date;
        if (!requireDate(request, response, date)) {
            return;
        }
        json body;
        bool completed = false;
        if (!parseBody(request, response, body) ||
            !requireBoolean(body, "completed", completed)) {
            sendError(response, 400, "The completed field must be a boolean.");
            return;
        }
        std::size_t index = 0;
        if (!parsePathIndex(request, index)) {
            sendError(response, 400, "A valid Quick Win index is required.");
            return;
        }
        if (!planner_.setQuickWinCompleted(date, index, completed)) {
            sendError(response, 404, "The Quick Win item was not found.");
            return;
        }
        if (savePlanner(planner_, response)) {
            sendJson(response, 200, json{{"date", date}, {"index", index},
                                         {"completed", completed}});
        }
    });

    server.Delete(R"(/api/quick-wins/(\d+))",
                  [this](const httplib::Request& request,
                         httplib::Response& response) {
        std::lock_guard<std::mutex> mutationLock(mutationMutex_);
        std::string date;
        if (!requireDate(request, response, date)) {
            return;
        }
        std::size_t index = 0;
        if (!parsePathIndex(request, index)) {
            sendError(response, 400, "A valid Quick Win index is required.");
            return;
        }
        if (!planner_.removeQuickWin(date, index)) {
            sendError(response, 404, "The Quick Win item was not found.");
            return;
        }
        if (savePlanner(planner_, response)) {
            sendJson(response, 200, json{{"date", date}, {"deleted", index}});
        }
    });
}
