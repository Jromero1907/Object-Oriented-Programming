#include "DataStorage.h"

#include "DateUtils.h"

#include <nlohmann/json.hpp>

#include <filesystem>
#include <fstream>
#include <cctype>
#include <limits>
#include <string>
#include <system_error>
#include <vector>

namespace {

using json = nlohmann::json;

bool isWhitespaceOnly(const std::string& text) {
    for (const unsigned char character : text) {
        if (std::isspace(character) == 0) {
            return false;
        }
    }

    return true;
}

json checklistToJson(const ChecklistItem& item) {
    return json{
        {"description", item.description},
        {"completed", item.completed}
    };
}

bool checklistFromJson(const json& value, ChecklistItem& item,
                       bool allowEmptyDescription) {
    if (!value.is_object() || !value.contains("description") ||
        !value.contains("completed") ||
        !value.at("description").is_string() ||
        !value.at("completed").is_boolean()) {
        return false;
    }

    const std::string description = value.at("description").get<std::string>();
    if (isWhitespaceOnly(description) &&
        (!allowEmptyDescription || !description.empty())) {
        return false;
    }

    item.description = description;
    item.completed = value.at("completed").get<bool>();
    return true;
}

json morningToJson(const MorningCheckIn& morning) {
    return json{
        {"medicationTaken", morning.medicationTaken()},
        {"hydrationChecked", morning.hydrationChecked()},
        {"nutritionChecked", morning.nutritionChecked()},
        {"movementChecked", morning.movementChecked()},
        {"positiveMindsetChecked", morning.positiveMindsetChecked()}
    };
}

bool morningFromJson(const json& value, MorningCheckIn& morning) {
    if (!value.is_object()) {
        return false;
    }

    const char* fields[] = {
        "medicationTaken", "hydrationChecked", "nutritionChecked",
        "movementChecked", "positiveMindsetChecked"
    };

    for (const char* field : fields) {
        if (!value.contains(field) || !value.at(field).is_boolean()) {
            return false;
        }
    }

    morning.setMedicationTaken(value.at("medicationTaken").get<bool>());
    morning.setHydrationChecked(value.at("hydrationChecked").get<bool>());
    morning.setNutritionChecked(value.at("nutritionChecked").get<bool>());
    morning.setMovementChecked(value.at("movementChecked").get<bool>());
    morning.setPositiveMindsetChecked(
        value.at("positiveMindsetChecked").get<bool>());
    return true;
}

json habitTrackerToJson(const HabitTracker& habits) {
    return json{
        {"waterCups", habits.waterCups()},
        {"walkingCompleted", habits.walkingCompleted()},
        {"stretchingCompleted", habits.stretchingCompleted()},
        {"workoutCompleted", habits.workoutCompleted()},
        {"additionalActivity", checklistToJson(habits.additionalActivity())}
    };
}

bool habitTrackerFromJson(const json& value, HabitTracker& habits) {
    if (!value.is_object() || !value.contains("waterCups") ||
        !value.contains("walkingCompleted") ||
        !value.contains("stretchingCompleted") ||
        !value.contains("workoutCompleted") ||
        !value.contains("additionalActivity") ||
        !value.at("waterCups").is_number_integer() ||
        !value.at("walkingCompleted").is_boolean() ||
        !value.at("stretchingCompleted").is_boolean() ||
        !value.at("workoutCompleted").is_boolean()) {
        return false;
    }

    const int waterCups = value.at("waterCups").get<int>();
    if (!habits.setWaterCups(waterCups)) {
        return false;
    }

    ChecklistItem additionalActivity;
    if (!checklistFromJson(value.at("additionalActivity"),
                           additionalActivity, true)) {
        return false;
    }

    habits.setWalkingCompleted(
        value.at("walkingCompleted").get<bool>());
    habits.setStretchingCompleted(
        value.at("stretchingCompleted").get<bool>());
    habits.setWorkoutCompleted(
        value.at("workoutCompleted").get<bool>());
    habits.setAdditionalActivity(additionalActivity);
    return true;
}

json journalToJson(const Journal& journal) {
    return json{
        {"brainDump", journal.brainDump()},
        {"wentWell", journal.wentWell()},
        {"improvementsTomorrow", journal.improvementsTomorrow()},
        {"accomplishments", journal.accomplishments()},
        {"tomorrowPriorities", journal.tomorrowPriorities()}
    };
}

bool journalFromJson(const json& value, Journal& journal) {
    if (!value.is_object()) {
        return false;
    }

    const char* fields[] = {
        "brainDump", "wentWell", "improvementsTomorrow",
        "accomplishments", "tomorrowPriorities"
    };

    for (const char* field : fields) {
        if (!value.contains(field) || !value.at(field).is_string()) {
            return false;
        }
    }

    journal.setBrainDump(value.at("brainDump").get<std::string>());
    journal.setWentWell(value.at("wentWell").get<std::string>());
    journal.setImprovementsTomorrow(
        value.at("improvementsTomorrow").get<std::string>());
    journal.setAccomplishments(
        value.at("accomplishments").get<std::string>());
    journal.setTomorrowPriorities(
        value.at("tomorrowPriorities").get<std::string>());
    return true;
}

json taskToJson(const Task& task) {
    return json{
        {"id", task.getId()},
        {"description", task.getDescription()},
        {"completed", task.isCompleted()}
    };
}

bool taskFromJson(const json& value, Task& task) {
    if (!value.is_object() || !value.contains("id") ||
        !value.contains("description") || !value.contains("completed") ||
        !value.at("id").is_number_integer() ||
        !value.at("description").is_string() ||
        !value.at("completed").is_boolean()) {
        return false;
    }

    task = Task(
        value.at("id").get<int>(),
        value.at("description").get<std::string>(),
        value.at("completed").get<bool>());
    return true;
}

json recordToJson(const PlannerRecord& record) {
    json priorities = json::array();
    for (const std::string& priority : record.topThreePriorities()) {
        priorities.push_back(priority);
    }

    json mustDo = json::array();
    for (const ChecklistItem& item : record.mustDoToday()) {
        mustDo.push_back(checklistToJson(item));
    }

    json tasks = json::array();
    for (const Task& task : record.tasks().getTasks()) {
        tasks.push_back(taskToJson(task));
    }

    json quickWins = json::array();
    for (const ChecklistItem& item : record.quickWins()) {
        quickWins.push_back(checklistToJson(item));
    }

    return json{
        {"revision", record.revision()},
        {"morningCheckIn", morningToJson(record.morningCheckIn())},
        {"topThreePriorities", priorities},
        {"mustDoToday", mustDo},
        {"tasks", tasks},
        {"nextTaskId", record.tasks().getNextId()},
        {"quickWins", quickWins},
        {"habitTracker", habitTrackerToJson(record.habitTracker())},
        {"journal", journalToJson(record.journal())}
    };
}

bool recordFromJson(const std::string& date, const json& value,
                    PlannerRecord& record) {
    if (!DateUtils::isValidDate(date) || !value.is_object() ||
        !value.contains("morningCheckIn") ||
        !value.contains("topThreePriorities") ||
        !value.contains("mustDoToday") || !value.contains("tasks") ||
        !value.contains("nextTaskId") ||
        !value.contains("quickWins") || !value.contains("habitTracker") ||
        !value.contains("journal") ||
        !value.at("topThreePriorities").is_array() ||
        value.at("topThreePriorities").size() != 3 ||
        !value.at("mustDoToday").is_array() ||
        !value.at("tasks").is_array() ||
        !value.at("quickWins").is_array() ||
        !value.at("nextTaskId").is_number_integer()) {
        return false;
    }

    PlannerRecord parsedRecord(date);
    if (value.contains("revision")) {
        if (!value.at("revision").is_number_unsigned()) {
            return false;
        }
        parsedRecord.setRevision(
            value.at("revision").get<std::uint64_t>());
    }
    if (!morningFromJson(value.at("morningCheckIn"),
                         parsedRecord.morningCheckIn()) ||
        !habitTrackerFromJson(value.at("habitTracker"),
                              parsedRecord.habitTracker()) ||
        !journalFromJson(value.at("journal"), parsedRecord.journal())) {
        return false;
    }

    for (std::size_t index = 0; index < 3; ++index) {
        if (!value.at("topThreePriorities").at(index).is_string()) {
            return false;
        }
        parsedRecord.topThreePriorities()[index] =
            value.at("topThreePriorities").at(index).get<std::string>();
    }

    for (const json& itemValue : value.at("mustDoToday")) {
        ChecklistItem item;
        if (!checklistFromJson(itemValue, item, false)) {
            return false;
        }
        parsedRecord.mustDoToday().push_back(item);
    }

    std::vector<Task> restoredTasks;
    for (const json& taskValue : value.at("tasks")) {
        Task task(0, "");
        if (!taskFromJson(taskValue, task)) {
            return false;
        }
        restoredTasks.push_back(task);
    }
    if (!parsedRecord.tasks().restoreTasks(
            restoredTasks, value.at("nextTaskId").get<int>())) {
        return false;
    }

    for (const json& itemValue : value.at("quickWins")) {
        ChecklistItem item;
        if (!checklistFromJson(itemValue, item, false)) {
            return false;
        }
        parsedRecord.quickWins().push_back(item);
    }

    record = parsedRecord;
    return true;
}

bool recordIsValid(const std::string& date, const PlannerRecord& record) {
    if (!DateUtils::isValidDate(date) || record.date() != date ||
        record.habitTracker().waterCups() < 0 ||
        record.habitTracker().waterCups() > 8) {
        return false;
    }

    const ChecklistItem& additional =
        record.habitTracker().additionalActivity();
    if (!additional.description.empty() &&
        isWhitespaceOnly(additional.description)) {
        return false;
    }

    const auto validItems = [](const std::vector<ChecklistItem>& items) {
        for (const ChecklistItem& item : items) {
            if (isWhitespaceOnly(item.description)) {
                return false;
            }
        }
        return true;
    };

    if (!validItems(record.mustDoToday()) || !validItems(record.quickWins())) {
        return false;
    }

    std::vector<Task> tasks;
    for (const Task& task : record.tasks().getTasks()) {
        tasks.push_back(task);
    }

    TaskManager validationManager;
    return validationManager.restoreTasks(tasks, record.tasks().getNextId());
}

}  // namespace

bool StorageLoadResult::mayCreateNewFile() const {
    return status == StorageLoadStatus::Loaded ||
           status == StorageLoadStatus::Missing;
}

DataStorage::DataStorage(const std::string& filePath)
    : filePath_(filePath) {}

StorageLoadResult DataStorage::load(
    std::map<std::string, PlannerRecord>& records) const {
    const std::filesystem::path path(filePath_);
    std::error_code filesystemError;

    if (!std::filesystem::exists(path, filesystemError)) {
        if (filesystemError) {
            return {StorageLoadStatus::Error,
                    "Unable to inspect planner data file."};
        }
        return {StorageLoadStatus::Missing, "Planner data file is missing."};
    }

    std::ifstream input(path);
    if (!input) {
        return {StorageLoadStatus::Error,
                "Unable to open planner data file."};
    }

    try {
        json root;
        input >> root;

        if (!root.is_object() || !root.contains("version") ||
            !root.contains("dates") || !root.at("version").is_number_integer() ||
            root.at("version").get<int>() != 1 ||
            !root.at("dates").is_object()) {
            return {StorageLoadStatus::Corrupt,
                    "Planner data file has an unsupported structure."};
        }

        std::map<std::string, PlannerRecord> parsedRecords;
        for (auto iterator = root.at("dates").begin();
             iterator != root.at("dates").end(); ++iterator) {
            PlannerRecord record;
            if (!recordFromJson(iterator.key(), iterator.value(), record)) {
                return {StorageLoadStatus::Corrupt,
                        "Planner data file contains an invalid date record."};
            }
            parsedRecords.emplace(iterator.key(), record);
        }

        records = parsedRecords;
        return {StorageLoadStatus::Loaded, "Planner data loaded."};
    } catch (const json::exception&) {
        return {StorageLoadStatus::Corrupt,
                "Planner data file contains invalid JSON."};
    } catch (const std::exception&) {
        return {StorageLoadStatus::Error,
                "Planner data file could not be read."};
    }
}

bool DataStorage::save(
    const std::map<std::string, PlannerRecord>& records) const {
    for (const auto& entry : records) {
        if (!recordIsValid(entry.first, entry.second)) {
            return false;
        }
    }

    json root{
        {"version", 1},
        {"dates", json::object()}
    };

    for (const auto& entry : records) {
        root["dates"][entry.first] = recordToJson(entry.second);
    }

    const std::filesystem::path path(filePath_);
    const std::filesystem::path parent = path.parent_path();
    std::error_code filesystemError;
    if (!parent.empty()) {
        std::filesystem::create_directories(parent, filesystemError);
        if (filesystemError) {
            return false;
        }
    }

    const std::filesystem::path temporaryPath = path.string() + ".tmp";
    {
        std::ofstream output(temporaryPath, std::ios::trunc);
        if (!output) {
            return false;
        }

        output << root.dump(2) << '\n';
        output.flush();
        if (!output) {
            return false;
        }
    }

    std::filesystem::rename(temporaryPath, path, filesystemError);
    return !filesystemError;
}

nlohmann::json DataStorage::serializeRecord(const PlannerRecord& record) {
    return recordToJson(record);
}

bool DataStorage::deserializeRecord(const std::string& date,
                                    const nlohmann::json& value,
                                    PlannerRecord& record) {
    return recordFromJson(date, value, record);
}

bool DataStorage::validateRecord(const std::string& date,
                                 const PlannerRecord& record) {
    return recordIsValid(date, record);
}

const std::string& DataStorage::filePath() const {
    return filePath_;
}
